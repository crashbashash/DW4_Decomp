#!/usr/bin/env python3
"""Compare the class headers (include/dw4/<library>/<Class>.h) with retail's own reflection data.

A host C++ compiler, with pointers of four bytes as on the EE, compiles every class header; the offsets and sizes it gives the
fields and the sizes of the classes are compared with what the game registers. Each mistake is one line: where it is, which
class and field, what the header has and what retail has. A wrong field moves the ones after it and the classes derived
from its own; only the first is given a line.

Retail's side is in two tables, which `--write` makes from data/reflection.json, config/SLUS-20836/authoritative-fields.tsv
(fields reflection does not list), the sizes in the registration functions (asm/) and the types in the headers. They are for
programs that read the class data; no source is made from them.

  data/classes.tsv        class, namespace, base, size, header
  data/class-fields.tsv   class, field, offset, kind (its metafield class), type, count (of an array), enum, source

Usage: scripts/check_reflected_layout.py [--write] [--cxx clang++] [--root .]
Exit status 0 when the headers compile, agree with retail and the tables are up to date.
"""
import argparse
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import reflectedclasses  # noqa: E402

# The headers are the compiler's of 2003: friend injection, `long` typedefs of the runtime and unnamed types are fine.
FLAGS = ["-x", "c++", "-std=gnu++98", "-mx32", "-nostdinc", "-S", "-emit-llvm", "-o", "-", "-fpermissive",
         "-fno-access-control", "-Wno-everything", "-fno-builtin", "-iquote", "include", "-iquote", ".", "-Iinclude", "-I.",
         "-Isrc/third_party/libc", "-D__MWERKS__=0x3000", "-D__PS2__", "-ferror-limit=5"]

# Pointers to a member function: twelve bytes for MWCC, eight for the host, so a class that ends in one is shorter here.
MEMBER_POINTERS = ("igMessageHandlerFunction", "igViewerFunction")

# The bytes a field of each kind takes; the element's for an array.
SIZES = {"Bool": 1, "Char": 1, "UnsignedChar": 1, "Short": 2, "UnsignedShort": 2, "Int": 4, "UnsignedInt": 4, "Enum": 4,
         "Float": 4, "Long": 8, "UnsignedLong": 8, "Double": 8, "ObjectRef": 4, "String": 4, "RawRef": 4, "MemoryRef": 4,
         "Vec2f": 8, "Vec3f": 12, "Vec4f": 16, "Matrix44f": 64}
REGISTERED_SIZE = re.compile(r"\bli\s+t2,(\d+)\b")


def kind_size(kind):
    """(bytes, whether the kind is an array of them), or (None, False) for an inline struct reflection does not name."""
    name = re.sub(r"^ig|MetaField$", "", kind)
    if name.endswith("Array"):
        return SIZES.get(name[:-len("Array")]), True
    return SIZES.get(name), False


def registered_size(asm, cls, known):
    """The size the class passes to igArkRegister (`li t2,N` in asm/<Class>_Register.s), else the one already in the table."""
    path = os.path.join(asm, cls + "_Register.s")
    found = REGISTERED_SIZE.findall(open(path, errors="replace").read()) if os.path.exists(path) else []
    return int(found[-1]) if found else known.get(cls)


def retail_fields(root):
    """{class: [(offset, name, kind, source)]} in the order of the offsets. A field with the name of an inherited one has a `_`
    behind it, as in the headers."""
    out = {}
    for row in json.load(open(os.path.join(root, "data", "reflection.json")))["classes"].values():
        out.setdefault(row["class"], [(f["offset"], reflectedclasses.identifier(f["name"]), f["type"], "reflection")
                                      for f in row.get("fields") or []])
    for cls, offset, kind, name in reflectedclasses.rows(os.path.join(root, reflectedclasses.AUTHORITATIVE), 4):
        out.setdefault(cls, []).append((int(offset), name, kind, "code"))
    parents = dict(reflectedclasses.rows(os.path.join(root, reflectedclasses.HIERARCHY), 2))
    for cls in sorted(out, key=lambda c: depth(c, parents)):
        inherited, base = set(), parents.get(cls)
        while base and base != cls:
            inherited.update(name for _offset, name, _kind, _source in out.get(base, []))
            base = parents.get(base) if parents.get(base) != base else None
        fields = []
        for offset, name, kind, source in sorted(out[cls], key=lambda f: f[0]):
            while name in inherited:
                name += "_"
            inherited.add(name)
            fields.append((offset, name, kind, source))
        out[cls] = fields
    return out


