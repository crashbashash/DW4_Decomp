#!/usr/bin/env python3
"""datamap.py — how much of the binary's *data* is matched from source, and what the rest is.

Decomp projects are read on two numbers, code and data. The data number is the bytes the
source defines and `make check` proved equal to retail (`source` below), the counterpart of
matched code; it moves only when a unit defines its data instead of referring to retail's
address. The other kinds classify the rest from the recovered metadata, which says what a
region is without making it decompiled.

What counts as data here: the image is **one merged section** (`0x100000..0x554b00`,
with a zero-initialised tail to `0x58d280`), so there are no sections to divide —
`tools/layout.py` already tiles the whole section into `code` (function) units and the
data regions between them, and that tiling is the definition used. `datamap` then
classifies each data byte, the first kind that claims it winning:

| kind | source | size |
| --- | --- | --- |
| `code` | `config/SLUS-20836/layout.txt` (`code` units — the functions) | the `symbols.txt` extents |
| `source` | `data/check-data.tsv` (data a fully matched unit defines or its compile emits, exception metadata and static-initializer entries included, and `make check` compared with retail, compiled into the section kind retail's region holds) and the `jtbl` units of fully matched owners | the compared sections |
| `align` | the zeros between two `source` neighbours, or fully matched functions, that the retail linker's placement rule gives (`alignment_spans`), and the word its script wrote (`LINKER_WORDS`) | from one's end to the other's start |
| `jtbl` | `config/SLUS-20836/layout.txt` (`jtbl` units of the other owners) | from `config/SLUS-20836/jumptables.txt` |
| `exc` | `config/SLUS-20836/exceptions.txt` and the static-initializer table: the metadata no fully matched unit reproduces | 12-byte index records, the recorded table sizes |
| `literal` | the compiler's float and double pool: the entries no fully matched unit reads | `0x554880`–`0x554974` |
| `vtable` | `data/vtables.json` (RTTI), `data/vtables-getvtable.json` (each class's `GetVTable`) and the `vtable` rows of `data/data-layout.tsv` (the vtable section, pure virtual functions' zero slots included) | `8 + 4 × len(vfuncs)`, the header and the run of function starts; the rows to the next vtable |
| `str` | `data/strings.json` and the `str` rows of `data/data-layout.tsv` (short strings a table names) | `length + 1`, for the strings that are actually in the image |
| `handle` | `data/reflection.json` | 4 bytes per class handle (they live in the `.bss` tail) |
| `table` | `table` rows of `data/data-layout.tsv` | a run of pointers to known starts, null members included, or of records each led by one |
| `region` | the `data` rows of `config/SLUS-20836/regions.tsv` that say what they hold (VU1 microcode, Sony library descriptors, kernel patch arrays) | the row |
| `pad` | alignment after a datum of known size (functions included) | zero bytes before the next aligned start (8; 4 in `.sdata`, `.sbss` and GCC-owned data), fewer than 16, or up to the alignment of a function start (at most 256) |
| `named` | `config/SLUS-20836/data-names.tsv` (the data rows) | to the next start or sized end |
| `ref` | `ref` rows of `data/data-layout.tsv`: an address retail code forms | to the next start or sized end |
| `ptr` | `ptr` rows: an address only a pointer word in the data holds | to the next start or sized end |
| `?` | everything else | |

`source` is the data half of the decompilation: bytes compiled from `src/` and proven equal to retail,
the counterpart of matched code. `align` is what the linker puts between two such data: it counts with them,
and is always shown apart, since nobody writes it. Fully matched means a unit `make check` classifies `match` or
`assembly`, as for the code headline. The other kinds say what the remaining bytes are, not that
they are decompiled.

`named`, `ref` and `ptr` know where a datum starts, not where it ends. Such a datum, with its padding,
runs to the next start any source records or to the end of a datum of known size, never past its
section, so a datum nothing references that sits inside that span is counted with it. A pointer table
is not such an end: its run stops at the first word that is not a pointer. These bytes are identified as
belonging to a known datum or one next to it, and are published apart (`START_ONLY`) from the data
whose extent is recorded. scripts/data_layout.py reads the facts that need the retail executable (code
references, pointer runs, vtables, short strings, the zero runs) into `data/data-layout.tsv`.

Usage:
  datamap.py                # the breakdown
  datamap.py --json         # machine-readable (used by tools/progress.py)
  datamap.py --list-vtables # every vtable region, for spot checks
  datamap.py --check-tails  # fail on a datum of the source that ends before nonzero bytes or runs into the next one (`make hygiene` runs it)
"""
import argparse
import bisect
import json
import os
import re
import sys

