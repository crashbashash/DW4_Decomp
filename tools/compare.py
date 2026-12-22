#!/usr/bin/env python3
"""compare.py — `make verify SRC=<file>`: one source file against the retail game, told for the person changing it.

It runs tools/verify.py on the file and says how many functions match. For one that differs it shows the instructions that
differ beside retail's, with the source line each of ours comes from. The verdict is verify.py's; this adds only the reading.

  python3 tools/compare.py src/game/beMovie.cpp            # what make verify runs
  python3 tools/compare.py src/engine/gfx/psx2/modes.inc   # a fragment: checks the file that includes it
"""
import argparse
import difflib
import functools
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import demangle  # noqa: E402
import listing  # noqa: E402
import project  # noqa: E402
import verify  # noqa: E402

BODY = re.compile(r"^(MATCH|DIFFER) emitted 0x([0-9a-f]+) (\S+) (\d+)B(?:, retail (\d+)B)?", re.M)
CONTEXT, SHOWN, FUNCTIONS = 2, 60, 3
_IMMEDIATE = re.compile(r"(?<![\w.])-?(?:0x[0-9a-f]+|\d+)(?=$|\()")


def plain(symbol):
    """`Class::member` of a compiler name; any other name, and the compiler's own (`@123`, a literal), as it is."""
    symbol = _compiler_names().get(symbol, symbol)
    if symbol.startswith("@"):
        return "a literal"
    found = demangle.demangle(symbol)
    return symbol if found is None else "::".join(p for p in (found.class_name, found.name) if p)


@functools.lru_cache(maxsize=1)
def _compiler_names():
    """{name in symbols.txt: compiler name} of the C++ functions."""
    with open(os.path.join(project.ROOT, "config", project.DEFAULT_VERSION, "compiler-names.tsv")) as fh:
        fields = [line.rstrip("\n").split("\t") for line in fh if not line.startswith("#")]
    return {f[2]: f[0] for f in fields if len(f) > 2}


