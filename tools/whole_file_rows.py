#!/usr/bin/env python3
"""whole_file_rows.py — derive the whole-file rows of a stock library from retail.

A stock file keeps its upstream text, so the rows that tie it to retail are measured, never typed
(docs/engine/emitted-functions.md, "Whole-file units"). Each listed file is compiled with the
unit's profile, then:

  members    each `.text` function is found in the retail range by its bytes, relocated fields
             masked; a name symbols.txt already places wins. Byte-identical functions left with the
             same starts take the ones retail's calls, pointers and vtable words name them at (one
             named outside the range is no member), and a `--at name=va` settles what that leaves
             open, which the run names. The file's static initializer (its
             `.init`) is the function of the static-initializer table it fits, outside the range
  duplicates a compiled function outside the range that a member still calls, that a vtable or
             other datum the file keeps names, or that an exception table names: the retail
             linker kept another file's copy, found at the address the retail call, data or table
             word holds, and what that copy reaches is walked in turn. A copy kept from a unit of
             another profile (a profile twin) must be reproduced as tools/verify.py checks it: the
             same source compiled under that unit's profile, at the retail extent
             An inline copy retail kept from a file whose source no longer makes the compiler write one is
             placed by a unit that does: its present row's `emitted` (or `--at`) names the retail place
             outside its range, and the range the place lies in leaves it out
  stripped   any other compiled function with no retail copy: the retail linker dropped it
  data       each datum a member, a duplicate, a kept datum or an exception table references (a
             type string only a `throw()` specification names), its address read back from the
             retail relocation fields. A named datum is a `data` row; an anonymous one (`@183`,
             `table$14`: MWCC numbers them across the whole translation unit, headers included)
             is its address in `anon`, and tools/verify.py binds it from its references. A named
             datum the file emits and nothing in it references (a vtable whose constructor is inlined in
             a library's registration only, a variable for other files) is a datum too, at the address another unit's row gives its name,
             with what it names, unless another unit places it (`make check` recorded who). A float
             or double literal has no row: each reference reads the pool entry its retail
             instruction names, which must hold the literal's bytes (verify.fold_literals), and
             one literal may be read at several entries
  externals  each call out of the file, read from the retail `jal` of a member or of a duplicate's
             retail copy, and each function out of the file an exception table names (a cleanup
             destructor no member calls), read from the retail table word
  symbol     the owner's compiler name when symbols.txt names it otherwise: a C++ file's mangled
             owner, or a `static` several files define (`setup`, which symbols.txt calls
             `setup_libosd`)

A retail function in the range that no compiled function reproduces stops the run with its name:
the compile is wrong, and writing rows would hide it behind `stripped`. A source file that is still
being recovered (`--partial`) lacks some of its functions: a retail function in the range that no
compiled function reproduces is then reported and keeps linking from the retail image, provided
the file defines nothing of that name; one such file's units.tsv row covers the whole range, so the
functions at its edges keep the file's profile.

A C++ file (`--cxx`) keeps its mangled names in the rows and writes the plain ones to `--names`. A
cross-file reference the compiler-name map binds (config/SLUS-20836/compiler-names.tsv, tools/compiler_names.py:
a member another unit's row places) gets no `externals` row, nor a `data` row when the file does not define the
datum; any other cross-file reference stays an external. The map is read without the rows this run replaces, so
a name only they bound (a call into the file's own range through a view's member name) stays an external.
`--write` then regenerates the map, so a changed member's defining unit is written first and the units that
call it after. The range's present rows settle what they settled before, so regenerating an unchanged unit writes
its row unchanged and a row's diff is what the change did (stable_row):

  * a compiler name they bind keeps its address (empty
    virtual functions fit many starts), and a name they strip is dropped (C++ files) unless it alone fits a retail
    start no other function takes, where it is placed (a body the object emits again: igDirectory's destructor at
    0x2c3b00 once igIGBFile no longer calls its C copy); a function whose name
    differs from one they placed only in a parameter's type or its class template's argument
    (`platformLoad(igFile *)` once igFile is `Gap::Core::igFile`, `igSmartPointer<igVertexStream>::~igSmartPointer`
    once igVertexStream is the Gap class: the same class, name, constness and parameter count, one such name either
    side) takes that name's address when it fits there (retyped);
  * the static initializer's entry is theirs when the file's initializer fits several table entries;
  * retail functions of the range no compiled function reproduces, none of which they placed, link from retail
    as they did (the run is `--partial` without saying so); one they placed stops the run, a wrong compile;
  * a `data` or `externals` name they listed stays in its place while it still binds at its address (the object
    names it, or symbols.txt, data-names.tsv, the compiler-name map, another unit's row or the address in the name
    binds it), so a caller whose code changed only at call sites keeps its row; one they left out that binds
    without a row (the same tables, less the other rows) stays out; a new one follows theirs; their `anon`
    addresses stay; the owner's `symbol` they wrote stays; a field with their content keeps their order.

`--drop` keeps a function out of the
range when it fits a start another function owns: stock `lua_dofile` and `lua_dobuffer` fit one retail start,
and only a call target tells them apart; two inline destructors of one shape do too, and the one a member still
reaches becomes a duplicate. A start a name is placed at (symbols.txt, the present row, `--at`) needs no `--drop`:
the byte-identical functions that fit it alone are no members (locate).

`--unit-va <va>` measures the whole-file unit of units.tsv that holds `va`: its source (the file under src/ its
unit name ends with, or `--source`), range, compiler, flags and exception mode come from its row, and `--write`
replaces its unit-objects.json row only, leaving units.tsv as it is. This is how the rows of a DW4 unit whose
functions became C++ members are written: never by hand.

A file with no retail function is data-only when the retail linker kept data of it
(docs/engine/emitted-functions.md, "Data-only units"): each of its data sections is placed where another
file's row, of this run or of unit-objects.json, reads a name it defines, and the row is keyed by the first.
Its `stripped` names are its compiled functions (none, with `--no-functions <stem>`, for a file whose original
defines data alone) and those of `--reference <stem>=<object>`, its library
object (an SDK archive member); none may have a copy anywhere in the retail code, relocated words masked.
A file none of whose data is reached was dropped whole and gets no row. A data-only file's units.tsv row
covers its first data section and goes after the code rows.

The rows go to stdout as JSON. `--write` merges them into unit-objects.json, replacing the
whole-file rows inside the range and each row of a function the file now places (a row of a
function the file leaves out stays), and replaces the units.tsv rows inside the range with one per
file. The rows are written in address order, and only once the whole file loads (unitobjects.load) and the
compiler-name map builds from it: otherwise the run stops with why and leaves both files as they were, naming each
function two rows place or one row gives two bodies, and a C definition left beside the member that replaced it
(shared_report). A datum that reads as two addresses names the class whose vtable left the file, its key function
declared and not defined there (moved_vtables). `--names`
writes a `.tsv` for tools/apply_names.py, which is what moves `FUN_` names to the library's own.

`--lock FILE` (default `$DW4_BUILD_LOCK`, not read under make) holds the build lock shared around each compile
and releases it between them (tools/buildlock.py), so a run over several files is a light run per file.

Usage:
  whole_file_rows.py --src src/third_party/zlib --files adler32 crc32 --range 0x221870 0x2252d8 \\
      --compiler combat --flags "-O4,p -sdatathreshold 2 -lang c -I- -Isrc/third_party/libc" \\
      --unit zlib [--write] [--names config/SLUS-20836/names/zlib.tsv]
  whole_file_rows.py --unit-va 0x44b860 --cxx [--write]
  whole_file_rows.py --src src/sony/libsdr --files sdr_main sdr_cb --range 0x118fe0 0x1194c0 \\
      --compiler ee-gcc-2.9 --flags "-O2 -G0 -ffunction-sections -Iinclude" --unit sony_libsdr \\
      --reference sdr_cb=<the SDK's libsdr.a member sdr_cb.o> [--write]
"""
import argparse
import collections
import contextlib
import glob
import json
import os
import re
import struct
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import buildlock
import cc
import compiler_names
import datamap
import demangle
import exceptions
import project
import reflectedclasses
import unitprofiles
import unitobjects
import verify

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CHECK_DATA = os.path.join(ROOT, project.data("check-data.tsv"))
R_32, R_26, R_HI16, R_LO16, R_GPREL16 = 2, 4, 5, 6, 7
FIELD_MASK = {R_32: 0xffffffff, R_26: 0x03ffffff, R_HI16: 0xffff, R_LO16: 0xffff, R_GPREL16: 0xffff}
CLASS_HEADERS = os.path.join(ROOT, "include", "dw4")


