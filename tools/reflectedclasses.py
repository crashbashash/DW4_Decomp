"""The classes include/dw4/support/reflected.h declares: base, size and fields, read back from the header.

`load(path)` gives {class: Class}; `Class.fields` are the class's own fields and `Class.layout` every field of an
object, the base classes' first. The generator is scripts/gen_type_headers.py; its field comments
(`/* +off Kind */`) are what is parsed here."""

import collections
import os
import re

HEADER = os.path.join("include", "dw4", "support", "reflected.h")
HIERARCHY = os.path.join("data", "class-hierarchy.tsv")
_CLASS = re.compile(r"^/\* handle 0x[0-9a-f]+, \d+ field\(s\), sizeof (\d+) [^*]*\*/\n"
                    r"(class|struct) (\w+)(?: : public [^{\n]+)? \{\n(.*?)^\};", re.M | re.S)
_FIELD = re.compile(r"^    ([A-Za-z_][\w:<>, ]*?[ *&]+)(\w+)((?:\[\d+\])*);\s*/\* \+(\d+)\s+(\w+) \*/", re.M)
_MEMBER = re.compile(r"^\s*(?:static\b|virtual\b|[A-Z_][A-Z0-9_]*\s*\(|[^/;{}\n]*\w\s*\([^;{}\n]*\)\s*(?:const\s*)?[;{])", re.M)

Field = collections.namedtuple("Field", "offset name type count kind")   # count: elements of an array, else None
OBJECT_HEADER = (Field(0, "_vtable", "int", None, "igObjectRefMetaField"),
                 Field(4, "_refCount", "unsigned int", None, "igUnsignedIntMetaField"))


class Class:
    def __init__(self, name, size, converted, fields, members):
        self.name, self.size, self.converted, self.fields, self.members = name, size, converted, fields, members
        self.base = None        # the Class it derives from
        self.layout = fields


def load(path=HEADER, hierarchy=None):
    text = open(path, errors="replace").read()
    out = {}
    for m in _CLASS.finditer(text):
        fields = []
        for f in _FIELD.finditer(m.group(4)):
            count = None
            for n in re.findall(r"\[(\d+)\]", f.group(3)):
                count = (count or 1) * int(n)
            fields.append(Field(int(f.group(4)), f.group(2), re.sub(r"\s+", " ", f.group(1)).strip(), count, f.group(5)))
        body = _FIELD.sub("", m.group(4))
        out[m.group(3)] = Class(m.group(3), int(m.group(1)), m.group(2) == "class", fields, bool(_MEMBER.search(body)))
    parents = {}
    hierarchy = hierarchy or os.path.join(os.path.dirname(os.path.abspath(path)), *[os.pardir] * 3, HIERARCHY)
    if os.path.exists(hierarchy):
        for line in open(hierarchy):
            if line.strip() and not line.startswith("#"):
                cls, base = line.rstrip("\n").split("\t")[:2]
                parents[cls] = base

    done = set()

    def finish(cls):
        if cls.name in done:
            return
        done.add(cls.name)
        base = out.get(parents.get(cls.name))
        if cls.name == "igObject" or not cls.converted:
            cls.layout = list(OBJECT_HEADER) + [f for f in cls.fields if f.offset >= 8]
        elif base is not None and base is not cls:
            finish(base)
            cls.base = base
            cls.layout = base.layout + cls.fields
        else:
            cls.layout = list(OBJECT_HEADER) + cls.fields
    for cls in out.values():
        finish(cls)
    return out