def depth(cls, parents):
    """How many classes `cls` derives from."""
    n = 0
    while parents.get(cls) and parents[cls] != cls:
        cls, n = parents[cls], n + 1
    return n


def tables(root, classes):
    """(text of classes.tsv, text of class-fields.tsv) for the classes the headers declare."""
    fields = retail_fields(root)
    known = {row[0]: int(row[3]) for row in reflectedclasses.rows(os.path.join(root, reflectedclasses.CLASSES), 5)}
    parents = dict(reflectedclasses.rows(os.path.join(root, reflectedclasses.HIERARCHY), 2))
    enums = reflectedclasses.Enums(os.path.join(root, reflectedclasses.INCLUDE), classes)
    first = ["# GENERATED by scripts/check_reflected_layout.py --write: the classes the game registers.",
             "# class\tnamespace\tbase\tsize\theader"]
    second = ["# GENERATED by scripts/check_reflected_layout.py --write: their fields. The offsets, kinds and names are retail's",
              "# (source `code`: config/SLUS-20836/authoritative-fields.tsv), the types the headers'.",
              "# class\tfield\toffset\tkind\ttype\tcount\tenum\tsource"]
    for name in sorted(classes):
        cls = classes[name]
        size = registered_size(os.path.join(root, "asm"), name, known)
        first.append("\t".join([name, cls.namespace, parents.get(name, "") if name != "igObject" else "",
                                str(cls.size if size is None else size), os.path.relpath(cls.path, root)]))
        for offset, field, kind, source in fields.get(name, []):
            if name == "igObject":
                continue                    # the vtable pointer and the reference word, which the class spells itself
            own = cls.by_name.get(field)
            second.append("\t".join([name, field, str(offset), kind, own.type if own else "",
                                     str(own.count) if own and own.count else "",
                                     enums.full_name(name, own.type) if own else "", source]))
    return "\n".join(first) + "\n", "\n".join(second) + "\n"


def compiled_layout(root, classes, wanted, cxx):
    """({(class, field or None): (offset, size)}, clang's errors): what the compiler makes of the headers."""
    values, keys = [], []
    for name in sorted(classes):
        spelled = "%s::%s" % (classes[name].namespace, name)
        keys.append((name, None))
        values += ["0", "sizeof(%s)" % spelled]
        for field in wanted.get(name, []):
            keys.append((name, field))
            values += ["__builtin_offsetof(%s, %s)" % (spelled, field), "sizeof(((%s *)0)->%s)" % (spelled, field)]
    headers = sorted({os.path.relpath(cls.path, os.path.join(root, "include")) for cls in classes.values()})
    source = "".join('#include "%s"\n' % name for name in headers) \
        + 'extern "C" { extern const unsigned int class_layout[]; const unsigned int class_layout[] = { %s }; }\n' % ",\n".join(values)
    r = subprocess.run([cxx] + FLAGS + ["-"], input=source, capture_output=True, text=True, cwd=root)
    if r.returncode:
        return None, [line for line in r.stderr.split("\n") if " error: " in line] or [r.stderr.strip()[:400]]
    found = re.search(r"@class_layout = [^\n]*?\[\d+ x i32\] \[([^\]]*)\]", r.stdout)
    numbers = [int(n) & 0xFFFFFFFF for n in re.findall(r"i32 (-?\d+)", found.group(1))]
    return {key: (numbers[2 * i], numbers[2 * i + 1]) for i, key in enumerate(keys)}, []


