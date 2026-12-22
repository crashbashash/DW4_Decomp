#!/usr/bin/env python3
"""
verify.py — verify a candidate C function against the retail binary, WITH relocations.

This is the tool that makes non-trivial functions matchable. `check.py` compares
raw object bytes, which only works for self-contained leaf functions, because an
unlinked object stores *relocations* rather than addresses: `lui at,0 /
lw v0,8(at)` plus R_MIPS_HI16/LO16 against a symbol, not `lui at,0x56 /
lw v0,-8392(at)`. That is ~99% of the binary, so without relocation handling the
decomp can only ever match leaf functions.

What it does:
  1. compiles the candidate with the original compiler (MWCCPS2 3.0 via wibo),
  2. reads the object's relocations (readelf -r),
  3. resolves each symbol to a retail address — functions from
     config/SLUS-20836/symbols.txt, data from an address-bearing name (`D_0056df30`,
     `DAT_0056df30`, `g_0056df30`, ...), which is the bootstrap convention,
  4. applies the relocations to the object's bytes,
  5. diffs the result against retail, instruction by instruction.

`gp` is solved rather than supplied: for each GP-relative relocation the retail
immediate implies `gp = symbol + addend - immediate`, and if those agree across
every GP-relative operand then `gp` is known. (It has to be solved — `__start`
does `move gp, a0`, so the value is not in the ELF.)

Usage:
  verify.py 0x246780 cand.c                  # single function
  verify.py 0x246780 cand.c --verbose        # show every instruction
  verify.py 0x246780 cand.c --flags "-O3"

Exit status: 0 match, 1 mismatch, 2 error.
"""
import argparse
import bisect
import collections
import os
import re
import shutil
import struct
import threading
import subprocess
import sys

import cc
import compiler_names
import demangle
import forkpool
import exceptions as exception_records
import units
import unitcompilers
import unitobjects
import unitprofiles
from functools import lru_cache

VADDR_BASE, FILE_BASE = 0x100000, 0x80
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF_DEFAULT = os.environ.get("DW4_ELF", os.path.join(ROOT, "orig", "SLUS-20836", "SLUS_208.36"))
MWCC_DEFAULT = os.environ.get(
    "DW4_MWCC", os.path.join(ROOT, "local", "mwcps2", "3.0-011126", "mwccps2.exe"))
WIBO_DEFAULT = os.environ.get("DW4_WIBO", os.path.join(ROOT, "local", "wibo"))
FLAGS_DEFAULT = "-O3 -Iinclude"

R_HI16, R_LO16, R_26, R_32, R_GPREL16, R_LITERAL = 0x05, 0x06, 0x04, 0x02, 0x07, 0x08

# Every scratch path carries the PID **and** the thread id. `verify_one` used fixed
# names, which is why the docs said "never call it from threads" — but two
# *processes* collide just the same, and that showed up as a bogus
# `struct.error: ... actual buffer size is 18` when a per-function loop ran beside
# `make check`. Namespacing the scratch files makes the tools safe to run
# concurrently.
def TMP_TAG():
    """A scratch-file tag unique to this *call's* thread.

    It has to be a function, not a module constant: a constant froze the importing
    thread's id, so a thread pool would have every worker write the
    same scratch path. `getpid` keeps separate processes apart, `get_ident` the
    threads within one.
    """
    return "%d_%d" % (os.getpid(), threading.get_ident())
TYPES = {"R_MIPS_HI16": R_HI16, "R_MIPS_LO16": R_LO16, "R_MIPS_26": R_26,
         "R_MIPS_32": R_32, "R_MIPS_GPREL16": R_GPREL16, "R_MIPS_LITERAL": R_GPREL16}
# The one address-in-name rule, shared with tools/linkgen.py: an address-bearing name ends in an
# underscore and the eight hex digits of the address (`FUN_00100240`, `DAT_0056df30`,
# `g_objectSystem_00586dc8`). A recovered name may end in letters that read as hex
# (`g_resultSucceeded`, `set__7igVec3fFfff`); without the underscore and the full eight digits
# they are no address.
ADDR_IN_NAME = re.compile(r"_([0-9a-fA-F]{8})$")
# The bootstrap spelling proper: eight digits of an EE address (`_00586dc8`). Only a
# mapped name in this form is held to its claim; `__adddf3` ends in six hex-looking
# letters but is the runtime helper's real name.
BOOTSTRAP_NAME = re.compile(r"(?:^|[^0-9a-fA-F])(0[01][0-9a-fA-F]{6})$")
# Bootstrap names say what they point at: a `FUN_`/`thunk_` name is a function and
# may resolve only to a recorded function start; a data name (`D_`, `DAT_`, `g_`,
# `GPR_`, `PTR_`, ...) may resolve only to an address that is not inside any
# function's code. A name of neither style is a function start or data, never an
# address inside a function body (see `sym_address`).
FUNCTION_STYLE = re.compile(r"^(?:thunk_)*FUN_")
DATA_STYLE = re.compile(r"^(?:D|DAT|g|s|GPR|PTR|UNK|FLOAT|DOUBLE|BYTE|WORD|DWORD|QWORD|data|str)_")
JUMPTABLES = "config/SLUS-20836/jumptables.txt"


# ---- the section census --------------------------------------------------------
# Every section name an object of the relink may carry, each with the one reason it is
# either compared with retail or deliberately ignored. tools/test_section_census.py scans
# build/link/u_*.o and fails on any name outside these two tables; tools/check.py prints
# the census after a whole-tree run. A pattern entry is a compiled regex.
COMPARED_SECTIONS = {
    ".text": "the function body or a raw retail unit: compared word for word, placed by the link",
    ".rodata": "a switch jump table: compared with the retail table of config/SLUS-20836/jumptables.txt, placed",
    re.compile(r"^\.rodata\.dw4_[0-9a-f]{8}$"): "one of several jump tables of a unit, renamed by "
                                                  "linkgen for placement: compared like .rodata",
    ".exceptix": "the C++ exception index record: compared with config/SLUS-20836/exceptions.txt's retail record, placed",
    ".exception": "the C++ exception table: compared with the retail table, placed",
    re.compile(r"^\.exceptix\.dw4_[0-9a-f]{8}$"): "a group member's exception record kept by "
                                                   "isolate_emitted_body, renamed by retail address: compared, placed",
    re.compile(r"^\.exception\.dw4_[0-9a-f]{8}$"): "a group member's exception table kept by "
                                                    "isolate_emitted_body, renamed by retail address: compared, placed",
    ".ctor": "a unit's static-initializer table entry: compared with its slot of the retail table "
             "(STATIC_INITIALIZERS), placed there",
    re.compile(r"^\.dw4_data_[0-9a-f]{8}$"): "a whole-file unit's data section that compared equal to retail, "
                                              "renamed by retail address by isolate_unit_data: placed by linkgen",
    re.compile(r"^\.rel\.dw4_data_[0-9a-f]{8}$"): "relocations of a placed data section: applied before comparing, "
                                                  "consumed by ld",
    ".rel.ctor": "relocation of the table entry to the unit's static initializer: applied before comparing, "
                 "consumed by ld",
    ".lit4": "MWCC's float literals: every entry compared with the retail pool by fold_literals, discarded by the link",
    ".lit8": "MWCC's double literals: every entry compared with the retail pool by fold_literals, discarded by the link",
    ".data": "ee-gcc emits it empty; verify fails any content as an unowned allocated section",
    ".bss": "ee-gcc emits it empty; verify fails any content as an unowned allocated section",
    "": "the null section header every ELF carries",
    ".symtab": "ELF symbol table: not loaded",
    ".strtab": "ELF string table: not loaded",
    ".shstrtab": "ELF section-name table: not loaded",
    ".rel.text": "relocations of .text: applied by verify before comparing, consumed by ld",
    ".rel.rodata": "relocations of a jump table: applied before comparing, consumed by ld",
    re.compile(r"^\.rel\.rodata\.dw4_[0-9a-f]{8}$"): "relocations of a renamed jump table: applied, consumed by ld",
    ".rel.exceptix": "relocations of the exception record: applied before comparing, consumed by ld",
    ".rel.exception": "relocations of the exception table: applied before comparing, consumed by ld",
    re.compile(r"^\.rel\.exceptix\.dw4_[0-9a-f]{8}$"): "relocations of a group member's renamed exception "
                                                        "record: applied before comparing, consumed by ld",
    re.compile(r"^\.rel\.exception\.dw4_[0-9a-f]{8}$"): "relocations of a group member's renamed exception "
                                                         "table: applied before comparing, consumed by ld",
    ".rela.text": "ee-gcc RELA relocations of .text: applied before comparing, consumed by ld",
    ".rela.rodata": "ee-gcc RELA relocations of a jump table: applied, consumed by ld",
    ".mwcats": "MWCC's catalogue of the unit's functions: not loaded, discarded by the link script",
    ".rel.mwcats": "relocations of .mwcats: not loaded, discarded with it",
    ".comment": "compiler version string: not loaded, discarded by the link script",
    ".reginfo": "ee-gcc register-use summary: not loaded, discarded (gp comes from the retail .reginfo)",
    ".mdebug": "ee-gcc debug tag: not loaded, no content",
    ".mdebug.eabi64": "ee-gcc ABI tag: not loaded, no content",
}
# The compiler's float and double constants in the retail image, reached through gp.
LITERAL_POOL = (0x554880, 0x554974)
# The static-initializer table `__init_cpp` walks (`__ctors_start__` up to `__ctors_end__`): one word per
# compiler unit that constructs global objects, pointing at that unit's `__sinit_<file>`, in link order.
STATIC_INITIALIZERS = (0x522440, 0x522480)
LITERAL_SECTIONS = {".lit4": 4, ".lit8": 8}
# Sections the oracle knows it does not yet compare. None today: every allocated section
# of every object is compared or fails verification.
DEBT_SECTIONS = {}
EMPTY_ONLY_SECTIONS = {".data", ".bss"}


def section_role(name):
    """"compared", "debt" or None for a section name (see COMPARED_SECTIONS)."""
    for table, role in ((COMPARED_SECTIONS, "compared"), (DEBT_SECTIONS, "debt")):
        for key in table:
            if key == name if isinstance(key, str) else key.match(name):
                return role
    return None


def section_census(objects):
    """Scan relocatable objects -> (counts by name, [(object, name)] unknown, [(object, name, size)] empty-only
    sections with content). Names matching a pattern entry are counted under the pattern's glob
    (`.rodata.dw4_*`)."""
    counts, unknown, filled = {}, [], []
    for path in objects:
        for name, header in elf_section_headers(path):
            role = section_role(name)
            key = name
            for pattern in COMPARED_SECTIONS:
                if not isinstance(pattern, str) and pattern.match(name):
                    key = re.sub(r"\[0-9a-f\]\{8\}", "*", pattern.pattern).strip("^$").replace("\\", "")
            counts[key] = counts.get(key, 0) + 1
            if role is None:
                unknown.append((path, name))
            elif name in EMPTY_ONLY_SECTIONS and header[5]:
                filled.append((path, name, header[5]))
    return counts, unknown, filled


class SymbolError(ValueError):
    """A relocation symbol or definition whose name cannot be resolved honestly.

    `kind` says what the refusal is debt for (tools/check.py's categories):
    "name" — the name is wrong for a real address (a data name on a function
    start, a mapped name whose eight-digit suffix is not its address);
    "gap"  — a `FUN_` name for code no recorded function covers (symbol-map gap);
    "extent" — the address is inside another function's recorded extent.
    """
    def __init__(self, message, kind):
        super().__init__(message)
        self.kind = kind


def jumptables_path(symbols="config/SLUS-20836/symbols.txt"):
    """config/SLUS-20836/jumptables.txt beside the symbol map (so --symbols still works)."""
    cand = os.path.join(os.path.dirname(os.path.abspath(symbols)), "jumptables.txt")
    return cand if os.path.exists(cand) else JUMPTABLES


def profile_input_files(unit_flags=None, unit_compilers=None, units=None):
    """Explicit profile tables and pinned executables required in callers' cache keys.

    The per-unit cache key (buildcache.unit_profile_sha) covers the default tables row
    by row. Alternate tables must additionally cover their compiler files, including
    ones outside local/mwcps2. Resolve relative paths exactly as the profile loaders
    do, against the repo.
    """
    paths = [os.path.abspath(os.path.join(ROOT, p))
             for p in (unit_flags, unit_compilers, units) if p is not None]
    if unit_compilers is not None:
        for executable, _digest in unitcompilers.load(unit_compilers).values():
            paths.append(os.path.join(ROOT, executable))
    if units is not None:
        for executable, _digest in unitprofiles.load(units).compilers.values():
            paths.append(os.path.join(ROOT, executable))
    return tuple(sorted(set(paths)))


# The categories whose code bytes equal retail (tools/check.py): what a profile has to
# reproduce for a function to count as compiled by it.
CODE_REPRODUCED = {"match", "code-only", "name-defect", "inventory-gap"}


def code_reproduced(report):
    """True when a verify report's head says the code bytes equal retail (whatever else is owed)."""
    head = report.partition("\n")[0]
    found = re.search(r"\bcat=([\w-]+)", head)
    return bool(found) and found.group(1) in CODE_REPRODUCED


def describe_profile(profile):
    """`local/mwcps2/combat/mwccps2.exe '-O3,p -Iinclude -Cpp_exceptions off'` for a report line."""
    compiler = profile.compiler
    if os.path.isabs(compiler) and compiler.startswith(ROOT + os.sep):
        compiler = os.path.relpath(compiler, ROOT)
    return "%s '%s'" % (compiler, unitprofiles.command_flags(profile))


@lru_cache(maxsize=8)
def load_jumptables(path=None):
    """config/SLUS-20836/jumptables.txt -> {fn_va: [(jtbl_va, count)]} (see tools/jumptables.py).

    Cached: `verify_one` needs it for every candidate, and re-parsing the file is
    pure GIL-bound work a `--jobs` thread pool cannot overlap (`lru_cache` is
    itself thread-safe). The mapping is read-only by contract.
    """
    path = path or JUMPTABLES
    out = {}
    if not os.path.exists(path):
        return out
    for ln in open(path):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.split()
        out.setdefault(int(p[0], 16), []).append((int(p[1], 16), int(p[2], 16)))
    return out


@lru_cache(maxsize=8)
def read_elf(path):
    """The whole retail image, cached by path (bytes, so trivially shareable)."""
    with open(path, "rb") as fh:
        return fh.read()


def va_bytes(img, va, n):
    return img[va - VADDR_BASE + FILE_BASE:va - VADDR_BASE + FILE_BASE + n]


