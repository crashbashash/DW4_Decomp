"""The classes the engine and the game register, read from their headers: base, size and fields.

Every class has a header of its own, include/dw4/<library>/<Class>.h, with its size at the end of the comment before it (`/* What it is for. 32 bytes. */`)
and each field's offset in the comment behind it (`/* +28 */`, which may say more after the number); a source of its own is
scripts/check_reflected_layout.py, which compares both with retail. `load(path)`, of a folder or one header, gives
{class: Class}; `Class.fields` are the class's own fields and `Class.layout` every field of an object, the base classes' first.
A field's metafield class (`kind`) is in data/class-fields.tsv."""

import collections
import glob
import os
import re

INCLUDE = os.path.join("include", "dw4")
HIERARCHY = os.path.join("data", "class-hierarchy.tsv")
CLASSES = os.path.join("data", "classes.tsv")
FIELDS = os.path.join("data", "class-fields.tsv")
AUTHORITATIVE = os.path.join("config", "SLUS-20836", "authoritative-fields.tsv")
_CLASS = re.compile(r"^/\* (?:(?!\*/).)*?\b(\d+) bytes\.? \*/\nclass (\w+)(?: : public [^{\n]+)? \{\n(.*?)^\};", re.M | re.S)
_FIELD = re.compile(r"^    ([A-Za-z_][\w:<>, *&]*?[ *&]+)(\w+)((?:\[\d+\])*);\s*/\* \+(\d+)\b[^\n]*?\*/", re.M)
_KEYWORDS = {"int", "char", "float", "double", "short", "long", "unsigned", "signed", "void", "const", "static", "struct",
             "union", "enum", "default", "case", "switch", "while", "for", "if", "else", "return", "bool", "class"}

Field = collections.namedtuple("Field", "offset name type count kind")   # count: elements of an array, else None
OBJECT_HEADER = (Field(0, "_vtable", "int", None, "igObjectRefMetaField"),
                 Field(4, "_refCount", "unsigned int", None, "igUnsignedIntMetaField"))


class Class:
    def __init__(self, name, size, fields, path, line, lines, namespace):
        self.name, self.size, self.fields, self.path = name, size, fields, path
        self.line, self.lines, self.namespace = line, lines, namespace      # lines: {field: its line in the header}
        self.by_name = {f.name: f for f in fields}
        self.base = None        # the Class it derives from
        self.layout = fields


def identifier(name):
    """A reflected field's name as C++ spells it."""
    out = re.sub(r"\W", "_", name)
    out = "_" + out if out[0].isdigit() else out
    return out + "_" if out in _KEYWORDS else out


def rows(path, columns):
    """The first `columns` cells of each row of a table; none when there is no such file."""
    if not os.path.exists(path):
        return []
    return [line.rstrip("\n").split("\t")[:columns] for line in open(path) if line.strip() and not line.startswith("#")]


def headers(path=INCLUDE):
    """The headers under the folder `path` that declare a registered class; `path` itself when it is a file."""
    if os.path.isfile(path):
        return [path]
    return sorted(name for name in glob.glob(os.path.join(path, "**", "*.h"), recursive=True)
                  if _CLASS.search(open(name, errors="replace").read()))


def bodies(text):
    """[(class, its body)] of the registered classes a header's text declares."""
    return [(m.group(2), m.group(3)) for m in _CLASS.finditer(text)]


def without_classes(text):
    """A header's text without the declarations of registered classes."""
    return _CLASS.sub("", text)


def load(path=INCLUDE, root=None):
    """`root` is the tree whose data/ has the hierarchy and the kinds: two folders above a folder `path`."""
    root = root or os.path.join(os.path.abspath(path), os.pardir, os.pardir)
    kinds = {(cls, field): kind for cls, field, _offset, kind in rows(os.path.join(root, FIELDS), 4)}
    out = {}
    for name in headers(path):
        text = open(name, errors="replace").read()
        for m in _CLASS.finditer(text):
            cls, fields, lines = m.group(2), [], {}
            start = text.count("\n", 0, m.start(3)) + 1
            for f in _FIELD.finditer(m.group(3)):
                count = None
                for n in re.findall(r"\[(\d+)\]", f.group(3)):
                    count = (count or 1) * int(n)
                fields.append(Field(int(f.group(4)), f.group(2), re.sub(r"\s+", " ", f.group(1)).strip(), count,
                                    kinds.get((cls, f.group(2)), "")))
                lines[f.group(2)] = start + m.group(3).count("\n", 0, f.start())
            out[cls] = Class(cls, int(m.group(1)), fields, name, start - 1, lines,
                             "::".join(_scope(text[:m.start()])))
    parents = dict(rows(os.path.join(root, HIERARCHY), 2))
    done = set()

    def finish(cls):
        if cls.name in done:
            return
        done.add(cls.name)
        base = out.get(parents.get(cls.name))
        if cls.name != "igObject" and base is not None and base is not cls:
            finish(base)
            cls.base = base
            cls.layout = base.layout + cls.fields
        else:
            cls.layout = list(OBJECT_HEADER) + [f for f in cls.fields if f.offset >= 8]
    for cls in out.values():
        finish(cls)
    return out


def _scope(text):
    """The namespaces open at the end of `text`, which opens and closes them at the start of a line."""
    scope = []
    for line in text.split("\n"):
        m = re.match(r"namespace (\w+) \{$|extern \"C\" \{$", line)
        if m:
            scope.append(m.group(1))
        elif line.rstrip() == "}" and scope:
            scope.pop()
    return [name for name in scope if name]


class Enums:
    """The enums the headers declare, by the name a class's field gives them."""

    def __init__(self, path, classes):
        self.classes, self.nested, self.free = classes, {}, {}        # nested: {(class, enum): full name}
        for name in glob.glob(os.path.join(path, "**", "*.h"), recursive=True):
            text = open(name, errors="replace").read()
            for m in re.finditer(r"^(?:class|struct) (\w+)[^;{]*\{\n(.*?)^\};", text, re.M | re.S):
                for enum in re.findall(r"^    enum (\w+)", m.group(2), re.M):
                    self.nested[m.group(1), enum] = "::".join(_scope(text[:m.start()]) + [m.group(1), enum])
            for m in re.finditer(r"^enum (\w+)", text, re.M):
                self.free.setdefault(m.group(1), "::".join(_scope(text[:m.start()]) + [m.group(1)]))

    def full_name(self, cls, ctype):
        """The enum `ctype` names in class `cls`, with its scope; empty when it is none."""
        owner, _, name = ctype.rpartition("::")
        if owner:
            return self.nested.get((owner.split("::")[-1], name), "")
        at = self.classes.get(cls)
        while at:
            if (at.name, name) in self.nested:
                return self.nested[at.name, name]
            at = at.base
        return self.free.get(name, "")
