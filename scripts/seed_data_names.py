#!/usr/bin/env python3
"""seed_data_names.py — name the `DAT_<addr>` data symbols the matched C refers to.

The matched sources came from a decompiler that labels every address it cannot
name `DAT_<addr>`.  Most of those are not mysterious: the address is a function
that is passed as a callback, the class-name string or the class-handle slot a
`<Class>_Register` function stores through, a reflection field/constructor table,
or a plain string literal.  Each of those has hard evidence in the image, so each
gets a name that says what it is.  The build resolves a recovered name through this
table (`tools/verify.py:data_symbols`), so the name carries no address; a function
reference takes the function's own symbol.

  python3 scripts/seed_data_names.py > config/SLUS-20836/data-names.tsv.new && mv config/SLUS-20836/data-names.tsv.new config/SLUS-20836/data-names.tsv

Rules (third column of the overlay):

  function-symbol  the address is the entry of a function in config/SLUS-20836/symbols.txt;
                   the data symbol IS that function (a callback argument)
  class-handle     `handle` of a class in data/reflection.json: the slot that
                   holds the class's igMetaObject pointer
  class-name       `name_ptr` of a reflected class: its class-name string
  field-table      `field_table` of a reflected class (its igMetaField list)
  ctor-table       `ctor_table` of a reflected class
  published-accessor  a 12-byte leaf `lui at; jr ra; lw v0,lo(at)` that returns a
                   class-handle slot: the `<Class>_GetPublishedMetaObject` accessor
                   a derived class's registrar is given, as the three already named
                   in config/SLUS-20836/symbols.txt are
  class-vtable     the address of a class's vtable record (data/vtables.json, the RTTI-headed ones,
                   and data/vtables-getvtable.json, those a `<Class>_GetVTable` builds):
                   `g_<Class>_vtable`.  A class name registered twice takes the symbol prefix
                   class_prefixes gives the copy in the vtable's namespace
                   (`Gap::Bec::` -> `<Class>Bec`); a class still named by an address is skipped
  string-literal   NUL-terminated printable text in the image, named after it

The overlay accumulates: once a row is applied its `DAT_` is gone from the sources,
so the generator keeps every row already in config/SLUS-20836/data-names.tsv and adds the
rows for placeholders that are still there.  Applied by tools/apply_data_names.py.
"""
import json
import os
import re
import struct
import sys
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from progress import carries_address  # noqa: E402
import project  # noqa: E402
import regions  # noqa: E402

ELF = os.path.join(ROOT, project.ELF)
SCOPE = ("engine", "game", "lua", "audio", "menu", "movie")
DAT = re.compile(r"\bDAT_([0-9a-f]{8})\b")
MIN_SLUG = 3     # alphanumerics a string needs before its text is a useful name
MAX_SLUG = 32
# A library that registers a class under a name another library also registers: the suffix its copy takes.
LIBRARY_SUFFIX = {"bec": "Bec", "ndmw": "Ndmw", "alchemy-scene-graph": "Sg"}


def class_prefixes(classes):
    """{handle: the symbol prefix of the class registered there}: the class name, unique across
    `data/reflection.json`.  A name registered twice is told apart by who registers it: the copy whose
    registrar lies in a game library takes the library's suffix (its RTTI namespace is that library's,
    `Gap::Bec::`); a copy with no such library keeps its handle address, which marks it as unresolved."""
    counts = Counter(c["class"] for c in classes.values())
    out = {}
    for handle, c in classes.items():
        name = c["class"]
        if counts[name] > 1:
            row = regions.of(int(c["register_site"], 16))
            suffix = LIBRARY_SUFFIX.get(row.id) if row else None
            name = name + suffix if suffix else "%s_%s" % (name, handle[2:].lower())
        out[handle] = name
    assert len(set(out.values())) == len(out), "two classes share a symbol prefix"
    return out


def symbols():
    out = {}
    for ln in open(os.path.join(ROOT, project.table("symbols.txt"))):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.split()
        out[int(p[0], 16)] = p[2]
    return out


def segments():
    data = open(ELF, "rb").read()
    phoff, = struct.unpack_from("<I", data, 0x1c)
    phentsize, phnum = struct.unpack_from("<HH", data, 0x2a)
    segs = []
    for i in range(phnum):
        t, off, va, _pa, filesz, memsz, _fl, _al = struct.unpack_from("<8I", data, phoff + i * phentsize)
        if t == 1:
            segs.append((va, off, filesz, memsz))
    return data, segs


def word_at(image, addr):
    data, segs = image
    for va, off, filesz, _ in segs:
        if va <= addr <= va + filesz - 4:
            return struct.unpack_from("<I", data, off + addr - va)[0]
    return None