def text(insn, relocated=None):
    """An instruction as the reader compares it: branches by distance, calls by name, an address the linker fills in by name."""
    if insn.callee:
        return "%-7s %s" % (insn.mnemonic, plain(insn.callee))
    if insn.target is not None:
        return "%-7s %s" % (insn.mnemonic, re.sub(r"0x[0-9a-f]+( <.*>)?$", "%+d" % ((insn.target - insn.offset) // 4), insn.operands))
    operands = _IMMEDIATE.sub("<%s>" % plain(relocated), insn.operands) if relocated else insn.operands
    return ("%-7s %s" % (insn.mnemonic, operands)).rstrip()


def masked(insn):
    """The instruction without its numbers, to line the two listings up."""
    return insn.mnemonic + " " + ("" if insn.callee or insn.target is not None else _IMMEDIATE.sub("#", insn.operands))


def rows(retail, ours, relocated):
    """[(same, retail insn or None, our insn or None)] of the two listings lined up. In functions of two sizes a branch over
    the place that differs has another distance; that alone is no difference."""
    out = []
    lined = difflib.SequenceMatcher(None, [masked(i) for i in retail], [masked(i) for i in ours], autojunk=False)
    for kind, a, b, c, d in lined.get_opcodes():
        if kind == "equal":
            for r, o in zip(retail[a:b], ours[c:d]):
                same = text(r) == text(o) or (o.offset in relocated and not o.callee)
                if o.target is not None and len(retail) != len(ours):
                    same = r.operands.rsplit(",", 1)[0] == o.operands.rsplit(",", 1)[0] if "," in o.operands else True
                out.append((same, r, o))
        else:
            for k in range(max(b - a, d - c)):
                out.append((False, retail[a + k] if a + k < b else None, ours[c + k] if c + k < d else None))
    return out


def hint(table):
    """What the pattern of the differences says about the source, or None when it is not one of the plain ones."""
    pairs = [(r, o) for same, r, o in table if not same]
    if not pairs or not all(r and o and r.mnemonic == o.mnemonic for r, o in pairs):
        return None
    places = [(listing.memory_operand(r), listing.memory_operand(o)) for r, o in pairs]
    if all(a and b and a[1] == b[1] != "sp" and a[0] != b[0] for a, b in places):
        return ("only the place of a field differs: a struct or class has a field too many, too few or of another size "
                "(first at offset %d, yours %d)" % (places[0][0][0], places[0][1][0]))
    operands = [(r.operands.split(","), o.operands.split(",")) for r, o in pairs]
    if all(a[0] == b[0] and a[1:] == b[:0:-1] for a, b in operands):
        return "only the order of two operands differs: write the expression the other way round (a == b, b == a)"
    if all(re.sub(r"\b[a-z]+\d*\b", "", r.operands) == re.sub(r"\b[a-z]+\d*\b", "", o.operands) for r, o in pairs):
        return "only registers differ: the order of the declarations or a variable more or less"
    return None


def show(source, owner, va, name):
    """Print the differing instructions of one function."""
    obj, debug_obj = (os.path.join(listing.cc.scratch_dir(), "compare%s_%s.o" % (g, verify.TMP_TAG())) for g in ("", "_g"))
    listing.compile_function(owner, source, obj)
    ours = listing.object_listing(obj, name)
    lines = []
    try:
        listing.compile_function(owner, source, debug_obj, "-g")
        records = listing.debug_records(debug_obj, name)
        if records and listing.body(debug_obj, name) == listing.body(obj, name):
            lines = sorted(records.lines)
    except ValueError:
        pass                    # no line numbers then
    offset, size, section = verify.object_sym(obj, name)
    relocated = {o - offset: symbol for _s, o, _k, symbol, _a in verify.object_relocs(obj, target_section=section)
                 if offset <= o < offset + size}
    table = rows(listing.retail_listing(va), ours, relocated)
    keep = sorted({j for i, row in enumerate(table) if not row[0] for j in range(i - CONTEXT, i + CONTEXT + 1) if 0 <= j < len(table)})
    if not keep:
        print("    the instructions are the same; the difference is in an address, the data or the exception table")
        return
    meaning = hint(table)
    if meaning:
        print("    " + meaning)
    print("    %-46s   %s" % ("retail", "yours"))
    last = None
    for count, i in enumerate(keep):
        if count == SHOWN:
            print("    ... %d more lines" % (len(keep) - SHOWN))
            break
        if last is not None and i != last + 1:
            print("    ...")
        last = i
        same, r, o = table[i]
        line = next((n for at, n in reversed(lines) if o and at <= o.offset), None)
        print(("  %s %-46s   %-46s%s" % (" " if same else "*", text(r)[:46] if r else "", text(o, relocated.get(o.offset))[:46] if o else "",
                                      "  line %d" % line if line and not same else "")).rstrip())


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source")
    ap.add_argument("--address", type=lambda s: int(s, 0), help="the file's first function, when its row does not give it")
    a = ap.parse_args(argv)
    va, source = (a.address, a.source) if a.address else project.file_address(project.DEFAULT_VERSION, a.source)
    ok, report = verify.verify_one(va, os.path.join(project.ROOT, source))
    if report.startswith("compile failed"):
        print(report.replace(" || ", "\n  ").replace("compile failed: ", source + " does not compile:\n  ", 1))
        return 2
    bodies = BODY.findall(report)
    wrong = [b for b in bodies if b[0] == "DIFFER"]
    if "emitted object rejected" in report and wrong:
        print("%s: a function has another size than retail's; the rest was not compared" % source)
    elif bodies:
        print("%s: %d of %d functions match" % (source, len(bodies) - len(wrong), len(bodies)))
    else:
        print(report.split("\n", 1)[0])
    if ok:
        return 0
    owner = verify.load_symbols(listing.SYMBOLS)[1].get(va, (None,))[0]
    for _verdict, address, name, size, retail in wrong[:FUNCTIONS]:
        print("\n  %s at 0x%s differs: %s bytes%s" % (plain(name), address, size, ", retail has " + retail if retail else ""))
        show(source, owner, int(address, 16), name)
    if len(wrong) > FUNCTIONS:
        print("\n  and %d more functions: %s" % (len(wrong) - FUNCTIONS, ", ".join(plain(b[2]) for b in wrong[FUNCTIONS:][:8])))
    if not wrong:
        other = [l for l in report.splitlines() if l and not l.startswith(("MATCH", " "))]
        print("\n".join("  " + l[:300] for l in other[:12]))
    print("\nWhy a small change moves so much, and how to get back: docs/engine/understanding-shapes.md")
    return 1


if __name__ == "__main__":
    sys.exit(main())