def mistakes(root, classes, layout, sizes, fields):
    """One line for each place where the headers and retail differ. A field in the wrong place moves the ones behind it and every
    class derived from its own: of those only the first line is given, with their number."""
    out, moved = [], {}

    def say(cls, field, text):
        line = cls.lines.get(field, cls.line)
        out.append("%s:%d: %s" % (os.path.relpath(cls.path, root), line, text))
    for name in sorted(classes, key=lambda c: (len(classes[c].layout) - len(classes[c].fields), c)):
        cls, at_first = classes[name], None
        base = cls.base
        while base is not None and base.name not in moved:
            base = base.base
        if base is not None:
            moved[base.name].append(name)
            continue
        for offset, field, kind, source in fields.get(name, []):
            if name == "igObject":
                continue
            origin = "retail's reflection data has it" if source == "reflection" else "%s has it" % reflectedclasses.AUTHORITATIVE
            if field not in cls.by_name:
                say(cls, None, "%s::%s is missing; %s at %d (%s)" % (name, field, origin, offset, kind))
                continue
            at, size = layout[name, field]
            if at != offset:
                if at_first is None:
                    say(cls, field, "%s::%s is at %d; %s at %d" % (name, field, at, origin, offset))
                at_first = at_first or field
            elif cls.by_name[field].offset != at:
                say(cls, field, "the comment of %s::%s says +%d, it is at %d" % (name, field, cls.by_name[field].offset, at))
            wanted, array = kind_size(kind)
            if wanted and (size % wanted if array else size != wanted):
                say(cls, field, "%s::%s takes %d bytes; retail registers it as an %s, %s%d"
                    % (name, field, size, kind, "a multiple of " if array else "", wanted))
        for field in cls.fields:
            if (name, field.name) in layout and layout[name, field.name][0] != field.offset \
                    and not any(f[1] == field.name for f in fields.get(name, [])):
                say(cls, field.name, "the comment of %s::%s says +%d, it is at %d"
                    % (name, field.name, field.offset, layout[name, field.name][0]))
        last = cls.fields[-1].type if cls.fields else ""
        size = layout[name, None][1] + (4 if last in MEMBER_POINTERS else 0)
        if size != sizes[name]:
            say(cls, None, "%s is %d bytes; retail registers %d" % (name, size, sizes[name]))
            moved[name] = []
        elif cls.size != size:
            say(cls, None, "the comment of %s says %d bytes, it has %d" % (name, cls.size, size))
    return out + ["%d classes derived from %s are off with it" % (len(derived), name)
                  for name, derived in sorted(moved.items()) if derived]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--write", action="store_true", help="write data/classes.tsv and data/class-fields.tsv")
    ap.add_argument("--cxx", default="clang++")
    ap.add_argument("--root", default=ROOT)
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    classes = reflectedclasses.load(os.path.join(root, reflectedclasses.INCLUDE))
    if not classes:
        print("reflected-check: no class found under %s" % reflectedclasses.INCLUDE)
        return 1
    fields = retail_fields(root)
    missing = sorted(cls for cls, own in fields.items() if own and cls not in classes)
    for cls in missing:
        print("%s: no header declares it with its size (`/* What it is for. N bytes. */` before the class)" % cls)
    wanted = {name: [f.name for f in cls.fields] for name, cls in classes.items() if name != "igObject"}
    layout, errors = compiled_layout(root, classes, wanted, a.cxx)
    if errors:
        print("\n".join(errors))
        print("reflected-check: FAILED, the class headers do not compile")
        return 1
    texts = dict(zip((reflectedclasses.CLASSES, reflectedclasses.FIELDS), tables(root, classes)))
    if a.write:
        for name, text in texts.items():
            open(os.path.join(root, name), "w").write(text)
    sizes = {line.split("\t")[0]: int(line.split("\t")[3]) for line in texts[reflectedclasses.CLASSES].split("\n")
             if line and line[0] != "#"}
    found = mistakes(root, classes, layout, sizes, fields)
    print("\n".join(found[:40]) + ("\n… and %d more" % (len(found) - 40) if len(found) > 40 else "") if found else
          "reflected-check: %d classes and %d fields agree with retail" % (len(classes), sum(map(len, fields.values()))))
    stale = [name for name, text in texts.items()
             if not os.path.exists(os.path.join(root, name)) or open(os.path.join(root, name)).read() != text]
    for name in stale if not found and not missing else ():
        print("%s is not up to date: python3 scripts/check_reflected_layout.py --write" % name)
    return 1 if found or missing or stale else 0


if __name__ == "__main__":
    sys.exit(main())