def is_pointer(image, addr):
    """`addr` holds an aligned address inside the loaded image (.bss included)."""
    w = word_at(image, addr)
    return w is not None and w % 4 == 0 and any(v <= w < v + m for v, _, _, m in image[1])


def c_string(image, addr):
    data, segs = image
    for va, off, filesz, _ in segs:
        if va <= addr < va + filesz:
            raw = data[off + addr - va: off + min(filesz, addr - va + 96)]
            end = raw.find(b"\0")
            if end < MIN_SLUG:
                return None
            text = raw[:end]
            # an aligned address in the image reads as three printable bytes and a NUL ("xUM" is
            # 0x004d5578); a real three-letter string that happens to look like one stays unnamed
            if end == 3 and is_pointer(image, addr):
                return None
            return text.decode() if all(32 <= c < 127 for c in text) else None
    return None


LUI_AT, JR_RA, LW_V0_AT = 0x3c010000, 0x03e00008, 0x8c220000


def returned_slot(image, addr):
    """The address a `lui at; jr ra; lw v0,lo(at)` leaf loads from, or None."""
    data, segs = image
    for va, off, filesz, _ in segs:
        if va <= addr < va + filesz - 12:
            w = struct.unpack_from("<3I", data, off + addr - va)
            if w[0] & 0xffff0000 == LUI_AT and w[1] == JR_RA and w[2] & 0xffff0000 == LW_V0_AT:
                lo = w[2] & 0xffff
                return (w[0] & 0xffff) << 16 | 0, (lo - 0x10000 if lo >= 0x8000 else lo)
    return None


def slug(text):
    words = re.sub(r"[^A-Za-z0-9]+", "_", text).strip("_")
    if sum(c.isalnum() for c in words) < MIN_SLUG or len(words) < len(text) / 2:
        return None
    return words[:MAX_SLUG].rstrip("_")


def ident(cls):
    return re.sub(r"\W", "_", cls)


def vtable_classes(classes):
    """{vtable address: the class symbol prefix} from data/vtables.json and data/vtables-getvtable.json.
    A class name registered twice is resolved through the vtable's namespace (`Gap::Bec::X` -> the copy
    the Bec library registers); a name still holding an address is left out."""
    prefix = class_prefixes(classes)
    by_library = {}                         # (class, namespace head) -> prefix of a doubly registered class
    for handle, c in classes.items():
        if prefix[handle] != c["class"]:
            for region_id, suffix in LIBRARY_SUFFIX.items():
                if prefix[handle] == c["class"] + suffix:
                    by_library[(c["class"], suffix)] = prefix[handle]
    doubled = {c["class"] for h, c in classes.items() if prefix[h] != c["class"]}
    out = {}
    records = list(json.load(open(os.path.join(ROOT, "data/vtables.json")))["vtables"].items()) + \
        list(json.load(open(os.path.join(ROOT, "data/vtables-getvtable.json"))).items())
    for va, rec in records:
        parts = rec["class"].split("::")
        cls = parts[-1]
        if cls in doubled:
            cls = by_library.get((cls, parts[-2] if len(parts) > 1 else ""))
        if cls and not carries_address(cls):
            out.setdefault(int(va, 16), ident(cls))
    return out


# C and C++ keywords and the literals they spell, which no name can take
KEYWORDS = frozenset(
    "asm auto bool break case catch char class const const_cast continue default delete do double "
    "dynamic_cast else enum explicit export extern false float for friend goto if inline int long "
    "mutable namespace new operator private protected public register reinterpret_cast return short "
    "signed sizeof static static_cast struct switch template this throw true try typedef typeid "
    "typename union unsigned using virtual void volatile wchar_t while NULL".split())


def string_name(text, syms, types):
    """A string's name is its text when that text is upper case (`SQ_OPEN`, `GAMERAM`), a spelling the
    game's own identifiers do not take. Any other text is named `text_<text>`: a lower-case or capitalised
    word (`size`, `showFrameRate`, `Zero`) is how a parameter, local or file-static is spelled, and the
    string's name would hide it or clash with it; so would a keyword, a function's or a type's name."""
    plain = (text[0].isupper() and text == text.upper() and text not in KEYWORDS
             and text not in syms.values() and text not in types)
    return text if plain else "text_" + text


def unique(name, va, rows, copies=False):
    """`name`, or a spelling no other row holds. Copies of one string take an ordinal; two different
    data under one name keep the address, which marks them as still needing a recovered name."""
    used = {row[0] for other, row in rows.items() if other != va}
    if name not in used:
        return name
    if not copies:
        return "%s_%08x" % (name, va)
    number = 2
    while "%s_%d" % (name, number) in used:
        number += 1
    return "%s_%d" % (name, number)