def sext(value):
    return value - 0x10000 if value & 0x8000 else value


class Retail:
    def __init__(self, elf):
        self.image = verify.read_elf(elf)
        self.gp = verify.reginfo_gp(elf)

    def word(self, va):
        return struct.unpack("<I", verify.va_bytes(self.image, va, 4))[0]


class Function:
    """One compiled `.text` section: its words and the mask of the fields the linker fills."""

    def __init__(self, name, section, obj, headers):
        self.name, self.section = name, section
        raw = verify.object_section(obj, headers[section][0], section)
        self.raw = raw
        self.relocs = verify.object_relocs(obj, target_section=section)
        self.words = struct.unpack("<%dI" % (len(raw) // 4), raw)
        masks = [0xffffffff] * len(self.words)
        for _section, offset, kind, _symbol, _addend in self.relocs:
            masks[offset // 4] &= ~FIELD_MASK.get(kind, 0xffffffff) & 0xffffffff
        self.masks = masks

    def fits(self, retail, va):
        return all(retail.word(va + 4 * i) & m == w & m
                   for i, (w, m) in enumerate(zip(self.words, self.masks)))


def compile_file(wibo, compiler, flags, source, out, hold=contextlib.nullcontext):
    """Compile `source` to `out`, inside `hold()` (the build lock taken shared, tools/buildlock.py)."""
    argv = cc.compile_argv(wibo, compiler, flags, source, out)
    with hold():
        done = subprocess.run(argv, cwd=ROOT, capture_output=True, text=True)
    if done.returncode:
        sys.exit("%s: compile failed\n%s%s" % (source, done.stdout, done.stderr))
    verify.trim_padded_names(out)


def text_functions(obj):
    syms, _ = verify.object_syms(obj)
    headers = verify.elf_section_headers(obj)
    out = {}
    for name, (section, value, size) in syms.items():
        if isinstance(section, int) and section < len(headers) and headers[section][0] == ".text" \
                and value == 0 and size:
            out[name] = Function(name, section, obj, headers)
    return syms, headers, out


def static_initializer(obj, syms, headers, retail, forced, settled=None):
    """(name, Function, retail address) of the file's static initializer, or None. It is the retail
    function of the static-initializer table its bytes fit, relocated fields masked, or the one
    `--at` names; of several that fit, the one the range's previous row places (`settled`)."""
    try:
        found = verify.static_initializer(obj, headers, syms)
    except ValueError as error:
        sys.exit("%s: %s" % (obj, error))
    if not found:
        return None
    name, section, _ctor = found
    function = Function(name, section, obj, headers)
    lo, hi = verify.STATIC_INITIALIZERS
    entries = [forced[name]] if name in forced else [retail.word(at) for at in range(lo, hi, 4)]
    hits = [va for va in entries if function.fits(retail, va)]
    if len(hits) > 1 and (settled or {}).get(name) in hits:
        hits = [settled[name]]
    if len(hits) != 1:
        sys.exit("%s fits %s of the static-initializer table: fix the compile or settle with --at %s=VA"
                 % (name, "/".join("0x%x" % va for va in hits) or "no entry", name))
    return name, function, hits[0]


class Twins:
    """The duplicates' copies as retail built them ("Profile twins", docs/engine/emitted-functions.md).

    Retail keeps the copy the linker saw first, compiled under the profile of the unit at its
    address (verify.duplicate_profiles). When that profile is not the file's, the same source is
    compiled under it, as verify_emitted_unit does, and that compile's copy is the one retail must
    hold, with the retail extent. Under the file's own profile the file's copy is the one."""

    def __init__(self, profile, source, tmp, config, wibo, hold=contextlib.nullcontext):
        self.profile, self.source, self.tmp, self.wibo, self.hold = profile, source, tmp, wibo, hold
        self.tables = dict(units=os.path.join(config, "units.tsv"),
                           symbols=os.path.join(config, "symbols.txt"))
        self.extents = verify.load_symbols(self.tables["symbols"])[1]
        self.objects, self.copies = {}, {}

    def __call__(self, name, address):
        """The copy of `name` retail must hold at `address`, or None for the file's own copy."""
        if (name, address) not in self.copies:
            self.copies[name, address] = self.copy(name, address)
        return self.copies[name, address]

    def copy(self, name, address):
        group = collections.namedtuple("Duplicates", "duplicates")(((name, address),))
        try:
            profiles = verify.duplicate_profiles(group, self.profile, **self.tables)
        except ValueError as error:
            sys.exit("%s at 0x%x: %s" % (name, address, error))
        if not profiles:
            return None
        (profile,) = profiles
        flags = unitprofiles.command_flags(profile)
        if profile not in self.objects:
            stem = os.path.splitext(os.path.basename(self.source))[0]
            obj = os.path.join(self.tmp, "twin%d_%s.o" % (len(self.objects), stem))
            compile_file(self.wibo, profile.compiler, flags, self.source, obj, self.hold)
            self.objects[profile] = text_functions(obj)[2]
        copy = self.objects[profile].get(name)
        extent = self.extents[address][1] if address in self.extents else None
        if copy is None or len(copy.raw) != extent:
            sys.exit("%s: %s compiled under '%s' is %s bytes and retail's copy at 0x%x is %s"
                     % (self.source, name, flags, len(copy.raw) if copy else "no", address, extent))
        return copy


def locate(functions, retail, starts, placed, dropped=(), retyped=None, referenced=None, stripped=()):
    """{name: va} for the functions with a retail copy. A function that fits several starts is
    settled by the others: a file keeps its functions in order, and each start is used once. A start a
    name is placed at (symbols.txt, the present row, `--at`) is that name's: a byte-identical function
    fitting only it is no member (a duplicate when reached, else stripped), as verify binds the start
    to the placed name alone. `retyped` ({name: va}, retyped()) settles a function at the address the present
    row placed it at under its former name, when it fits there.

    Byte-identical functions left with the same starts (two empty virtual slots, inline destructors of one
    shape) are settled by what retail says of them: `referenced(found)` ({name: va}, the addresses the retail
    calls, pointers and vtable words of the functions placed so far give the functions not placed, as reach
    reads them) places one at the start retail names it at, and one retail names outside its starts is no
    member (a duplicate). What that leaves to a guess stops the run with the candidates.

    `stripped` names the present rows strip (each of `dropped` too, so it takes no start another function fits):
    one the object now compiles to the retail copy at a start no function took is that start's member, where it
    fits that one free start alone and no other of them fits it (igDirectory's destructor at 0x2c3b00, emitted
    once igIGBFile's conversion stopped calling the C copy)."""
    found, open_, settled = {}, {}, set()
    for name, function in functions.items():
        if name in dropped:
            continue
        if name in placed:
            if not function.fits(retail, placed[name]):
                sys.exit("%s does not reproduce its retail copy at 0x%x: fix the compile"
                         % (name, placed[name]))
            found[name] = placed[name]
            continue
        hits = [va for va in starts if function.fits(retail, va)]
        if (retyped or {}).get(name) in hits:
            found[name] = retyped[name]
            settled.add(name)
        elif len(hits) == 1:
            found[name] = hits[0]
        elif hits:
            open_[name] = hits
    owner = {va: name for name, va in found.items() if name in placed or name in settled}
    found = {name: va for name, va in found.items() if name in placed or name in settled or va not in owner}
    clash = [v for v, n in collections.Counter(found.values()).items() if n > 1]
    if clash:
        sys.exit("one retail start fits two functions: %s; settle with --at or --drop"
                 % ", ".join("0x%x %s" % (v, "/".join(n for n in found if found[n] == v)) for v in clash))
    asked = None
    while open_:
        taken = set(found.values())
        left = {n: [v for v in hits if v not in taken] for n, hits in open_.items()}
        # a function whose every retail copy belongs to a byte-identical twin was stripped
        open_ = {n: hits for n, hits in left.items() if hits}
        if not open_:
            break
        # a start that is the last one of several functions is none of theirs by elimination
        last = collections.Counter(hits[0] for hits in open_.values() if len(hits) == 1)
        single = {n: hits[0] for n, hits in open_.items() if len(hits) == 1 and last[hits[0]] == 1}
        if not single and referenced is not None and asked != set(found):
            asked = set(found)
            reached = referenced(dict(found))
            single = {n: reached[n] for n in open_ if reached.get(n) in open_[n]}
            outside = {n for n in open_ if n in reached and reached[n] not in open_[n]}
            if len(set(single.values())) != len(single):
                single = {}
            open_ = {n: h for n, h in open_.items() if n not in outside}
            if outside and not single:
                continue
        if not single:
            sys.exit("ambiguous: %s; settle with --at name=va"
                     % ", ".join("%s at %s" % (n, "/".join("0x%x" % v for v in h)) for n, h in open_.items()))
        found.update(single)
        open_ = {n: h for n, h in open_.items() if n not in single}
    taken = set(found.values())
    revived = {n: [va for va in starts if va not in taken and functions[n].fits(retail, va)]
               for n in stripped if n in functions and n not in found}
    revived = {n: hits[0] for n, hits in revived.items() if len(hits) == 1}
    fits = collections.Counter(revived.values())
    found.update({n: va for n, va in revived.items() if fits[va] == 1})
    return found


def retyped(names, previous, placed, lo, hi):
    """{name: va} of the compiled functions the range's present rows place under a mangled name that changed
    only in a parameter's type (a parameter's class became the Gap class: `platformLoad__Q33Gap3Gfx7igImageFP6igFile`
    is `platformLoad__Q33Gap3Gfx7igImageFPQ33Gap4Core6igFile` now) or in its class template's argument the same
    way (`__dt__32igSmartPointer<14igVertexStream>Fv` is `__dt__42igSmartPointer<Q33Gap3Gfx14igVertexStream>Fv`).
    Of the members the present rows place in [lo, hi) (`previous`, {name: va}) that the compile no longer has, the
    one of a function's class (template arguments unqualified), name, constness and parameter count, where it is
    the only one and no other function not `placed` has that shape."""
    def shape(name):
        d = demangle.demangle(name)
        if d is None or d.data or not d.class_name:
            return None
        template, bracket, arguments = d.class_name.partition("<")
        cls = template + bracket + re.sub(r"\b\w+::", "", arguments)
        return d.namespaces, cls, d.name, d.const, d.special, len(d.params)

    gone, new = collections.defaultdict(list), collections.defaultdict(list)
    for name, va in previous.items():
        if lo <= va < hi and name not in names and shape(name):
            gone[shape(name)].append(va)
    for name in names:
        if name not in placed and shape(name):
            new[shape(name)].append(name)
    return {found[0]: gone[s][0] for s, found in new.items() if len(found) == 1 and len(gone.get(s, ())) == 1}


def moved_vtables(syms, functions, headers=None):
    """[(class, key function or None)] of the classes the object registers (it defines their `_Meta`) and whose
    vtable it only references. MWCC emits a class's vtable, and the inline virtuals only the vtable names (getMeta),
    in the unit that defines the class's key function: the first virtual the class declares that is neither inline
    nor pure. Declared and defined nowhere in the file (a partial file leaving it to retail), it takes the vtable
    out, and a member of another class with the same shape fits the retail copy the moved one left. The key
    function is the first such virtual the class's header under `headers` declares, when the object does not
    define it; None when the class declares none."""
    declared = {}                                # class -> the virtuals it declares, neither inline nor pure
    for path in reflectedclasses.headers(headers or CLASS_HEADERS):
        for cls, body in reflectedclasses.bodies(open(path, errors="replace").read()):
            declared[cls] = [m.group(1) for m in re.finditer(r"^    virtual [^;{}\n]*?(~?\w+)\s*\([^;{}\n]*;", body, re.M)
                             if not re.search(r"=\s*0\s*;", m.group(0))]
    out = []
    for name, (section, _value, _size) in sorted(syms.items()):
        found = demangle.demangle(name)
        if (not found or found.special != "vt" or isinstance(section, int)
                or not isinstance(syms.get("_Meta__" + name[len("__vt__"):], (None,))[0], int)):
            continue
        defined = {d.name for d in map(demangle.demangle, functions)
                   if d and d.class_name == found.class_name and d.namespaces == found.namespaces}
        first = (declared.get(found.class_base) or [None])[0]
        key = "::".join(found.namespaces + (found.class_name, first)) if first and first not in defined else None
        out.append(("::".join(found.namespaces + (found.class_name,)), key))
    return out


def reads_twice(obj, syms, functions, name, first, second):
    """Stop: `name` reads as two addresses, naming a class whose vtable moved out of the file (moved_vtables)."""
    why = "".join("; %s's vtable is not in this object although the file registers the class: MWCC emits a class's "
                  "vtable (and the inline virtuals only it names, getMeta) with the class's key function, its first "
                  "declared virtual that is neither inline nor pure, and %s" % (
                      cls, "%s is declared and not defined in this file: define it, or declare first a virtual the "
                           "file defines" % key if key else "that function is not defined in this file")
                  for cls, key in moved_vtables(syms, functions))
    sys.exit("%s: %s reads as 0x%x and 0x%x%s" % (obj, name, first, second, why))


def reach(function_at, retail, syms, headers, obj, functions, records, names, hi, twins=None, sections=()):
    """(data, duplicates, externals) of one file: what its placed members reach in retail.

    The walk starts at each member's body and its retail exception table and follows every
    relocation, as verify keeps a section live (verify.dead_data):
      a compiled function outside the file is a duplicate: an inline destructor a member calls, a
      virtual function a reached vtable names, a cleanup an exception table names. The retail
      linker kept another file's copy, at the address the retail `jal`, `lui`/`addiu` pair or data
      word holds, and that copy must fit there: the compiled one, or the profile twin
      `twins(name, address)` returns when another unit's profile built it. Its body and table are
      walked in turn, so a body a kept vtable names is never `stripped` (verify.unreferenced)
      a datum is read back from the retail relocation fields and its section walked in turn: a
      vtable, an RTTI record, a type string only an exception table names
      a call out of the file is an external, read from the retail `jal`; a call only a duplicate
      makes (`operator delete` in an inline destructor) has no member's `jal` to be read from
    A twin is read for its calls and the functions it reaches only: its data are the twin object's,
    compared under that profile. So is a vtable whose own class's virtual (its `getMeta`) is a twin: the
    retail linker kept both from the twin's unit (verify.vtable_twins), so the RTTI record an RTTI-on
    file's copy names is not in it. A function an exception table names and nothing in the file
    defines is table_externals'. A data-only file has no member: its walk starts at its kept data
    `sections`, [(retail address, section index)]; a file with members can add sections no member reaches
    (unreached_data)."""
    tables = exception_tables(syms, headers, obj, functions)
    data, duplicates, externals, seen, work = {}, {}, {}, set(), []

    def twin_vtable(name, base, raw, relocs):
        return twins is not None and any(
            target in functions and target not in function_at
            and twins(target, (retail.word(base + offset) - struct.unpack_from("<I", raw, offset)[0]) & 0xffffffff)
            for offset, target in verify.own_virtuals(name, relocs))

    def walk_section(base, index, name=None):
        raw = verify.object_section(obj, headers[index][0], index)
        relocs = verify.object_relocs(obj, target_section=index)
        mode = ("table" if headers[index][0] == ".exception"
                else "twin" if name and twin_vtable(name, base, raw, relocs) else "data")
        work.append((base, raw, relocs, mode, index))

    def walk_body(name, address, copy):
        own = copy is functions[name]
        work.append((address, copy.raw, copy.relocs, "data" if own else "twin", (name, address)))
        if own:     # a twin's record and table belong to its unit's compile, as in verify
            for table_va, index in table_fields({name: address}, tables, records):
                walk_section(table_va, index)

    for name, va in function_at.items():
        walk_body(name, va, functions[name])
    for base, index in sections:
        walk_section(base, index)
    while work:
        base, raw, relocs, mode, key = work.pop()
        if key in seen:
            continue
        seen.add(key)
        for index, (_section, offset, kind, name, _addend) in enumerate(relocs):
            if name in function_at or kind == R_LO16:
                continue
            field = retail.word(base + offset)
            own = struct.unpack_from("<I", raw, offset)[0]
            if name in functions:
                if kind == R_26:
                    address = (base & 0xf0000000) | ((field & 0x3ffffff) << 2)
                elif kind == R_32:
                    address = (field - own) & 0xffffffff
                elif kind == R_HI16:
                    address = pair_address(retail, base, raw, relocs, index, field, own)
                else:
                    sys.exit("%s: relocation type %d against function %s" % (obj, kind, name))
                if duplicates.get(name, address) != address:
                    reads_twice(obj, syms, functions, name, duplicates[name], address)
                if name not in duplicates:
                    copy = (twins(name, address) if twins else None) or functions[name]
                    if not copy.fits(retail, address):
                        sys.exit("%s: %s is reached at 0x%x, which holds other code" % (obj, name, address))
                    duplicates[name] = address
                    walk_body(name, address, copy)
                continue
            home = syms.get(name, (None,))[0]
            if (mode == "twin" and kind != R_26) or (mode == "table" and not isinstance(home, int)):
                continue
            if name in names and (kind == R_26 or names[name] < hi):
                continue
            if isinstance(home, int) and headers[home][0] in verify.LITERAL_SECTIONS:
                continue        # a literal has no row: literals() proves each reference
            if kind == R_26:
                target = (base & 0xf0000000) | ((field & 0x3ffffff) << 2)
                if externals.get(name, target) != target:
                    reads_twice(obj, syms, functions, name, externals[name], target)
                externals[name] = target
                continue
            if kind == R_HI16:
                address = pair_address(retail, base, raw, relocs, index, field, own)
            elif kind == R_GPREL16:
                address = (retail.gp + sext(field & 0xffff) - sext(own & 0xffff)) & 0xffffffff
            elif kind == R_32:
                address = (field - own) & 0xffffffff
            else:
                sys.exit("%s: relocation type %d against %s" % (obj, kind, name))
            if name in names:
                continue
            if data.get(name, address) != address:
                reads_twice(obj, syms, functions, name, data[name], address)
            data[name] = address
            if isinstance(home, int):
                walk_section(address - syms[name][1], home, name)
    return data, duplicates, externals


def datum_fits(raw, relocated, retail, address):
    """Whether retail holds this datum at `address`: the words the compiler wrote are equal, and each word it
    left to the linker names something (retail's is 0 where a unit built without RTTI gave the kept copy)."""
    held = verify.va_bytes(retail.image, address, len(raw))
    return len(held) == len(raw) and all(
        held[at:at + 4] != bytes(4) if at in relocated else held[at:at + 4] == raw[at:at + 4]
        for at in range(0, len(raw), 4))


def unreached_data(syms, data, bound, placed, fits):
    """{name: retail address} of the named data the object holds that no reference of the file reaches: a vtable,
    or a variable the file defines for others (std::__new_handler).

    MWCC emits a class's vtable with its key function, and the constructor that names it can be inlined in
    another file only (a library's registration instantiates the class). The other file's row then binds the
    name, `bound`, as the file's present row or `--at` does; the datum is this file's when `fits(section, address)` and no other unit places it,
    `placed(address)`."""
    return {name: bound[name] for name, (section, _value, size) in syms.items()
            if isinstance(section, int) and size and name not in data
            and name in bound and not placed(bound[name]) and fits(section, bound[name])}


def placed_by_others(path, lo, hi):
    """placed(address): whether a unit outside [lo, hi) defines the datum there (data/check-data.tsv)."""
    spans = set()
    if os.path.exists(path):
        for line in open(path):
            p = line.split("\t")
            if not line.startswith("#") and not lo <= int(p[3], 16) < hi:
                spans.add(int(p[0], 16))
    return spans.__contains__


def unmapped(externals, data, syms, mapped, obj):
    """(externals, data) less the references the compiler-name map binds: every external, and each datum the
    object does not define (a defined datum keeps its row, which places it). The map and the retail reference
    must agree on the address."""
    def keep(name, address, defined):
        if name not in mapped or defined:
            return True
        if mapped[name][0] != address:
            sys.exit("%s: %s reads as 0x%x, and the compiler-name map binds it at 0x%x"
                     % (obj, name, address, mapped[name][0]))
        return False
    return ({name: address for name, address in externals.items() if keep(name, address, False)},
            {name: address for name, address in data.items()
             if keep(name, address, isinstance(syms.get(name, (None,))[0], int))})


def unit_row(units_path, va):
    """(lo, hi, unit name, @compiler id, flags, exception mode) of the whole-file units.tsv row holding `va`."""
    with open(units_path) as fh:
        rows = [line.rstrip("\n").split("\t") for line in fh]
    for fields in rows:
        if not fields[0].startswith("0x") or len(fields) < 7:
            continue
        lo, hi = int(fields[0], 16), int(fields[1], 16)
        if lo <= va < hi:
            if fields[6].split(";")[0] != "whole file":
                sys.exit("0x%x is in %s, which is not a whole-file unit" % (va, fields[2]))
            return lo, hi, fields[2], fields[3], fields[4], fields[5]
    sys.exit("no units.tsv row holds 0x%x" % va)


def unit_source(name, src=os.path.join(ROOT, "src")):
    """The one .c/.cpp file under `src` whose stem the unit name `<library>_<stem>` ends with."""
    found = [path for ext in (".c", ".cpp") for path in glob.glob(os.path.join(src, "**", "*" + ext), recursive=True)
             if name.endswith("_" + os.path.splitext(os.path.basename(path))[0])]
    longest = max((len(os.path.basename(p)) for p in found), default=0)
    found = [p for p in found if len(os.path.basename(p)) == longest]
    if len(found) != 1:
        sys.exit("unit %s: %s; name its file with --source" % (name, "files " + ", ".join(sorted(found))
                                                                if found else "no source file"))
    return found[0]


def named_source(previous):
    """The file the previous rows of a range name in `source`, or None."""
    return next((os.path.join(ROOT, "src", row["source"]) for row in previous.values() if row.get("source")), None)


def data_rows(data):
    """A row's `data` and `anon` from reach's {name: address}: a named datum keeps its name, an
    anonymous one is listed by its retail address alone, as verify.bind_anonymous binds it."""
    anon = collections.defaultdict(list)
    for name, address in data.items():
        if unitobjects.is_anonymous(name):
            anon[address].append(name)
    shared = {address: names for address, names in anon.items() if len(names) > 1}
    if shared:
        address, names = sorted(shared.items())[0]
        sys.exit("anonymous data %s are all read at 0x%x" % (" and ".join(sorted(names)), address))
    return ({name: "0x%08x" % address for name, address in sorted(data.items())
             if not unitobjects.is_anonymous(name)},
            ["0x%08x" % address for address in sorted(anon)])


def pair_address(retail, base, raw, relocs, index, field, own):
    """The address the `lui` of relocation `index` and its low half name in retail, less the
    compiled addend."""
    name = relocs[index][3]
    low = next(r for r in relocs[index + 1:] if r[2] == R_LO16 and r[3] == name)
    retail_low = retail.word(base + low[1])
    own_low = struct.unpack_from("<I", raw, low[1])[0]
    return (((field & 0xffff) << 16) + sext(retail_low & 0xffff)
            - ((own & 0xffff) << 16) - sext(own_low & 0xffff)) & 0xffffffff


def literals(function_at, duplicates, retail, syms, headers, obj, functions, data, deferred=()):
    """Prove the float and double literals the kept bodies read, as verify folds them
    (verify.fold_literals): each reference reads the pool entry its retail instruction names, and
    that entry must hold exactly the literal's bytes. The retail linker gave each reference its own
    pool lookup, so one literal can be read at several entries, and a literal has no `data` row.
    The stripped bodies and the data only they reach are dropped with them, as in verify; a
    duplicate built under another profile (`deferred`) is no body here, as in verify."""
    kept = {name: va for name, va in list(function_at.items()) + list(duplicates.items())
            if name not in deferred}
    live = {functions[name].section for name in list(function_at) + list(duplicates)}
    stripped = {f.section for name, f in functions.items() if name not in function_at and name not in duplicates}
    declared = {syms[name][0] for name in data if isinstance(syms.get(name, (None,))[0], int)}
    dead = stripped | verify.dead_data(obj, headers, syms, live, declared)
    with tempfile.TemporaryDirectory(prefix="dw4-whole-file-literals-") as tmp:
        copy = os.path.join(tmp, os.path.basename(obj))
        shutil.copyfile(obj, copy)
        _folded, errors = verify.fold_literals(copy, kept, retail.image, retail.gp, dead)
    if errors:
        sys.exit("%s: %s" % (obj, errors[0]))


def exception_tables(syms, headers, obj, functions):
    """{name: `.exception` section} of the compiled functions that have a table."""
    compiled = {name: (None, f.section, len(f.raw)) for name, f in functions.items()}
    return {name: table for name, (_index, table)
            in verify.group_exception_sections(obj, headers, syms, compiled).items() if table is not None}


def table_fields(placed, tables, records):
    """[(retail table va, `.exception` section)] of the placed bodies whose retail record has a table."""
    return [(records[va][1], tables[name]) for name, va in placed.items()
            if name in tables and va in records and records[va][1]]


def table_externals(placed, retail, syms, headers, obj, functions, records, names, data, externals, starts):
    """`externals` with the functions out of the file that an exception table of a member or
    duplicate names and nothing in the file defines: a cleanup destructor that is declared only and
    that no member calls (`__dt__10igNodeViewFv` in a GetVTable whose base subobject is torn down on
    unwind). The address is the retail table word less the compiled addend, as verify resolves the
    table word, and it must start a retail function in `starts`; verify then compares the table bytes."""
    out = dict(externals)
    for base, section in table_fields(placed, exception_tables(syms, headers, obj, functions), records):
        raw = verify.object_section(obj, headers[section][0], section)
        for _section, offset, kind, name, _addend in verify.object_relocs(obj, target_section=section):
            if (name in functions or name in names or name in data
                    or isinstance(syms.get(name, (None,))[0], int)):
                continue
            if kind != R_32:
                sys.exit("%s: exception table relocation type %d against %s" % (obj, kind, name))
            address = (retail.word(base + offset) - struct.unpack_from("<I", raw, offset)[0]) & 0xffffffff
            if address not in starts:
                sys.exit("%s: exception table names %s at 0x%x, which starts no retail function"
                         % (obj, name, address))
            if out.get(name, address) != address:
                reads_twice(obj, syms, functions, name, out[name], address)
            out[name] = address
    return out


def unrecovered(missing, defined):
    """The names of the retail functions a partial file has no source for, or None when the file
    defines one of them: a definition that reproduces no retail copy is a wrong compile, not a
    function still to be written."""
    names = [m[0] if isinstance(m, tuple) else m for m in missing]
    if any(name in defined for name in names):
        return None
    return names


def object_functions(obj):
    """{name: (bytes, relocated word offsets)} of each sized function of an object's executable sections:
    a compile's own (one section per function) or a reference library object's (one `.text` for all)."""
    syms, _ = verify.object_syms(obj)
    headers = verify.elf_section_headers(obj)
    out = {}
    for name, (section, value, size) in syms.items():
        if not (isinstance(section, int) and 0 < section < len(headers) and headers[section][1][2] & 4 and size):
            continue
        raw = verify.object_section(obj, headers[section][0], section)[value:value + size]
        relocated = {(offset - value) & ~3 for _s, offset, _k, _n, _a in verify.object_relocs(obj, target_section=section)
                     if value <= offset < value + size}
        out[name] = (raw, relocated)
    return out


def retail_copies(raw, relocated, retail, lo, hi):
    """The word-aligned addresses in [lo, hi) whose words are `raw`'s, the words at the `relocated`
    offsets masked: where retail keeps a copy of a function."""
    pattern = b"".join(b"...." if at in relocated else re.escape(raw[at:at + 4]) for at in range(0, len(raw), 4))
    code = verify.va_bytes(retail.image, lo, hi - lo)
    return [lo + m.start() for m in re.finditer(b"(?=" + pattern + b")", code, re.DOTALL) if m.start() % 4 == 0]


def data_only_row(source, obj, syms, headers, functions, retail, addresses, dropped, code, records, known, hi,
                  src_root=os.path.join(ROOT, "src"), functionless=False):
    """(key, row, units.tsv span) of a file the retail linker kept data of and no function, or None when
    no datum it defines has a known retail address (the linker dropped the whole file).

    `addresses` gives the retail address of the names other files' rows read from retail, and each
    data section holding one is placed there; a section none of them reaches went with the code.
    `dropped`, [(name, object_functions entry)], holds the file's functions, the compiled ones and those
    of its library object (`--reference`), or nothing for a file `functionless` in the original: none may have a copy anywhere in the retail `code` range,
    relocated words masked, and the kept data may name none. The rows are keyed by the first kept
    datum, which must start its section, and the units.tsv span is that section."""
    placed = {}
    for name, (section, value, _size) in sorted(syms.items()):
        if (name in addresses and isinstance(section, int) and 0 < section < len(headers)
                and headers[section][1][2] & 2 and not headers[section][1][2] & 4):
            if placed.setdefault(section, addresses[name] - value) != addresses[name] - value:
                sys.exit("%s: %s reads as 0x%x, against its section's other data" % (source, name, addresses[name]))
    if not placed:
        return None
    if functionless and dropped:
        sys.exit("%s: --no-functions, and it defines %s" % (source, ", ".join(sorted(name for name, _f in dropped))))
    if not dropped and not functionless:
        sys.exit("%s: a data-only file names the functions the retail linker dropped: give its library object "
                 "with --reference, or --no-functions when the original file has none" % source)
    for name, (raw, relocated) in dropped:
        found = retail_copies(raw, relocated, retail, *code)
        if found:
            sys.exit("%s: %s has a retail copy at 0x%x: a file the linker kept a function of is not data-only"
                     % (source, name, found[0]))
    data, duplicates, _externals = reach({}, retail, syms, headers, obj, functions, records, known, hi,
                                         sections=sorted((address, section) for section, address in placed.items()))
    if duplicates:
        sys.exit("%s: its kept data names %s: the retail linker keeps a function kept data names"
                 % (source, ", ".join(sorted(duplicates))))
    for section, address in placed.items():
        start = sorted(n for n, (s, v, _z) in syms.items()
                       if s == section and v == 0 and not n.startswith(".") and not unitobjects.is_anonymous(n))
        if not start:
            sys.exit("%s: no name starts the data section at 0x%x to key its row" % (source, address))
        # an ee-gcc section symbol (`@data`) names a whole section; an MWCC datum is its own section
        data[next((n for n in start if n.startswith("@")), start[0])] = address
    named, anon = data_rows(data)
    key = min(placed.values())
    first = next(section for section, address in placed.items() if address == key)
    row = {"whole_file": True, "data": named}
    if anon:
        row["anon"] = anon
    row["stripped"] = sorted({name for name, _function in dropped})
    row["source"] = os.path.relpath(os.path.abspath(source), src_root)
    if row["source"].startswith(".."):
        sys.exit("%s: a data-only unit's source is a file under %s" % (source, src_root))
    return "0x%08x" % key, row, (key, key + headers[first][1][5])


def units_rows(path, lo, hi, rows):
    """units.tsv with `rows` in place of everything inside [lo, hi); a row across `lo` is cut. Rows past
    every unit (a data-only unit's span lies in the data) go at the end."""
    out, placed = [], False
    for line in open(path):
        fields = line.split("\t")
        if fields[0].startswith("0x") and len(fields) > 3:
            start, end = int(fields[0], 16), int(fields[1], 16)
            if not placed and start >= lo:
                out += rows
                placed = True
            if lo <= start < hi and end <= hi:
                continue
            if start < lo < end:
                tail = list(fields)
                fields[1] = "0x%08x" % lo
                line = "\t".join(fields)
                if end > hi:
                    tail[0] = "0x%08x" % hi
                    out += [line] + rows
                    placed = True
                    line = "\t".join(tail)
            elif lo <= start < hi:
                fields[0] = "0x%08x" % hi
                line = "\t".join(fields)
        out.append(line)
    if not placed:
        out += rows
    open(path, "w").writelines(out)


def merge_rows(overlay, lo, hi, rows):
    """unit-objects.json `overlay` with `rows` in place of the rows they supersede inside [lo, hi):
    each whole-file row, and each row that places a function the new rows place (a function's own
    row before it joined its file). A row of a function the file does not define, such as a held-out
    function a partial file leaves to its own source, stays."""
    placed = {int(key, 16) for key in rows} | {int(va, 16) for row in rows.values()
                                               for va in row.get("emitted", {}).values()}
    for key in [k for k in overlay if lo <= int(k, 16) < hi]:
        row = overlay[key]
        if row.get("whole_file") or placed & ({int(key, 16)} | {int(va, 16) for va in row.get("emitted", {}).values()}):
            del overlay[key]
    overlay.update(rows)
    return overlay


def shared_bodies(overlay, by_va):
    """[(address, [(row key, name)])] of the functions `overlay` gives more than one body, as unitobjects.load
    refuses them: an address one row names twice among its key, `emitted` and `duplicates`, or one two rows place
    (key or `emitted`). A row's key is named by its `symbol`, else its symbols.txt name, else the key."""
    placed, out = collections.defaultdict(list), []
    for key, row in overlay.items():
        owner = int(key, 16)
        own = [(int(va, 16), name) for name, va in (row.get("emitted") or {}).items()]
        if not (row.get("whole_file") and owner in {int(va, 0) for va in (row.get("data") or {}).values()}):
            own.insert(0, (owner, row.get("symbol") or by_va.get(owner, (key,))[0]))    # not a data-only row's datum
        bodies = collections.defaultdict(list)
        for va, name in own + [(int(va, 16), name) for name, va in (row.get("duplicates") or {}).items()]:
            bodies[va].append((key, name))
        out += [(va, names) for va, names in bodies.items() if len(names) > 1]
        for va, name in own:
            placed[va].append((key, name))
    out += [(va, rows) for va, rows in placed.items() if len({key for key, _name in rows}) > 1]
    return sorted(out)


def leftover(names):
    """The names of `names` that are no member function, when one of them is: the C definitions a conversion left
    beside the member that replaced them (`igInfoList_GetElementMeta` beside `getElementMeta__...CFv`)."""
    def member(name):
        found = demangle.demangle(name)
        return bool(found and found.class_name and not found.data)
    if not any(member(name) for name in names):
        return []
    return [name for name in names if not member(name) and not name.startswith("0x")]


def shared_report(overlay, symbols):
    """What makes `overlay` place a function twice, for write_overlay's refusal: each address with its rows or
    bodies, and the definition each leaves over."""
    _by_name, by_va = verify.load_symbols(symbols)
    out = []
    for va, bodies in shared_bodies(overlay, by_va):
        keys = list(dict.fromkeys(key for key, _name in bodies))
        names = [name for _key, name in bodies]
        line = ("0x%08x is placed by the rows %s (%s)" % (va, ", ".join(keys), ", ".join(names)) if len(keys) > 1
                else "0x%08x has %d bodies in the row %s: %s" % (va, len(names), keys[0], ", ".join(names)))
        stale = leftover(names)
        if stale:
            member = next(name for name in names if name not in stale and not name.startswith("0x"))
            line += (": %s is likely a definition left over from the conversion to the member %s; delete it from "
                     "the source" % (" and ".join(stale), member))
        out.append(line)
    return out


def write_overlay(path, overlay, symbols):
    """Write unit-objects.json `overlay` to `path`, in address order (a data-only row after the code), once it
    loads (unitobjects.load) and the compiler-name map builds from it; otherwise exit with why, `path` as it was."""
    fd, tmp = tempfile.mkstemp(suffix=".json", dir=os.path.dirname(os.path.abspath(path)))
    try:
        with os.fdopen(fd, "w") as fh:
            json.dump(dict(sorted(overlay.items(), key=lambda row: int(row[0], 16))), fh, indent=2)
            fh.write("\n")
        try:
            unitobjects.load(tmp)
            compiler_names.generate(symbols, tmp)
        except ValueError as e:
            shared = "".join("; " + line for line in shared_report(overlay, symbols))
            sys.exit("%s left as it was: the rows would not load: %s%s" % (path, e, shared))
        finally:
            unitobjects.load.cache_clear()
        shutil.copymode(path, tmp)
        os.replace(tmp, path)
    finally:
        if os.path.exists(tmp):
            os.unlink(tmp)


def overlay_addresses(path, skip=()):
    """{name: retail address} of the data the rows of unit-objects.json name, where every row naming it
    agrees; a section symbol (`@data`) is each object's own and is left out, and so are the rows `skip` keys."""
    seen = collections.defaultdict(set)
    with open(path) as fh:
        rows = json.load(fh)
    for key, row in rows.items():
        if key in skip:
            continue
        for name, address in row.get("data", {}).items():
            if not name.startswith("@"):
                seen[name].add(int(address, 0))
    return {name: addresses.pop() for name, addresses in seen.items() if len(addresses) == 1}


def previous_rows(path, lo, hi):
    """{key: row} of the whole-file rows of unit-objects.json inside [lo, hi): what the range's last run wrote."""
    if not os.path.exists(path):
        return {}
    with open(path) as fh:
        return {key: row for key, row in json.load(fh).items() if row.get("whole_file") and lo <= int(key, 16) < hi}


def lent_places(path, lo, hi):
    """The places in [lo, hi) that rows of units outside the range fill: inline copies retail kept from a file of
    the range, which another unit's object writes."""
    if not os.path.exists(path):
        return set()
    with open(path) as fh:
        return {int(va, 16) for key, row in json.load(fh).items() if row.get("whole_file") and not lo <= int(key, 16) < hi
                for va in (row.get("emitted") or {}).values() if isinstance(va, str) and lo <= int(va, 16) < hi}


def previous_places(previous):
    """{name: va} of the functions the previous rows place: each row's `symbol` at its key and its `emitted`
    names (a static initializer's too, outside the range)."""
    out = {}
    for key, row in previous.items():
        if row.get("symbol"):
            out.setdefault(row["symbol"], int(key, 16))
        for name, va in (row.get("emitted") or {}).items():
            if isinstance(va, str):
                out.setdefault(name, int(va, 16))
    return out


def settled_partial(missing, previous):
    """Whether the retail functions at `missing` (addresses no compiled function reproduces) were left to link
    from retail by the previous rows: there are previous rows and none of them placed any of those addresses
    (the range's last run was `--partial` for exactly these). A function a previous row placed and the compile
    no longer reproduces is a wrong compile, never settled this way."""
    if not missing or not previous:
        return False
    covered = {int(key, 16) for key in previous} | set(previous_places(previous).values())
    return not any(va in covered for va in missing)


def stable_row(row, old, owner, syms, resolves, elsewhere=None):
    """`row` as the range's previous row `old` spelled what still holds, so that a regenerated row differs from
    it only where the compile changed (a unit whose code changed only at call sites keeps its row):

      data, externals  an entry `old` had stays, in `old`'s order, while its name still binds at its address:
                       the object has the name (at a new address the entry takes it), or it binds there without
                       this row (`resolves(name)`: symbols.txt, data-names.tsv, the compiler-name map, the address
                       an address-bearing name spells; `elsewhere`, {name: address} another unit's row binds); an
                       entry `old` had not, for a name the object does not define and `resolves(name)` binds at
                       the same address without a row, stays out as before; the other new entries follow `old`'s
                       in name order; an entry for a function the row now emits (a call target, or a function a
                       vtable the file keeps names, that the file came to define) is dropped
      anon             `old`'s addresses stay (an address binds itself); new ones join them, the list in ascending
                       order as unitobjects.load requires
      symbol           the `symbol` `old` wrote for the owner (`owner`, its compiled name) stays
    the fields in `old`'s order, a field `old` had empty kept, and a field with `old`'s content in `old`'s order (a
    list it did not sort). Without `old`, `row` as it is."""
    if old is None:
        return row
    elsewhere = elsewhere or {}
    out = dict(row)
    for field in ("data", "externals"):
        new, before = dict(row.get(field) or {}), old.get(field) or {}
        kept = {}
        for name, va in before.items():
            if name in (row.get("emitted") or {}):
                continue
            if name in new:
                kept[name] = new[name]
            elif name in syms or int(va, 16) in (resolves(name), elsewhere.get(name)):
                kept[name] = va
        for name, va in sorted(new.items()):
            defined = isinstance(syms.get(name, (None,))[0], int)
            if name not in kept and (defined or resolves(name) != int(va, 16)):
                kept[name] = va
        if kept or field in old:
            out[field] = kept
        else:
            out.pop(field, None)
    if old.get("anon") is not None:
        anon = list(old["anon"])
        anon += [va for va in row.get("anon") or () if va not in anon]
        out["anon"] = sorted(anon, key=lambda va: int(va, 16))
    if "symbol" not in out and old.get("symbol") == owner:
        out["symbol"] = owner
    for field, value in out.items():
        before = old.get(field)
        if isinstance(value, list) and isinstance(before, list) and sorted(value) == sorted(before):
            out[field] = before
        elif isinstance(value, dict) and value == before:
            out[field] = before
    order = list(old) + [f for f in out if f not in old]
    return {f: out[f] for f in order if f in out}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--src", help="the folder holding the stock files")
    ap.add_argument("--ext", default=".c")
    ap.add_argument("--files", nargs="+", help="file stems")
    ap.add_argument("--range", nargs=2, metavar=("LO", "HI"), type=lambda v: int(v, 0))
    ap.add_argument("--compiler", help="an @compiler id of units.tsv")
    ap.add_argument("--flags", help="the unit's complete flag string")
    ap.add_argument("--exceptions", default="off")
    ap.add_argument("--unit", help="unit name prefix, `<unit>_<file>`")
    ap.add_argument("--unit-va", type=lambda v: int(v, 0),
                    help="measure the whole-file units.tsv unit holding this address, from its row")
    ap.add_argument("--source", help="with --unit-va: the unit's file, when its name does not find it")
    ap.add_argument("--macro-names", action="store_true",
                    help="the file writes its functions' names through macros, or holds one routine per macro defined: "
                         "the row names it in `source` (kept when the present row has one)")
    ap.add_argument("--at", action="append", default=[], metavar="NAME=VA")
    ap.add_argument("--drop", action="append", default=[], metavar="NAME",
                    help="a function that fits a retail start another owns: a duplicate when reached, else stripped")
    ap.add_argument("--config", default=os.path.join(ROOT, project.tables_dir()))
    ap.add_argument("--elf", default=os.path.join(ROOT, project.ELF))
    ap.add_argument("--wibo", default=os.path.join(ROOT, "local", "wibo"))
    ap.add_argument("--cxx", action="store_true", help="the object's names are mangled: keep symbols.txt plain")
    ap.add_argument("--partial", action="store_true",
                    help="the file is still being recovered: retail functions it lacks link from retail")
    ap.add_argument("--reference", action="append", default=[], metavar="STEM=OBJECT",
                    help="a file's library object (an SDK archive member): its functions are the ones a data-only "
                         "file lost, each searched for in retail")
    ap.add_argument("--no-functions", action="append", default=[], metavar="STEM",
                    help="a data-only file whose original defines no function (newlib's ctype_.c): its row's "
                         "stripped is empty")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--names", help="write the name rows for tools/apply_names.py here")
    ap.add_argument("--lock", metavar="FILE", default=None,
                    help="hold the build lock FILE shared around each compile (default $DW4_BUILD_LOCK outside "
                         "make; '' for none; tools/buildlock.py)")
    a = ap.parse_args(argv)
    hold = buildlock.holder(buildlock.path(a.lock))

    units_path = os.path.join(a.config, "units.tsv")
    if a.unit_va is not None:
        if any(v is not None for v in (a.src, a.files, a.range, a.compiler, a.flags, a.unit)):
            ap.error("--unit-va takes the source, range and profile from units.tsv")
        lo, hi, unit_name, a.compiler, a.flags, a.exceptions = unit_row(units_path, a.unit_va)
        source = (os.path.abspath(a.source) if a.source else
                  named_source(previous_rows(os.path.join(a.config, "unit-objects.json"), lo, hi)) or unit_source(unit_name))
        a.src, (stem, a.ext) = os.path.dirname(source), os.path.splitext(os.path.basename(source))
        a.files, a.range = [stem], (lo, hi)
    elif a.source or any(v is None for v in (a.src, a.files, a.range, a.compiler, a.flags, a.unit)):
        ap.error("give --unit-va, or all of --src, --files, --range, --compiler, --flags and --unit")
    lo, hi = a.range
    compilers = {p[1]: p[2] for p in (l.rstrip("\n").split("\t") for l in open(units_path))
                 if p[0] == "@compiler"}
    compiler = os.path.join(ROOT, compilers[a.compiler])
    profile = unitprofiles.Profile(compiler, a.flags, a.exceptions)
    by_name, by_va = verify.load_symbols(os.path.join(a.config, "symbols.txt"))
    mapped = {}
    if a.cxx:
        # the map as the other rows bind it: a name only the rows this run replaces bind (a call into the file's
        # own range through a view's member name) stays an external of the new row
        others = [g for g in unitobjects.load(os.path.join(a.config, "unit-objects.json"))
                  if not (g.whole_file and lo <= g.owner < hi)]
        mapped = {name: (va, retail) for name, va, retail in compiler_names.build(
            others, by_va, verify.data_symbols(os.path.join(a.config, "symbols.txt")))}
    retail = Retail(a.elf)
    records = exceptions.load(exceptions.config_path(os.path.join(a.config, "symbols.txt")))
    lent = lent_places(os.path.join(a.config, "unit-objects.json"), lo, hi)
    starts = sorted(va for va in by_va if lo <= va < hi and va not in lent)
    forced = {n: int(v, 0) for n, v in (item.split("=") for item in a.at)}
    placed = {n: by_name[n][0] for n in by_name if lo <= by_name[n][0] < hi and by_name[n][0] not in lent}
    # the range's present rows: what they settled is settled again (an ambiguous start, the static initializer's
    # table entry, the retail functions a partial file links from retail, the data names they spelled)
    previous = previous_rows(os.path.join(a.config, "unit-objects.json"), lo, hi)
    settled = previous_places(previous)
    was_stripped = []
    if a.cxx:
        # a compiler name they bind keeps its address,
        # since members of one shape (empty virtual functions) fit several starts, and a function they strip is
        # dropped, since byte-identical inline copies (one shape of destructor) fit the start one of them owns;
        # one that alone fits a start nothing else takes is placed there (locate's `stripped`); an inline copy they
        # place outside the range stays this unit's
        for name, va in settled.items():
            if va not in lent:
                placed.setdefault(name, va)
        for row in previous.values():
            was_stripped.extend(name for name in row.get("stripped") or () if name not in forced
                                and name not in a.drop)
        a.drop.extend(was_stripped)
    placed.update(forced)
    symbols_path = os.path.join(a.config, "symbols.txt")

    def resolves(name):
        """The address a name binds at with no row of this unit's: a symbols.txt function, a compiler name another
        unit's row binds, a data-names.tsv datum, the address an address-bearing name spells (`DAT_0056df30`), as
        verify.sym_address resolves it."""
        for table in (by_name, mapped):
            if name in table:
                return table[name][0]
        return verify.spelled_address(name, symbols_path)

    references = dict(item.split("=", 1) for item in a.reference)
    # the retail address of each datum other files name, for a file the linker kept the data of only
    addresses = overlay_addresses(os.path.join(a.config, "unit-objects.json"))
    # the data the other units' rows bind: a name the present row spelled still binds while one of them does
    elsewhere = overlay_addresses(os.path.join(a.config, "unit-objects.json"), skip=set(previous))
    # the addresses known for a datum nothing refers to: another row's, the present row's, `--at`
    unreferenced = {**elsewhere, **{name: int(va, 16) for row in previous.values()
                                    for name, va in (row.get("data") or {}).items()}, **forced}
    rows, spans, data_spans, names, owned = {}, [], [], {}, {}
    with tempfile.TemporaryDirectory(prefix="dw4-whole-file-rows-") as tmp:
        compiled = []
        for stem in a.files:
            obj = os.path.join(tmp, stem + ".o")
            source = os.path.join(a.src, stem + a.ext)
            compile_file(a.wibo, compiler, unitprofiles.command_flags(profile), source, obj, hold)
            syms, headers, functions = text_functions(obj)
            twins = Twins(profile, source, tmp, a.config, a.wibo, hold)

            def referenced(found, obj=obj, syms=syms, headers=headers, functions=functions, twins=twins):
                """{name: va} the retail references of the members `found` place give the functions not placed."""
                known = {n: v for n, (v, _s) in by_name.items()}
                if not a.cxx:
                    known.update({name: va for va, name in owned.items()})
                return reach(found, retail, syms, headers, obj, functions, records, known, hi, twins)[1]

            at = locate(functions, retail, [v for v in starts if v not in owned], placed, a.drop,
                        retyped(functions, settled, placed, lo, hi) if a.cxx else None, referenced, was_stripped)
            owned.update({va: name for name, va in at.items()})
            # the static initializer is a member at its retail address, after all `.text`
            initializer = static_initializer(obj, syms, headers, retail, forced, settled)
            if initializer and not at:
                sys.exit("%s: only its static initializer has a retail copy" % source)
            if initializer:
                functions[initializer[0]] = initializer[1]
                at[initializer[0]] = initializer[2]
            compiled.append((stem, obj, syms, headers, functions, at, twins, initializer and initializer[0]))
        missing = [by_va[v] for v in starts if v not in owned]
        if not a.partial and settled_partial([v for v in starts if v not in owned], previous):
            a.partial = True        # the previous rows left exactly these to link from retail
        lacking = unrecovered(missing, {n for c in compiled for n in c[4]}) if a.partial else None
        if lacking:
            print("partial: %d retail functions without source link from retail: %s"
                  % (len(lacking), ", ".join(lacking)), file=sys.stderr)
            missing = []
        if missing:
            sys.exit("no compiled function reproduces %s: fix the compile, the range or the extents"
                     % ", ".join(str(m) for m in missing))
        known = dict(((n, v) for n, (v, _s) in by_name.items()))
        if not a.cxx:
            known.update({name: va for va, name in owned.items()})
        data_only = []
        for stem, obj, syms, headers, functions, at, twins, initializer in compiled:
            if not at:
                data_only.append((stem, obj, syms, headers, functions))
                continue
            data, duplicates, externals = reach(at, retail, syms, headers, obj, functions, records, known, hi,
                                                twins)
            def fits(section, address, obj=obj, headers=headers):
                header = headers[section][1]
                if header[1] == 8:      # NOBITS: zeroed data has its place behind the file image alone
                    return address >= datamap.FILE_HI
                return not header[2] & 4 and datum_fits(
                    verify.object_section(obj, headers[section][0], section),
                    {r[1] for r in verify.object_relocs(obj, target_section=section)}, retail, address)
            vtables = unreached_data(syms, data, unreferenced, placed_by_others(CHECK_DATA, lo, hi), fits)
            if vtables:
                data, duplicates, externals = reach(
                    at, retail, syms, headers, obj, functions, records, known, hi, twins,
                    sorted((address - syms[name][1], syms[name][0]) for name, address in vtables.items()))
                data.update(vtables)
            twinned = {name for name, va in duplicates.items() if twins(name, va)}
            literals(at, duplicates, retail, syms, headers, obj, functions, data, twinned)
            externals = table_externals({**at, **{n: v for n, v in duplicates.items() if n not in twinned}},
                                        retail, syms, headers, obj, functions, records, known, data,
                                        externals, by_va)
            members = sorted(((va, name) for name, va in at.items()), key=lambda m: (not lo <= m[0] < hi, m))
            externals, kept = unmapped(externals, data, syms, mapped, obj)
            named, anon = data_rows(kept)
            row = {"whole_file": True,
                   "emitted": {name: "0x%08x" % va for va, name in members[1:]},
                   "data": named}
            if anon:
                row["anon"] = anon
            if duplicates:
                row["duplicates"] = {k: "0x%08x" % v for k, v in sorted(duplicates.items())}
            stripped = sorted(n for n in functions if n not in at and n not in duplicates)
            if stripped:
                row["stripped"] = stripped
            if externals:
                row["externals"] = {k: "0x%08x" % v for k, v in sorted(externals.items())}
            if by_va.get(members[0][0], (members[0][1],))[0] != members[0][1]:
                # a mangled owner, or a `static` several files define that symbols.txt names apart
                row["symbol"] = members[0][1]
            if a.macro_names or named_source(previous):
                row["source"] = os.path.relpath(os.path.abspath(os.path.join(a.src, stem + a.ext)),
                                                os.path.join(ROOT, "src"))
            key = "0x%08x" % members[0][0]
            row = stable_row(row, previous.get(key), members[0][1], syms, resolves, elsewhere)
            rows[key] = row
            # the file's code ends with its last `.text` member; its `.init` sits after all `.text`
            last = max((va, name) for va, name in members if name != initializer and lo <= va < hi)
            spans.append((members[0][0], last[0] + len(functions[last[1]].raw), stem))
            names.update({name: va for va, name in members if name != initializer})
            print("%-10s members %3d duplicates %3d stripped %3d data %3d externals %3d"
                  % (stem, len(members), len(duplicates), len(stripped), len(data), len(externals)),
                  file=sys.stderr)
            addresses.update({name: va for name, va in data.items()
                              if not name.startswith("@") and not unitobjects.is_anonymous(name)})
        code = (min(by_va), max(va + size for va, (_name, size) in by_va.items()))
        for stem, obj, syms, headers, functions in data_only:
            source = os.path.join(a.src, stem + a.ext)
            dropped = list(object_functions(obj).items())
            if stem in references:
                dropped += list(object_functions(references[stem]).items())
            found = data_only_row(source, obj, syms, headers, functions, retail, {**addresses, **forced}, dropped,
                                  code, records, known, hi, functionless=stem in a.no_functions)
            if found is None:
                print("%-10s no retail function: the linker dropped the file" % stem, file=sys.stderr)
                continue
            key, row, (start, end) = found
            rows[key] = row
            data_spans.append((start, end, stem))
            print("%-10s data-only: data %3d stripped %3d" % (stem, len(row["data"]) + len(row.get("anon", [])),
                                                              len(row["stripped"])), file=sys.stderr)

    if a.partial and len(spans) == 1:
        # one file still being recovered owns its whole range, the edges it has no source for too
        spans = [(lo, hi, spans[0][2])]
    print(json.dumps(rows, indent=1))
    if a.names:
        with open(a.names, "w") as fh:
            for name, va in sorted(names.items(), key=lambda kv: kv[1]):
                fh.write("0x%08x\t%s\n" % (va, name.split("__F")[0] if a.cxx else name))
    if a.write:
        path = os.path.join(a.config, "unit-objects.json")
        # the rows are written only once they load and bind: a failed run leaves the file as it was
        write_overlay(path, merge_rows(json.load(open(path)), lo, hi, rows), symbols_path)
        if a.unit_va is None:
            line = "0x%08x\t0x%08x\t%s_%s\t%s\t%s\t%s\twhole file\n"
            units_rows(units_path, lo, hi, [line % (start, end, a.unit, stem, a.compiler, a.flags, a.exceptions)
                                            for start, end, stem in sorted(spans)])
            for start, end, stem in data_spans:
                units_rows(units_path, start, end,
                           [line % (start, end, a.unit, stem, a.compiler, a.flags, a.exceptions)])
        # the rows bind compiler names: the map other units resolve them through follows them
        names_path, count = compiler_names.write(symbols_path, path)
        print("compiler names: %d -> %s" % (count, names_path), file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