import cc
import project
import unitprofiles

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LAYOUT = os.path.join(ROOT, project.table("layout.txt"))
VTABLES = os.path.join(ROOT, project.data("vtables.json"))
STRINGS = os.path.join(ROOT, project.data("strings.json"))
REFLECTION = os.path.join(ROOT, project.data("reflection.json"))
CHECK_DATA = os.path.join(ROOT, project.data("check-data.tsv"))
CATEGORIES = os.path.join(ROOT, project.data("check-categories.tsv"))
DATA_LAYOUT = os.path.join(ROOT, project.data("data-layout.tsv"))
EXCEPTIONS = os.path.join(ROOT, project.table("exceptions.txt"))
REGIONS_TSV = os.path.join(ROOT, project.table("regions.tsv"))
UNITS = os.path.join(ROOT, project.table("units.tsv"))
DATA_OWNERS = os.path.join(ROOT, project.table("data-owners.tsv"))
FULLY_MATCHED = ("match", "assembly")

# The image: the one file-backed section, plus the zero-initialised tail the loader
# still maps (`tools/retailasm.py:load_bounds` reads both from the program headers).
SECTIONS = project.SECTIONS         # config/<GAMEID>/config.yml
IMG_LO, IMG_HI = project.IMAGE["start"], SECTIONS["end"]
FILE_HI = SECTIONS["sbss"]
# Most specific first: an earlier kind wins a byte two sources claim.
KINDS = ["code", "source", "align", "jtbl", "exc", "literal", "vtable", "str", "handle", "table", "region", "pad",
         "named", "ref", "ptr", "?"]
DATA_NAMES = os.path.join(ROOT, project.table("data-names.tsv"))
# kinds known by where a datum starts, not where it ends: their extent runs to the next datum
START_ONLY = ("named", "ref", "ptr")
GETVTABLES = os.path.join(ROOT, project.data("vtables-getvtable.json"))
NOT_DATA = ("function-symbol", "published-accessor", "string-literal", "class-name", "class-handle")
# The compiler's float and double literals, reached through gp (tools/verify.py LITERAL_POOL), and the
# static-initializer table `__init_cpp` walks (verify.STATIC_INITIALIZERS).
LITERAL_POOL = (SECTIONS["literal"], SECTIONS["literal_end"])
STATIC_INITIALIZERS = (SECTIONS["ctor"], SECTIONS["vtables"])
# regions.tsv data rows that only say "data follows" rather than what it is
GENERIC_REGIONS = ("data", "vtables")
# The retail linker's output sections, each from its start: the section kind a compiled datum must have to be
# the one retail placed there. The read-only sequence starts at 0x4d1c00 in the USA version (regions.tsv; the
# runtime's RTTI pointer there compiles read-only), the rest as docs/engine/data-regions.md measures them.
# `literal` is the float and double pool the linker makes from the objects' .lit4 and .lit8.
REGIONS = tuple((SECTIONS[name], "literal" if name == "literal" else "." + name) for name in (
    "data", "rodata", "ctor", "vtables", "exception", "exceptix", "literal", "sdata", "sbss", "bss"))
MICROCODE = SECTIONS["microcode"]            # the VU1 microcode, an initialised section of its own between the code and .data
# The retail linker starts a datum at the previous one's end rounded up to its own alignment, and to 8 at
# least, except in the regions of single words, where 4 is enough
WORD_REGIONS = (".ctor", ".exception", ".exceptix", "literal", ".sdata", ".sbss")
# Each output section starts at the previous one's end rounded up to its own alignment: (start, start, alignment),
# neighbours without bytes for `alignment_spans`. `init` is the static-initializer code; `end` is the end of memory,
# behind the common symbols.
SECTION_STARTS = [(SECTIONS[name], SECTIONS[name], alignment) for name, alignment in (
    ("microcode", 128), ("data", 128), ("rodata", 128), ("init", 128), ("ctor", 64), ("vtables", 128), ("exception", 16),
    ("exceptix", 16), ("literal", 128), ("sdata", 128), ("sbss", 128), ("bss", 128), ("end", 128))]