def referenced():
    """The `DAT_` addresses the C reaches, and those it indexes (`DAT_x[2]`, an array declaration)."""
    found, indexed = set(), set()
    for mod in SCOPE:
        # library units live in subfolders (src/engine/attrs/), with headers and .inc fragments
        for root, _, names in os.walk(os.path.join(ROOT, "src", mod)):
            for f in sorted(names):
                if f.endswith((".c", ".cpp", ".h", ".inc")):
                    text = open(os.path.join(root, f), errors="replace").read()
                    for m in DAT.finditer(text):
                        found.add(int(m.group(1), 16))
                        if text[m.end():m.end() + 1] == "[":
                            indexed.add(int(m.group(1), 16))
    return sorted(found), indexed


def main():
    syms = symbols()
    by_handle = json.load(open(os.path.join(ROOT, "data/reflection.json")))["classes"]
    classes = by_handle.values()
    vtables = vtable_classes(by_handle)
    handle, name_str, field_tab, ctor_tab = {}, {}, {}, {}
    for c in classes:
        for key, table in (("handle", handle), ("name_ptr", name_str),
                           ("field_table", field_tab), ("ctor_table", ctor_tab)):
            if c.get(key):
                table.setdefault(int(c[key], 16) if isinstance(c[key], str) else c[key], c["class"])
    image = segments()
    rows = {}
    table = os.path.join(ROOT, project.table("data-names.tsv"))
    if os.path.exists(table):
        for ln in open(table):
            if not ln.startswith("#") and ln.strip():
                va, name, rule = ln.rstrip("\n").split("\t")
                rows[int(va, 16)] = (name, rule)
    # a datum a whole-file unit already names in its `data` rows takes no row here (verify requires that
    # the unit's definition is the one name); an address-spelled key (`DAT_x`) names nothing
    unit_named = set()
    for unit in json.load(open(os.path.join(ROOT, project.table("unit-objects.json")))).values():
        unit_named.update(int(a, 16) for n, a in (unit.get("data") or {}).items()
                          if isinstance(a, str) and not carries_address(n))
    prefix = class_prefixes(by_handle)
    for h, c in by_handle.items():
        handle[int(h, 16)] = prefix[h]
    print("# GENERATED by scripts/seed_data_names.py; do not edit.")
    print("# Data symbols named from the image: function entries, reflection slots/strings/tables, string text.")
    print("# <va>\t<name>\t<rule>")
    for va, cls in sorted(handle.items()):      # also read by absolute address: `*(int *)0x58a0e0`
        if va not in unit_named:
            rows.setdefault(va, (unique("g_%s_metaObject" % ident(cls), va, rows), "class-handle"))
    types = {c["class"] for c in classes}
    found, indexed = referenced()
    for va in found:
        if va in rows and rows[va][1] != "function-symbol":
            continue    # a recorded name (seeded earlier or recovered by hand) stays; a function's follows its symbol
        if va not in rows and va in unit_named:
            continue
        sym = syms.get(va)
        if sym and va in indexed:
            continue    # code read as an array keeps its address name: the function's name declares a function
        if sym:
            name, rule = sym, "function-symbol"
        elif va in handle:
            name, rule = unique("g_%s_metaObject" % ident(handle[va]), va, rows), "class-handle"
        elif va in name_str:
            name, rule = unique("%s_className" % ident(name_str[va]), va, rows, copies=True), "class-name"
        elif va in field_tab:
            name, rule = unique("g_%s_fieldTable" % ident(field_tab[va]), va, rows), "field-table"
        elif va in ctor_tab:
            name, rule = unique("g_%s_ctorTable" % ident(ctor_tab[va]), va, rows), "ctor-table"
        elif (slot := returned_slot(image, va)) and slot[0] + slot[1] in handle:
            name, rule = unique("%s_GetPublishedMetaObject" % ident(handle[slot[0] + slot[1]]), va, rows), "published-accessor"
        elif va in vtables:
            name, rule = unique("g_%s_vtable" % vtables[va], va, rows), "class-vtable"
        else:
            text = c_string(image, va)
            s = slug(text) if text else None
            if not s:
                continue
            name, rule = unique(string_name(s, syms, types), va, rows, copies=True), "string-literal"
        rows[va] = (name, rule)
    for va in sorted(rows):
        print("0x%08x\t%s\t%s" % (va, rows[va][0], rows[va][1]))


if __name__ == "__main__":
    sys.exit(main())
