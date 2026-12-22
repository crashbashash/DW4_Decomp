#!/usr/bin/env python3
"""vu1_microcode.py — the VU1 renderer's microcode map.

The VU assembler left its symbol table in the image: a `name;offset;name;offset;...` string at 0x491910, from
`vu1_entry_UCODE_BEGIN;0` to `vu1_end_UCODE_END;109184`.  It gives every program's entry and end in the 109,184-byte
microcode image.  The `p2` backend looks programs up in it by name when it reads its program list.

Many names share a start offset (`LIGHT_SHARED` is the code of `LIGHT_N_DIFFUSE_AMBIENT_DIRECTIONAL`), and ranges
nest: the shared name encloses the others.

    scripts/vu1_microcode.py                     # summary
    scripts/vu1_microcode.py --out docs/engine/vu1-microcode.md
    scripts/vu1_microcode.py --check
"""
import argparse
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..")
sys.path.insert(0, os.path.join(ROOT, "tools"))
import project  # noqa: E402
TABLE_VA = 0x00491910
UCODE_BYTES = 109184

# The image: p2VuMicrocode, the address p2InitVuPrograms adds the symbol table's offsets to. The 96 bytes ahead of it
# are zeros that align it to 128 bytes, and it ends where the next library's data starts.
BLOB_VA = project.SECTIONS["microcode"]
BLOB_SIZE = 109184
ELF_DEFAULT = project.ELF
# The first pair: a branch to itself, with the end bit.
START_MARKER = (0x400007FF, 0x400002FF)
NOP_LOWER = 0x8000033C
NOP_UPPER = 0x000002FF


def va_to_file(elf, va):
    """File offset of `va` in an ELF, from its program headers (the image is one PT_LOAD)."""
    import struct
    data = open(elf, "rb").read()
    phoff = struct.unpack_from("<I", data, 28)[0]
    phentsize = struct.unpack_from("<H", data, 42)[0]
    phnum = struct.unpack_from("<H", data, 44)[0]
    for i in range(phnum):
        o = phoff + i * phentsize
        p_type, p_offset, p_vaddr, _pa, p_filesz, _msz = struct.unpack_from("<IIIIII", data, o)[:6]
        if p_type == 1 and p_vaddr <= va < p_vaddr + p_filesz:
            return data, p_offset + (va - p_vaddr)
    raise SystemExit("vu1_microcode: 0x%08x is not in any PT_LOAD" % va)


def verify_blob(elf):
    """Measure the microcode image: its start marker, and the NOP pairs in either order."""
    import struct
    data, off = va_to_file(elf, BLOB_VA)
    pairs = list(struct.iter_unpack("<II", data[off:off + BLOB_SIZE]))
    return {"forward_nop_pairs": pairs.count((NOP_LOWER, NOP_UPPER)),
            "reversed_nop_pairs": pairs.count((NOP_UPPER, NOP_LOWER)),
            "start_marker": pairs[0] == START_MARKER}


def extract_blob(elf, out):
    data, off = va_to_file(elf, BLOB_VA)
    with open(out, "wb") as f:
        f.write(data[off:off + BLOB_SIZE])
    print("wrote %s (%d bytes of VU1 microcode from 0x%08x)" % (out, BLOB_SIZE, BLOB_VA))


def load_table():
    """[(kind, name, offset)] straight from the symbol table string in the image."""
    path = os.path.join(ROOT, project.data("strings.json"))
    for s in json.load(open(path))["strings"]:
        if s["value"].startswith("vu1_entry_UCODE_BEGIN"):
            toks = s["value"].split(";")
            out = []
            for i in range(0, len(toks) - 1, 2):
                name, off = toks[i], toks[i + 1]
                if not name.startswith("vu1_"):
                    continue
                kind, _, rest = name.partition("_")
                ent = "entry" if name.startswith("vu1_entry_") else "end"
                out.append((ent, name[len("vu1_") + len(ent) + 1:], int(off)))
            return int(s["address"], 16), out
    raise SystemExit("vu1_microcode: the symbol table string is not in data/strings.json")