# What the original's linker script wrote itself: [(address, word)]. The word behind the exception index is no
# object's: nothing refers to it, and the original linker's EXCEPTION statement ends with the last entry.
LINKER_WORDS = [(SECTIONS["exceptix_end"], 0x100000)]
# the names the linker script gives to places in the image, which start no datum
LINKER_SYMBOL_RE = re.compile(r"__\w+_(?:start|end|size)__")


def region_kind(address):
    """The section kind retail's layout gives `address`, or None outside the data regions."""
    kind = ".data" if MICROCODE <= address < REGIONS[0][0] else None
    for start, name in REGIONS:
        if address >= start:
            kind = name
    return kind if address < IMG_HI else None


def categories():
    """{function name: category} as `make check` classified them (data/check-categories.tsv)."""
    if not os.path.exists(CATEGORIES):
        return {}
    rows = (ln.rstrip("\n").split("\t") for ln in open(CATEGORIES) if not ln.startswith("#"))
    return {p[1]: p[2] for p in rows if len(p) > 2}


def check_rows():
    """[(lo, hi, section, category, alignment)] of data/check-data.tsv."""
    if not os.path.exists(CHECK_DATA):
        return []
    out = []
    for ln in open(CHECK_DATA):
        p = ln.rstrip("\n").split("\t")
        if not ln.startswith("#") and len(p) > 5:
            lo = int(p[0], 16)
            out.append((lo, lo + int(p[1]), p[2], p[4], int(p[5])))
    return out


def alignment_spans(data, zero, starts=()):
    """[(lo, hi)] of the bytes between two neighbours of `data`, [(lo, hi, alignment)] of data and functions, that
    the retail linker's placement rule makes: the second starts at the first one's end rounded up to its own
    alignment, and to 8 at least (4 in WORD_REGIONS). `zero(lo, hi)` says whether the bytes are zero. A gap that one of the addresses
    `starts` lies in holds a datum of its own, unless the rule forbids a datum there (a biased array base), and one the
    rule does not give exactly stays unexplained."""
    starts = sorted(starts)
    out, reach = [], None
    for lo, hi, align in sorted(data):
        if reach is not None and lo > reach:
            least = 4 if region_kind(lo) in WORD_REGIONS else 8
            step = max(align, least)
            inside = starts[bisect.bisect_left(starts, reach):bisect.bisect_left(starts, lo)]
            if (lo == (reach + step - 1) // step * step and zero(reach, lo)
                    and not any(start % least == 0 for start in inside)):
                out.append((reach, lo))
        reach = hi if reach is None else max(reach, hi)
    return out


def function_alignment(address, gcc, assembly):
    """The alignment of a function's section: 16 under MWCC, 8 under the Sony EE GCC. An assembly source sets its
    own (`.align`), which its address shows: 256 at most."""
    return min(address & -address, 256) if assembly else 8 if gcc else 16


def owned_functions(names):
    """[(lo, hi, alignment)] of the functions of the layout that `names`, {name: category}, holds."""
    table = unitprofiles.load(UNITS)
    out = []
    for ln in open(LAYOUT):
        p = ln.split()
        if not ln.startswith("#") and len(p) > 3 and p[2] == "code" and p[3] in names:
            lo = int(p[0], 16)
            unit = unitprofiles.unit_for(lo, table)
            out.append((lo, lo + int(p[1], 16), function_alignment(
                lo, bool(unit) and cc.is_eegcc(table.compilers[unit.compiler][0]), names[p[3]] == "assembly")))
    return out


def recorded_zeros():
    """zero(lo, hi) for alignment_spans, from the `zeros` rows of data/data-layout.tsv; past the file image
    everything is zero."""
    runs = sorted((va, va + size) for va, size, kind in layout_rows() if kind == "zeros")

    def zero(lo, hi):
        i = bisect.bisect_right(runs, (lo, IMG_HI)) - 1
        return lo >= FILE_HI or (i >= 0 and runs[i][1] >= hi)
    return zero


