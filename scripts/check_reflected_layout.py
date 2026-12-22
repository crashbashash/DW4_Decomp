#!/usr/bin/env python3
"""Check the classes of include/dw4/support/reflected.h with a host C++ compiler: every field sits at the offset the
reflection metadata recorded and has the size its MetaField kind prescribes, and every class has the size it registers.

The offsets and sizes in the comments of reflected.h are the authority (data/reflection.json and the registered
instance size from asm/<Class>_Register.s); this turns each into a compile-time assertion on the class itself, with
pointers of four bytes as on the EE. A class that fails here would shift every field after it.

Usage: scripts/check_reflected_layout.py [--header include/dw4/support/reflected.h] [--cxx clang++] [--keep FILE]
Exit status 0 when the header compiles and all assertions hold.
"""
import argparse
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import cxxscope  # noqa: E402
import reflectedclasses  # noqa: E402
from gen_type_headers import ARRAY, C_SIZE, SCALAR, VECTOR, load_converted  # noqa: E402

# The headers are the compiler's of 2003: friend injection, `long` typedefs of the runtime and unnamed types are fine.
FLAGS = ["-x", "c++", "-std=gnu++98", "-mx32", "-nostdinc", "-fsyntax-only", "-fpermissive", "-fno-access-control",
         "-Wno-everything", "-fno-builtin", "-iquote", "include", "-iquote", ".", "-Iinclude", "-I.",
         "-Isrc/third_party/libc", "-D__MWERKS__=0x3000", "-D__PS2__", "-ferror-limit=40"]

# Pointers to a member function: twelve bytes for MWCC, eight for the host, so a class that ends in one is shorter here.
MEMBER_POINTERS = ("igMessageHandlerFunction", "igViewerFunction")


def field_size(field):
    """The bytes the field's MetaField kind gives it; None for an inline struct reflection does not name."""
    if field.kind in SCALAR:
        return SCALAR[field.kind][1]
    if field.kind in VECTOR:
        element, count = VECTOR[field.kind]
        return C_SIZE[element] * count
    return None


def assertions(classes, converted):
    """(lines, number of offsets, number of field sizes)"""
    lines, offsets, sizes = [], 0, 0

    def check(what, text):
        lines.append('typedef char check_%d[(%s) ? 1 : -1]; /* %s */' % (len(lines), what, text))
    for name in sorted(classes):
        cls = classes[name]
        spelled = "%s::%s" % (cxxscope.gap_namespace(converted[name]), name) if name in converted else name
        short = 4 if cls.fields and cls.fields[-1].type in MEMBER_POINTERS else 0
        check("sizeof(%s) == %d" % (spelled, cls.size - short), "size of %s" % name)
        for f in cls.fields:
            if name == "igObject":
                continue                    # the vtable pointer and the reference word, which the class spells itself
            check("__builtin_offsetof(%s, %s) == %d" % (spelled, f.name, f.offset), "%s::%s" % (name, f.name))
            offsets += 1
            size = field_size(f)
            if size is not None:
                check("sizeof(((%s *)0)->%s) == %d" % (spelled, f.name, size), "size of %s::%s" % (name, f.name))
                sizes += 1
            elif f.kind in ARRAY and f.count:
                check("sizeof(((%s *)0)->%s) %% %d == 0" % (spelled, f.name, C_SIZE[ARRAY[f.kind]]),
                      "elements of %s::%s" % (name, f.name))
                sizes += 1
    return lines, offsets, sizes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--header", default=reflectedclasses.HEADER)
    ap.add_argument("--cxx", default="clang++")
    ap.add_argument("--keep", help="write the generated check file here as well")
    a = ap.parse_args()
    os.chdir(ROOT)
    classes = reflectedclasses.load(a.header)
    if not classes:
        print("reflected layout: FAILED (no class found in %s)" % a.header)
        return 1
    converted = load_converted("config/converted-classes.tsv")
    converted.setdefault("igObject", "Core")
    lines, offsets, sizes = assertions(classes, converted)
    source = '#include "%s"\n' % os.path.relpath(a.header, "include") + "\n".join(lines) + "\n"
    if a.keep:
        open(a.keep, "w").write(source)
    r = subprocess.run([a.cxx] + FLAGS + ["-"], input=source, capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stderr[:4000])
        print("reflected layout: FAILED (%d classes, %d fields checked)" % (len(classes), offsets))
        return 1
    print("reflected layout: %d class sizes, %d field offsets and %d field sizes verified with the host compiler"
          % (len(classes), offsets, sizes))
    return 0


if __name__ == "__main__":
    sys.exit(main())
