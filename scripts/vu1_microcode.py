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
TABLE_VA = 0x00491910
UCODE_BYTES = 109184

# The image: p2VuMicrocode, the address p2InitVuPrograms adds the symbol table's offsets to. The 96 bytes ahead of it
# are zeros that align it to 128 bytes, and it ends where the next library's data starts.
BLOB_VA = 0x00467180
BLOB_SIZE = 109184
ELF_DEFAULT = "orig/SLUS-20836/SLUS_208.36"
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
    path = os.path.join(ROOT, "data", "strings.json")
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
    path = os.path.join(ROOT, "data", "strings.json")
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


# Name tokens used to read the flag bitmask: each bit is a pipeline capability, so the programs
# that have it set should be the ones whose names mention it.  The best-matching token is reported
# per bit, with precision/recall, as a *correlation* -- a perfect one (f1 1.00) is the bit's meaning.
CAP_TOKENS = ["LOCAL_OBJ", "LOCAL_1", "LOCAL_N", "LOCAL", "NOSPEC", "LINEAR_ATT", "SPOT",
              "POSITIONAL", "INFINITE_4", "SPRITE_GLOBAL", "SPRITE_XY", "SPRITE", "TEX",
              "ROTATION", "MVPS", "MVP", "MVN", "MV", "PS", "NORMAL", "MC_AD", "MC_A", "MC_E",
              "MC_D", "MC_S", "FOG", "LINEAR", "EXP2", "EXP", "ARRAY", "FAN", "STRIP", "TRIANGLE",
              "CULLFACE", "CULLBACK", "CULLFRONT", "CLIP", "POINT", "LINE", "SPOTLIGHT",
              "DECOMPRESSION", "COMPRESS", "SETCOLOR", "CONVERT", "NOCONVERT", "COLOR", "SCALE",
              "KICK", "END", "BLEND", "SETCOLOR", "OUTPUT", "GOTO", "SAVE", "DRAWMULTIPLE",
              "PARTICLE", "NORMALIZE", "TEXGEN", "EXECUTE", "CALC", "VIEWPORT", "TRANS", "MT"]


# The four bits whose set is a combination rather than one name feature.  The *sets* are the
# evidence (printed above); these lines are the reading of them, kept separate so the distinction
# between proof and interpretation stays visible.
UNPROVEN_NOTES = {
    0x00000080: "the programs that light with **four infinite (directional) lights** -- every "
                "`INFINITE_4` program, and none of the `LIGHT_LOCAL_N_INFINITE_4_*` ones (which are "
                "0x4000, positional, instead)",
    0x00000800: "**the model-view matrix is needed** -- every `TRANS_MV*` transform plus every "
                "`COMPRESS_*`; it is the weaker of the two MV bits (24 of the 26 also carry 0x40000)",
    0x00040000: "**the model-view-projection matrix is needed** -- `TRANS_MVP`/`MVPN`/`MVPS`/`MP` "
                "and the `COMPRESS_*` programs, i.e. one step further through the transform chain "
                "than 0x800",
    0x02000000: "**the projected (MVPS) matrix is needed** -- the `TRANS_MVPS*`/`COMPRESS_*` set "
                "plus all four `VIEWPORT_KICK_END*` programs, which project and then kick",
    0x00400000: "**primitive-specific clipping** -- the `CLIP_*` programs parameterised by primitive "
                "kind (`LINE`, `LINESTRIP`, `POINT`, `SPRITE`, `TRIANGLE`, `TRIANGLEFAN`, "
                "`TRIANGLESTRIP`, and their `_ARRAY`/`_CULLFACE` forms), as against the general "
                "clippers in 0x800000",
}


def cap_conditions(meta, depth=4):
    """{bit: (condition_text, [programs])} -- each bit's meaning, proven by set equality.

    A bit's program set is read as a boolean condition over the *words* in the program names:
    conjunctive terms (words present, words absent) combined with OR.  A condition that reproduces
    the set exactly, over all 201 records, is a proof that the bit means that; where no condition
    matches, the set itself is reported, because the set IS the meaning.

    Terms are **deduplicated by the set they select** before the OR search -- thousands of terms
    collapse to a few dozen distinct sets, which is what makes an exhaustive search cheap.
    """
    import itertools
    names = list(meta)
    W = {n: set(n.split("_")) for n in names}
    allw = sorted({w for n in names for w in W[n]})
    terms = [((w,), ()) for w in allw]
    terms += [((w,), (z,)) for w in allw for z in allw if z != w]
    terms += [((a, b), ()) for a, b in itertools.combinations(allw, 2)
              if any(a in W[n] and b in W[n] for n in names)]
    byset = {}
    for t in terms:
        p, q = t
        sel = frozenset(n for n in names if set(p) <= W[n] and not (set(q) & W[n]))
        if sel and sel not in byset:
            byset[sel] = t
    sets = sorted(byset, key=lambda x: (len(x), sorted(x)))

    def show(e):
        return " OR ".join((" + ".join(byset[x][0]) + (" - " + " - ".join(byset[x][1])
                                                       if byset[x][1] else "")) for x in e)

    out = {}
    for b in sorted({x for _n, (f, _c) in meta.items() for x in range(32) if f >> x & 1}):
        bit = 1 << b
        S = [n for n, (f, _c) in meta.items() if f & bit]
        Sset = frozenset(S)
        sub = [x for x in sets if x <= Sset]
        found = None
        for k in range(1, depth + 1):
            for combo in itertools.combinations(sub, k):
                if frozenset().union(*combo) == Sset:
                    found = combo
                    break
            if found:
                break
        out[bit] = (show(found) if found else None, sorted(S))
    return out