def loaded_bytes(img, va, n):
    """The `n` bytes at `va` as the loader lays out the image: a segment's file bytes, then the
    zeros it fills up to its memory size (where `.bss` lives). Short where no segment covers it."""
    phoff, = struct.unpack_from("<I", img, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", img, 0x2A)
    for k in range(phnum):
        p_type, offset, vaddr, _paddr, filesz, memsz = struct.unpack_from("<6I", img, phoff + k * phentsize)
        if p_type == 1 and vaddr <= va < vaddr + memsz:
            start, end = va - vaddr, min(va + n, vaddr + memsz) - vaddr
            filed = img[offset + min(start, filesz):offset + min(end, filesz)]
            return filed + bytes(end - start - len(filed))
    return b""


def load_symbols(path):
    """config/SLUS-20836/symbols.txt -> {name: (va, size)} plus {(va): name}. Cached per path.

    `verify_one` calls this once per candidate (up to three times with the address
    modes), and parsing 16k lines is enough to dominate a sweep's Python time. The
    two mappings are read-only by contract. Cached by absolute path, so a caller
    that changes directory (the fixture tests do) cannot poison another's entry.
    """
    return _load_symbols(os.path.abspath(path))


@lru_cache(maxsize=8)
def _load_symbols(path):
    by_name, by_va = {}, {}
    if not os.path.exists(path):
        return by_name, by_va      # a fixture without a map: nothing resolves by name
    for ln in open(path):
        if ln.startswith("#") or not ln.strip():
            continue
        parts = ln.split()
        va, sz, nm = int(parts[0], 16), int(parts[1], 16), parts[2]
        by_name[nm] = (va, sz)
        by_va[va] = (nm, sz)
    return by_name, by_va


def function_extents(path):
    """config/SLUS-20836/symbols.txt -> (sorted starts, [(start, end, name)]) for `code_owner`."""
    return _function_extents(os.path.abspath(path))


@lru_cache(maxsize=8)
def _function_extents(path):
    _, by_va = load_symbols(path)
    rows = sorted((va, va + size, name) for va, (name, size) in by_va.items())
    return [row[0] for row in rows], rows


def code_owner(address, symbols="config/SLUS-20836/symbols.txt"):
    """(function start, name) of the recorded function whose code holds `address`, or None."""
    starts, rows = function_extents(symbols)
    i = bisect.bisect_right(starts, address) - 1
    if i >= 0 and rows[i][0] <= address < rows[i][1]:
        return rows[i][0], rows[i][2]
    return None


def address_in_name(name):
    """The retail address a bootstrap name carries (`D_0056df30` -> 0x56df30), or None."""
    m = ADDR_IN_NAME.search(name)
    return int(m.group(1), 16) if m else None


_DATA_SYMBOLS = {}
_STRING_NAMES = {}


def data_symbols(symbols="config/SLUS-20836/symbols.txt"):
    """{name: va} for the recovered data names, from the data-names.tsv beside `symbols`.

    `function-symbol` rows are left out: those names live in the symbol map, and a row kept after
    a function's rename must not resolve. A name given two addresses, or a row whose name spells
    another address, stops the run rather than picking one.
    """
    path = os.path.join(ROOT, os.path.dirname(symbols), "data-names.tsv")
    if path in _DATA_SYMBOLS:
        return _DATA_SYMBOLS[path]
    out = {}
    if os.path.exists(path):
        with open(path) as fh:
            for ln in fh:
                if not ln.startswith("0x"):
                    continue
                va, name, rule = ln.rstrip("\n").split("\t")[:3]
                if rule == "function-symbol":
                    continue
                va = int(va, 16)
                spelled = BOOTSTRAP_NAME.search(name)
                if spelled and int(spelled.group(1), 16) != va:
                    raise ValueError(f"{path}: {name} is recorded at 0x{va:x} but spells {spelled.group(1)}")
                if out.setdefault(name, va) != va:
                    raise ValueError(f"{path}: {name} has two addresses, 0x{out[name]:x} and 0x{va:x}")
    _DATA_SYMBOLS[path] = out
    return out


def is_string_name(name, symbols="config/SLUS-20836/symbols.txt"):
    """True when data-names.tsv records `name` as a string. A string's name has no prefix to mark
    it as data, so its row does: it may never resolve into code."""
    path = os.path.join(ROOT, os.path.dirname(symbols), "data-names.tsv")
    if path not in _STRING_NAMES:
        names = set()
        if os.path.exists(path):
            with open(path) as fh:
                for ln in fh:
                    fields = ln.rstrip("\n").split("\t")
                    if ln.startswith("0x") and fields[2] in ("string-literal", "class-name"):
                        names.add(fields[1])
        _STRING_NAMES[path] = names
    return name in _STRING_NAMES[path]


def spelled_address(name, symbols="config/SLUS-20836/symbols.txt"):
    """The retail address a name stands for without the symbol map: its data-names.tsv row, else
    the address it carries (`D_0056df30` -> 0x56df30), else None."""
    base = name.split("+")[0].strip()
    table = data_symbols(symbols)
    return table[base] if base in table else address_in_name(base)


def sanitize(nm):
    return re.sub(r"[^A-Za-z0-9_]", "_", nm)


def object_text(obj):
    return object_section(obj, ".text")


# A whole-file unit's object holds one .text section per function, and the measuring tools ask for
# each function's relocations and symbols in turn: reading the object once per question made a
# library-sized unit quadratic. The answers depend only on the file, so each is kept per path,
# modification time and size; a recompile changes the key.
_READELF_CACHE = {}
_HEADER_CACHE = {}
_TABLE_CACHE = {}
_RELOCATION_LINES_CACHE = {}


def _file_key(path):
    st = os.stat(path)
    return (os.path.realpath(path), st.st_mtime_ns, st.st_size, st.st_ino, st.st_ctime_ns)


def _forget(path):
    """Drop every cached answer about `path`: the tools rewrite an object in place, and a rewrite
    that keeps the size can land inside one tick of the file system's clock."""
    real = os.path.realpath(path)
    for cache in (_READELF_CACHE, _HEADER_CACHE, _TABLE_CACHE, _RELOCATION_LINES_CACHE):
        for key in [k for k in list(cache) if real in k[:2]]:
            cache.pop(key, None)


def _readelf(flag, obj):
    try:
        key = (flag,) + _file_key(obj)
    except OSError:
        key = None
    out = _READELF_CACHE.get(key) if key else None
    if out is None:
        if len(_READELF_CACHE) > 64:
            _READELF_CACHE.clear()
        out = subprocess.run(["mipsel-linux-gnu-readelf", flag, obj],
                             capture_output=True, text=True).stdout
        if key:
            _READELF_CACHE[key] = out
    return out


def elf_section_headers(path):
    """Indexed (name, ELF32 section-header tuple) records, preserving duplicates."""
    key = _file_key(path)
    rows = _HEADER_CACHE.get(key)
    if rows is None:
        if len(_HEADER_CACHE) > 64:
            _HEADER_CACHE.clear()
        rows = _HEADER_CACHE[key] = _elf_section_headers(path)
    return list(rows)


def _elf_section_headers(path):
    with open(path, "rb") as fh:
        data = fh.read()
    if data[:6] != b"\x7fELF\x01\x01":
        raise ValueError("expected little-endian ELF32: " + str(path))
    shoff, = struct.unpack_from("<I", data, 0x20)
    entsize, count, strings = struct.unpack_from("<HHH", data, 0x2e)
    rows = [struct.unpack_from("<10I", data, shoff + i * entsize) for i in range(count)]
    names = data[rows[strings][4]:rows[strings][4] + rows[strings][5]]
    return [(names[row[0]:names.find(b"\0", row[0])].decode("latin1"), row) for row in rows]


# ---- the object's tables, read in Python ------------------------------------------------
# `object_syms` and `object_relocs` used to parse `readelf -sW`/`-rW` (and `-SW`) output. The
# reader below decodes the same ELF32 tables and lays each entry out as the tokens readelf prints
# for it, which then go through the very parse the text took, so every quirk of that parse is kept
# (a symbol size above 99999 prints in hex and is refused, a processor-specific binding is three
# tokens). Anything whose printed form is not
# certain here (a name readelf would escape or that holds a blank, a visibility with extra bits, a
# special section index, a relocation without a symbol, a type outside TYPES) makes the caller ask
# readelf itself, so the answers are readelf's, byte for byte.

class _AskReadelf(Exception):
    """The Python reader cannot be sure how readelf prints this object."""


_SYMBOL_TYPES = {0: "NOTYPE", 1: "OBJECT", 2: "FUNC", 3: "SECTION", 4: "FILE", 5: "COMMON", 6: "TLS"}
_SYMBOL_BINDINGS = {0: ["LOCAL"], 1: ["GLOBAL"], 2: ["WEAK"],
                    13: ["<processor", "specific>:", "13"], 14: ["<processor", "specific>:", "14"],
                    15: ["<processor", "specific>:", "15"]}
_VISIBILITIES = ("DEFAULT", "INTERNAL", "HIDDEN", "PROTECTED")
_RELOCATION_NAMES = {R_32: "R_MIPS_32", R_26: "R_MIPS_26", R_HI16: "R_MIPS_HI16", R_LO16: "R_MIPS_LO16",
                     R_GPREL16: "R_MIPS_GPREL16", R_LITERAL: "R_MIPS_LITERAL"}
_PRINTABLE = re.compile(r"^[!-~]+$")


def _printed(name):
    """`name` as one readelf token, or _AskReadelf when readelf would escape or split it."""
    if not _PRINTABLE.match(name) or "'" in name or "+" in name:
        raise _AskReadelf(name)
    return name


class _ElfTables:
    """The symbol and relocation tables of one ELF32 little-endian relocatable object."""

    def __init__(self, data):
        if data[:6] != b"\x7fELF\x01\x01":
            raise _AskReadelf("not ELF32 little-endian")
        shoff, = struct.unpack_from("<I", data, 0x20)
        entsize, count, strings = struct.unpack_from("<HHH", data, 0x2e)
        if not shoff or not count or entsize != 40 or strings >= count:
            raise _AskReadelf("section header table")
        self.data = data
        self.rows = [struct.unpack_from("<10I", data, shoff + i * entsize) for i in range(count)]
        table = self.rows[strings]
        self.shstr = data[table[4]:table[4] + table[5]]
        self.names = [self._string(self.shstr, row[0]) for row in self.rows]
        if any(row[1] in (11, 18, 19) for row in self.rows):    # DYNSYM, SYMTAB_SHNDX, RELR
            raise _AskReadelf("dynamic or extended tables")
        self._symbols = {}
        self._relocations = {}
        self._kept = {}

    @staticmethod
    def _string(table, offset):
        if offset >= len(table):
            raise _AskReadelf("string offset")
        end = table.find(b"\0", offset)
        if end < 0:
            raise _AskReadelf("unterminated string")
        return table[offset:end].decode("latin1")

    def symbols(self, index):
        """[(name as readelf prints it, value, size, info, other, shndx)] of symbol table `index`."""
        if index not in self._symbols:
            if not 0 < index < len(self.rows) or self.rows[index][1] != 2:
                raise _AskReadelf("symbol table link")
            row = self.rows[index]
            if row[9] != 16 or row[5] % 16 or not 0 < row[6] < len(self.rows) or self.rows[row[6]][1] != 3:
                raise _AskReadelf("symbol table shape")
            strtab = self.rows[row[6]]
            strings = self.data[strtab[4]:strtab[4] + strtab[5]]
            out = []
            for at in range(row[4], row[4] + row[5], 16):
                st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", self.data, at)
                if st_name:
                    name = _printed(self._string(strings, st_name))
                elif info & 15 == 3 and shndx < len(self.rows):
                    name = _printed(self.names[shndx]) if self.names[shndx] else None
                elif info & 15 == 3:
                    name = None
                else:
                    name = ""
                out.append((name, value, size, info, other, shndx))
            self._symbols[index] = out
        return self._symbols[index]

    def section_names(self):
        """{index: name} exactly as `object_syms` read it from `readelf -SW`."""
        secs = {}
        for index, (name, row) in enumerate(zip(self.names, self.rows)):
            if name:
                printed = _printed(name)
                if "[" in printed or "]" in printed:
                    raise _AskReadelf(name)
            elif row[1] == 0:
                printed = "NULL"      # the unnamed null header: the first word after its index is its type
            else:
                raise _AskReadelf("unnamed section")
            secs[index] = printed
        return secs

    def symbol_table(self):
        """{name: (ndx, value, size)} exactly as `object_syms` read it from `readelf -sW`."""
        tables = [i for i, row in enumerate(self.rows) if row[1] == 2]
        if len(tables) != 1:
            raise _AskReadelf("symbol table count")
        syms = {}
        for number, (name, value, size, info, other, shndx) in enumerate(self.symbols(tables[0])):
            kind, binding = _SYMBOL_TYPES.get(info & 15), _SYMBOL_BINDINGS.get(info >> 4)
            if name is None or kind is None or binding is None or other & ~3:
                raise _AskReadelf("symbol %d" % number)
            if shndx == 0:
                ndx = "UND"
            elif shndx == 0xfff1:
                ndx = "ABS"
            elif shndx == 0xfff2:
                ndx = "COM"
            elif shndx < len(self.rows):
                ndx = "%d" % shndx
            else:
                raise _AskReadelf("symbol %d section index" % number)
            f = ["%d:" % number, "%08x" % value, "%d" % size if size <= 99999 else "%#x" % size, kind,
                 *binding, _VISIBILITIES[other & 3], ndx] + ([name] if name else [])
            # the parse `object_syms` applies to each line of readelf's table
            if len(f) < 8 or not f[0].rstrip(":").isdigit():
                continue
            try:
                section = int(f[-2])
            except ValueError:
                section = f[-2]
            syms[f[-1]] = (section, int(f[1], 16), int(f[2], 10))
        return syms

    def relocation_sections(self):
        """[(section name, sh_offset, [(offset, type, symbol name, addend) or (offset, None, ...)])] for
        every relocation section readelf lists, in its order; an entry whose type is not in TYPES has
        type None, so the caller can let readelf name it."""
        return self._once("sections", self._relocation_sections)

    def _relocation_sections(self):
        out = []
        for index, row in enumerate(self.rows):
            if row[1] not in (4, 9) or not row[5]:
                continue
            rela = row[1] == 4
            width = 12 if rela else 8
            if row[5] % width:
                raise _AskReadelf("relocation section size")
            symbols = self.symbols(row[6])
            entries = []
            for at in range(row[4], row[4] + row[5], width):
                offset, info = struct.unpack_from("<II", self.data, at)
                symbol = info >> 8
                if not symbol and not rela and (info & 0xff == 0 or info & 0xff in _RELOCATION_NAMES):
                    # readelf prints a REL entry without a symbol as offset, info and type only, a
                    # line too short for the parse (fold_literals clears a folded entry so)
                    continue
                if not 0 < symbol < len(symbols):
                    raise _AskReadelf("relocation without a symbol")
                name = symbols[symbol][0]
                if name is None:
                    raise _AskReadelf("section symbol name")
                name = name or "<null>"
                addend = 0
                if rela:
                    # readelf prints the signed addend as `+ <hex>` or `- <hex>`
                    addend, = struct.unpack_from("<i", self.data, at + 8)
                kind = _RELOCATION_NAMES.get(info & 0xff)
                entries.append((offset, TYPES[kind] if kind in TYPES else None, name, addend))
            out.append((_printed(self.names[index]), row[4], entries))
        return out

    def _once(self, name, read):
        """`read()`, answered once: the callers ask per section, and a refusal costs as much to find as an answer."""
        if name not in self._kept:
            try:
                self._kept[name] = read(), None
            except (_AskReadelf, struct.error) as refused:
                self._kept[name] = None, refused
        answer, refused = self._kept[name]
        if refused is not None:
            raise refused.with_traceback(None)
        return answer

    def object_syms(self):
        return self._once("object_syms", lambda: (self.symbol_table(), self.section_names()))

    def _sections_by_target(self):
        """{section index: the `relocation_sections` that patch it, in their order}."""
        targets = {row[4]: row[7] for row in self.rows if row[1] in (4, 9)}
        out = {}
        for section in self.relocation_sections():
            out.setdefault(targets.get(section[1]), []).append(section)
        return out

    def relocations(self, target_section=None):
        """`object_relocs(obj, target_section)`, answered from the tables; _AskReadelf when an
        entry's type is outside TYPES, so readelf's own name for it reaches the refusal."""
        if target_section not in self._relocations:
            sections = (self.relocation_sections() if target_section is None
                        else self._once("by target", self._sections_by_target).get(target_section, ()))
            rows = []
            for name, _offset, entries in sections:
                m = re.match(r"\.rel(?:a)?(.*)$", name)
                if m is None:
                    continue
                for entry in entries:
                    if entry[1] is None:
                        raise _AskReadelf("relocation type")
                    rows.append((m.group(1),) + entry)
            self._relocations[target_section] = rows
        return list(self._relocations[target_section])


def _elf_tables(obj):
    """The parsed tables of `obj`, cached like the readelf output; None when readelf must answer."""
    try:
        key = _file_key(obj)
    except OSError:
        return None
    tables = _TABLE_CACHE.get(key)
    if tables is None:
        if len(_TABLE_CACHE) > 256:
            _TABLE_CACHE.clear()
        try:
            with open(obj, "rb") as fh:
                tables = _ElfTables(fh.read())
        except (_AskReadelf, struct.error):
            tables = False
        _TABLE_CACHE[key] = tables
    return tables or None


def _from_tables(obj, what):
    """`what(tables)` for `obj`, or None when only readelf can answer exactly."""
    tables = _elf_tables(obj)
    if tables is None:
        return None
    try:
        return what(tables)
    except (_AskReadelf, struct.error):
        return None


def object_section(obj, sname, index=None):
    """Raw bytes of a section in a relocatable object (b"" if absent); a `.bss` (SHT_NOBITS)
    section holds no file bytes and reads as the zeros it allocates.

    A `switch` puts its jump table in `.rodata`, so `.rodata` has to be read and
    compared too — checking only `.text` would call a switch function matched while
    its table was never looked at.
    """
    if index is not None:
        name, header = elf_section_headers(obj)[index]
        if name != sname:
            raise ValueError("section index/name mismatch")
        if header[1] == 8:                         # SHT_NOBITS
            return bytes(header[5])
        with open(obj, "rb") as fh:
            fh.seek(header[4])
            return fh.read(header[5])
    out = os.path.join(cc.scratch_dir(), "verify_%s_%s.bin" % (TMP_TAG(), re.sub(r"\W", "_", sname)))
    if os.path.exists(out):
        os.remove(out)
    subprocess.run(["mipsel-linux-gnu-objcopy", "-j", sname, "-O", "binary", obj, out],
                   capture_output=True)
    return open(out, "rb").read() if os.path.exists(out) else b""


def object_syms(obj):
    """Symbol table of an object -> ({name: (ndx, value, size)}, {ndx: section}).

    Local symbols matter here: MWCC names an anonymous jump table `@21` and
    relocates the dispatcher against it, so resolving that relocation needs the
    symbol's defining section (see `object_section_base`).
    """
    tables = _from_tables(obj, lambda t: t.object_syms())
    if tables is not None:
        return dict(tables[0]), dict(tables[1])
    return _object_syms_readelf(obj)


def _object_syms_readelf(obj):
    """`object_syms` from readelf's own output, for an object the Python reader cannot vouch for."""
    secs, syms = {}, {}
    out = _readelf("-SW", obj)
    for ln in out.splitlines():
        f = ln.replace("[", " ").replace("]", " ").split()
        if len(f) >= 3 and f[0].isdigit():
            try:
                secs[int(f[0])] = f[1]      # "5 .rodata PROGBITS ..." -> index 5
            except ValueError:
                pass
    out = _readelf("-sW", obj)
    for ln in out.splitlines():
        f = ln.split()
        if len(f) < 8 or not f[0].rstrip(":").isdigit():
            continue
        try:
            ndx = int(f[-2])
        except ValueError:
            ndx = f[-2]                      # UND, ABS, ...
        # readelf prints Value in hex but Size in decimal. A single-function
        # section used to hide the wrong radix by truncating the oversized slice.
        # Processor-specific bindings print as several tokens. The section
        # index and undecorated name are always the final two columns.
        syms[f[-1]] = (ndx, int(f[1], 16), int(f[2], 10))
    return syms, secs


def jump_table_sections(obj, tables):
    """Map each MWCC table section index to its retail address and byte size.

    MWCC emits a separate .rodata section per switch, including repeated names.
    Section order follows the retail compiler's table order. Require a one-to-one
    size match; code relocations and every table byte must still verify separately.
    Padding between retail table sections belongs to the surrounding raw layout.
    """
    sections = [(index, header[5]) for index, (name, header)
                in enumerate(elf_section_headers(obj)) if name == ".rodata" and header[5]]
    tables = sorted(tables)
    if sections and not tables:
        raise ValueError("object has .rodata but no jump table is recorded")
    if len(sections) != len(tables):
        raise ValueError("compiled .rodata sections %d, recorded jump tables %d"
                         % (len(sections), len(tables)))
    result = []
    for (index, size), (address, count) in zip(sections, tables):
        # A literal pool shorter than a whole word (a 2-byte string such as "/") is recorded as the
        # words it occupies; the rest of its last word is retail padding, which the caller checks.
        if not count * 4 - 4 < size <= count * 4:
            raise ValueError("jump table 0x%x: section %d has %d bytes, expected %d"
                             % (address, index, size, count * 4))
        result.append((index, address, size))
    return result


def rename_object_sections(obj, names, headers=None):
    """Rename generated object sections by index, preserving bytes and ownership.

    objcopy's name-based selection cannot distinguish duplicate .rodata names.
    Append a replacement section-name string table and change only sh_name and
    its string table's file offset/size. Symbol indices and relocation sh_info
    remain unchanged, so GNU ld can place the tables independently. `headers` are the object's
    section headers when the caller already holds them.
    """
    headers = headers if headers is not None else elf_section_headers(obj)
    with open(obj, "rb") as fh:
        data = bytearray(fh.read())
    shoff, = struct.unpack_from("<I", data, 0x20)
    entsize, count, strings_index = struct.unpack_from("<HHH", data, 0x2e)
    strings_header = headers[strings_index][1]
    strings = bytearray(data[strings_header[4]:strings_header[4] + strings_header[5]])
    for index, name in sorted(names.items()):
        if not 0 <= index < count or not name or "\0" in name:
            raise ValueError("invalid generated section rename")
        name_offset = len(strings)
        strings.extend(name.encode("ascii") + b"\0")
        struct.pack_into("<I", data, shoff + index * entsize, name_offset)
    struct.pack_into("<II", data, shoff + strings_index * entsize + 16, len(data), len(strings))
    data.extend(strings)
    with open(obj, "wb") as fh:
        fh.write(data)
    _forget(obj)


def object_sym(obj, name):
    """(value, size, section_index) of a named symbol in an object."""
    syms, _secs = object_syms(obj)
    if name in syms:
        ndx, value, size = syms[name]
        return value, size, ndx
    return None, None, None


def object_relocs(obj, target_section=None):
    """-> [(section, offset, type, symbol, addend)] over every relocation section.

    `section` is the *target* section name (`.text`, `.rodata`, …): the jump table
    is relocated by its own `.rel.rodata` against the function symbol, so a caller
    that only looked at `.rel.text` would never see those.
    """
    rows = _from_tables(obj, lambda t: t.relocations(target_section))
    if rows is not None:
        return rows
    # MWCC emits one section named .text per function. The relocation section's
    # sh_info, not its repeated .rel.text name or offsets, identifies its owner.
    targets = ({header[4]: header[7] for _, header in elf_section_headers(obj)
                if header[1] in (4, 9)} if target_section is not None else None)
    return _object_relocs_readelf(obj, target_section, targets)


def _readelf_relocation_lines(obj):
    """[(name after `.rel`, whether RELA, sh_offset, its lines)] of the relocation sections `readelf -rW` prints, in its
    order; kept like the text: an object with thousands of sections is asked for each of them in turn."""
    try:
        key = _file_key(obj)
    except OSError:
        key = None
    sections = _RELOCATION_LINES_CACHE.get(key) if key else None
    if sections is None:
        sections = []
        for ln in _readelf("-rW", obj).splitlines():
            if ln.startswith("Relocation section"):
                m = re.search(r"'\.rel(a?)([^']*)'", ln)
                at = re.search(r"at offset 0x([0-9a-fA-F]+)", ln)
                sections.append((m.group(2) if m else None, bool(m and m.group(1)), int(at[1], 16) if at else None, []))
            elif sections:
                sections[-1][3].append(ln)
        if key:
            if len(_RELOCATION_LINES_CACHE) > 64:
                _RELOCATION_LINES_CACHE.clear()
            _RELOCATION_LINES_CACHE[key] = sections
    return sections


def _object_relocs_readelf(obj, target_section, targets):
    """`object_relocs` from readelf's own output; `targets` maps a relocation section's file offset
    to the section it patches (None when `target_section` is None)."""
    rows = []
    for cur, rela, at, lines in _readelf_relocation_lines(obj):
        if cur is None or targets is not None and (at is None or targets.get(at) != target_section):
            continue
        for ln in lines:
            f = ln.split()
            if len(f) < 4 or not re.match(r"^[0-9a-f]+$", f[0]):
                continue
            tname = f[2]
            name = f[7] if len(f) > 7 else f[4]
            if tname not in TYPES:
                # Dropping it silently would compare bytes the relocation never patched
                # and could call an unpatched word a match. Every type MWCC and ee-gcc
                # emit for this target is in TYPES; anything else is an error.
                raise ValueError(f"unsupported relocation type {tname} against {name!r} "
                                 f"at +0x{int(f[0], 16):x} in .rel{cur}")
            addend = 0
            m = re.search(r"\s([+-])\s+([0-9a-f]+)$", ln.rstrip()) if rela else None
            if m:
                # a RELA entry ends in its signed addend, printed in hex: `x + 1c`, `x - 8`
                addend = int(m.group(2), 16) * (-1 if m.group(1) == "-" else 1)
            rows.append((cur, int(f[0], 16), TYPES[tname], name, addend))
    # Preserve ELF relocation order. MWCC can place a loop's HI16 at a higher
    # address than its paired LO16; sorting by offset destroys that pairing.
    return rows


def function_relocs(relocs, offset, size):
    """Select .text relocations and rebase them to a sliced function symbol.

    C++ helpers can precede/follow the target. Preserve ELF table order, since
    an HI16 can have a larger instruction offset than its paired LO16.
    """
    return [(section, at - offset, kind, name, addend)
            for section, at, kind, name, addend in relocs
            if section == ".text" and offset <= at and at + 4 <= offset + size]


def reginfo_gp(path):
    """gp from the ELF's .reginfo section.

    MIPS .reginfo is 24 bytes: gprmask, cprmask[4], then gp_value. This is the
    authoritative gp — the PS2 loader reads it and passes it in a0, which is why
    __start can just `move gp, a0` (0x001001c0). Sanity check: gp - 32112 ==
    0x00554b00, the first byte of .sbss, so the small-data region starts exactly
    where gp says it should.
    """
    img = read_elf(path)
    # find .reginfo via the section header table
    e_shoff, = struct.unpack_from("<I", img, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", img, 0x2e)
    shstr = struct.unpack_from("<IIIIIIIIII", img, e_shoff + e_shstrndx * e_shentsize)
    shstr_off = shstr[4]
    for i in range(e_shnum):
        sh = struct.unpack_from("<IIIIIIIIII", img, e_shoff + i * e_shentsize)
        nm = img[shstr_off + sh[0]:img.find(b"\0", shstr_off + sh[0])].decode("latin1")
        if nm == ".reginfo":
            return struct.unpack_from("<I", img, sh[4] + 20)[0]
    return None


@lru_cache(maxsize=None)
def compiler_runtime_symbols():
    """{name: va} for the MWCC runtime helpers, from config/SLUS-20836/compiler-runtime-symbols.tsv."""
    out = {}
    with open(os.path.join(ROOT, "config", "SLUS-20836", "compiler-runtime-symbols.tsv")) as fh:
        for ln in fh:
            if ln.startswith("#") or not ln.strip():
                continue
            nm, va = ln.split()
            out[nm] = int(va, 16)
    return out


def sym_address(name, sym_by_name, symbols="config/SLUS-20836/symbols.txt"):
    """Retail address for a relocation's symbol, or None; `SymbolError` when dishonest.

    Functions come from the layout; C++ compiler names a unit row binds from compiler-names.tsv
    (tools/compiler_names.py); recovered data names from data-names.tsv; anything
    else from an address-bearing name (the bootstrap convention: `D_0056df30`,
    `DAT_0056df30`, `g_0056df30`, `FUN_00100240`). A name in none of these cannot be
    resolved yet — that is what a fuller symbol map would fix.

    The name's own claims are checked against `symbols` (the map `sym_by_name`
    was loaded from), the one resolver shared with tools/linkgen.py:

    * a mapped name that carries an address must carry its own (`thunk_FUN_x`
      names its target by convention and is exempt);
    * a `FUN_`/`thunk_` name resolves only to a recorded function start;
    * a data-style name (`D_`, `DAT_`, `g_`, `GPR_`, `PTR_`, ...) or a string in
      data-names.tsv resolves only to an address outside every function's code;
    * any other name resolves to a function start or to data, never to an
      address inside a function body (`Foo_002d3074` for a call to 0x2d3070+4);
    * no range check: scratchpad, hardware register and kernel addresses are
      honest targets, and the function-extent rules above are the real test.

    What bytes cannot tell: a name that is NOT in the map, carries the right
    function-start address and merely calls the function something else
    (`whatever_002d3070`) still resolves — see
    docs/engine/compiler-object-verification.md, "Known limits".
    """
    if name in sym_by_name:
        va = sym_by_name[name][0]
        found = BOOTSTRAP_NAME.search(name)
        claimed = int(found.group(1), 16) if found else None
        if claimed is not None and claimed != va and not name.startswith("thunk_"):
            raise SymbolError(f"{name} is at 0x{va:x} in the symbol map but its name says 0x{claimed:x}", "name")
        return va
    if name in compiler_runtime_symbols():
        return compiler_runtime_symbols()[name]
    mapped = compiler_names.load(symbols)
    if name in mapped:
        # a C++ compiler name another unit's row binds (config/SLUS-20836/compiler-names.tsv)
        return mapped[name][0]
    base = name.split("+")[0].strip()
    claimed = spelled_address(base, symbols)
    if claimed is None:
        return None
    # No address bound: the EE's scratchpad (0x70000000), hardware registers
    # (0x10000000...) and kernel area (below 0x100000) are all honest targets.
    owner = code_owner(claimed, symbols)
    if FUNCTION_STYLE.match(base):
        if owner is None or owner[0] != claimed:
            raise SymbolError(f"{base} names 0x{claimed:x}, which is not a recorded function start"
                              + (f" (inside {owner[1]})" if owner
                                 else " (no recorded function covers it: a symbol-map gap)"),
                              "extent" if owner else "gap")
    elif DATA_STYLE.match(base) or is_string_name(base, symbols):
        if owner is not None:
            raise SymbolError(f"data name {base} points at 0x{claimed:x} inside the code of "
                              f"{owner[1]} (0x{owner[0]:x})", "name" if owner[0] == claimed else "extent")
    elif owner is not None and owner[0] != claimed:
        raise SymbolError(f"{base} names 0x{claimed:x} inside the code of {owner[1]} "
                          f"(0x{owner[0]:x}), not a function start", "extent")
    return claimed


def category(code_ok, refusals, exc_status):
    """tools/check.py's one-of category for a verified unit (see its docstring).

    `refusals` are the SymbolErrors the resolver recorded; `exc_status` is the
    exception-metadata status ("ok" or "-" pass). Precedence: a byte or shape
    difference is a mismatch whatever else is wrong; an inventory gap outranks
    a name defect, which outranks unproven exception metadata.
    """
    if not code_ok:
        return "mismatch"
    kinds = {error.kind for error in refusals}
    if kinds & {"gap", "extent"}:
        return "inventory-gap"
    if kinds:
        return "name-defect"
    if exc_status not in ("ok", "-"):
        return "code-only"
    return "match"


def apply_relocs(text, relocs, resolve, gp):
    """Patch a copy of `text`. Returns (patched, gp_needed, unresolved)."""
    buf = bytearray(text)
    pend_hi, unresolved = [], []

    def patch(off, imm, mask, shift):
        w = struct.unpack_from("<I", buf, off)[0]
        w = (w & ~(mask << shift)) | ((imm & mask) << shift)
        struct.pack_into("<I", buf, off, w)

    for _sec, off, rtype, name, addend in relocs:
        if off + 4 > len(buf):
            # A relocation beyond the compiled section (a candidate whose object carries
            # no/short `.text`, e.g. an empty object after a heavy compile) — record it
            # unresolved instead of raising, so one bad candidate cannot abort a sweep.
            unresolved.append((off, name))
            if rtype == R_LO16:
                pend_hi = []
            continue
        if rtype == R_HI16:
            pend_hi.append((off, name))
            continue
        target = resolve(name)
        if target is None:
            unresolved.append((off, name))
            # keep going so other relocations still get applied
            if rtype == R_LO16:
                pend_hi = []
            continue
        if rtype == R_LO16:
            # REL: the addend is split over the pair, (AHI << 16) + sign-extended ALO. MWCC
            # leaves AHI nonzero when it folds a large offset into the `lui` (table[i - 0x10000]).
            raw = struct.unpack_from("<I", buf, off)[0] & 0xffff
            low = addend + (raw - 0x10000 if raw & 0x8000 else raw)
            pairs = [hoff for hoff, hname in pend_hi if hname == name]
            highs = {struct.unpack_from("<I", buf, hoff)[0] & 0xffff for hoff in pairs}
            if len(highs) > 1:
                # halves that disagree on the addend have no one value to compare: unresolved
                unresolved.extend([(hoff, name) for hoff in pairs] + [(off, name)])
                pend_hi = [(o, n) for o, n in pend_hi if n != name]
                continue
            ahi = highs.pop() if highs else 0
            s = target + (ahi << 16) + low
            patch(off, s & 0xffff, 0xffff, 0)
            lo = s & 0xffff
            lo_signed = lo - 0x10000 if lo & 0x8000 else lo
            hi = ((s - lo_signed) >> 16) & 0xffff
            for hoff in pairs:
                patch(hoff, hi, 0xffff, 0)
            pend_hi = [(o, n) for o, n in pend_hi if n != name]
        elif rtype == R_26:
            w = struct.unpack_from("<I", buf, off)[0]
            patch(off, ((target + addend + ((w & 0x3FFFFFF) << 2)) >> 2) & 0x3FFFFFF, 0x3FFFFFF, 0)
        elif rtype == R_32:
            # MIPS relocatable objects are REL, not RELA: the addend lives in the
            # field itself (this is how a jump table entry points at a case body).
            cur = struct.unpack_from("<I", buf, off)[0]
            struct.pack_into("<I", buf, off, (target + addend + cur) & 0xffffffff)
        elif rtype == R_GPREL16:
            if gp is None:
                return None, None, [(off, name, target, addend)]
            patch(off, (target + addend - gp) & 0xffff, 0xffff, 0)
    for off, name in pend_hi:
        unresolved.append((off, name))
    return bytes(buf), None, unresolved


def literal_error(address, data, img):
    """Why a literal cannot be the retail pool entry at `address`, or None when it is."""
    width = len(data)
    if not LITERAL_POOL[0] <= address <= LITERAL_POOL[1] - width:
        return f"literal at 0x{address:x} is outside the retail pool"
    if address % width:
        return f"literal at 0x{address:x} is not aligned to {width} bytes"
    if va_bytes(img, address, width) != data:
        return f"literal {data.hex()} is not the retail pool entry at 0x{address:x}"
    return None


def fold_literals(obj, bodies, img, gp, dead=(), taken=None):
    """Point the `R_MIPS_LITERAL` references of `bodies` ({name: retail address}) at the retail pool.

    MWCC gives each object its own `.lit4`/`.lit8`. The retail linker built one shared pool and gave
    each *reference* an entry as it walked the program (mwldps2 looks a value up in a table whose
    newest entry of a hash slot replaces the older one, so a later reference to an equal value can get
    a new entry): one literal of one object can be read at several pool addresses. The retail
    instruction names the entry, so each reference takes its address from there, and the value must
    be the one retail holds at that address. The immediate is written into the object and the
    relocation cleared; `taken`, a dictionary, gets {pool address: the object's bytes}, from which
    tools/linkgen.py builds the pool. An object is rewritten only when every
    reference is proven and every entry of its literal sections is referenced, so nothing else can
    ride along. `dead` holds the sections the link drops (a whole-file unit's stripped bodies and the
    data only they reach): their references are not folded and their literals need no reference.

    -> (indices of the folded sections, error strings). With errors the object is unchanged.
    """
    with open(obj, "rb") as fh:
        data = bytearray(fh.read())
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]

    def section_name(section):
        start = sections[shstrndx][4] + section[0]
        return bytes(data[start:data.index(0, start)]).decode()

    names = [section_name(section) for section in sections]
    literal_sections = {i: LITERAL_SECTIONS[n] for i, n in enumerate(names)
                        if n in LITERAL_SECTIONS and sections[i][5] and i not in dead}
    if not literal_sections:
        return [], []
    spans, errors = {}, []
    for name, va in bodies.items():
        start, size, index = object_sym(obj, name)
        if size is None or not isinstance(index, int):
            errors.append(f"object defines no symbol {name!r}")
        else:
            spans.setdefault(index, []).append((start, start + size, va))
    used, patches, cleared = set(), [], []
    for section in sections:
        if section[1] != 9 or section[7] in dead:            # SHT_REL
            continue
        symbols = sections[section[6]]
        for at in range(section[4], section[4] + section[5], 8):
            offset, info = struct.unpack_from("<II", data, at)
            if info & 0xff != R_LITERAL:
                continue
            owner = [(start, va) for start, end, va in spans.get(section[7], ()) if start <= offset < end]
            if not owner:
                errors.append(f"literal reference at +0x{offset:x} of section {section[7]} is in no known body")
                continue
            start, va = owner[0]
            value, _sz, _info, _other, index = struct.unpack_from("<IIBBH", data, symbols[4] + (info >> 8) * 16 + 4)
            width = literal_sections.get(index)
            if width is None:
                errors.append(f"literal reference at +0x{offset:x} is not into .lit4 or .lit8")
                continue
            word_at = sections[section[7]][4] + offset
            word, = struct.unpack_from("<I", data, word_at)
            entry = value + (word & 0xffff)
            retail, = struct.unpack("<I", va_bytes(img, va + offset - start, 4))
            imm = retail & 0xffff
            address = gp + (imm - 0x10000 if imm & 0x8000 else imm)
            source = sections[index][4] + entry
            error = literal_error(address, bytes(data[source:source + width]), img)
            if error:
                errors.append(f"{error} (+0x{offset:x})")
                continue
            used.add((index, entry))
            if taken is not None:
                taken[address] = bytes(data[source:source + width])
            patches.append((word_at, (word & ~0xffff) | imm))
            cleared.append(at)
    for index, width in literal_sections.items():
        for entry in range(0, sections[index][5], width):
            if (index, entry) not in used:
                errors.append(f"{names[index]} entry +0x{entry:x} is not referenced by a known body")
    if errors:
        return [], errors
    for at, word in patches:
        struct.pack_into("<I", data, at, word)
    for at in cleared:
        struct.pack_into("<I", data, at + 4, 0)
    with open(obj, "wb") as fh:
        fh.write(data)
    _forget(obj)
    return sorted(literal_sections), []


def solve_gp(text, relocs, resolve, retail, base_va):
    """Infer gp from the retail immediates of the GP-relative operands."""
    gps = []
    for _sec, off, rtype, name, addend in relocs:
        if rtype != R_GPREL16:
            continue
        if off + 4 > len(retail):
            # The object is larger than the retail function (a candidate that cannot
            # match anyway), so there is no retail word to read the immediate from.
            # Skipping keeps this a mismatch instead of an exception that aborts a
            # whole sweep.
            continue
        target = resolve(name)
        if target is None:
            continue
        raw = struct.unpack_from("<I", retail, off)[0] & 0xffff
        imm = raw - 0x10000 if raw & 0x8000 else raw
        gps.append(target + addend - imm)
    if not gps:
        return None, 0
    if len(set(gps)) == 1:
        return gps[0], len(gps)
    return None, len(gps)


def unowned_contents(syms, headers, indices):
    """`name (section, N bytes)` of each symbol the object defines in the sections `indices`, in section and
    address order; a section no symbol names is `section (N bytes)` itself. What an emitted object holds that its
    row does not own: a member, datum or table the row leaves out."""
    names = {name for name, _ in headers}
    out = []
    for index in sorted(indices):
        section, header = headers[index]
        defined = sorted((value, name, size) for name, (home, value, size) in syms.items()
                         if home == index and name not in names and not name.startswith("."))
        out += ["%s (%s, %d bytes)" % (name, section, size) for _value, name, size in defined]
        if not defined:
            out.append("%s (%d bytes)" % (section, header[5]))
    return out


def defined_outside(syms, headers, spans, exempt=()):
    """Defined symbols whose name stands for an address outside the object's own bodies.

    A candidate that DEFINES `g_objectSystem_00586dc8` instead of referencing it
    smuggles the datum: its relocations then resolve to the object's own copy and
    the bytes still compare equal. `spans` are the retail [start, end) extents the
    object legitimately owns; `exempt` are the body names it is expected to define
    (a `thunk_FUN_x` body names its target, not itself). Returns [(name, claimed)].
    """
    names = {name for name, _ in headers}
    out = []
    for name, (section, _value, _size) in syms.items():
        if not isinstance(section, int) or name in names or name in exempt or name.startswith("."):
            continue
        claimed = spelled_address(name)
        if claimed is None or any(start <= claimed < end for start, end in spans):
            continue
        out.append((name, claimed))
    return out


def stripped_bodies(obj, headers, syms, group, sections, image, by_va, by_name=None):
    """{name: section} for the group's `stripped` destructor bodies (config/SLUS-20836/unit-objects.json).

    MWCC emits an out-of-line copy of an inline destructor even when every use is
    inlined; the retail linker dead-stripped such a copy, so no retail function holds
    it. A stripped body is accepted only when it is a complete `.text` section of its
    own, no retail function has its bytes (relocated words masked; a retail copy must be
    named as a duplicate instead; not asked of a whole-file unit with members) and nothing
    else in the object references it (checked by `unreferenced`). It is never compared and
    never linked.

    A data-only unit's source carries its data alone, so a dropped function it does not define
    is accepted when no retail function bears its name (`by_name`) and the object does not refer
    to it; one it does define is searched for in retail like a destructor copy.
    """
    out = {}
    if not group.stripped:
        return out
    lo = min(by_va)
    hi = max(address + size for address, (_name, size) in by_va.items())
    retail = va_bytes(image, lo, hi - lo)
    for name in group.stripped:
        section, value, size = syms.get(name, (None, None, None))
        if group.data_only and not isinstance(section, int):
            if section is not None:
                raise ValueError(f"stripped function {name} is referenced by the object's data: the retail "
                                 "linker keeps what kept data names")
            if by_name and name in by_name:
                raise ValueError(f"stripped function {name} is the retail function at 0x{by_name[name][0]:x}: "
                                 "a file with a kept function is not data-only")
            continue
        if not isinstance(section, int) or not 0 < section < len(headers):
            raise ValueError(f"stripped body {name} is not defined by the object")
        label, header = headers[section]
        if (label != ".text" or value != 0 or size != header[5] or not size or size % 4
                or not header[2] & 4 or section in sections or section in out.values()):
            raise ValueError(f"stripped body {name} is not a complete .text section of its own")
        if group.whole_file and not group.data_only:
            # A stock getter is any getter once its relocated words are masked. The name earns
            # no credit and is never linked, so a retail copy just stays its own function.
            out[name] = section
            continue
        raw = object_section(obj, ".text", section)
        relocated = {offset // 4 for _s, offset, _k, _n, _a in object_relocs(obj, target_section=section)}
        words = [raw[i:i + 4] for i in range(0, size, 4)]
        pattern = b"".join(b"...." if i in relocated else re.escape(w) for i, w in enumerate(words))
        for found in re.finditer(pattern, retail, re.DOTALL):
            if found.start() % 4 == 0:
                raise ValueError(f"stripped body {name} has a retail copy at "
                                 f"0x{lo + found.start():x}; name it as a duplicate")
        out[name] = section
    return out


def own_virtuals(vtable, relocs):
    """[(offset, function)] of the relocations in `vtable`'s section that name its own class's `getMeta`, the
    inline virtual the object macros define in every class and MWCC emits with the vtable, or [] when `vtable`
    is no vtable (`__vt__`). An out-of-line virtual the class defines (igFolder's `getSubFolders`) may be another
    unit's copy while the vtable is the unit's own, so it tells nothing."""
    found = demangle.demangle(vtable)
    if not found or found.special != "vt":
        return []
    return [(offset, target) for _section, offset, _kind, target, _addend in relocs
            for named in [demangle.demangle(target)]
            if named and not named.data and named.name == "getMeta" and named.class_name == found.class_name
            and named.namespaces == found.namespaces]


def vtable_twins(obj, group, profiles):
    """{vtable: Profile} of the row's `data` vtables whose retail copy a unit of another profile built.

    MWCC emits the vtable of a class without a key function, and the inline virtuals it names, in every
    unit that uses the class; the retail linker kept the first unit's copies of both. So the vtable is the
    unit's whose copy of a virtual of the class itself (its `getMeta`) the row places as a duplicate deferred
    to that profile (`profiles`, duplicate_profiles): the Bec unit's RTTI-on copy of igNamedObject's vtable
    is not the -RTTI off attrs copy retail keeps at 0x524950, beside attrs' getMeta at 0x142b60. Such a
    vtable is compared as that profile builds it (verify_emitted_unit), like the duplicate."""
    deferred = {name: profile for profile, names in profiles.items() for name in names}
    syms, _ = object_syms(obj)
    out = {}
    for name, _address in group.data:
        section = syms.get(name, (None,))[0]
        if not isinstance(section, int):
            continue
        twin = next((deferred[target] for _offset, target in
                     own_virtuals(name, object_relocs(obj, target_section=section)) if target in deferred), None)
        if twin is not None:
            out[name] = twin
    return out


def dead_data(obj, headers, syms, bodies, declared, opaque=()):
    """Data sections of a whole-file unit that no placed body or declared datum reaches.

    The retail linker dropped them with the functions that used them. They are never linked,
    and a datum a placed body does reach stays allocated, so it must be declared or the object
    is rejected. An `opaque` section (a duplicate built under another profile) reaches nothing:
    the retail copy is the twin's compile, and so are its data.
    """
    live = set(bodies) | set(declared)
    work = [section for section in live if section not in opaque]
    while work:
        for _s, _offset, _k, symbol, _a in object_relocs(obj, target_section=work.pop()):
            target = syms.get(symbol, (None,))[0]
            if isinstance(target, int) and target not in live:
                live.add(target)
                if target not in opaque:
                    work.append(target)
    return {i for i, (_name, h) in enumerate(headers)
            if h[2] & 2 and not h[2] & 4 and h[5] and i not in live}


def trim_padded_names(obj):
    """Cut every symbol name of `obj` that holds a blank at its first blank, in place.

    MWCC names a unit's static initializer after its source file (`__sinit_be.cpp`) and writes that
    name, its table entry's (`.p__sinit_be.cpp`), its exception record's and its catalogue's padded with
    blanks and leftover bytes whose length changes from one compile to the next. No other name holds a
    blank, so the cut gives every compile the same names, which the overlay and the link refer to. A
    name sharing the string of a cut one starts at or before the cut and holds the blank too.
    """
    headers = elf_section_headers(obj)
    with open(obj, "rb") as fh:
        data = bytearray(fh.read())
    cuts = set()
    for _, header in headers:
        if header[1] != 2:      # SHT_SYMTAB
            continue
        base = headers[header[6]][1][4]
        for at in range(header[4], header[4] + header[5], header[9]):
            start = base + struct.unpack_from("<I", data, at)[0]
            blank = data.find(b" ", start, data.index(0, start))
            if blank >= 0:
                cuts.add(blank)
    if not cuts:
        return
    for blank in cuts:
        data[blank] = 0
    with open(obj, "wb") as fh:
        fh.write(data)
    _forget(obj)


def static_initializer(obj, headers, syms):
    """(name, `.init` section, `.ctor` section) of the unit's static initializer, or None.

    A file defining global objects that need construction compiles their construction into one
    function, `__sinit_<file>`, in a section of its own named `.init`, and a 4-byte `.ctor` word
    pointing at it. The retail linker put every unit's `.init` after all `.text` and every `.ctor` in
    the table `__init_cpp` walks (STATIC_INITIALIZERS), both in link order. Any other shape of the
    two sections raises ValueError.
    """
    inits = [i for i, (name, h) in enumerate(headers) if name == ".init" and h[5]]
    ctors = [i for i, (name, h) in enumerate(headers) if name == ".ctor" and h[5]]
    if not inits and not ctors:
        return None
    if len(inits) != 1 or len(ctors) != 1 or headers[ctors[0]][1][5] != 4:
        raise ValueError("a static initializer is one .init function and one 4-byte .ctor word")
    functions = [name for name, (section, _value, _size) in syms.items()
                 if section == inits[0] and name.startswith("__sinit_")]
    if (len(functions) != 1 or syms[functions[0]][1] != 0
            or syms[functions[0]][2] != headers[inits[0]][1][5]):
        raise ValueError("the .init section is not one __sinit_ function")
    pointer = [(offset, kind, symbol) for _s, offset, kind, symbol, _a in object_relocs(obj, target_section=ctors[0])]
    if pointer != [(0, R_32, functions[0])]:
        raise ValueError(f"the .ctor word does not point at {functions[0]}")
    return functions[0], inits[0], ctors[0]


def initializer_slot(image, address):
    """The address of the retail static-initializer table entry that holds `address`."""
    lo, hi = STATIC_INITIALIZERS
    slots = [at for at in range(lo, hi, 4) if struct.unpack("<I", va_bytes(image, at, 4))[0] == address]
    if len(slots) != 1:
        raise ValueError(f"0x{address:x} is not one entry of the static-initializer table")
    return slots[0]


def retail_references(raw, relocations, retail_word, gp):
    """[(offset, symbol, address)]: for each relocation of a section, the address of its symbol that
    makes the relocated field equal the retail word at that offset (`retail_word(offset)`), the
    inverse of `apply_relocs`. A `lui` and its low half are read as one address, reported at the
    `lui`; a `jal` field and a half without its pair name no whole address and are left out."""
    def sext(value):
        value &= 0xffff
        return value - 0x10000 if value & 0x8000 else value

    out, pending = [], []
    for _section, offset, kind, name, addend in relocations:
        if offset + 4 > len(raw):
            continue
        own, = struct.unpack_from("<I", raw, offset)
        if kind == R_HI16:
            pending.append((offset, name))
        elif kind == R_32:
            out.append((offset, name, (retail_word(offset) - own - addend) & 0xffffffff))
        elif kind == R_GPREL16 and gp is not None:
            out.append((offset, name, (gp + sext(retail_word(offset)) - addend) & 0xffffffff))
        elif kind == R_LO16:
            low = addend + sext(own)
            for high, _name in [p for p in pending if p[1] == name]:
                ahi = struct.unpack_from("<I", raw, high)[0] & 0xffff
                whole = ((retail_word(high) & 0xffff) << 16) + sext(retail_word(offset))
                out.append((high, name, (whole - (ahi << 16) - low) & 0xffffffff))
            pending = [p for p in pending if p[1] != name]
    return out


def bind_anonymous(obj, headers, syms, sources, image, gp, listed, dropped=()):
    """Bind each anonymous datum of a whole-file unit to the retail address its references read.

    MWCC numbers its anonymous data (`@183`) and function-local statics (`table$14`) by a counter
    that every declaration of the translation unit advances, headers included, so the row lists
    their retail addresses (`anon`) rather than their names. `sources` are the sections already
    placed in retail, [(section, retail address, label, strong)]: the compared bodies and named
    data (strong) and the exception tables (weak). Each reference to an anonymous datum names the
    address that makes its field equal retail (`retail_references`); the first one binds the datum,
    whose own references are read in turn from there. The weak sources are read only after every
    strong one, so an exception table binds only a datum no body or datum reaches: a table that
    disagrees with a body is an exception-metadata difference the table comparison reports.

    -> (bound {name: address}, failed {name: section}, report lines). A datum fails when two
    references of the class that bound it disagree, when its address is not in `listed` (the row's
    `anon`), or when another anonymous datum is bound to the same address. A datum no source
    reaches is in neither map.
    """
    candidates = {}
    for name, (section, value, size) in syms.items():
        if not (unitobjects.is_anonymous(name) and isinstance(section, int) and 0 < section < len(headers)):
            continue
        label, header = headers[section]
        if (header[2] & 2 and not header[2] & 4 and section not in dropped
                and label not in LITERAL_SECTIONS and label not in (".exceptix", ".exception")):
            candidates[name] = (section, value, size)
    first, disagree, bases = {}, {}, {}
    queue = collections.deque(source for source in sources if source[3])
    weak = collections.deque(source for source in sources if not source[3])
    visited = set()
    while queue or weak:
        section, base, label, strong = (queue or weak).popleft()
        if section in visited:
            continue
        visited.add(section)
        raw = object_section(obj, headers[section][0], section)
        relocations = object_relocs(obj, target_section=section)
        word = lambda offset: struct.unpack("<I", va_bytes(image, base + offset, 4))[0]
        for offset, name, address in retail_references(raw, relocations, word, gp):
            if name not in candidates:
                continue
            where = f"{label}+0x{offset:x}"
            if name in first:
                if first[name][0] == strong and first[name][1] != address:
                    disagree.setdefault(name, [first[name][1:]]).append((address, where))
                continue
            first[name] = (strong, address, where)
            datum, value, _size = candidates[name]
            if bases.setdefault(datum, address - value) != address - value:
                # another anonymous datum of its section was bound first
                disagree[name] = [(bases[datum] + value, "its section"), (address, where)]
                continue
            queue.append((datum, address - value, name, True))
    bound, failed, lines = {}, {}, []

    def fail(name, why):
        section, _value, size = candidates[name]
        failed[name] = section
        lines.append(f"DIFFER anonymous datum {name} ({headers[section][0]} {size}B): {why}")

    owners = collections.defaultdict(list)
    for name, (_strong, address, where) in first.items():
        if name in disagree:
            fail(name, "read as " + " and ".join(f"0x{a:x} by {w}" for a, w in disagree[name]))
        elif address not in listed:
            fail(name, f"read as 0x{address:x} by {where}, an address the row's anon does not list")
        else:
            owners[address].append(name)
    for address, names in owners.items():
        if len(names) > 1:
            for name in names:
                fail(name, f"read at 0x{address:x}, as is {' and '.join(n for n in names if n != name)}")
        else:
            bound[names[0]] = address
    return bound, failed, lines


def unreferenced(obj, headers, names, dropped):
    """Reject a stripped body that any kept section of the object still references."""
    if not names:
        return
    for index, (_label, header) in enumerate(headers):
        if index in dropped or not header[5] or not header[2] & 2:
            continue
        for _s, offset, _k, symbol, _a in object_relocs(obj, target_section=index):
            if symbol in names:
                raise ValueError(f"stripped body {symbol} is referenced at +0x{offset:x} of section "
                                 f"{index}; a referenced body cannot have been dead-stripped")


def group_exception_sections(obj, headers, syms, records):
    """Attribute every `.exceptix` record and `.exception` table of a compiler unit to a member.

    MWCC emits one 12-byte index record per function body, relocated at word 0 against
    the function and, when the function has cleanup actions, at word 2 against a label
    in the body's own `.exception` table section. Returns
    {compiler_name: (index_section, table_section or None)}. A record of a function the
    overlay does not own (an inline member that was not inlined), a second record for a
    member, a malformed record or a table no record points at raise ValueError: those
    are shapes the retail metadata cannot be compared against.
    """
    index = [i for i, (n, h) in enumerate(headers) if n == ".exceptix" and h[5]]
    tables = {i for i, (n, h) in enumerate(headers) if n == ".exception" and h[5]}
    out, claimed = {}, set()
    for section in index:
        if headers[section][1][5] != 12:
            raise ValueError("exception index section is not one 12-byte record")
        relocations = object_relocs(obj, target_section=section)
        first = [r for r in relocations if r[1] == 0]
        if len(first) != 1 or first[0][2] != R_32 or first[0][4] != 0:
            raise ValueError("exception index record is not relocated against its function")
        name = first[0][3]
        if name not in records:
            raise ValueError(f"exception index record of an unowned function {name} "
                             "(a body the compiler emitted that the overlay does not own, "
                             "for example an inline member that was not inlined)")
        if name in out:
            raise ValueError(f"two exception index records for {name}")
        table = None
        for _sec, offset, kind, symbol, _addend in relocations:
            if offset == 8:
                defining = syms.get(symbol, (None,))[0]
                if kind != R_32 or defining not in tables or defining in claimed:
                    raise ValueError(f"exception record of {name} does not point at its own .exception table")
                table = defining
                claimed.add(defining)
        out[name] = (section, table)
    if tables - claimed:
        raise ValueError("an .exception table no index record points at")
    return out


def expected_exception_records(group, symbols):
    """{member address: (index_va, table_va or None, table_size)} retail keeps for a group.

    The source is config/SLUS-20836/exceptions.txt (tools/exceptions.py). An ``exceptions`` row in
    config/SLUS-20836/unit-objects.json is an optional assertion for the owner: it must agree with
    the recovered table when both exist, and it stands in for the table when none is
    recovered (a fixture with its own symbol map).
    """
    retail = exception_records.load(exception_records.config_path(symbols))
    expected = {address: retail[address] for address in group.members if address in retail}
    if group.exceptions:
        index_at, table_at, table_size = group.exceptions
        ends = sorted([(index_at, index_at + 12), (table_at, table_at + table_size)])
        if ends[0][1] > ends[1][0]:
            raise ValueError("exception index and table extents overlap")
        if group.owner in expected and expected[group.owner] != group.exceptions:
            raise ValueError("declared exception metadata disagrees with config/SLUS-20836/exceptions.txt "
                             f"(retail index 0x{expected[group.owner][0]:x}, table "
                             f"{'0x%x' % expected[group.owner][1] if expected[group.owner][1] else 'none'})")
        if group.owner not in expected and retail:
            raise ValueError(f"declared exception metadata at 0x{index_at:x}, but retail keeps "
                             f"no index record for 0x{group.owner:x}")
        expected[group.owner] = group.exceptions
    return expected


class Records(dict):
    """The verified members of a compiler unit, {compiler_name: (address, section, size)},
    plus `exception_placements`: {compiler_name: (index_section, index_va, table_section or
    None, table_va or None, table_size)} for every placed member whose retail exception
    metadata the object reproduces, so `isolate_emitted_body` can keep those sections,
    `ctor_placements`: {compiler_name: (ctor_section, table entry va)} for the static
    initializer whose `.ctor` word equals its retail table entry,
    `data`: {compiler_name: retail address} of a whole-file unit's data, its named rows and
    the anonymous data bound to its `anon` addresses, and `data_placements`: {section: (retail
    address, size, label, nobits, alignment)} for every data section of a whole-file unit that compared
    equal to retail, which linkgen places from the source (`isolate_unit_data`), and `literals`:
    {pool address: bytes} of the float and double literals the unit's bodies read."""
    exception_placements = {}
    ctor_placements = {}
    data = {}
    data_placements = {}
    literals = {}


def duplicate_tables(group, jumptables):
    """Switch tables of the verify-only duplicates of an ownership group.

    A duplicate (a callee compiled first in the owner's unit so the compiler knows its
    register use) brings its own `.rodata` jump table into the object. It is compared
    against the retail table of the duplicate's address like the owner's tables and then
    dropped with the duplicate: only the independently placed unit owns the table.
    """
    return [table for _, address in group.duplicates for table in jumptables.get(address, [])]


class RejectedBodies(ValueError):
    """A unit whose bodies are missing or of the wrong extent: `lines` report every body that differs."""

    def __init__(self, message, lines):
        super().__init__(message)
        self.lines = lines


# the bits of a word a relocation of each type fills
RELOCATED_FIELD = {R_32: 0xffffffff, R_26: 0x03ffffff, R_HI16: 0xffff, R_LO16: 0xffff, R_GPREL16: 0xffff,
                   R_LITERAL: 0xffff}


def differing_bodies(obj, headers, syms, group, members, image, by_va, deferred=()):
    """Report lines for every body of `members` that differs from its retail function: one the object lacks, and
    one whose size or words differ, each differing word with its index. The relocated fields are masked, since a
    rejected object's references are never resolved. Only a rejected unit asks, so a match costs nothing."""
    duplicates = {name for name, _ in group.duplicates}
    lines = []
    for name, address in members:
        if name in deferred:
            continue
        kind = "duplicate" if name in duplicates else "emitted"
        section, value, size = syms.get(name, (None, None, None))
        if not isinstance(section, int) or not 0 < section < len(headers):
            lines.append(f"MISSING {kind} 0x{address:x} {name}: the object does not define it")
            continue
        ours = object_section(obj, headers[section][0], section)[value:value + size]
        masks = [0xffffffff] * (len(ours) // 4)
        for _section, offset, kind_, _symbol, _addend in object_relocs(obj, target_section=section):
            if value <= offset < value + len(masks) * 4:
                masks[(offset - value) // 4] &= ~RELOCATED_FIELD.get(kind_, 0xffffffff) & 0xffffffff
        retail = va_bytes(image, address, by_va[address][1])
        words = []
        for at in range(0, max(len(ours), len(retail)), 4):
            got, want = ours[at:at + 4], retail[at:at + 4]
            mask = masks[at // 4] if at // 4 < len(masks) else 0xffffffff
            if (len(got) != 4 or len(want) != 4
                    or (int.from_bytes(got, "little") ^ int.from_bytes(want, "little")) & mask):
                words.append(f"  body 0x{address:x} [{at // 4}] retail {want[::-1].hex() or '-' * 8} "
                             f"ours {got[::-1].hex() or '-' * 8}")
        if words:
            lines.append(f"DIFFER {kind} 0x{address:x} {name} {len(ours)}B, retail {len(retail)}B")
            lines += words
    return lines


def verify_emitted_object(obj, group, elf, symbols, gp_override=None, verbose=False,
                          requested=None, jumptables=None, deferred=(), requested_lines=None, deferred_data=()):
    """Verify every explicitly owned body before any per-function extraction.

    Code sections must be exactly the owner, its placed emitted members and its
    verify-only duplicates. Other allocated data is accepted only when the overlay
    gives it a retail identity: the owner's switch tables (config/SLUS-20836/jumptables.txt),
    with an ``exceptions`` declaration the owner's exception index record and table, and
    in a whole-file unit each ``data`` row and each anonymous datum bound to an ``anon``
    address (`bind_anonymous`). Each is compared byte for byte, relocations applied, with
    retail. A whole-file unit's switch tables are anonymous data too. A member may be the
    unit's static initializer (`static_initializer`), in `.init`; its `.ctor` word is
    compared with the retail table entry that points at the member's address.
    Runtime data and exception tables without such a declaration fail closed
    rather than becoming unplaced orphan sections.

    ``deferred`` names duplicates whose retail copy came from a unit built with a
    different compiler profile; their bytes cannot equal this object's, so only
    their presence as a complete section is required here. `verify_emitted_unit`
    then compiles the same source with that unit's own profile and compares them
    there; nothing is skipped without such a second, exact comparison. ``deferred_data``
    names the ``data`` vtables retail kept from such a unit (vtable_twins): their
    references bind the row's address, and their sections, like a deferred body's,
    keep no datum of this object; they are compared there too and not placed.

    ``requested_lines``, a list, gets an entry when the report shows a body's words, the one
    part of the report `requested` changes.

    The object's padded names are cut first (`trim_padded_names`), in place.
    """
    trim_padded_names(obj)
    by_name, by_va = load_symbols(symbols)
    headers = elf_section_headers(obj)
    syms, _ = object_syms(obj)
    image = read_elf(elf)
    if jumptables is None:
        jumptables = load_jumptables(jumptables_path(symbols))
    try:
        # a data-only unit has no owner function: its row is keyed by its first datum
        members = ([] if group.data_only else [(group.symbol or by_va[group.owner][0], group.owner)]) \
            + list(group.emitted) + list(group.duplicates)
        aliases = dict(group.externals)
        if any(address not in by_va for address in group.members + tuple(aliases.values())):
            raise ValueError("emitted body or external alias has no retail function")
        literals = {}
        def fold(dead=()):
            folded, errors = fold_literals(
                obj, {member: address for member, address in members if member not in deferred}, image,
                gp_override if gp_override is not None else reginfo_gp(elf), dead, literals)
            if errors:
                raise ValueError(errors[0])
            return folded

        literal_sections = [] if group.whole_file else fold()
        initializer = static_initializer(obj, headers, syms)
        initializer_name = initializer[0] if initializer else None
        records, sections, wrong = {}, set(), []
        for compiler_name, address in members:
            section, value, size = syms.get(compiler_name, (None, None, None))
            if not isinstance(section, int) or not 0 < section < len(headers):
                wrong.append(f"missing emitted function {compiler_name}")
                continue
            label, header = headers[section]
            expected = size if compiler_name in deferred else by_va[address][1]
            home = ".init" if compiler_name == initializer_name else ".text"
            if (label != home or value != 0 or size != expected
                    or header[5] != expected or not header[2] & 4 or section in sections):
                wrong.append(f"emitted extent differs for {compiler_name}: object symbol "
                             f"{size} bytes in a section of {header[5]}, retail {by_va[address][1]}")
                continue
            records[compiler_name] = (address, section, size)
            sections.add(section)
        if wrong:
            # every body of the unit is told, not the first: what differs, and each word that does
            raise RejectedBodies("; ".join(wrong), differing_bodies(obj, headers, syms, group, members, image,
                                                                     by_va, deferred))
        ctor_section = ctor_slot = None
        if initializer:
            if initializer_name not in dict(group.emitted):
                raise ValueError(f"the static initializer {initializer_name} is not a member: the row's emitted "
                                 "names it at the address of its retail initializer")
            ctor_section = initializer[2]
            ctor_slot = initializer_slot(image, records[initializer_name][0])
        initializer_sections = {ctor_section} - {None}
        tables = [] if group.whole_file else jump_table_sections(
            obj, sorted(jumptables.get(group.owner, []) + duplicate_tables(group, jumptables)))
        table_sections = {index for index, _, _ in tables}
        data_addresses = dict(group.data)
        data_sections = {}      # section -> retail address of its first byte
        data_labels = {}        # section -> the row naming its first byte, for report lines
        twin_data = set()       # the sections of the vtables deferred to another profile
        for name, address in group.data:
            section, value, _ = syms.get(name, (None, None, None))
            if isinstance(section, int) and headers[section][0] in LITERAL_SECTIONS:
                raise ValueError(f"data row {name} is a compiler literal: each reference reads the pool "
                                 "entry its retail instruction names, so a literal has no row")
            if name in deferred_data:
                twin_data.add(section)
                continue
            if isinstance(section, int) and data_sections.setdefault(section, address - value) != address - value:
                raise ValueError(f"data symbol {name} disagrees with its section's retail address")
            if isinstance(section, int) and value == 0:
                data_labels.setdefault(section, name)
        stripped = stripped_bodies(obj, headers, syms, group, sections, image, by_va, by_name)
        # Every exception record and table belongs to a member; they are compared with
        # config/SLUS-20836/exceptions.txt below (never a reason to reject before the byte compare).
        # A stripped body's own record and table are dropped with it.
        exc_all = group_exception_sections(obj, headers, syms, {**records, **stripped})
        exc_sections = {name: pair for name, pair in exc_all.items() if name not in stripped}
        dropped = set(stripped.values()) | {i for name in stripped for i in exc_all.get(name, ())
                                            if i is not None}
        # a placed member's exception record and table point at it, not the other way round; a duplicate
        # or vtable deferred to another profile keeps no datum of this object (its data are the twin's, as in
        # whole_file_rows.reach)
        exc_live = {i for pair in exc_sections.values() for i in pair if i is not None}
        twin_bodies = {section for name, (_address, section, _size) in records.items() if name in deferred}
        dead = (dead_data(obj, headers, syms, sections,
                          set(data_sections) | exc_live | initializer_sections | twin_data, twin_bodies | twin_data)
                if group.whole_file else set())
        dropped |= dead
        if group.whole_file:
            # folded once the dropped bodies are known: their references and the literals only
            # they reach go with them
            literal_sections = fold(dropped)
        unreferenced(obj, headers, set(stripped), dropped)
        exc_expected = expected_exception_records(group, symbols)
        # the retail table address of every .exception section the object carries, for the resolver
        exc_table_va = {table: exc_expected[records[name][0]][1]
                        for name, (_index, table) in exc_sections.items()
                        if table is not None and records[name][0] in exc_expected
                        and exc_expected[records[name][0]][1] is not None}
        gp = gp_override if gp_override is not None else reginfo_gp(elf)
        anon_bound, anon_failed, anon_lines = {}, {}, []
        if group.whole_file:
            # the anonymous data take the addresses their references read in retail
            sources = ([(section, address, name, True) for name, (address, section, _size) in records.items()
                        if name not in deferred]
                       + [(section, address, data_labels.get(section, f"data 0x{address:x}"), True)
                          for section, address in data_sections.items()]
                       + [(exc_sections[name][1], address, f"exception table of {name}", False)
                          for name in exc_sections if name not in deferred
                          for address in [exc_table_va.get(exc_sections[name][1])] if address is not None])
            anon_bound, anon_failed, anon_lines = bind_anonymous(obj, headers, syms, sources, image, gp,
                                                                 set(group.anon), dropped)
            for name, address in anon_bound.items():
                section, value, _ = syms[name]
                data_addresses[name] = address
                if data_sections.setdefault(section, address - value) != address - value:
                    raise ValueError(f"anonymous datum {name} disagrees with its section's retail address")
        if group.data_only and min(data_sections.values(), default=None) != group.owner:
            raise ValueError("a data-only row is keyed by the retail address of its first datum; the object's data "
                             "sections start at " + (", ".join(sorted("0x%x" % a for a in data_sections.values()))
                                                     or "no row's address"))
        allocated = {i for i, (_, h) in enumerate(headers) if h[2] & 2 and h[5] and i not in dropped}
        executable = {i for i, (_, h) in enumerate(headers) if h[2] & 4 and h[5] and i not in dropped}
        named_text = {i for i, (name, h) in enumerate(headers)
                      if name in (".text", ".init") and h[5] and i not in dropped}
        auxiliary = (table_sections | set(data_sections) | set(literal_sections) | set(anon_failed.values())
                     | {i for pair in exc_sections.values() for i in pair if i is not None} | initializer_sections
                     | twin_data)
        unbound = sorted(name for name, (section, _value, _size) in syms.items()
                         if unitobjects.is_anonymous(name) and section in allocated - auxiliary - sections)
        if unbound:
            raise ValueError(f"anonymous datum {unbound[0]} is kept, but no compared body, datum or exception "
                             "table refers to it")
        if (allocated != sections | auxiliary or executable != sections
                or named_text != sections):
            stray = (allocated - sections - auxiliary) | (executable - sections) | (named_text - sections)
            detail = ", ".join(unowned_contents(syms, headers, stray))
            raise ValueError("unowned code or runtime data in emitted object" + (": " + detail if detail else ""))
        for alias, address in aliases.items():
            if alias in syms and syms[alias][0] != "UND":
                raise ValueError(f"external alias {alias} is defined by the object")
            known = sym_address(alias, by_name, symbols)
            if known is not None and known != address:
                raise ValueError(f"external alias {alias} conflicts with the symbol map")
        spans = sorted((address, address + size) for address, _, size in records.values())
        if any(end > following for (_, end), (following, _) in zip(spans, spans[1:])):
            raise ValueError("emitted retail function extents overlap")
        # a datum the unit's own rows place at the address its name already spells is that datum, compared
        # with retail there below, not a smuggled copy (data-names.tsv keeps the name while a unit that is
        # not compiled whole still refers to it)
        # so is one inside a section the rows place, at the address the placement gives it
        own_data = {name for name, address in data_addresses.items() if spelled_address(name, symbols) == address}
        own_data |= {name for name, (section, value, _size) in syms.items() if section in data_sections
                     and spelled_address(name, symbols) == data_sections[section] + value}
        smuggled = defined_outside(syms, headers, spans, exempt=set(records) | set(stripped) | own_data)
        if smuggled:
            raise ValueError(f"object defines {smuggled[0][0]}, which names retail address "
                             f"0x{smuggled[0][1]:x} outside its own bodies (a candidate may only "
                             "reference that datum)")
    except RejectedBodies as error:
        return False, "\n".join([f"emitted object rejected: {error}"] + error.lines), None
    except (KeyError, ValueError) as error:
        return False, f"emitted object rejected: {error}", None

    success, reports = not anon_lines, list(anon_lines)
    requested = group.owner if requested is None else requested

    table_addresses = {index: address for index, address, _ in tables}
    dishonest = {}     # symbol -> why the shared resolver refused it (reported, fails)

    def resolver(section=None, address=None):
        def resolve(name):
            if name in records:
                return records[name][0]
            if name in aliases:
                return aliases[name]
            if name in data_addresses:
                return data_addresses[name]
            if name in syms and isinstance(syms[name][0], int):
                defining, value, _ = syms[name]
                # Local labels may resolve within this body. Cross-body calls
                # must use an explicitly owned member symbol, not a hidden label.
                if section is not None and defining == section:
                    return address + value
                if defining in exc_table_va:
                    return exc_table_va[defining] + value
                if defining in table_addresses:
                    return table_addresses[defining] + value
                return None
            try:
                return sym_address(name, by_name, symbols)
            except SymbolError as error:
                # Still compare the bytes at the address the name spells (what the
                # relink provides), so a naming defect is told apart from a mismatch.
                dishonest[name] = error
                return spelled_address(name, symbols)
        return resolve

    for compiler_name, (address, section, size) in records.items():
        if compiler_name in deferred:
            reports.append(f"DEFERRED duplicate 0x{address:x} {compiler_name} {size}B "
                           "(compared under the profile of its retail unit)")
            continue
        raw = object_section(obj, headers[section][0], section)
        relocations = object_relocs(obj, target_section=section)
        patched, _, unresolved = apply_relocs(raw, relocations, resolver(section, address), gp)
        if patched is None:
            return False, "emitted object rejected: could not resolve gp", None
        retail = va_bytes(image, address, size)
        good = patched == retail and len(retail) == size and not unresolved
        success = success and good
        kind = "duplicate" if any(name == compiler_name for name, _ in group.duplicates) else "emitted"
        reports.append(f"{'MATCH' if good else 'DIFFER'} {kind} 0x{address:x} "
                       f"{compiler_name} {size}B {len(relocations)} relocs")
        for offset, name in unresolved:
            reports.append(f"  unresolved relocation {name!r} at +0x{offset:x}")
        if patched is not None:
            for at in range(0, size, 4):
                got, want = patched[at:at + 4], retail[at:at + 4]
                if verbose or got != want:
                    if requested_lines is not None:
                        requested_lines.append(address)
                    if address == requested:
                        prefix = "   " + ("  " if got == want else "!!")
                    else:
                        prefix = f"  body 0x{address:x} "
                    reports.append(f"{prefix}[{at // 4}] retail {want[::-1].hex()} ours {got[::-1].hex()}")

    def compare_data(label, section, kind, address, length, pad=0):
        """Relocated object data against retail bytes; `pad` zero bytes may follow. A `.bss`
        section is compared with the zeros the retail loader fills past its segment's file bytes."""
        raw = object_section(obj, kind, section)
        relocations = object_relocs(obj, target_section=section)
        patched, _, unresolved = apply_relocs(raw, relocations, resolver(), gp)
        nobits = headers[section][1][1] == 8
        retail = (loaded_bytes if nobits else va_bytes)(image, address, length + pad)
        good = (patched is not None and not unresolved and len(raw) == length
                and patched == retail[:length] and not any(retail[length:]))
        # a matching datum's line carries its section's alignment: tools/check.py records it with the span,
        # since the zeros between two data are explained by the second one's
        reports.append(f"MATCH {label} 0x{address:x} {length}B align {headers[section][1][8]}" if good
                       else f"DIFFER {label} 0x{address:x} {length}B")
        for offset, name in unresolved:
            reports.append(f"  unresolved relocation {name!r} at +0x{offset:x}")
        if patched is not None and not good:
            targets = {offset: symbol for _s, offset, rkind, symbol, _a in relocations if rkind == R_32}
            for at in range(0, min(length, len(patched)), 4):
                if patched[at:at + 4] != retail[at:at + 4]:
                    reports.append(f"  {label} [{at // 4}] retail {retail[at:at + 4][::-1].hex()} "
                                   f"ours {patched[at:at + 4][::-1].hex()}")
                    if at in targets:
                        # a relocated word: name both targets so the source side can re-point
                        # the duplicate (a table's destructor address is the common case)
                        ours, theirs = struct.unpack_from("<I", patched, at)[0], struct.unpack_from("<I", retail, at)[0]
                        reports.append(f"  {label} [{at // 4}] is a relocated address: ours 0x{ours:x} "
                                       f"({targets[at]}), retail 0x{theirs:x} "
                                       f"({by_va[theirs][0] if theirs in by_va else 'not a recorded function'})")
        return good

    for section, address, size in tables:
        success = compare_data("jump table", section, ".rodata", address, size) and success
    data_placements = {}
    for section, address in sorted(data_sections.items()):
        label, header = headers[section]
        if compare_data(f"data {label}", section, label, address, header[5]):
            data_placements[section] = (address, header[5], label, header[1] == 8, header[8])
        else:
            success = False
    # each was proven equal to its pool entry as it was folded
    reports += [f"MATCH literal 0x{address:x} {len(value)}B align {len(value)}"
                for address, value in sorted(literals.items())]
    ctor_placements = {}
    if ctor_section is not None:
        if compare_data("static-initializer table entry", ctor_section, ".ctor", ctor_slot, 4):
            ctor_placements[initializer_name] = (ctor_section, ctor_slot)
        else:
            success = False

    # ---- the exception metadata, member by member (as the standalone path does) -------
    # A placed body (owner, emitted) must reproduce retail's record and table exactly:
    # emitted where retail has none is `extra`, absent where retail has one `missing`,
    # different `differ`. A verify-only duplicate is compared only when both exist: its
    # copy is discarded with its body and its retail record belongs to the placing unit.
    duplicates = {name for name, _ in group.duplicates}
    statuses, placements = [], {}
    for name, (address, _section, _size) in records.items():
        expected = exc_expected.get(address)
        emitted = exc_sections.get(name)
        if name in deferred or (expected is None and emitted is None):
            continue
        if expected is None:
            if name not in duplicates:
                statuses.append("extra")
                reports.append(f"  exception metadata: the object emits a record for 0x{address:x} {name}, "
                               "but retail keeps none (its unit was compiled without exception metadata)")
            continue
        index_at, table_at, table_size = expected
        if emitted is None:
            if name not in duplicates:
                statuses.append("missing")
                reports.append(f"  exception metadata: retail keeps an index record at 0x{index_at:x} for "
                               f"0x{address:x} {name} that the object does not produce (its unit was C++ "
                               "with exceptions on)")
            continue
        index_section, table_section = emitted
        if (table_at is None) != (table_section is None):
            statuses.append("differ")
            reports.append(f"DIFFER exception metadata 0x{address:x} {name}: retail record is "
                           f"{'packed' if table_at is None else 'a table of %d bytes' % table_size}, the object "
                           f"emits {'no' if table_section is None else 'a'} table")
            continue
        good = compare_data(f"exception index ({name})", index_section, ".exceptix", index_at, 12)
        if table_at is not None:
            length = headers[table_section][1][5]
            pad = table_size - length
            if not 0 <= pad <= 3:
                good = False
                reports.append(f"DIFFER exception table 0x{table_at:x} ({name}): exception table size differs "
                               f"from its section ({length} bytes against a retail slot of {table_size})")
            else:
                good = compare_data(f"exception table ({name})", table_section, ".exception", table_at,
                                    length, pad) and good
        statuses.append("ok" if good else "differ")
        if good and name not in duplicates:
            placements[name] = (index_section, index_at, table_section, table_at, table_size)
    exc_status = next((s for s in ("differ", "missing", "extra") if s in statuses), "ok" if statuses else "-")
    for name, error in sorted(dishonest.items()):
        reports.append(f"  symbol {name!r}: {error}")
    # `exc=` and `cat=` tell tools/check.py how the retail exception metadata fared
    # and which category the unit falls in. The records are returned whenever the
    # bodies and jump tables are exact, so linkgen can still place the code and
    # keep retail's bytes for metadata it does not reproduce.
    kind = category(success, dishonest.values(), exc_status)
    token = (f" exc={exc_status}" if exc_status != "-" else "") + f" cat={kind}"
    what = (f"data-only unit: {len(data_sections)} data sections, {len(group.stripped)} functions dropped"
            if group.data_only else f"emitted object: {len(records)} complete bodies")
    report = ("MATCH" if kind == "match" else "DIFFER") + f" {what}{token}\n"
    result = Records(records)
    result.exception_placements = placements
    result.ctor_placements = ctor_placements
    # a vtable deferred to a twin (twin_data) is the twin's unit's to place, like a dropped datum
    result.data_sections = set(data_sections) | dead | twin_data
    result.data = {**dict(group.data), **anon_bound}
    result.data_placements = data_placements
    result.literals = literals
    return kind == "match", report + "\n".join(reports), result if success else None


def duplicate_profiles(group, profile, unit_flags=None, unit_compilers=None, units=None,
                       symbols="config/SLUS-20836/symbols.txt"):
    """Duplicates built by a different unit profile -> {Profile: [symbol]}.

    Retail keeps one copy of a function several units instantiate: the first the
    linker saw. That copy's bytes depend on *its* unit's profile (config/SLUS-20836/units.tsv
    at the copy's address, or the copy's own provisional override), not on the
    owner's, so it is compared against a compile of the same source under that
    profile.
    """
    result = {}
    for name, address in group.duplicates:
        own = unitprofiles.resolve(address, FLAGS_DEFAULT, MWCC_DEFAULT, units=units,
                                   unit_flags=unit_flags, unit_compilers=unit_compilers, symbols=symbols)
        own = own.override or own.profile
        if not unitprofiles.same_profile(own, profile):
            result.setdefault(own, []).append(name)
    return result


def verify_emitted_unit(obj, group, elf, symbols, profile, recompile,
                        gp_override=None, verbose=False, requested=None, jumptables=None,
                        unit_flags=None, unit_compilers=None, units=None, requested_lines=None):
    """`verify_emitted_object` plus the exact comparison of profile-deferred duplicates.

    `profile` is the unitprofiles.Profile `obj` was compiled with.
    ``recompile(compiler, flags, out)`` builds the same translation unit with
    another profile's compiler and command flags and returns whether `out` exists.
    Every deferred duplicate must then be a complete, correctly sized `.text` body
    equal to its retail unit after relocation, and every vtable retail kept with one
    (vtable_twins) a complete datum equal to retail at the row's address. Any failure
    rejects the whole unit.
    """
    try:
        profiles = duplicate_profiles(group, profile, unit_flags, unit_compilers, units, symbols)
    except ValueError as error:
        return False, f"emitted object rejected: {error}", None
    deferred = {name for names in profiles.values() for name in names}
    vtables = vtable_twins(obj, group, profiles) if group.data else {}
    good, report, records = verify_emitted_object(obj, group, elf, symbols, gp_override, verbose,
                                                  requested, jumptables, deferred=deferred,
                                                  requested_lines=requested_lines, deferred_data=set(vtables))
    if not records and not good and not report.startswith("DIFFER"):
        return good, report, records
    by_name, by_va = load_symbols(symbols)
    image = read_elf(elf)
    gp = gp_override if gp_override is not None else reginfo_gp(elf)
    aliases = dict(group.externals)
    # a whole-file row's data names bind the twin's references too, as they bind the unit's own compile (a
    # duplicate inline accessor reading a static data member the row places under its compiler name)
    data_addresses = dict(group.data)
    lines, success, twins_ok, twin_refusals = [], good, True, []
    for number, (twin_profile, names) in enumerate(sorted(profiles.items())):
        twin_flags = unitprofiles.command_flags(twin_profile)
        twin = os.path.join(cc.scratch_dir(), "twin_%s_%d.o" % (TMP_TAG(), number))
        if os.path.exists(twin):
            os.remove(twin)
        try:
            if not recompile(twin_profile.compiler, twin_flags, twin) or not os.path.exists(twin):
                return False, report + f"\nDIFFER duplicate profile '{twin_flags}' does not compile", None
            headers, (syms, _) = elf_section_headers(twin), object_syms(twin)
            addresses = dict(group.duplicates)
            for name in names + sorted(v for v, p in vtables.items() if p == twin_profile):
                vtable = name in vtables
                address = data_addresses[name] if vtable else addresses[name]
                section, value, size = syms.get(name, (None, None, None))
                expected = size if vtable else by_va[address][1]
                code = isinstance(section, int) and headers[section][0] == ".text" and headers[section][1][2] & 4
                if (not isinstance(section, int) or value != 0 or size != expected
                        or headers[section][1][5] != expected or bool(code) == vtable):
                    lines.append(f"DIFFER vtable 0x{address:x} {name}: not a whole section under '{twin_flags}'"
                                 if vtable else f"DIFFER duplicate 0x{address:x} {name}: extent {size} "
                                 f"under '{twin_flags}', retail {expected}")
                    success = twins_ok = False
                    continue

                def resolve(symbol, section=section, address=address):
                    if symbol in addresses:
                        return addresses[symbol]
                    if symbol in aliases:
                        return aliases[symbol]
                    if symbol in data_addresses:
                        return data_addresses[symbol]
                    if records and symbol in records:
                        # a body the unit itself emits (the twin defines it too, in its own section):
                        # the twin's call reaches the unit's copy, at its retail address
                        return records[symbol][0]
                    if symbol in syms and isinstance(syms[symbol][0], int):
                        if syms[symbol][0] == section:
                            return address + syms[symbol][1]
                        # a datum of the twin's own compile that another unit's row binds (a base class's
                        # vtable), which the unit's walk leaves to the twin (whole_file_rows.reach)
                        return compiler_names.load(symbols).get(symbol, (None,))[0]
                    try:
                        return sym_address(symbol, by_name, symbols)
                    except SymbolError as error:
                        lines.append(f"  symbol {symbol!r}: {error}")
                        twin_refusals.append(error)
                        return spelled_address(symbol, symbols)

                patched, _, unresolved = apply_relocs(
                    object_section(twin, headers[section][0], section),
                    object_relocs(twin, target_section=section), resolve, gp)
                retail = va_bytes(image, address, expected)
                ok = patched == retail and not unresolved
                success, twins_ok = success and ok, twins_ok and ok
                lines.append(f"{'MATCH' if ok else 'DIFFER'} {'vtable' if vtable else 'duplicate'} 0x{address:x} "
                             f"{name} {expected}B under '{twin_flags}'")
                for offset, symbol in unresolved:
                    lines.append(f"  unresolved relocation {symbol!r} at +0x{offset:x}")
                if patched is not None and not ok:
                    for at in range(0, expected, 4):
                        if patched[at:at + 4] != retail[at:at + 4]:
                            lines.append(f"  body 0x{address:x} [{at // 4}] retail "
                                         f"{retail[at:at + 4][::-1].hex()} ours {patched[at:at + 4][::-1].hex()}")
        finally:
            if os.path.exists(twin):
                os.remove(twin)
    head, _, rest = report.partition("\n")
    # A twin that differs makes the unit a mismatch; a twin's naming refusal is at
    # least a name defect. Rewrite the head's verdict and category accordingly.
    found = re.search(r"cat=(\S+)", head)
    kind = found.group(1) if found else "mismatch"
    if not twins_ok:
        kind = "mismatch"
    elif twin_refusals and kind in ("match", "code-only", "name-defect"):
        kind = category(True, twin_refusals, "-")
    success = success and twins_ok and not twin_refusals
    head = ("MATCH" if kind == "match" else "DIFFER") + head[head.index(" "):]
    head = re.sub(r"cat=\S+", "cat=" + kind, head) if found else head + f" cat={kind}"
    return kind == "match", "\n".join([head, rest] + lines) if lines else (head + "\n" + rest), \
        records if (records is not None and twins_ok) else None


def unshared_renames(renames, addresses=None, keep=None):
    """`renames` without the entries whose target several names share.

    A unit can reach one retail address through several local names (separately declared
    aliases make the compiler materialise the address once per use, as retail does, and a
    library unit can name one retail destructor through several holder classes). objcopy
    cannot redefine two symbols to one name. `keep`, the member being isolated, always takes
    its retail label, which defines it for the link. A name that already carries its address
    keeps its own spelling and resolves through `sym_address` at link. Any other such name (a
    mangled destructor) is renamed to itself plus the retail address it stands for (from
    `addresses`), which `sym_address` resolves the same way. The relocation comparison reads
    the same map, so every one is still checked.
    """
    shared = collections.Counter(new for old, new in renames.items() if old != new)
    out = {}
    for old, new in renames.items():
        if old == new or shared[new] == 1 or old == keep:
            out[old] = new
        elif addresses is not None and old in addresses and not BOOTSTRAP_NAME.search(old):
            out[old] = "%s_%08x" % (old, addresses[old])
    return out


def mapped_references(syms, symbols, bound):
    """{name: retail address} of the undefined references in `syms` (an `object_syms` table) that the
    compiler-name map binds (tools/compiler_names.py) and the unit's own rows, `bound`, do not: a member
    another unit defines, reached with no `externals` row."""
    table = compiler_names.load(symbols)
    return {name: table[name][0] for name, (section, _value, _size) in syms.items()
            if section == "UND" and name in table and name not in bound}


def retail_label(address, by_va):
    """The name the link gives a retail address: its symbols.txt function, else `DAT_<address>`."""
    return by_va[address][0] if address in by_va else "DAT_%08x" % address


def isolate_emitted_body(obj, requested, records, group, symbols, source=None):
    """Select one already-verified member; every other member has its own unit.

    Only symbol/section metadata changes. Retained instructions and relocations
    are preserved, and references to other owned members become external calls.
    `source`, when given, is the verified object `obj` is a byte copy of: its tables are
    read once for every member of a unit instead of once per copy.
    """
    _, by_va = load_symbols(symbols)
    src = source or obj
    selected = next(name for name, (address, _, _) in records.items() if address == requested)
    selected_section = records[selected][1]
    headers = elf_section_headers(src)
    payload = object_section(src, headers[selected_section][0], selected_section)
    relocations = object_relocs(src, target_section=selected_section)
    # stripped bodies (verified unreferenced by verify_emitted_object) are removed with
    # the siblings; their symbols become undefined and nothing relocates against them
    defined, _ = object_syms(src)
    stripped_sections = {defined[name][0] for name in group.stripped
                         if name in defined and isinstance(defined[name][0], int)}
    # a body keeps references to its unit's data, not copies: linkgen places the data that compared
    # equal to retail from one copy of the unit (`isolate_unit_data`)
    data_addresses = getattr(records, "data", None) or dict(group.data)
    data_names = set(data_addresses)
    stripped_sections |= getattr(records, "data_sections", set())
    with open(obj, "rb") as original:
        data = bytearray(original.read())
    for _, h in headers:
        if h[1] != 2:  # SHT_SYMTAB
            continue
        strings = headers[h[6]][1]
        table = data[strings[4]:strings[4] + strings[5]]
        for offset in range(h[4], h[4] + h[5], h[9]):
            name_offset, = struct.unpack_from("<I", data, offset)
            end = table.find(b"\0", name_offset)
            name = table[name_offset:end].decode("latin1")
            if name not in records and name not in group.stripped and name not in data_names:
                continue
            # MWCC's binding 13 is compiler-specific. Explicitly owned symbols
            # become ordinary globals for GNU ld; code bytes remain untouched.
            data[offset + 12] = (1 << 4) | (data[offset + 12] & 15)
            if name != selected:
                struct.pack_into("<II", data, offset + 4, 0, 0)
                struct.pack_into("<H", data, offset + 14, 0)  # SHN_UNDEF
    with open(obj, "wb") as output:
        output.write(data)
    _forget(obj)
    # The selected member's exception record and table are kept when verify_emitted_object
    # found them equal to retail (renamed by retail address so linkgen can pin them there,
    # like a standalone unit's); every other copy is discarded and retail's bytes stay. The
    # static initializer keeps its `.ctor` word the same way, and its `.init` becomes `.text`.
    # Switch tables are placed only with the owner that jumps through them.
    kept = {}
    placement = getattr(records, "exception_placements", {}).get(selected)
    if placement:
        index_section, index_at, table_section, table_at, _size = placement
        kept[index_section] = ".exceptix.dw4_%08x" % index_at
        if table_section is not None:
            kept[table_section] = ".exception.dw4_%08x" % table_at
    ctor = getattr(records, "ctor_placements", {}).get(selected)
    if ctor:
        kept[ctor[0]] = ".ctor"
    dup_tables = set()
    # a whole-file unit's switch tables are its anonymous data (removed with the data sections above), not
    # tables of its owner: only a function group pairs its .rodata with jumptables.txt here
    if group.duplicates and not group.whole_file:
        jumptables = load_jumptables(jumptables_path(symbols))
        owned = sorted(jumptables.get(group.owner, []) + duplicate_tables(group, jumptables))
        dup_addresses = set(duplicate_tables(group, jumptables))
        dup_tables = {index for index, address, _ in jump_table_sections(obj, owned)
                      if any(address == a for a, _count in dup_addresses)}
    discarded = {i for i, (name, h) in enumerate(headers) if h[5] and i not in kept and (
        i in stripped_sections or name in (".exceptix", ".exception", ".ctor")
        or (name == ".rodata" and (requested != group.owner or i in dup_tables)))}
    rename_object_sections(obj, {**{section: ".text" if section == selected_section
                                    else f".text.owned_{section}"
                                    for _, section, _ in records.values()},
                                 **{i: f".text.owned_{i}" for i in discarded}, **kept}, headers=headers)
    # Removing the verified siblings preserves undefined symbols in MWCC
    # objects; objcopy's --only-section path incorrectly drops some of them.
    # An ee-gcc object's `.mdebug` (ECOFF symbols, not loaded) describes the whole file: GNU ld
    # crashes on its symbols for a `.bss` removed here, so the one kept body goes without it.
    arguments = ["mipsel-linux-gnu-objcopy", "--remove-section=.text.owned_*",
                 "--remove-section=.mwcats", "--remove-section=.mdebug"]
    renames = {name: by_va[address][0] for name, (address, _, _) in records.items()}
    renames.update({name: by_va[address][0] for name, address in group.externals})
    renames.update({name: "DAT_%08x" % address for name, address in data_addresses.items()})
    mapped = mapped_references(defined, symbols, renames)
    renames.update({name: retail_label(address, by_va) for name, address in mapped.items()})
    addresses = {name: address for name, (address, _, _) in records.items()}
    addresses.update(dict(group.externals))
    addresses.update(data_addresses)
    addresses.update(mapped)
    renames = unshared_renames(renames, addresses, keep=selected)
    for old, new in renames.items():
        if old != new:
            arguments += ["--redefine-sym", f"{old}={new}"]
    subprocess.run(arguments + [obj], check=True, capture_output=True)
    _forget(obj)
    final_headers = elf_section_headers(obj)
    allocated = [name for name, h in final_headers if h[2] & 2 and h[5]]
    if any(name not in (".text", ".rodata") and name not in kept.values() and name not in LITERAL_SECTIONS
           for name in allocated):
        raise ValueError("emitted body extraction left unplaced allocated data")
    text = [(i, h) for i, (name, h) in enumerate(final_headers) if name == ".text" and h[5]]
    if len(text) != 1 or text[0][1][5] != records[selected][2]:
        raise ValueError("emitted body extraction changed its extent")
    if object_section(obj, ".text", text[0][0]) != payload:
        raise ValueError("emitted body extraction changed instruction bytes")
    # the body's section is `.text` now, a static initializer's `.init` included
    expected = [(".text", offset, kind, renames.get(name, name), addend)
                for _section, offset, kind, name, addend in relocations]
    if object_relocs(obj, target_section=text[0][0]) != expected:
        raise ValueError("emitted body extraction changed relocation ownership or order")


def isolate_unit_data(source, obj, records, group, symbols, keep):
    """Write `obj`: a copy of the verified whole-file object `source` holding only the data sections
    in `keep`, {section index: retail address}, a subset of `records.data_placements`.

    Each kept section is renamed `.dw4_data_<address>` (its relocations `.rel.dw4_data_<address>`) so
    linkgen can pin it at the address its bytes were proven equal to; every other allocated section
    goes. A symbol a kept section relocates against that the copy no longer defines becomes an
    undefined reference under the name the bodies' copies give it (`isolate_emitted_body`): a member's
    retail label, `DAT_<address>` for a datum, so the link resolves it the same way. A relocation
    against the section symbol of a dropped section has no such name and raises ValueError. Every
    symbol a kept section defines is made local: the address is reached by name through the bodies'
    `DAT_<address>` references, so two units placing one shared datum can never clash.
    """
    _, by_va = load_symbols(symbols)
    shutil.copyfile(source, obj)
    _forget(obj)
    headers = elf_section_headers(obj)
    with open(obj, "rb") as fh:
        data = bytearray(fh.read())
    symtab = [i for i, (_n, h) in enumerate(headers) if h[1] == 2]
    if len(symtab) != 1:
        raise ValueError("the object has no single symbol table")
    table = headers[symtab[0]][1]
    strings = headers[table[6]][1]
    entries = list(range(table[4], table[4] + table[5], 16))

    def symbol(number):
        st_name, _value, _size, info, _other, shndx = struct.unpack_from("<IIIBBH", data, entries[number])
        end = data.index(0, strings[4] + st_name)
        return bytes(data[strings[4] + st_name:end]).decode("latin1"), info, shndx

    external, local = set(), set()
    for index, (_name, header) in enumerate(headers):
        if header[1] not in (4, 9) or header[7] not in keep:      # SHT_RELA, SHT_REL
            continue
        width = 12 if header[1] == 4 else 8
        for at in range(header[4], header[4] + header[5], width):
            number = struct.unpack_from("<I", data, at + 4)[0] >> 8
            name, info, shndx = symbol(number)
            if not shndx or shndx >= 0xff00 or shndx in keep:     # undefined, absolute, common
                continue
            if info & 15 == 3:
                raise ValueError(f"data section {header[7]} relocates against the section symbol of "
                                 f"section {shndx}, which is not placed with it")
            external.add(number)
    for number in range(len(entries)):
        name, info, shndx = symbol(number)
        if number in external or shndx in (0xfff2, 0xff00, 0xff03):      # COMMON, MIPS ACOMMON, SCOMMON
            # a common would be allocated again by the link: it is reached at its retail address instead
            struct.pack_into("<IIBBH", data, entries[number] + 4, 0, 0, (1 << 4) | (info & 15), 0, 0)
        elif name and shndx in keep and info >> 4:
            local.add(name)
    with open(obj, "wb") as fh:
        fh.write(data)
    _forget(obj)
    renames, removed = {}, {}
    for index, (name, header) in enumerate(headers):
        if index in keep:
            renames[index] = ".dw4_data_%08x" % keep[index]
        elif header[1] in (4, 9) and header[7] in keep:
            renames[index] = ".rel.dw4_data_%08x" % keep[header[7]]
        elif header[2] & 2:
            removed[index] = f".text.owned_{index}"
    rename_object_sections(obj, {**renames, **removed}, headers=headers)
    data_addresses = getattr(records, "data", None) or dict(group.data)
    labels = {name: by_va[address][0] for name, (address, _, _) in records.items()}
    labels.update({name: by_va[address][0] for name, address in group.externals})
    labels.update({name: "DAT_%08x" % address for name, address in data_addresses.items()})
    mapped = mapped_references(object_syms(source)[0], symbols, labels)
    labels.update({name: retail_label(address, by_va) for name, address in mapped.items()})
    addresses = {name: address for name, (address, _, _) in records.items()}
    addresses.update(dict(group.externals))
    addresses.update(data_addresses)
    addresses.update(mapped)
    arguments = ["mipsel-linux-gnu-objcopy", "--remove-section=.text.owned_*",
                 "--remove-section=.mwcats", "--remove-section=.mdebug"]
    renames = unshared_renames(labels, addresses)
    # objcopy matches --localize-symbol against the name --redefine-sym gives
    for name in sorted({renames.get(n, n) for n in local}):
        arguments += ["--localize-symbol", name]
    for old, new in renames.items():
        if old != new:
            arguments += ["--redefine-sym", f"{old}={new}"]
    subprocess.run(arguments + [obj], check=True, capture_output=True)
    _forget(obj)
    final = {name: h[5] for name, h in elf_section_headers(obj) if h[2] & 2}
    wanted = {".dw4_data_%08x" % address: headers[index][1][5] for index, address in keep.items()}
    if final != wanted:
        raise ValueError("data extraction left a section other than the placed data, or changed a size")
    tables = _elf_tables(obj)
    table = [i for i, row in enumerate(tables.rows) if row[1] == 2] if tables else []
    if len(table) != 1:
        raise ValueError("data extraction left an unreadable symbol table")
    defined = [name for name, _value, _size, info, _other, shndx in tables.symbols(table[0])
               if shndx and info >> 4]
    if defined:
        raise ValueError(f"data extraction left a global definition, {defined[0]}")
    for index, address in keep.items():
        if (headers[index][1][1] != 8 and object_section(obj, ".dw4_data_%08x" % address)
                != object_section(source, headers[index][0], index)):
            raise ValueError(f"data extraction changed the bytes of the datum at 0x{address:x}")


def compile_error(output):
    """The compiler's diagnostics on one line. The `File:` line is dropped: it holds a host path."""
    kept = []
    for line in output.splitlines():
        text = line.lstrip("# ").rstrip()
        if (line.startswith("###") or text.startswith(("File:", "Errors caused")) or not text.strip("-^ ")
                or re.fullmatch(r"(Error|Warning):\s*\^*", text)):
            continue
        kept.append(text)
    return " | ".join(kept) or "no output"


def verify_one(va, source, flags=FLAGS_DEFAULT, elf=ELF_DEFAULT,
               symbols="config/SLUS-20836/symbols.txt", mwcc=MWCC_DEFAULT, wibo=WIBO_DEFAULT,
               gp_override=None, verbose=False, jumptables=None,
               unit_flags=None, unit_compilers=None, unit_objects=None, units=None):
    """Verify one candidate against retail. -> (ok: bool, report: str)

    Shared by `main`, `tools/check.py` and `permuter_one.py`, so `make check` is relocation-aware for every function
    rather than only for leaf functions.

    A `switch` compiles its jump table into `.rodata`, which is placed at the retail
    table address (config/SLUS-20836/jumptables.txt, from tools/jumptables.py). That table is
    compared here too, and an object that carries `.rodata` for a function with no
    recorded table is a **failure**: otherwise a switch function could "verify" on
    its code alone while its table was never looked at, and the relink would orphan
    it.

    The compiler, flags and exception mode are the function's **unit profile**
    (config/SLUS-20836/units.tsv, tools/unitprofiles.py; `units` selects another table, and
    outside every unit the caller's `flags` and `mwcc` apply). A per-function row in
    config/SLUS-20836/unit-flags.tsv / config/SLUS-20836/unit-compilers.tsv (`unit_flags`, `unit_compilers`
    select other tables) is a provisional override: it is compiled only after the
    unit profile failed to reproduce the code bytes, and a function that matches
    only that way is reported `cat=foreign-profile` (debt, never a match).
    Registered emitted members inherit their owner's profile and verify every body
    in that compiler unit before returning success.
    """
    img = read_elf(elf)
    by_name, by_va = load_symbols(symbols)
    group = unitobjects.group_for(va, unit_objects)
    # a data-only unit is keyed by its first datum: it is verified whole, like any group
    if va not in by_va and not (group and group.data_only):
        return False, f"0x{va:x} is not in {symbols}"
    name, size = by_va.get(va, (group and group.source, 0))
    owner = group.owner if group else va
    try:
        resolution = unitprofiles.resolve(owner, flags, mwcc, units=units, unit_flags=unit_flags,
                                          unit_compilers=unit_compilers, symbols=symbols)
    except ValueError as error:
        return False, f"compile failed: {error}"
    retail = va_bytes(img, va, size)
    own_tables = jumptables is None
    if jumptables is None:
        jumptables = load_jumptables(jumptables_path(symbols))
    tabs = sorted(jumptables.get(va, []))
    env = dict(os.environ, MWCIncludes=os.path.dirname(os.path.abspath(source)))

    def attempt(profile):
        """Compile `source` under `profile` and verify it -> (ok, report)."""
        profile = unitprofiles.for_source(profile, source, flags, mwcc)
        cmd_flags = unitprofiles.command_flags(profile)
        if group:
            # Every member of a compiler unit compiles the same source and verifies the same
            # bodies; only the lines showing a body's words name the member asked about.
            key = (_source_key(source), profile, cmd_flags, group, elf, symbols, gp_override, wibo,
                   os.path.realpath(env["MWCIncludes"]), jumptables_path(symbols), unit_flags,
                   unit_compilers, units, unit_objects) if own_tables and not verbose else None
            return _unit_result(key, lambda: attempt_unit(profile, cmd_flags))
        obj = compile_candidate(profile, cmd_flags)
        if not isinstance(obj, str):
            return obj
        # what the head line shows of the profile: the flags when they are not the caller's
        # defaults, the compiler when it is not the caller's
        notes = []
        if cmd_flags.split() != flags.split():
            notes.append("flags '%s'" % cmd_flags)
        if os.path.realpath(profile.compiler) != os.path.realpath(
                mwcc if os.path.isabs(mwcc) else os.path.join(ROOT, mwcc)):
            notes.append("compiler %s" % describe_profile(profile).split(" '")[0])
        try:
            return _verify_standalone(obj, va, name, size, retail, img, by_name, symbols, tabs,
                                      notes, gp_override, elf, verbose)
        except ValueError as error:
            # An unsupported relocation type or a malformed object: a failure with its
            # reason, never a silent skip (and never an exception that aborts a sweep).
            return False, f"DIFFER 0x{va:06x} {name} {size}B: {error}"

    def compile_candidate(profile, cmd_flags):
        """The object path, or the (False, report) of a failed compile."""
        obj = os.path.join(cc.scratch_dir(), "cand_%s.o" % TMP_TAG())
        if os.path.exists(obj):
            os.remove(obj)
        _forget(obj)
        r = subprocess.run(cc.compile_argv(wibo, profile.compiler, cmd_flags, source, obj),
                           capture_output=True, text=True, env=env)
        if not os.path.exists(obj):
            return False, "compile failed: " + compile_error(r.stdout + r.stderr)
        return obj

    def attempt_unit(profile, cmd_flags):
        """-> (ok, report, whether the report holds for every member of the unit)."""
        obj = compile_candidate(profile, cmd_flags)
        if not isinstance(obj, str):
            return obj + (cc.scratch_dir() not in obj[1] and "cand_" not in obj[1],)

        def recompile(twin_compiler, twin_flags, out):
            subprocess.run(cc.compile_argv(wibo, twin_compiler, twin_flags, source, out),
                           capture_output=True, text=True, env=env)
            return os.path.exists(out)

        requested_lines = []
        good, report, _ = verify_emitted_unit(
            obj, group, elf, symbols, profile, recompile, gp_override, verbose, va,
            jumptables, unit_flags, unit_compilers, units, requested_lines=requested_lines)
        return good, report, not requested_lines and cc.scratch_dir() not in report and obj not in report

    ok, report = attempt(resolution.profile)
    if resolution.override is not None and not code_reproduced(report):
        ok_over, report_over = attempt(resolution.override)
        if code_reproduced(report_over):
            return False, foreign_profile_report(report_over, report, resolution)
        report += ("\n   provisional override (%s) does not reproduce the code bytes either"
                   % describe_profile(resolution.override))
    elif resolution.override is not None:
        head, _, rest = report.partition("\n")
        report = (head + " override=unused\n   provisional override (%s) is not needed: the unit profile "
                  "reproduces the code bytes; delete its row(s)" % describe_profile(resolution.override)
                  + ("\n" + rest if rest else ""))
    elif resolution.redundant:
        head, _, rest = report.partition("\n")
        report = (head + " override=redundant\n   per-function row(s) repeat the unit profile; delete them"
                  + ("\n" + rest if rest else ""))
    return ok, report


# One verification per compiler unit and run: {key: (ok, report)}, and a lock per key so the members
# a thread pool takes up together wait for the first instead of each compiling the unit again. A
# tools/forkpool.py worker's new results travel back to the caller (tools/check.py names this memo).
_UNIT_RESULTS = forkpool.Memo()
_UNIT_LOCKS = {}
_UNIT_LOCKS_GUARD = threading.Lock()


class _NotShared:
    """The marker of a unit whose result depends on the member asked about; unpickles as itself."""

    def __reduce__(self):
        return "_NOT_SHARED"


_NOT_SHARED = _NotShared()


def _source_key(source):
    """What a compile of `source` depends on that can differ between two calls of one run."""
    st = os.stat(source)
    return (os.path.realpath(source), st.st_mtime_ns, st.st_size, st.st_ino)


def _unit_result(key, compute):
    """`compute()` -> (ok, report, shared) once per `key`; a result is reused only when `shared`
    says it does not depend on the member asked about. A None key is never reused."""
    if key is None or _UNIT_RESULTS.get(key) is _NOT_SHARED:
        return compute()[:2]
    with _UNIT_LOCKS_GUARD:
        lock = _UNIT_LOCKS.setdefault(key, threading.Lock())
    with lock:
        hit = _UNIT_RESULTS.get(key)
        if hit is not None and hit is not _NOT_SHARED:
            return hit
        ok, report, shared = compute()
        _UNIT_RESULTS[key] = (ok, report) if shared else _NOT_SHARED
        return ok, report


def foreign_profile_report(report_over, report_unit, resolution):
    """The report of a function whose code bytes match only under its provisional override.

    The head is the override compile's (its `exc=`/`orphan=` tokens describe the
    object the relink will place) with the verdict DIFFER and `cat=foreign-profile`;
    the first body line names both profiles, then the unit-profile attempt's own
    lines follow, indented, so the reader sees what the unit's compiler produced.
    """
    head, _, rest = report_over.partition("\n")
    head = "DIFFER" + head[len("MATCH ") if head.startswith("MATCH ") else len("DIFFER"):]
    head = re.sub(r"\bcat=[\w-]+", "cat=foreign-profile", head)
    if "cat=" not in head:
        head += " cat=foreign-profile"
    head += " override=foreign"
    unit = resolution.unit.name if resolution.unit is not None else "(no unit: the caller's defaults)"
    lines = [head,
             "   foreign-profile: the code bytes are reproduced only under the provisional override (%s); "
             "under the unit profile of %s (%s) they are not" % (
                 describe_profile(resolution.override), unit, describe_profile(resolution.profile))]
    unit_lines = report_unit.splitlines()
    lines += ["      unit profile: " + ln.strip() for ln in unit_lines[:12]]
    if len(unit_lines) > 12:
        lines.append("      unit profile: ... %d more line(s)" % (len(unit_lines) - 12))
    if rest:
        lines += rest.splitlines()
    return "\n".join(lines)


def _verify_standalone(obj, va, name, size, retail, img, by_name, symbols, tabs,
                       notes, gp_override, elf, verbose):
    """The non-group half of `verify_one`: one compiled body against retail.

    Everything the object carries must have a retail identity: its one `.text`
    body, the recorded jump tables (config/SLUS-20836/jumptables.txt) and, when retail keeps
    an exception index record for the function (config/SLUS-20836/exceptions.txt), the
    `.exceptix` record and `.exception` table — each compared byte for byte with
    relocations applied, like the group path in `verify_emitted_object`. Any other
    allocated section, a defined symbol that names a retail address outside the
    body, a dishonest relocation name or exception metadata retail contradicts
    (emitted where retail has no record, or absent where retail has one) is a
    failure with a message.
    """
    off, symsize, ndx = object_sym(obj, name)
    if symsize is None or not isinstance(ndx, int):
        return False, f"object defines no symbol {name!r}"
    headers = elf_section_headers(obj)
    if not 0 <= ndx < len(headers) or headers[ndx][0] != ".text":
        return False, f"object symbol {name!r} is not defined in .text"
    all_text = object_section(obj, ".text", ndx)
    if symsize <= 0 or off + symsize > len(all_text):
        return False, f"object symbol {name!r} has an invalid .text extent"
    literal_sections, literal_errors = fold_literals(
        obj, {name: va}, img, gp_override if gp_override is not None else reginfo_gp(elf))
    all_text = object_section(obj, ".text", ndx)
    object_relocs(obj)      # rejects unsupported relocation types in any section
    text = all_text[off:off + symsize]
    text_sections = [header for section, header in headers if section == ".text" and header[5]]
    text_bytes = sum(header[5] for header in text_sections)
    isolated = off == 0 and len(text_sections) == 1 and text_bytes == symsize
    table_errors = []
    try:
        table_sections = jump_table_sections(obj, tabs)
    except ValueError as error:
        table_sections = []
        table_errors.append("   " + str(error))
    table_bases = {index: address for index, address, _size in table_sections}
    tbl_lo = tabs[0][0] if tabs else None

    # Place the selected symbol at its retail VA (section base VA - off), and
    # our `.rodata` at the retail jump-table address. That is what makes a relocation
    # against a *local* symbol (MWCC's anonymous table, `@21`) resolvable at all.
    obj_syms, obj_secs = object_syms(obj)
    index_sections = [i for i, (n, h) in enumerate(headers) if n == ".exceptix" and h[5]]
    table_sections_exc = [i for i, (n, h) in enumerate(headers) if n == ".exception" and h[5]]
    record = exception_records.load(exception_records.config_path(symbols)).get(va)
    exc_table_va = record[1] if record else None
    dishonest = {}

    def resolve(nm):
        # The object's own definitions first: MWCC's local labels (`@21`, `@ET@FUN_x`)
        # carry the function's name, so a name lookup would hand the exception
        # record's table pointer the function's address.
        if nm in obj_syms and isinstance(obj_syms[nm][0], int):
            sndx, value, _sz = obj_syms[nm]
            sec = obj_secs.get(sndx)
            if sec == ".rodata":
                return table_bases[sndx] + value if sndx in table_bases else None
            if sec == ".text":
                return va + value - off if sndx == ndx else None
            if sec == ".exception" and exc_table_va is not None and len(table_sections_exc) == 1:
                return exc_table_va + value if sndx == table_sections_exc[0] else None
            return None
        try:
            base = sym_address(nm, by_name, symbols)
        except SymbolError as error:
            # Still compare the bytes at the address the name spells (what the
            # relink provides), so a naming defect is told apart from a mismatch.
            dishonest[nm] = error
            return spelled_address(nm, symbols)
        if base is not None:
            return base
        if nm == ".rodata" and len(table_bases) == 1:
            return list(table_bases.values())[0]
        return None

    gp = gp_override if gp_override is not None else reginfo_gp(elf)
    text_rel = function_relocs(object_relocs(obj, target_section=ndx), off, symsize)
    _solved, ngp = solve_gp(text, text_rel, resolve, retail, va)
    patched, _, unresolved = apply_relocs(text, text_rel, resolve, gp)
    if patched is None:
        return False, "could not resolve gp"

    words_a = [struct.unpack_from("<I", patched, 4 * i)[0] for i in range(len(patched) // 4)]
    words_b = [struct.unpack_from("<I", retail, 4 * i)[0] for i in range(size // 4)]
    bad = [i for i in range(min(len(words_a), len(words_b))) if words_a[i] != words_b[i]]
    ok = (isolated and not bad and len(words_a) == len(words_b) and not unresolved
          and len(text) == size and not table_errors)

    # ---- every allocated section must have a retail identity -----------------
    owned = {ndx} | set(table_bases) | set(index_sections) | set(table_sections_exc) | set(literal_sections)
    unowned = [(n, h[5]) for i, (n, h) in enumerate(headers)
               if h[2] & 2 and h[5] and i not in owned]
    smuggled = defined_outside(obj_syms, headers, [(va, va + size)], exempt={name})
    ok = ok and not unowned and not smuggled and not literal_errors

    # ---- the jump table -----------------------------------------------------
    tbl_report = list(table_errors)
    for section_index, table_address, want in table_sections:
        rodata = object_section(obj, ".rodata", section_index)
        tbl_rel = object_relocs(obj, target_section=section_index)
        got, _, unres2 = apply_relocs(rodata, tbl_rel, resolve, gp)
        got = got if got is not None else b""
        retail_tbl = va_bytes(img, table_address, want)
        # a pool shorter than its recorded words: the rest of its last word must be zero padding
        padding = va_bytes(img, table_address + want, -want % 4)
        good = len(got) == want and got == retail_tbl and not unres2 and not any(padding)
        if any(padding):
            tbl_report.append("   jump table 0x%06x: the %d bytes after the section are not padding"
                              % (table_address, len(padding)))
        if good:
            tbl_report.append("   jump table 0x%06x: %d entries, %d bytes, matches retail"
                              % (table_address, -(-want // 4), want))
        else:
            ok = False
            tbl_report.append("   jump table 0x%06x differs (section %d)"
                              % (table_address, section_index))
            for off_, nm in (unres2 or []):
                tbl_report.append("   jump table: unresolved relocation against %r at "
                                  "+0x%x" % (nm, off_))
            for i in range(0, min(len(got), want), 4):
                if got[i:i + 4] != retail_tbl[i:i + 4]:
                    tbl_report.append("      [%2d] retail %s  ours %s"
                                      % (i // 4, retail_tbl[i:i + 4][::-1].hex(),
                                         got[i:i + 4][::-1].hex()))

    # ---- the exception metadata ---------------------------------------------
    exc_status, exc_report = _compare_exception_metadata(
        obj, headers, name, va, record, index_sections, table_sections_exc, resolve, gp, img)
    kind = category(ok, dishonest.values(), exc_status)
    ok = kind == "match"

    bits = [f"0x{va:06x} {name}", f"{size}B", f"{len(text_rel)} relocs"] + list(notes or ())
    if gp:
        bits.append(f"gp=0x{gp:x}")
    if tabs:
        bits.append("jtbl 0x%06x/%d" % (tbl_lo, sum(t[1] for t in tabs)))
    if exc_status != "-":
        bits.append(f"exc={exc_status}")
    if exc_status in ("extra", "differ"):
        # bytes the relink cannot place at a retail slot (it links them outside .text);
        # aligned as ld will lay them out, so linkcheck's orphan gate can bound them
        bits.append("orphan=%d" % sum(-(-h[5] // max(h[8], 1)) * max(h[8], 1)
                                      for i in index_sections + table_sections_exc
                                      for h in [headers[i][1]]))
    bits.append(f"cat={kind}")
    lines = [("MATCH " if ok else "DIFFER") + " " + " ".join(bits)]
    if len(text) != size:
        lines.append(f"   size: retail {size}, ours {len(text)}")
    if not isolated:
        lines.append("   object has %d additional .text bytes (symbol section %d, offset 0x%x); "
                     "per-function linking requires an isolated body"
                     % (text_bytes - symsize, ndx, off))
    for section_name, length in unowned:
        lines.append(f"   unowned allocated section {section_name} ({length} bytes): a candidate may "
                     "carry only its code, its recorded jump tables and its exception metadata")
    for symbol, claimed in smuggled:
        lines.append(f"   object defines {symbol}, which names retail address 0x{claimed:x} outside "
                     "the function (a candidate may only reference that datum)")
    lines += ["   " + error for error in literal_errors]
    for off_, nm in unresolved:
        lines.append(f"   unresolved relocation against {nm!r} at +0x{off_:x}")
    for nm, error in sorted(dishonest.items()):
        lines.append(f"   symbol {nm!r}: {error}")
    lines += tbl_report
    lines += exc_report
    if verbose:
        for i in range(len(words_a)):
            mark = "  " if i < len(words_b) and words_a[i] == words_b[i] else "!!"
            lines.append(f"   {mark}[{i:3}] retail {words_b[i] if i < len(words_b) else 0:08x}"
                         f"  ours {words_a[i]:08x}")
    else:
        for i in bad:
            lines.append(f"   [{i:3}] retail {words_b[i]:08x}  ours {words_a[i]:08x}")
    return ok, "\n".join(lines)


def _compare_exception_metadata(obj, headers, name, va, record, index_sections, table_sections,
                                resolve, gp, img):
    """Compare a standalone unit's `.exceptix` record and `.exception` table with retail.

    `record` is the retail (index_va, table_va or None, table_size) from
    config/SLUS-20836/exceptions.txt, or None when retail keeps no record for the function.
    Returns (status, report lines) with status one of:

      "-"        neither retail nor the object has exception metadata;
      "ok"       the record (and table, if any) equals retail;
      "extra"    the object emits metadata retail never kept (the retail unit was
                 compiled without it: `-Cpp_exceptions off`, or it was C);
      "missing"  retail keeps a record the object does not produce (the retail
                 unit was C++ with exceptions on);
      "differ"   both exist but the shape or the bytes differ.
    """
    emitted = index_sections or table_sections
    if record is None and not emitted:
        return "-", []
    if record is None:
        shape = ", ".join(f"{headers[i][0]} {headers[i][1][5]} bytes"
                          for i in index_sections + table_sections)
        return "extra", [f"   exception metadata: the object emits {shape}, but retail keeps no "
                         f"index record for 0x{va:x} (its unit was compiled without exception "
                         "metadata: `-Cpp_exceptions off`, or as C)"]
    index_at, table_at, table_size = record
    what = f"packed" if table_at is None else f"table 0x{table_at:x} {table_size} bytes"
    if not emitted:
        return "missing", [f"   exception metadata: retail keeps an index record at 0x{index_at:x} "
                           f"({what}) that the object does not produce (its unit was C++ with "
                           "exceptions on)"]
    lines = []
    if len(index_sections) != 1 or headers[index_sections[0]][1][5] != 12:
        return "differ", [f"   exception metadata: expected one 12-byte .exceptix record, found "
                          + ", ".join(str(headers[i][1][5]) for i in index_sections)]
    index = index_sections[0]
    relocations = object_relocs(obj, target_section=index)
    first = [r for r in relocations if r[1] == 0]
    if len(first) != 1 or first[0][2] != R_32 or first[0][3] != name or first[0][4] != 0:
        return "differ", [f"   exception metadata: the .exceptix record is not relocated against {name}"]
    if (table_at is None) != (not table_sections) or len(table_sections) > 1:
        return "differ", [f"   exception metadata: retail record at 0x{index_at:x} is {what}, the "
                          f"object emits {len(table_sections)} .exception section(s)"]
    status = "ok"
    got, _, unresolved = apply_relocs(object_section(obj, ".exceptix", index), relocations, resolve, gp)
    want = va_bytes(img, index_at, 12)
    if got == want and not unresolved:
        lines.append(f"   exception index 0x{index_at:x}: matches retail ({what})")
    else:
        status = "differ"
        lines.append(f"   exception index 0x{index_at:x} differs: retail {want.hex()} ours "
                     f"{(got or b'').hex()}")
        for offset, symbol in unresolved or ():
            lines.append(f"   exception index: unresolved relocation against {symbol!r} at +0x{offset:x}")
    if table_at is not None:
        section = table_sections[0]
        raw = object_section(obj, ".exception", section)
        pad = table_size - len(raw)
        got, _, unresolved = apply_relocs(raw, object_relocs(obj, target_section=section), resolve, gp)
        want = va_bytes(img, table_at, table_size)
        if 0 <= pad <= 3 and got == want[:len(raw)] and not any(want[len(raw):]) and not unresolved:
            lines.append(f"   exception table 0x{table_at:x}: {len(raw)} bytes, matches retail")
        else:
            status = "differ"
            lines.append(f"   exception table 0x{table_at:x} differs: retail {table_size} bytes, "
                         f"ours {len(raw)}")
            for offset, symbol in unresolved or ():
                lines.append(f"   exception table: unresolved relocation against {symbol!r} at +0x{offset:x}")
            for i in range(0, min(len(got or b''), table_size), 4):
                if got[i:i + 4] != want[i:i + 4]:
                    lines.append("      [%2d] retail %s  ours %s"
                                 % (i // 4, want[i:i + 4][::-1].hex(), got[i:i + 4][::-1].hex()))
    return status, lines


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("address")
    ap.add_argument("source")
    ap.add_argument("--flags", default=FLAGS_DEFAULT)
    ap.add_argument("--elf", default=os.environ.get("DW4_ELF", ELF_DEFAULT))
    ap.add_argument("--symbols", default="config/SLUS-20836/symbols.txt")
    ap.add_argument("--mwcc", default=os.environ.get("DW4_MWCC", MWCC_DEFAULT))
    ap.add_argument("--wibo", default=os.environ.get("DW4_WIBO", WIBO_DEFAULT))
    ap.add_argument("--gp", type=lambda s: int(s, 0), default=None)
    ap.add_argument("--unit-flags", default=None,
                    help="per-unit flag override table (default config/SLUS-20836/unit-flags.tsv)")
    ap.add_argument("--unit-compilers", default=None,
                    help="content-pinned compiler table (default config/SLUS-20836/unit-compilers.tsv)")
    ap.add_argument("--unit-objects", default=None,
                    help="explicit emitted-body ownership (default config/SLUS-20836/unit-objects.json)")
    ap.add_argument("--units", default=None,
                    help="unit profile table (default config/SLUS-20836/units.tsv, or units.tsv beside --symbols)")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args(argv)
    va = int(a.address, 0)
    source, tmp = a.source, None
    # A translation unit defines many functions; verify the one at this address by
    # splitting it out first (tools/units.py).  A one-function file is used as-is.
    if os.path.exists(source) and len(units.definitions(open(source).read())) > 1:
        _by_name, by_va = load_symbols(a.symbols)
        nm = by_va.get(va, (None,))[0]
        if nm is None:
            print("verify: 0x%x is not in %s" % (va, a.symbols), file=sys.stderr)
            return 2
        source, tmp = units.standalone(a.source, nm, symbols=a.symbols,
                                       unit_objects=a.unit_objects)
    try:
        ok, report = verify_one(va, source, flags=a.flags, elf=a.elf,
                                symbols=a.symbols, mwcc=a.mwcc, wibo=a.wibo,
                                gp_override=a.gp, verbose=a.verbose,
                                unit_flags=a.unit_flags, unit_compilers=a.unit_compilers,
                                unit_objects=a.unit_objects, units=a.units)
    finally:
        if tmp:
            os.remove(tmp)
    print(report)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