def recorded_starts():
    """The addresses a name, a code reference, a pointer or a recorded string gives a datum at."""
    out = {va for va, _size, kind in layout_rows() if kind in ("ref", "ptr", "str", "table")}
    out |= {int(s["address"], 16) for s in json.load(open(STRINGS))["strings"]}
    places = set()
    for ln in open(DATA_NAMES):
        p = ln.rstrip("\n").split("\t")
        if not ln.startswith("#") and len(p) > 2 and p[2] not in NOT_DATA:
            (places if LINKER_SYMBOL_RE.fullmatch(p[1]) else out).add(int(p[0], 16))
    return out - places


def linker_words():
    """[(lo, hi, alignment)] of LINKER_WORDS, for alignment_spans."""
    return [(address, address + 4, 16) for address, _word in LINKER_WORDS]


def source_rows():
    """(consistent, mismatched): [(lo, hi, alignment)] of the data rows of data/check-data.tsv whose unit is fully
    matched, split by whether the compiled section is of the kind retail's region holds. A literal
    compiled into `.data` at a read-only address, or a zero global in `.bss` at a `.data` address, has
    retail's bytes but not retail's section: the source still differs from the original, so it is not
    counted as matched."""
    consistent, mismatched = [], []
    for lo, hi, section, category, align in check_rows():
        if category in FULLY_MATCHED:
            # `.lead`: an assembly file's words ahead of its first function, among the code (tools/eegcc_compile.py)
            kind = {"jump-table": ".rodata", ".lead": None}.get(section, section)
            (consistent if region_kind(lo) == kind else mismatched).append((lo, hi, align))
    return consistent, mismatched


def fixed_intervals():
    """[(lo, hi, kind)] whose extent the repository records outright: the exception index records and
    tables (config/SLUS-20836/exceptions.txt), the static-initializer table, the literal pool, and the
    data rows of config/SLUS-20836/regions.tsv that say what they hold (the VU1 microcode, the Sony
    library descriptors, the kernel patch arrays)."""
    out = [(STATIC_INITIALIZERS[0], STATIC_INITIALIZERS[1], "exc"), (LITERAL_POOL[0], LITERAL_POOL[1], "literal")]
    for ln in open(EXCEPTIONS):
        p = ln.split()
        if ln.startswith("#") or len(p) < 4:
            continue
        index = int(p[1], 16)
        out.append((index, index + 12, "exc"))
        if p[2] != "-":
            table = int(p[2], 16)
            out.append((table, table + int(p[3], 16), "exc"))
    for ln in open(REGIONS_TSV):
        p = ln.rstrip("\n").split("\t")
        if not ln.startswith("#") and len(p) > 5 and p[5] == "data" and p[2] not in GENERIC_REGIONS:
            out.append((int(p[0], 16), int(p[1], 16), "region"))
    return out


def gcc_owned():
    """[(lo, hi)] of the data stretches config/SLUS-20836/data-owners.tsv gives to a library
    config/SLUS-20836/regions.tsv builds with GCC, in address order. A GCC unit's data is one block per
    section kind, and inside it a datum starts at its own alignment, 4 for a word, not 8."""
    builds = {}
    for ln in open(REGIONS_TSV):
        p = ln.rstrip("\n").split("\t")
        if not ln.startswith("#") and len(p) > 5:
            builds[p[2]] = p[5]
    out = []
    for ln in open(DATA_OWNERS):
        p = ln.rstrip("\n").split("\t")
        if not ln.startswith("#") and len(p) > 3 and builds.get(p[3]) == "gcc":
            out.append((int(p[0], 16), int(p[1], 16)))
    return sorted(out)


def layout_rows():
    """[(va, size, kind)] of data/data-layout.tsv (scripts/data_layout.py), or [] before it is generated."""
    if not os.path.exists(DATA_LAYOUT):
        return []
    out = []
    for ln in open(DATA_LAYOUT):
        p = ln.split()
        if not ln.startswith("#") and len(p) == 3:
            out.append((int(p[0], 16), int(p[1]), p[2]))
    return out