def cap_bits(meta):
    """[(bit, count, best_token, precision, recall, [names])] -- one row per flag bit used."""
    use = sorted({b for _n, (f, _c) in meta.items() for b in range(32) if f >> b & 1})
    out = []
    for b in use:
        bit = 1 << b
        S = {n for n, (f, _c) in meta.items() if f & bit}
        best = (0.0, 0.0, "")
        for t in CAP_TOKENS:
            T = {n for n in meta if t in n}
            if not T:
                continue
            tp = len(S & T)
            prec = tp / len(S)
            rec = tp / len(T)
            f1 = 2 * prec * rec / (prec + rec) if prec + rec else 0.0
            if (f1, prec, ) > (best[0], best[1]):
                best = (f1, prec, t)
        out.append((b, len(S), best[2], best[1], len({n for n in meta if best[2] in n}),
                    sorted(S)))
    return out


def family(name):
    for fam in ("EXECUTE", "TRANS", "LIGHT", "CLIP", "TEXGEN", "FOG", "CULL", "SPRITE",
                "PARTICLE", "MULTIPASS", "COMPRESS", "BLEND", "VIEWPORT", "CALC",
                "DECOMPRESSION", "NORMALIZE", "SCALE", "XGKICK"):
        if name.startswith(fam):
            return fam
    return "OTHER"


# What reading the microcode established. The counts come from a disassembly of the whole image that assembles back to
# the same bytes; the addresses are the ones the renderer's uploads use.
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

## Variations of a few programs

Most programs are variations of another. Compared by instruction names, 112 of the 175 ranges of code share at least
70 % with an earlier one; that leaves 63 families, 28 of them with one program. Byte for byte, 55 % of the pairs lie in
runs of eight or more that already stood earlier in the image. `CLIP_TRIANGLEFAN` and `CLIP_TRIANGLESTRIP` are the same
throughout.

The suffix `_MC_` names the material colour the vertex colour replaces (`p2SetLightingMode`): `A` ambient, `D` diffuse,
`AD` both, `S` specular, `E` emission. The five `LIGHT_N_SPOTLIGHT_MC` programs differ in nothing else. Each reads the
material's colours from the lighting block, and the replaced one from the vertex colours instead:

| quadword of the lighting block | holds | read from the vertex by |
| --- | --- | --- |
| 2 | ambient | `_MC_A`, `_MC_AD` |
| 3 | diffuse | `_MC_D`, `_MC_AD` |
| 4 | specular, and the shininess | `_MC_S` |
| 5 | emission | `_MC_E` |

`p2UpdateLights` writes the block in that order, behind the light count (0) and the lighting colour (1).

## VU1 data memory

Addresses are in quadwords.

| address | holds | written by |
| --- | --- | --- |
| `0x00` | model-view matrix, four rows | `p2SetMatrix`, slot 0 |
| `0x04` | model-view times projection | `CALC_MVP` |
| `0x0c` | projection matrix | `p2SetMatrix`, slot 3 |
| `0x10`, `0x14` | the matrices of slots 4 and 5 | `p2SetMatrix` |
| `0x18`, `0x19` | GIF tags | `p2SendGifTags` |
| `0x1b` | the current colour | `p2SetColour` |
| `0x1c` | x: half the sprite size | `p2SetSpriteHalfSize` |
| `0x1d` | colour scale | `p2SetColorScaler` |
| `0x1e` | component scales | `p2UploadComponentScales` |
| `0x1f` | fog scale, offset and enable | `p2UploadFog` |
| `0x20` | clip result (below) | the `TRANS` programs |
| `0x21` | function table 1 | `p2SendRenderState` |
| `0x27` | the lighting functions' table | `p2SendRenderState` |
| `0x2b` | x: program to run ahead of the draw's | `p2CallDisplayList` |
| `0x2c`, `0x2d` | viewport scale and offset | `p2UploadViewport` |
| `0x4a` | positions, normals, colours, texture coordinates: offsets in a batch buffer | `p2SendVuBufferLayout` |
| `0x4b` | x, y: blend weights and indices, offsets in a batch buffer; z, w: addresses of the lighting block and the blend matrices | `p2SendVuBufferLayout` |
| `0x4c` | x: the output's offset; y, z: addresses of the two batch buffers | `p2SendVuBufferLayout` |
| `0x4d` | x: the place in the function table, while a program needs its register | the programs |
| `0x4e` | function table 0, twelve quadwords or more | `p2SendRenderState` |
| behind it | the lighting block, the blend matrices, the two batch buffers | placed by `p2LayoutVuBuffers` |

