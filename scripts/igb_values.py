#!/usr/bin/env python3
"""igb_values.py: what the disc's files set in the game's own objects, beside what the code would set.

    igb_values.py DIR                       every class of Gap::Bec that a file has, one line for each field
    igb_values.py DIR beGeneraterInfoRam    only these classes
    igb_values.py DIR --write               data/file-values.tsv

DIR holds NDMW.IGB, NDMW.AFS and AREA.AFS. What a field starts with in code is read from the class registrations in src/
(`setDefault`, `_construct`, `_persistent`). What it means that a file's object never gets those values is in
docs/engine/values-from-files.md.
"""
import argparse
import collections
import csv
import glob
import math
import multiprocessing
import os
import re
import sys

import igb

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
OUT = os.path.join(ROOT, "data", "file-values.tsv")
HEAD = ["class", "field", "kind", "declared in", "files", "objects", "start in code", "differ", "values"]
FEW = 6                         # so many different values are all listed
IDENTITY = tuple(float(i % 5 == 0) for i in range(16))
NUMBER = re.compile(r"-?[\d.]+(?:e-?\d+)?")


def class_bases():
    """{class: (namespace, base)} of the classes the game registers."""
    with open(os.path.join(ROOT, "data", "classes.tsv"), encoding="utf-8") as f:
        rows = csv.reader((line for line in f if not line.startswith("#")), delimiter="\t")
        return {row[0]: (row[1], row[2]) for row in rows}


def registrations():
    """({class: {field: settings}} of the fields a class declares, the same of the inherited ones it changes)."""
    own, changed = {}, collections.defaultdict(dict)
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*.*"), recursive=True):
        if not path.endswith((".inc", ".cpp")):
            continue
        with open(path, encoding="utf-8", errors="replace") as f:
            text = f.read()
        for m in re.finditer(r"^void (\w+)::arkRegisterInitialize\(\)\s*\{(.*?)^\}", text, re.M | re.S):
            cls, body = m.groups()
            names = re.search(r"names\[\] = \{(.*?)\};", body, re.S)
            names = re.findall(r'"([^"]*)"', names[1]) if names else []
            own[cls] = {name: settings("") for name in names}
            for q in re.finditer(r"getIndexedMetaField\(start(?: \+ (\d+))?\);(.*?)\n    \}", body, re.S):
                own[cls][names[int(q[1] or 0)]] = settings(q[2])
            for q in re.finditer(r'getMetaField\("(\w+)"\)(.*?)release\(\);', body, re.S):
                changed[cls][q[1]] = settings(q[2])
    return own, changed


def settings(text):
    default = re.search(r"metaField->setDefault\((.*?)\);", text, re.S)
    return {"default": default[1] if default else None, "made": "_construct = 1" in text,
            "stored": "_persistent = 0" not in text}


def numbers(text):
    return tuple(float(x) for x in NUMBER.findall(re.sub(r"ig\w+", "", text)))


class Code:
    """What the code starts a field with."""

    def __init__(self):
        self.bases = class_bases()
        self.own, self.changed = registrations()

    def lineage(self, cls):
        while cls in self.bases:
            yield cls
            cls = self.bases[cls][1]

    def field(self, cls, name):
        """(the class that declares it, its settings) of a field."""
        found = None
        for c in self.lineage(cls):
            found = found or self.changed.get(c, {}).get(name)
            if name in self.own.get(c, {}):
                return c, found or self.own[c][name]
        return "", found or {"default": None, "made": False, "stored": True}


def text_of(default):
    """The text a `setDefault` gives; a string field without one, or with 0, is empty."""
    return default.strip('"') if default and default.startswith('"') else ""


def begin(kind, start):
    """The start value of a field in code as the table shows it."""
    if start["made"]:
        return "made"
    if kind == "igString":
        return '"%s"' % text_of(start["default"])
    if kind == "igBool":
        return "true" if start["default"] == "1" else "false"
    if kind.endswith("Ref"):
        return "none"
    default = re.sub(r"ig\w+", "", start["default"] or "0")
    if kind == "igMatrix44f":
        return "identity" if numbers(default) == IDENTITY else "0"
    return re.sub(r"(-?[\d.]+)(?:f|LL)?", lambda m: "%.10g" % float(m[1]), default)


def is_start(value, kind, start):
    """Whether a value of a file is the one the code starts the field with."""
    default = start["default"]
    if kind in ("igObjectRef", "igMemoryRef"):
        return (value is not None) == start["made"]
    if kind == "igString":
        return value == text_of(default)
    if isinstance(value, bytes):
        return not any(value)
    value = value if isinstance(value, tuple) else (value,)
    wanted = numbers(default) if default else (0.0,)
    if len(wanted) == 1:
        wanted *= len(value)
    return len(wanted) == len(value) and all(math.isclose(a, b, rel_tol=1e-6, abs_tol=1e-9)
                                             for a, b in zip(value, wanted))