def load_program_list():
    """[(name, key, flags, shared)] from the program list: `name;key;list value;flags;;;;shared;` lines, '.' between them.

    `key` is the feature mask, the high half of `flags` the program's slot among those of its key, and `shared` the
    program whose code it uses.  A program can have several lines.
    """
    path = os.path.join(ROOT, project.data("strings.json"))
    for s in json.load(open(path))["strings"]:
        if s["value"].startswith("EXECUTE_PATH;1073741824"):
            out = []
            for rec in s["value"].split("."):
                f = rec.split(";")
                if len(f) == 8 and f[0]:
                    out.append((f[0], int(f[1]), int(f[3]), f[7]))
            return int(s["address"], 16), out
    raise SystemExit("vu1_microcode: the program list is not in data/strings.json")


def feature_masks(lines):
    """{name: (every key bit of its lines, None)}"""
    out = {}
    for name, key, _flags, _shared in lines:
        out[name] = (out.get(name, (0, None))[0] | key, None)
    return out


def ranges(entries):
    """{suffix: [entry_offset, end_offset]} pairing an entry with its own end marker."""
    starts = {k: o for kind, k, o in entries if kind == "entry"}
    ends = {k: o for kind, k, o in entries if kind == "end"}
    out = {}
    for k, s in starts.items():
        out[k] = [s, ends.get(k)]
    return out


# What each bit of a program's key stands for.
FEATURES = {
    0: "fixed-point arrays: the offsets come off first", 1: "particles", 2: "moving vertices with bones",
    3: "one colour for all vertices", 4: "colours that are integers", 6: "bringing normals to length 1",
    7: "up to four directional lights", 8: "point lights, brought to the model's space",
    9: "texture coordinates from positions, without a normal", 10: "saving a pass's arrays for the next one",
    11: "the model-view matrix", 12: "texture coordinates made from positions or normals",
    13: "any number of directional lights", 14: "point lights, lit in eye space, and the general light program",
    15: "spot lights", 16: "saving a pass's arrays for the next one", 17: "a texture matrix", 18: "the projection",
    19: "sprites", 20: "a scale for the colours", 21: "saving a pass's arrays without the normals",
    22: "clipping, by the kind of primitive", 23: "tests ahead of the clipping, and culling without it", 24: "fog",
    25: "to the screen: projection, division and the packet in one, or the packet for a batch",
    26: "the packet for sprites", 27: "what the clipper calls: culling, fog and the packet for one polygon",
    28: "setting up the clipper", 29: "matrices and lights, once a draw", 30: "starting, ending and going on",
    31: "drawing the later passes",
}


def family(name):
    for fam in ("EXECUTE", "TRANS", "LIGHT", "CLIP", "TEXGEN", "FOG", "CULL", "SPRITE",
                "PARTICLE", "MULTIPASS", "COMPRESS", "BLEND", "VIEWPORT", "CALC",
                "DECOMPRESSION", "NORMALIZE", "SCALE", "XGKICK"):
        if name.startswith(fam):
            return fam
    return "OTHER"


# What reading the microcode established. The counts come from a disassembly of the whole image that assembles back to
# the same bytes.
CONTENT = ["""## What the image holds

| | |
| --- | --- |
| instruction pairs | 13,648 |
| pairs that do nothing | 1,483 |
| zero fill, which aligns programs to 16 bytes | 91 pairs |
| code no entry reaches | 45 pairs, all in the `LIGHT_N` programs; some of it stands behind a branch that skips it |
| data | none: the only constants are 277 numbers loaded into the `I` register |

Every one of the 557 branches stays inside its own program, so a program can be loaded anywhere in VU1 memory. A program
ends by jumping to the next address in the function table (`p2BuildFunctionTables`), which is how a draw's features are
chained.

What the programs compute, how they vary and the VU1 data memory they work on are in
[`vu1-programs.md`](vu1-programs.md).

## A slip in the program list

Both lines of `MULTIPASS_SAVE_DRAWMULTIPLE_NORMAL` name `MULTIPASS_SHARED2` as the program whose code it uses. Its code is in
`MULTIPASS_SHARED6`. `p2LoadVuProgram` would load `MULTIPASS_SHARED2`, 60 pairs, and place the program 190 pairs behind its
start, where some other program or nothing is.

The game never gets that far:

* `p2BuildFunctionTables` picks the program to draw a list of triangle strips with multipass on, vertex colours in use,
  and a stage beyond the first that takes its texture coordinates from the normals (sphere map or camera-space normal).
* Multipass goes on only with more than one pass and the pixel pipeline mode `PSX2_MULTISTAGE`. In the engine only
  `igMultiTextureShader` and `igPsx2EnvironmentMapShader` set both, and the attributes for them can come from a scene file.
* No scene file on the disc (USA) names either shader, `igMultiPassStateAttr` or `igPixelPipelineModeAttr` in its class
  directory, and no code creates the shaders. So no draw uses multipass, and none of the `MULTIPASS` programs runs.
* The environment-map shader would not hit it either: it puts the sphere map in the first stage.
"""]