The first quadword of a batch buffer holds the vertex count (x) and the strip count (y). `EXECUTE_PATH` writes the
addresses of the four main arrays into the second. The arrays start at quadword 18, one quadword a vertex.

Three programs, one of each kind:

* **`TRANS_MVP`** reads the positions, the colours and the matrix at `0x04`. It writes the clip-space positions over the
  positions and sets each texture coordinate's z to 1/w and its w to 0; the colours go back unchanged. At `0x20` it leaves
  the clip result: x is not zero when some vertex lies outside a plane, and y has a bit for each plane all vertices lie
  outside of. It works on two vertices a turn. When the count is odd it computes one vertex too many and keeps its flags out of
  x, but not out of y.
* **`LIGHT_INFINITE_4`** reads the normals and the lighting block: quadwords 0 to 2 hold the x, y and z of the four lights'
  directions, 6 to 9 their colours with the material's diffuse multiplied in, and 14 the ambient light and emission. The
  colour it writes is `min(255, ambient + sum of max(0, normal . direction i) * colour i)`, as floats, with the alpha of the
  first light's quadword. Four vertices are in its loop at once, so a batch of fewer still gets four colours.
* **`BLEND_W4`** reads the positions, four weights and four matrix indices a vertex, and the blend matrices, four rows
  each. It writes the sum of `weight k * (position * matrix k)` over the positions.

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
    w("# The VU1 renderer's microcode map\n")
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
      "offset 16.\n" % (BLOB_VA, BLOB_VA + BLOB_SIZE))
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
    caps = cap_bits(meta)
    w("## The capability bits\n")
    w("A program's `key` is a **mask with one bit per feature** (%d bits are used); `p2FindVuProgramVariants` finds the "
      "programs of a feature by it. For each bit, the programs that have it on any of their lines are compared with "
      "the programs whose *names* contain each word, and the best match is given with its precision and recall. "
      "Where a match is exact, the bit marks those programs and no others.\n" % len(caps))
    w("| bit | programs | best-matching token | precision | recall |")
    w("| --- | --- | --- | --- | --- |")
    for b, n, tok, prec, tot, _names in caps:
        # recall = (the bit's set) n (the token's set) / |token set|; with the best token this is
        # reported as the count of token-matching programs that also have the bit
        S = {nm for nm, (f, _c) in meta.items() if f & (1 << b)}
        T = {nm for nm in meta if tok in nm}
        rec = len(S & T) / len(T) if T else 0.0
        f1 = 2 * prec * rec / (prec + rec) if prec + rec else 0.0
        if not tok:
            w("| `0x%08x` | %d | *(no token matches)* %s | - | - |"
              % (1 << b, n, ", ".join("`%s`" % x for x in _names[:4])))
        else:
            w("| `0x%08x` | %d | %s | %.2f | %.2f |"
              % (1 << b, n, "`%s`%s" % (tok, " **(exact)**" if f1 >= 0.999 else ""), prec, rec))
    w("")
    w("The exact ones name the pipeline's vocabulary directly: `0x1` COMPRESS, `0x100` LOCAL_OBJ, "
      "`0x8000` SPOT, `0x100000` SCALE. The rest are read off the same table with their match "
      "quality beside them.\n")
    conds = cap_conditions(meta)
    proven = sum(1 for _b, (c, _s) in conds.items() if c)
    w("## What each bit means\n")
    w("Each bit's program set is written as a condition on the words of the program names (words present, words "
      "absent, combined with OR) that selects **exactly that set out of all %d names**. **%d of %d bits** have such a "
      "condition; for the rest the set itself is given.\n"
      % (len(meta), proven, len(conds)))
    w("| bit | programs | meaning (proven by set equality) |")
    w("| --- | --- | --- |")
    for bit in sorted(conds, reverse=True):
        c, S = conds[bit]
        if c:
            w("| `0x%08x` | %d | `%s` |" % (bit, len(S), c))
        else:
            names_txt = ", ".join("`%s`" % x for x in S)
            w("| `0x%08x` | %d | *(no condition; the set is)* %s |" % (bit, len(S), names_txt))
    w("")
    w("What the sets without a condition have in common:\n")
    for bit, note in sorted(UNPROVEN_NOTES.items(), reverse=True):
        c, S = conds.get(bit, (None, []))
        if c:
            continue
        w("* `0x%08x` (%d programs) -- %s" % (bit, len(S), note))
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
             "vu1_entry_" + k, "<br>".join("0x%x" % ln[1] for ln in of_name),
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