def read_file(spec):
    """({(class, field): (kind, Counter of values)}, Counter of objects) of one file, None for another kind of file."""
    data = igb.load(spec)
    if data[40:44] != igb.COOKIE.to_bytes(4, "little"):
        return None
    f = igb.File(data)
    values, objects = {}, collections.Counter()
    for obj in f.objects:
        if obj.cls not in _wanted:
            continue
        objects[obj.cls] += 1
        for name, value in obj.fields.items():
            kind = obj.types[name]
            if kind == "igObjectRef":
                target = f.ref(value)
                value = (target.cls, target.fields.get("_count")) if target is not None else None
            elif kind == "igMemoryRef":
                target = f.ref(value)
                value = target.size if target is not None else None
            values.setdefault((obj.cls, name), (kind, collections.Counter()))[1][value] += 1
    return values, objects


def show(value):
    if value is None:
        return "none"
    if isinstance(value, bytes):
        return "%d bytes" % len(value)
    if isinstance(value, str):
        return '"%s"' % value.encode("latin1").decode("shift_jis", "replace")
    if isinstance(value, tuple):
        return "(%s)" % ", ".join("%.6g" % x for x in value)
    return "%.6g" % value if isinstance(value, float) else str(value).lower() if isinstance(value, bool) else str(value)


def summary(kind, counts):
    """The values of a field in a few words, each with how often it occurs."""
    if kind == "igObjectRef":
        classes, lengths = collections.Counter(), [v[1] for v in counts if v and v[1] is not None]
        for value, n in counts.items():
            classes[value[0] if value else "none"] += n
        text = ", ".join("%s: %d" % item for item in classes.most_common())
        return text + (", of %d to %d" % (min(lengths), max(lengths)) if lengths else "")
    if kind == "igMemoryRef":
        sizes = [v for v in counts if v is not None]
        return "%d to %d bytes" % (min(sizes), max(sizes)) if sizes else "none"
    if len(counts) <= FEW:
        merged = collections.Counter()
        for value, n in counts.items():
            merged[show(value)] += n
        return ", ".join("%s: %d" % item for item in merged.most_common())
    first = next(iter(counts))
    if isinstance(first, (int, float)):
        return "%s to %s" % (show(min(counts)), show(max(counts)))
    if isinstance(first, tuple) and len(first) <= 4:
        return "(%s) to (%s)" % tuple(", ".join("%.6g" % pick(axis) for axis in zip(*counts)) for pick in (min, max))
    if isinstance(first, str):
        return "%d texts: %s, ..." % (len(counts), ", ".join(show(v) for v, _ in counts.most_common(3)))
    return "%d values" % len(counts)


def rows(folder, classes):
    """The lines of the table."""
    global _wanted
    code = Code()
    _wanted = classes or {c for c, (namespace, _) in code.bases.items() if namespace == "Gap::Bec"}
    specs = [os.path.join(folder, "NDMW.IGB")]
    for name in ("NDMW.AFS", "AREA.AFS"):
        archive = os.path.join(folder, name)
        specs += ["%s:%d" % (archive, i) for i in range(igb.entry_count(archive))]
    values, objects, files = {}, collections.Counter(), collections.Counter()
    with multiprocessing.get_context("fork").Pool() as pool:
        for found in filter(None, pool.imap_unordered(read_file, specs, chunksize=8)):
            objects += found[1]
            files.update(found[1].keys())
            for key, (kind, counts) in found[0].items():
                values.setdefault(key, (kind, collections.Counter()))[1].update(counts)
    out = []
    for (cls, name), (kind, counts) in values.items():
        where, start = code.field(cls, name)
        differ = sum(n for value, n in counts.items() if not is_start(value, kind, start))
        # ties are broken by the value, so that the order of the files does not show
        ordered = collections.Counter(dict(sorted(counts.items(), key=lambda item: (-item[1], str(item[0])))))
        out.append([cls, name, kind, where, files[cls], objects[cls], begin(kind, start), differ, summary(kind, ordered)])
    for cls in objects:
        for c in code.lineage(cls):
            for name, start in code.own.get(c, {}).items():
                if (cls, name) not in values:
                    out.append([cls, name, "", c, files[cls], objects[cls], begin("", start), "", "not in the files"])
    return sorted(out, key=lambda row: (row[0], row[1]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("dir")
    ap.add_argument("classes", nargs="*")
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    if a.write and a.classes:
        ap.error("--write takes every class")
    lines = ["\t".join(map(str, row)) for row in rows(a.dir, set(a.classes))]
    if not a.write:
        print("\n".join(["\t".join(HEAD)] + lines))
        return 0
    with open(OUT, "w", encoding="utf-8") as f:
        f.write("# GENERATED by scripts/igb_values.py --write: the fields of the game's own objects in the disc's files.\n# ")
        f.write("\n".join(["\t".join(HEAD)] + lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