def build_rows():
    addr, entries = load_table()
    list_addr, lines = load_program_list()
    of_name = {}
    for line in lines:
        of_name.setdefault(line[0], []).append(line)
    rows = []
    for k, (s, e) in ranges(entries).items():
        rows.append((s, e, k, (e - s) if e is not None else None, of_name.get(k, [])))
    rows.sort(key=lambda t: (t[0], -(t[3] or 0)))
    return addr, entries, rows, list_addr, lines


def code_ranges(rows):
    """[(start, end, family)]: the programs' ranges, with those that nest or coincide counted once."""
    out = []
    for s, e, k, size, _lines in rows:
        if size and not (out and s < out[-1][1]):
            out.append((s, e, family(k)))
    return out


def report():
    addr, entries, rows, list_addr, lines = build_rows()
    print("VU1 microcode symbol table: %s, %d tokens, %d entry / %d end"
          % (hex(addr), len(entries), sum(1 for k, _, _ in entries if k == "entry"),
             sum(1 for k, _, _ in entries if k == "end")))
    print("microcode image: %d bytes (vu1_end_UCODE_END)" % UCODE_BYTES)
    print("program list: %s, %d lines, %d names\n" % (hex(list_addr), len(lines), len({ln[0] for ln in lines})))
    fam = {}
    for ln in {ln[0] for ln in lines}:
        fam.setdefault(family(ln), [0, 0, 0])[0] += 1
    for s, e, f in code_ranges(rows):
        fam[f][1] += 1
        fam[f][2] += e - s
    print("%-16s %6s %6s %10s" % ("family", "names", "ranges", "bytes"))
    for f, (n, r, b) in sorted(fam.items(), key=lambda kv: -kv[1][2]):
        print("%-16s %6d %6d %10d" % (f, n, r, b))
    return addr, rows, fam, list_addr, lines


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--elf", default=ELF_DEFAULT)
    ap.add_argument("--extract", metavar="OUT",
                    help="write the 109,184-byte microcode image (game data: not committed)")
    ap.add_argument("--default-out", default="docs/engine/vu1-microcode.md")
    args = ap.parse_args()

    addr, rows, fam, list_addr, lines = report()
    meta = feature_masks(lines)

    if args.extract:
        extract_blob(args.elf, args.extract)
    if os.path.exists(args.elf):
        b = verify_blob(args.elf)
        print("image 0x%08x + %d = 0x%08x: start marker %s, %d NOP pairs, %d reversed"
              % (BLOB_VA, BLOB_SIZE, BLOB_VA + BLOB_SIZE, "found" if b["start_marker"] else "MISSING",
                 b["forward_nop_pairs"], b["reversed_nop_pairs"]))
    else:
        print("image: %s not present, not re-verified" % args.elf)

    out = []
    w = out.append
    w("# The VU1 programs of the renderer\n")
    w("_Generated by `scripts/vu1_microcode.py` -- do not hand-edit._\n")
    w("The renderer's VU1 programs are linked into the executable as one image of %s bytes. The VU assembler's symbol "
      "table stands beside it: a `name;offset;...` string at `0x%06x`, from `vu1_entry_UCODE_BEGIN;0` to "
      "`vu1_end_UCODE_END;%d`, with the entry and end of every program. `p2OpenVu1Symbols` splits it, and "
      "`p2FindVu1Symbol` looks programs up in it by name while `p2ParseVuProgramList` reads the program list. Names can "
      "share a start offset (`LIGHT_SHARED` is the code of `LIGHT_N_DIFFUSE_AMBIENT_DIRECTIONAL`), and ranges nest: "
      "the shared name encloses the others.\n" % (format(UCODE_BYTES, ","), addr, UCODE_BYTES))
    w("## Where the bytes are\n")
    w("The image is `p2VuMicrocode`, `0x%08x` to `0x%08x`. `p2InitVuPrograms` passes its address to the symbol lookup, "
      "which adds the table's offsets to it. The 96 bytes ahead of it, from `0x00467120`, are zeros that align it to "
      "128 bytes. A pair is stored lower instruction first. The first two pairs belong to no program: a branch to "
      "itself with the end bit, and one that loads a number nothing reads (`0x2ded`). `EXECUTE_PATH` follows at "
      "offset 16. The source is VU assembly, `src/engine/gfx/vu1/`, "
      "[assembled](assembly-sources.md#the-vu1-microcode) by `tools/vuasm.py`.\n" % (BLOB_VA, BLOB_VA + BLOB_SIZE))
    w("The PS2 releases for Europe and Japan hold the same image, symbol table and program list, byte for byte; the "
      "image is at `0x00467e80` and `0x00468880` there. `scripts/vu1_microcode.py --elf <game.elf> --extract <out>` "
      "writes the image out (it is game data and is never committed).\n")
    out.extend(CONTENT)
    w("## By family\n")
    w("A name can have several lines in the program list, and names can share code, so the bytes are counted by range: "
      "programs that nest or coincide count once.\n")
    w("| family | names in the list | ranges of code | bytes |")
    w("| --- | --- | --- | --- |")
    for f, (n, r, b) in sorted(fam.items(), key=lambda kv: -kv[1][2]):
        w("| %s | %d | %d | %d |" % (f, n, r, b))
    w("| all | %d | %d | %d |" % tuple(sum(v[i] for v in fam.values()) for i in range(3)))
    w("")
    w("## The features\n")
    w("The key of a program has a bit for each feature it does. `p2FindVuProgramVariants` finds the programs of a feature by "
      "it. A program with several bits does all of them at once.\n")
    w("| bit | programs | feature |")
    w("| --- | ---: | --- |")
    for b in range(32):
        n = sum(1 for f, _c in meta.values() if f >> b & 1)
        if n:
            w("| %d | %d | %s |" % (b, n, FEATURES[b]))
    w("")
    w("## Every program\n")
    named = len(rows) - 1
    w("The program list at `0x%08x` has %d lines, `name;key;list value;flags;;;;shared;`, for %d names. Of the symbol "
      "table's %d names besides `UCODE_BEGIN`, the other %d contain `SHARED` and stand for code that several programs "
      "use. The high half of `flags` is the program's slot among those of its key, which the variant tables of "
      "`src/engine/renderState.cpp` index; the low half holds `p2VuProgram`'s flags. A name with several lines is in "
      "the slots of several features.\n"
      % (list_addr, len(lines), len(meta), named, named - len(meta)))
    w("| start | end | bytes | name | key | flags | other names at this start |")
    w("| --- | --- | --- | --- | --- | --- | --- |")
    shared = {}
    for s, e, k, size, _lines in rows:
        shared.setdefault(s, []).append(k)
    for s, e, k, size, of_name in rows:
        al = [x for x in shared[s] if x != k]
        w("| %d | %s | %s | `%s` | %s | %s | %s |"
          % (s, e if e is not None else "-", size if size is not None else "-",
             k, "<br>".join("0x%x" % ln[1] for ln in of_name),
             "<br>".join("0x%x" % ln[2] for ln in of_name),
             ", ".join("`%s`" % x for x in al) if al else ""))
    w("")
    text = "\n".join(out)
    if args.check:
        cur = open(os.path.join(ROOT, args.default_out)).read()
        if cur != text:
            print("vu1_microcode: %s is STALE -- regenerate" % args.default_out)
            return 1
        print("\nvu1_microcode: %s is current" % args.default_out)
        return 0
    if args.out:
        open(os.path.join(ROOT, args.out), "w").write(text)
        print("\nwrote %s" % args.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
