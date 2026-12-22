#!/usr/bin/env python3
"""dump_getvtable_vtables.py: the vtables of the classes without a type record, data/vtables-getvtable.json.

`data/vtables.json` maps a vtable to its class by the class's `__RTTI__` record, which 478 classes have. Every
class has its own `<Class>_GetVTable` function, though, and that stamps the class's vtable on an object on the
stack: the last rodata-range value stored to the slot the first one goes to, before the read (an inlined base
constructor stamps the base's table first; `class_vtable`).

A table ends where the next one starts (its address loaded by code, its header `[0 or a pointer, 0]`), at a word
that is no function, or at its last slot before the zeros that pad it (`table_words`).

    python3 scripts/dump_getvtable_vtables.py            # write data/vtables-getvtable.json
    python3 scripts/dump_getvtable_vtables.py --check    # exit 1 when it is stale
"""
import argparse
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(REPO, "tools"))

import project  # noqa: E402
import regions  # noqa: E402

ELF_DEFAULT = os.environ.get("DW4_ELF", os.path.join(REPO, project.ELF))
SYMBOLS = os.path.join(REPO, project.table("symbols.txt"))
OUT = os.path.join(REPO, project.data("vtables-getvtable.json"))
VADDR_BASE, FILE_BASE = project.IMAGE["start"], project.IMAGE["file_offset"]
VLO, VHI = 0x500000, 0x580000          # .rodata / .data, where a vtable lives


def table_words(word, start, starts, functions):
    """The words of the table at `start`, its two header words included: up to the next table, one of `starts` with
    a header (0 or a data pointer, then 0), or to the first word that is neither 0 nor in `functions`. Zeros inside
    are pure virtual slots; the zeros after the last slot are padding and left out, so a pure virtual at the very end
    of a table is not seen (`data/vtables.json` has the same rule)."""
    words = [word(start), word(start + 4)]
    va = start + 8
    while True:
        w = word(va)
        if w is None or (w and w not in functions):
            break
        if va in starts and word(va + 4) == 0 and (w == 0 or VLO <= w < VHI):
            break
        words.append(w)
        va += 4
    while len(words) > 2 and not words[-1]:
        words.pop()
    return words


def load_symbols(path):
    rows = []
    for ln in open(path):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.split()
        rows.append((int(p[0], 16), int(p[1], 16), p[2]))
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--elf", default=ELF_DEFAULT)
    ap.add_argument("--out", default=OUT)
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()

    image = open(a.elf, "rb").read()

    def word(va):
        off = va - VADDR_BASE + FILE_BASE
        if not 0 <= off <= len(image) - 4:
            return None
        return struct.unpack_from("<I", image, off)[0]

    rows = load_symbols(SYMBOLS)

    with open(os.path.join(REPO, project.data("vtables.json"))) as fh:
        rtti_addrs = {int(k, 16) for k in json.load(fh)["vtables"]}

    def class_vtable(va, size):
        """The class's own vtable as GetVTable stamps it on its temporary: the last rodata-range value
        stored to the stack slot the first one goes to, up to the read (`addu rd, rs, sp`, the
        object-system offset added to the frame).  An inlined base constructor stamps its own vtable
        first and the class's own goes over it.  When the constructor is called out of line, the read
        comes first and the destructor's first stamp is the class's own (its later ones are the bases')."""
        reg, slot, found, read = {}, None, None, False
        for k in range(size // 4):
            ins = word(va + 4 * k)
            if ins is None:
                break
            op, rs, rt, imm = ins >> 26, (ins >> 21) & 0x1F, (ins >> 16) & 0x1F, ins & 0xFFFF
            if op == 0 and (ins & 0x3F) == 0x21 and 29 in (rs, rt):
                if found is not None:
                    break                                         # addu rd, rs, sp: the read
                read = True
            if op == 0x0F:                                        # lui
                reg[rt] = imm << 16
            elif op in (0x09, 0x0D) and rs in reg:                # addiu / ori
                reg[rt] = reg[rs] + (imm - 0x10000 if imm & 0x8000 else imm)
            elif op == 0x2B and rs == 29:                         # sw rt,imm(sp)
                v = reg.pop(rt, None)
                if v is not None and VLO <= v < VHI and slot in (None, imm):
                    if read:
                        return v
                    slot, found = imm, v
            else:
                reg.pop(rt, None)
        return found

    def loaded_addresses():
        """Every vtable-range address built by a lui/addiu pair, the tables' starts among them."""
        out = set()
        for addr, size, _n in rows:
            reg = {}
            for k in range(size // 4):
                ins = word(addr + 4 * k)
                if ins is None:
                    break
                op, rs, rt, imm = ins >> 26, (ins >> 21) & 0x1F, (ins >> 16) & 0x1F, ins & 0xFFFF
                if op == 0x0F:
                    reg[rt] = imm << 16
                elif op == 0x09 and rs in reg:
                    v = reg[rs] + (imm - 0x10000 if imm & 0x8000 else imm)
                    if VLO <= v < VHI:
                        out.add(v)
        return out

    # every class's own vtable, from its <Class>_GetVTable function
    vtable_of = {}
    for addr, size, n in rows:
        if not n.endswith("_GetVTable"):
            continue
        v = class_vtable(addr, size)
        if v:
            vtable_of.setdefault(v, []).append(n[:-len("_GetVTable")])

    retail = regions.retail_namespaces(image)
    registrar = {n[:-len("_Register")]: addr for addr, _s, n in rows
                 if n.endswith("_Register") and not n.startswith("thunk_")}
    unique = {v: cs[0] for v, cs in vtable_of.items() if len(cs) == 1}
    table_starts = loaded_addresses() | rtti_addrs | set(vtable_of)
    bodies = {addr for addr, _s, _n in rows}
    slots_of = {c: table_words(word, v, table_starts, bodies) for v, c in unique.items()}

    tables = {}
    for v, cls in unique.items():
        if v not in rtti_addrs:
            tables["0x%06x" % v] = {
                "class": "%s::%s" % (regions.class_namespace(cls, retail, registrar), cls),
                "vfuncs": [("0x%08x" % b) if b else None for b in slots_of[cls]],
            }
    text = json.dumps(tables, indent=1, sort_keys=True) + "\n"

    if a.check:
        with open(a.out) as fh:
            if fh.read() != text:
                print("dump_getvtable_vtables: %s is stale" % a.out)
                return 1
        print("dump_getvtable_vtables: current (%d vtables)" % len(tables))
        return 0
    with open(a.out, "w") as fh:
        fh.write(text)
    print("dump_getvtable_vtables: wrote %s (%d vtables)" % (a.out, len(tables)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