def known_intervals():
    """-> [(lo, hi, kind)] from every recovered source."""
    out = []
    matched = {name: kind for name, kind in categories().items() if kind in FULLY_MATCHED}
    for ln in open(LAYOUT):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.split()
        va, size, kind = int(p[0], 16), int(p[1], 16), p[2]
        if kind == "jtbl" and len(p) > 4 and p[4] in matched:
            out.append((va, va + size, "source"))
        elif kind in ("code", "jtbl"):
            out.append((va, va + size, kind))
    source = source_rows()[0]
    out += [(lo, hi, "source") for lo, hi, _align in source]
    vt = json.load(open(VTABLES))["vtables"]
    for addr, d in vt.items():
        a = int(addr, 16)
        out.append((a, a + 8 + 4 * len(d["vfuncs"]), "vtable"))
    for s in json.load(open(STRINGS))["strings"]:
        a = int(s["address"], 16)
        if IMG_LO <= a < IMG_HI:              # some entries are at 0 (not in the image)
            out.append((a, a + s["length"] + 1, "str"))
    for c in json.load(open(REFLECTION))["classes"].values():
        a = int(c["handle"], 16)
        if IMG_LO <= a < IMG_HI:
            out.append((a, a + 4, "handle"))
    out += fixed_intervals()
    rows = layout_rows()
    out += [(va, va + size, kind) for va, size, kind in rows if size and kind != "zeros"]
    out += bounded_intervals(out, [va for va, _s, kind in rows if kind == "ref"],
                             [va for va, _s, kind in rows if kind == "ptr"],
                             sorted((va, va + size) for va, size, kind in rows if kind == "zeros"))
    out += [(lo, hi, "align") for lo, hi in alignment_spans(
        source + SECTION_STARTS + linker_words() + owned_functions(matched), recorded_zeros(), recorded_starts())]
    out += [(lo, hi, "align") for lo, hi, _align in linker_words()]
    return out


def bounded_intervals(known, refs, pointed, zero_runs):
    """GetVTable vtables, the padding, and the data known only by where it starts.

    A name (config/SLUS-20836/data-names.tsv), a code reference (`ref`) or a data pointer (`ptr`, rows of
    data/data-layout.tsv) gives a datum's start; the datum, with any alignment padding after it, runs to
    the next start any source records or the end of a datum of known size, never past the end of its
    section (REGIONS) or of the image. A pointer table is not a bound: its run ends at the first word that is
    not a pointer, which may be a null or integer member of the same datum (a vtable-like table's empty
    slots, a record's count), and a run no name, reference or pointer starts may be a member of the datum
    before it, so a datum runs past it to the next start. A GetVTable dump is cut the same way.

    Padding follows a datum whose size is known: zero bytes up to the next start, fewer than 16 of them,
    and that start 8-aligned (4 in `.sdata` and `.sbss`), the retail linker's placement rule (docs/engine/
    emitted-functions.md, "A unit's own data"); before a function the assembler's `.align` may pad up to
    the function's own alignment (at most 256). In the zero-initialised tail every byte is zero; in the
    file image `zero_runs` ([(lo, hi)], the `zeros` rows) says which bytes are, and the first non-zero byte
    after a run starts a datum too.
    """
    named = []
    for ln in open(DATA_NAMES):
        p = ln.rstrip("\n").split("\t")
        if ln.startswith("#") or len(p) < 3 or p[2] in NOT_DATA:
            continue
        a = int(p[0], 16)
        if IMG_LO <= a < IMG_HI:
            named.append(a)
    getv = [(int(k, 16), d) for k, d in json.load(open(GETVTABLES)).items()]
    starts = sorted({lo for lo, _hi, _k in known} | set(named) | set(refs) | set(pointed)
                    | {a for a, _d in getv} | {s for s, _n in REGIONS} | {FILE_HI, IMG_HI})
    sized = [(lo, hi) for lo, hi, kind in known if kind != "table"]
    # where a datum known only by its start can end: the next start, or the end of a sized datum (what
    # follows that is a different datum or padding)
    bounds = sorted({lo for lo, _hi in sized} | {hi for _lo, hi in sized} | set(named) | set(refs) | set(pointed)
                    | {a for a, _d in getv} | {s for s, _n in REGIONS} | {FILE_HI, IMG_HI})

    def next_bound(a):
        return bounds[bisect.bisect_right(bounds, a)]
    # these lists hold the two header words too
    out = [(a, min(next_bound(a), a + 4 * len(d["vfuncs"])), "vtable") for a, d in getv]
    out += [(a, next_bound(a), "named") for a in named]
    out += [(a, next_bound(a), "ref") for a in refs if IMG_LO <= a < IMG_HI]
    out += [(a, next_bound(a), "ptr") for a in pointed if IMG_LO <= a < IMG_HI]
    run_starts = [lo for lo, _hi in zero_runs]
    functions = {lo for lo, _hi, kind in known if kind == "code"}
    gcc = gcc_owned()
    for _lo, end, _kind in known:
        # a function is a datum of known size too: the zeros up to the next one are its alignment
        if not IMG_LO <= end < IMG_HI:
            continue
        i = bisect.bisect_right(gcc, (end, IMG_HI)) - 1
        align = 4 if region_kind(end) in WORD_REGIONS or (i >= 0 and end < gcc[i][1]) else 8
        # the next start the alignment allows: an unaligned reference or pointer names a member, or a base
        # the compiler biased by a constant index (`token2string[token - 257]`), not a datum
        i = bisect.bisect_left(starts, end)
        while starts[i] % align:
            i += 1
        following = starts[i]
        if end < FILE_HI:
            i = bisect.bisect_right(run_starts, end) - 1
            if i < 0 or zero_runs[i][1] <= end:
                continue
            following = min(following, zero_runs[i][1])
        # before a function the assembler aligns further (`.align`, zero words), up to 256
        longest = max(16, min(following & -following, 256)) if following in functions else 16
        if 0 < following - end < longest and following % align == 0:
            out.append((end, following, "pad"))
    return out


