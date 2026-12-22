#!/usr/bin/env python3
"""seed_names_getvtable_slots.py — name the vtable slots of the classes RTTI never listed.

`data/vtables.json` maps a vtable to its class from the class's `__RTTI__` record, and the
RTTI pass names those slots.  But only **478** classes emit an RTTI record; every class still
has its own `<Class>_GetVTable` function, and that function stamps the class's vtable on a stack
temporary: the **last rodata-range value stored to the slot the first one goes to, before the
read** (an inlined base constructor stamps the base's table first; `class_vtable`).  Resolving
those gives the RTTI-less vtables (`data/vtables-getvtable.json`, `--json`), and each one's slots are unnamed.

A table ends where the next one starts (its address loaded by code, its header `[0 or a pointer, 0]`), at a
word that is no function, or at its last slot before the zeros that pad it (`table_words`). A slot body that (a) still has a
`FUN_` name, (b) is used by exactly one class's vtable and pointed at by nothing else, and (c) is not
inherited from a resolved ancestor's vtable, is that class's own override, so it is named `<Namespace>::<Class>::vfunc_N`.  Nothing is guessed from the body: the class comes from
the class's own `GetVTable`, the namespace from retail strings or the class's row in
`config/SLUS-20836/regions.tsv` (`Gap` alone when neither gives one), and the role from the slot
index.  The generator is
idempotent and skips anything already named.

The names are middleware (`ig*`) classes: the game's own `Gap::Bec::be*` classes all carry RTTI,
so their slots were named by the RTTI pass already.  They are deliberately **not** fed to the
receiver-typing rule, which covers game code.

  scripts/seed_names_getvtable_slots.py                 # print the rows
  scripts/seed_names_getvtable_slots.py --out config/SLUS-20836/names/GetVTableSlots.tsv
"""
import argparse
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(REPO, "tools"))

import regions  # noqa: E402

ELF_DEFAULT = os.environ.get("DW4_ELF", os.path.join(REPO, "orig", "SLUS-20836", "SLUS_208.36"))
SYMBOLS = os.path.join(REPO, "config", "SLUS-20836", "symbols.txt")
MODULE = "engine"
VADDR_BASE, FILE_BASE = 0x100000, 0x80
VLO, VHI = 0x500000, 0x580000          # .rodata / .data, where a vtable lives
DATA_LO, DATA_HI = 0x4833C8, 0x554B00  # every word that could point at a slot body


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
    ap.add_argument("--out", default=None)
    ap.add_argument("--json", default=None,
                    help="also write the vtable -> {class, slots} map for the RTTI-less "
                         "vtables")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()

    image = open(a.elf, "rb").read()

    def word(va):
        off = va - VADDR_BASE + FILE_BASE
        if not 0 <= off <= len(image) - 4:
            return None
        return struct.unpack_from("<I", image, off)[0]

    rows = load_symbols(SYMBOLS)
    syms = {v: n for v, _, n in rows}
    named = lambda n: bool(n) and not n.startswith(("FUN_", "thunk_"))

    vt = json.load(open(os.path.join(REPO, "data", "vtables.json")))
    rtti_by_addr = vt["rtti"]
    rtti_vtables = vt["vtables"]
    rtti_slot_names = vt["names"]
    ambiguous = {int(x["addr"], 16) for x in vt["ambiguous"]}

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
    parent = {}
    for ln in open(os.path.join(REPO, "data", "class-hierarchy.tsv")):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.rstrip("\n").split("\t")
        if len(p) >= 2:
            parent[p[0]] = p[1]

    # the vtables the RTTI pass already covered are named; the rest are named here
    rtti_addrs = {int(k, 16) for k in rtti_vtables}
    unique = {v: cs[0] for v, cs in vtable_of.items() if len(cs) == 1}
    table_starts = loaded_addresses() | rtti_addrs | set(vtable_of)
    bodies = {addr for addr, _s, _n in rows}
    slots_of = {c: table_words(word, v, table_starts, bodies) for v, c in unique.items()}

    # a body used by more than one class is a shared default, not this class's override (T7)
    users = {}
    for c, slots in slots_of.items():
        for s, body in enumerate(slots):
            if body:
                users.setdefault(body, set()).add(c)

    def ancestors(c):
        out, seen = [], set()
        while c in parent and parent[c] not in seen:
            c = parent[c]
            seen.add(c)
            out.append(c)
        return out

    pointers = {}
    for at in range(DATA_LO, DATA_HI, 4):
        if word(at) in bodies:
            pointers.setdefault(word(at), []).append(at)

    def owned(body, v):
        """Only this table points at the body."""
        end = v + 4 * len(slots_of[unique[v]])
        return all(v <= p < end for p in pointers.get(body, ()))

    out = []
    for v, cls in sorted(unique.items(), key=lambda kv: (kv[1], kv[0])):
        if v in rtti_addrs or re.search(r"_[0-9a-f]{6}$", cls):
            continue                                  # RTTI owns this vtable, or the class is unnamed
        ns = regions.class_namespace(cls, retail, registrar)
        for s in range(2, len(slots_of[cls])):
            body = slots_of[cls][s]
            if not body:
                continue
            gen = "%s::%s::vfunc_%02d" % (ns, cls, s)
            n = syms.get(body, "")
            # `FUN_` before the batch; after `apply_names.py` the symbol carries the generated
            # name, so emit it either way or a re-run would write an empty overlay.
            if body in ambiguous or (n.startswith("FUN_") is False
                                     and n != gen.replace("::", "__")):
                continue
            if len(users.get(body, set())) != 1 or not owned(body, v):
                continue                              # shared body (inherited default)
            if any(slots_of.get(c, [])[s:s + 1] == [body] for c in ancestors(cls)):
                continue                              # inherited from a resolved ancestor
            out.append((body, gen))

    seen = set()
    lines = ["# Vtable slots of the classes that emit no __RTTI__ record, named from the class's",
             "# own <Class>_GetVTable vtable and the slot index.",
             "# GENERATED by scripts/seed_names_getvtable_slots.py."]
    for addr, name in sorted(out):
        if addr in seen:
            continue
        seen.add(addr)
        lines.append("0x%08x\t%s\t%s" % (addr, name, MODULE))
    text = "\n".join(lines) + "\n"

    if a.json and not a.check:
        m = {}
        for v, cls in sorted(unique.items(), key=lambda kv: kv[1]):
            if v in rtti_addrs:
                continue
            ns = regions.class_namespace(cls, retail, registrar)
            slots = slots_of[cls]
            m["0x%06x" % v] = {
                "class": "%s::%s" % (ns, cls),
                "vfuncs": [("0x%08x" % b) if b else None for b in slots],
            }
        with open(a.json, "w") as fh:
            json.dump(m, fh, indent=1, sort_keys=True)
            fh.write("\n")
        print("seed_names_getvtable_slots: wrote %s (%d vtable(s))" % (a.json, len(m)))

    if a.check:
        cur = open(a.out).read() if a.out and os.path.exists(a.out) else ""
        if cur != text:
            print("seed_names_getvtable_slots: %s is stale" % (a.out or "-"))
            return 1
        print("seed_names_getvtable_slots: current (%d name(s))" % (len(seen)))
        return 0
    if a.out:
        open(a.out, "w").write(text)
        print("seed_names_getvtable_slots: wrote %s (%d name(s))" % (a.out, len(seen)))
    else:
        sys.stdout.write(text)
    print("%d name(s) over %d RTTI-less vtable(s)" % (len(seen), len(unique)),
          file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