def nonzero_tails(spans, starts, zero_runs, end=FILE_HI):
    """[(lo, hi, next start)] of the `spans` (the data the source defines) that nonzero bytes follow before the
    next start: a table written shorter than it is, or a type too narrow. The data check compares what the
    source defines, so it passes such a datum. `zero_runs` are the image's runs of zero bytes, each whole."""
    starts, zero_runs = sorted(starts), sorted(zero_runs)
    run_starts = [lo for lo, _hi in zero_runs]
    out = []
    for lo, hi in sorted(spans):
        i = bisect.bisect_left(starts, hi)
        if hi >= end or i == len(starts):
            continue
        run = bisect.bisect_right(run_starts, hi) - 1
        if starts[i] > hi and (run < 0 or zero_runs[run][1] < starts[i]):
            out.append((lo, hi, starts[i]))
    return out


def overlaps(spans):
    """[(lo, hi, next lo)] of the `spans` (the data the source defines) that another datum starts in: a table written
    longer than it is, in zeroed data mostly, where no byte contradicts it. The link refuses the second one."""
    out, reach = [], None
    for lo, hi in sorted(spans):
        if reach is not None and lo < reach[1] and lo > reach[0]:
            out.append((reach[0], reach[1], lo))
        if reach is None or hi > reach[1]:
            reach = (lo, hi)
    return out


def check_tails():
    """Print nonzero_tails() and overlaps() of the committed tables. A new datum enters it with its row of data/check-data.tsv,
    which `make check` writes."""
    known = known_intervals()
    starts = {lo for lo, _hi, kind in known if kind not in ("pad", "align")} | {s for s, _n in REGIONS} | {FILE_HI}
    zero_runs = [(va, va + size) for va, size, kind in layout_rows() if kind == "zeros"]
    tails = nonzero_tails([(lo, hi) for lo, hi, _align in source_rows()[0]], starts, zero_runs)
    for lo, hi, following in tails:
        print("0x%08x: the source defines %d bytes; nonzero bytes follow at 0x%08x, before the next datum at 0x%08x"
              % (lo, hi - lo, hi, following))
    over = overlaps([(lo, hi) for lo, hi, _section, _kind, _align in check_rows()])
    for lo, hi, following in over:
        print("0x%08x: the source defines %d bytes, into the datum at 0x%08x" % (lo, hi - lo, following))
    if not tails and not over:
        print("datamap: no datum of the source is cut short, and none runs into the next")
    return 1 if tails or over else 0


def build():
    """A kind per image byte. `code`, then `source`, win over a string that overlaps them."""
    rank = {k: i for i, k in enumerate(KINDS)}
    kinds = bytearray(len(KINDS)) * 0                       # placeholder, replaced below
    kinds = bytearray(IMG_HI - IMG_LO)
    unknown = KINDS.index("?")
    for i in range(len(kinds)):
        kinds[i] = unknown
    # rare-first so the more specific kind wins an overlap; `?` is never written
    for lo, hi, kind in sorted(known_intervals(), key=lambda t: -rank[t[2]]):
        lo = max(lo, IMG_LO)
        hi = min(hi, IMG_HI)
        if hi > lo:
            kinds[lo - IMG_LO:hi - IMG_LO] = bytes([rank[kind]]) * (hi - lo)
    return kinds


def summarise(kinds):
    counts = {k: 0 for k in KINDS}
    for b in kinds:
        counts[KINDS[b]] += 1
    code = counts["code"]
    data = sum(v for k, v in counts.items() if k != "code")
    identified = data - counts["?"]
    start_only = sum(counts[k] for k in START_ONLY)
    mismatched, reach = 0, 0
    for lo, hi, _align in sorted(source_rows()[1]):
        lo = max(lo, reach)
        if hi > lo:
            mismatched, reach = mismatched + hi - lo, hi
    return {
        "image_bytes": len(kinds),
        "code_bytes": code,
        "data_bytes": data,
        "matched_data_bytes": counts["source"],
        "alignment_data_bytes": counts["align"],
        "kind_mismatch_bytes": mismatched,
        "identified_data_bytes": identified,
        "start_only_data_bytes": start_only,
        "unidentified_data_bytes": counts["?"],
        "kinds": counts,
        "matched_data_pct": round(100.0 * counts["source"] / data, 2) if data else 0.0,
        "alignment_data_pct": round(100.0 * counts["align"] / data, 2) if data else 0.0,
        "owned_data_pct": round(100.0 * (counts["source"] + counts["align"]) / data, 2) if data else 0.0,
        "identified_data_pct": round(100.0 * identified / data, 2) if data else 0.0,
        "start_only_data_pct": round(100.0 * start_only / data, 2) if data else 0.0,
    }


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--list-vtables", action="store_true")
    ap.add_argument("--check-tails", action="store_true")
    a = ap.parse_args(argv)
    if a.check_tails:
        return check_tails()
    if a.list_vtables:
        for addr, d in sorted(json.load(open(VTABLES))["vtables"].items(),
                              key=lambda kv: int(kv[0], 16)):
            print("%s %5d bytes  %s" % (addr, 8 + 4 * len(d["vfuncs"]), d["class"]))
        return 0
    s = summarise(build())
    if a.json:
        print(json.dumps(s, indent=2, sort_keys=True))
        return 0
    print("image  %10d bytes" % s["image_bytes"])
    print("code   %10d bytes  %5.1f %% of the image"
          % (s["code_bytes"], 100.0 * s["code_bytes"] / s["image_bytes"]))
    print("data   %10d bytes  %5.1f %% of the image  (%5.1f %% of it written or emitted by the source, %5.1f %% "
          "alignment between it, %5.1f %% identified, %5.1f %% known only by where a datum starts)"
          % (s["data_bytes"], 100.0 * s["data_bytes"] / s["image_bytes"], s["matched_data_pct"],
             s["alignment_data_pct"], s["identified_data_pct"], s["start_only_data_pct"]))
    for k in KINDS[1:]:
        v = s["kinds"][k]
        print("   %-7s %9d bytes  %5.1f %% of the data"
              % (k, v, 100.0 * v / s["data_bytes"]))
    print("compared equal but compiled into another section kind than retail's region (not matched): %d bytes"
          % s["kind_mismatch_bytes"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
