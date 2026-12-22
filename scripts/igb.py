#!/usr/bin/env python3
"""igb.py: read an igBinary (.igb) file, the format of docs/engine/igbinary-format.md.

A file names its own classes, states the size of every section and record, and numbers its objects and memory blocks, so
it is read from front to back without a search. A file is given by its path, or as an entry of an archive:

    igb.py NDMW.AFS:622                          the sections and how many objects of each class there are
    igb.py NDMW.AFS:622 --classes                the class table, with the fields each class has in the file
    igb.py NDMW.AFS:622 --class beGeneraterData  the objects of a class
    igb.py NDMW.AFS:622 --id 916                 one object or memory block
    igb.py NDMW.AFS:625 --textures               the textures: name, size, image block, palette block
    igb.py NDMW.AFS:625 --texture P12W00.png --png out.png
    igb.py NDMW.AFS:614 --lights                 the lights (igLightAttr)
    igb.py NDMW.IGB --names                      the name, archive and entry of every file the disc's own list names
    igb.py NDMW.AFS --names                      the developers' name of every file of an archive (data/disc-files.tsv)
    igb.py NDMW.AFS --check                      read every .igb file of an archive to its last byte

As a module: `f = igb.read("NDMW.AFS:622")`, then `f.items[id]` is an Object (with `fields` by name) or a Block, and
`f.refs(list_object)` the objects of a list.
"""
import argparse
import collections
import csv
import json
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
REFLECTION = os.path.join(HERE, "..", "data", "reflection.json")
DISC_FILES = os.path.join(HERE, "..", "data", "disc-files.tsv")
COOKIE = 0xFADA
VERSION = 6
HAS_INFO, HAS_EXTERNAL, SHARED_ENTRIES, HAS_POOL_NAMES = 8, 4, 2, 1

Header = collections.namedtuple("Header", "entry_bytes entries class_bytes classes object_bytes objects "
                                          "memory_bytes blocks type_bytes types cookie version")
Class = collections.namedtuple("Class", "name parent slots fields")     # fields: [(type, slot, size)]
Block = collections.namedtuple("Block", "id offset size type")

_SCALARS = {"igBool": "?", "igChar": "b", "igUnsignedChar": "B", "igShort": "h", "igUnsignedShort": "H",
            "igLong": "q", "igUnsignedLong": "Q", "igFloat": "f", "igDouble": "d", "igUnsignedInt": "I",
            "igVec2f": "2f", "igVec3f": "3f", "igVec4f": "4f", "igQuaternionf": "4f", "igMatrix44f": "16f"}


class Object:
    __slots__ = ("id", "cls", "offset", "size", "fields", "types")

    @property
    def name(self):
        return self.fields.get("_name") or ""


def align4(n):
    return (n + 3) & ~3


def entry_count(archive):
    with open(archive, "rb") as f:
        head = f.read(8)
    if head[:4] != b"AFS\0":
        raise SystemExit("%s is not an AFS archive" % archive)
    return struct.unpack_from("<I", head, 4)[0]


def load(spec):
    """The bytes of a file, or of `archive:entry`."""
    path, colon, entry = spec.rpartition(":")
    if not colon or os.path.exists(spec):
        with open(spec, "rb") as f:
            return f.read()
    if int(entry, 0) >= entry_count(path):
        raise SystemExit("%s has no entry %s" % (path, entry))
    with open(path, "rb") as f:
        f.seek(8 + 8 * int(entry, 0))
        offset, size = struct.unpack("<II", f.read(8))
        f.seek(offset)
        return f.read(size)


def developers_names(archive):
    """[(folder, name)] of the files of `NDMW.AFS` or `AREA.AFS`, in their order (docs/engine/afs-archives.md)."""
    with open(DISC_FILES, encoding="utf-8", newline="") as f:
        return [(row["folder"], row["name"]) for row in csv.DictReader(f, delimiter="\t") if row["archive"] == archive]


_reflection = None


def _field_names():
    """{class: [the names of the fields it declares]}; a class has the same names here as in a file."""
    global _reflection
    if _reflection is None:
        with open(REFLECTION) as f:
            classes = json.load(f)["classes"].values()
        _reflection = {c["class"].split("::")[-1]: [x["name"] for x in c["fields"]] for c in classes}
        _reflection["igObject"] = ["_memoryPoolIndex", "_refCount"]
    return _reflection


def is_igb(data):
    return len(data) >= 48 and struct.unpack_from("<I", data, 40)[0] == COOKIE


class File:
    def __init__(self, data):
        if not is_igb(data):
            raise ValueError("not an .igb file")
        self.data = data
        self.header = h = Header(*struct.unpack_from("<12I", data, 0))
        if h.version & 0xFFFF != VERSION:
            raise ValueError("version %d, not %d" % (h.version & 0xFFFF, VERSION))
        flags = h.version >> 28
        self.sections = []                                   # [(name, offset, bytes)]
        self.types = self._read_types(self._section("field types", 48, h.type_bytes))
        at = self._end()
        size, _, count = struct.unpack_from("<3I", data, at)
        self.alignments = self._names(self._section("alignments", at, size) + 12 + 4 * count, count)
        self.classes = self._read_classes(self._section("classes", self._end(), h.class_bytes))
        self.externals = []
        if flags & HAS_EXTERNAL:
            at = self._end()
            size, _, count = struct.unpack_from("<3I", data, at)
            self.externals = self._names(self._section("external files", at, size) + 12 + 4 * count, count)
        self.pool_names = []
        if flags & HAS_POOL_NAMES:
            at = self._end()
            size, count = struct.unpack_from("<2I", data, at)
            self.pool_names = self._names(self._section("pool names", at, size) + 8, count)
        entries = self._read_objects(self._section("entries", self._end(), h.entry_bytes), h.entries)
        if not flags & SHARED_ENTRIES:
            raise ValueError("a file without shared entries")
        at = self._end()
        size, count = struct.unpack_from("<2I", data, at)
        index = struct.unpack_from("<%dH" % count, data, self._section("entry index", at, size) + 8)
        if flags & HAS_INFO:
            self.info_id = struct.unpack_from("<I", data, self._section("info id", self._end(), 4))[0]
        self.objects = self._read_objects(self._section("objects", self._end(), h.object_bytes), h.objects)
        self.items = self._number(entries, index, self._section("memory", self._end(), h.memory_bytes))
        self.entries, self.index = entries, index
        if self._end() != len(data):
            raise ValueError("%d bytes behind the last section" % (len(data) - self._end()))

    # --- sections -----------------------------------------------------------------------------------------------------

    def _section(self, name, at, size):
        self.sections.append((name, at, size))
        return at

    def _end(self):
        return self.sections[-1][1] + self.sections[-1][2]

    def _names(self, at, count):
        out = []
        for _ in range(count):
            end = self.data.index(b"\0", at)
            out.append(self.data[at:end].decode("latin1"))
            at = end + 1
        return out

    def _read_types(self, at):
        count = self.header.types
        text, out = at + 12 * count, []
        for i in range(count):
            size = struct.unpack_from("<I", self.data, at + 12 * i)[0]
            out.append(self.data[text:text + size].split(b"\0")[0].decode("latin1").removesuffix("MetaField"))
            text += size
        return out

    def _read_classes(self, at):
        count = self.header.classes
        text, out = at + 24 * count, []
        for i in range(count):
            size, _major, _minor, fields, parent, slots = struct.unpack_from("<6i", self.data, at + 24 * i)
            name = self.data[text:text + size].split(b"\0")[0].decode("latin1")
            text += size
            out.append(Class(name, parent, slots,
                             [struct.unpack_from("<3H", self.data, text + 6 * k) for k in range(fields)]))
            text += 6 * fields
        if text != self._end():
            raise ValueError("the class table does not fill its section")
        return out

    def slot_name(self, cls, slot):
        """The name of a class's field: the class that declares the slot is the nearest whose parent ends before it."""
        while cls.parent >= 0 and slot < self.classes[cls.parent].slots:
            cls = self.classes[cls.parent]
        own = slot - (self.classes[cls.parent].slots if cls.parent >= 0 else 0)
        names = _field_names().get(cls.name, ())
        return names[own] if own < len(names) else "slot%d" % slot

    def _read_objects(self, at, count):
        data, end, out = self.data, self._end(), []
        layouts = {}
        while at < end:
            index, size = struct.unpack_from("<2I", data, at)
            if index not in layouts:
                cls = self.classes[index]
                layouts[index] = [(self.slot_name(cls, slot), self.types[t], width) for t, slot, width in cls.fields]
            obj = Object()
            obj.id, obj.cls, obj.offset, obj.size = None, self.classes[index].name, at, size
            obj.fields, obj.types = {}, {}
            p = at + 8
            for name, kind, width in layouts[index]:
                obj.types[name] = kind
                if kind == "igString":
                    length = struct.unpack_from("<I", data, p)[0]
                    obj.fields[name] = data[p + 4:p + 4 + length].split(b"\0")[0].decode("latin1") if length else ""
                    p += 4 + length
                    continue
                form = _SCALARS.get(kind)
                if form is not None:
                    value = struct.unpack_from("<" + form, data, p)
                    obj.fields[name] = value[0] if len(value) == 1 else value
                elif width == 4:
                    obj.fields[name] = struct.unpack_from("<i", data, p)[0]
                else:
                    obj.fields[name] = data[p:p + width]
                p += align4(width)
            if p != at + size:
                raise ValueError("%s at 0x%x has %d bytes, its fields %d" % (obj.cls, at, size, p - at))
            out.append(obj)
            at = p
        if len(out) != count:
            raise ValueError("%d records, not %d" % (len(out), count))
        return out

    def _number(self, entries, index, memory):
        objects, items, at = iter(self.objects), [], memory
        for number, k in enumerate(index):
            entry = entries[k]
            if entry.cls == "igMemoryDirEntry":
                size, kind = entry.fields["_memSize"], self.types[entry.fields["_memTypeIndex"]]
                items.append(Block(number, at, size, kind))
                at += align4(size)
            else:
                obj = next(objects)
                obj.id = number
                items.append(obj)
        if at != memory + self.header.memory_bytes:
            raise ValueError("the memory blocks do not fill their section")
        return items

    def place(self, record, field):
        """Where a field of an object or of an entry stands in the file."""
        cls, at = self.classes[struct.unpack_from("<I", self.data, record.offset)[0]], record.offset + 8
        for kind, slot, width in cls.fields:
            if self.slot_name(cls, slot) == field:
                return at
            at += 4 + struct.unpack_from("<I", self.data, at)[0] if self.types[kind] == "igString" else align4(width)
        raise KeyError(field)

    # --- what the numbers stand for ----------------------------------------------------------------------------------

    def ref(self, number):
        """The object or block of a number, None for -1."""
        return None if number is None or number < 0 else self.items[number]

    def get(self, obj, field):
        """What a reference field of an object leads to."""
        return self.ref(obj.fields.get(field))

    def bytes(self, block):
        return self.data[block.offset:block.offset + block.size]

    def words(self, block, form="i"):
        return struct.unpack_from("<%d%s" % (block.size // struct.calcsize("<" + form), form), self.data, block.offset)

    def refs(self, list_object):
        """The objects in a list object; [] without one."""
        block = self.get(list_object, "_data") if list_object is not None else None
        if block is None:
            return []
        return [self.ref(n) for n in self.words(block)[:list_object.fields["_count"]]]

    def of(self, cls, name=None):
        return [o for o in self.objects if o.cls == cls and (name is None or o.name == name)]

    def texture(self, image):
        """An igImage with a palette as (width, height, RGBA bytes), the first row the one at v = 0."""
        f, clut = image.fields, self.get(image, "_pClut")
        if clut is None or self.get(image, "_pImage") is None:
            return None
        palette, pixels = self.bytes(self.get(clut, "_pData")), self.bytes(self.get(image, "_pImage"))
        width, height, stride = f["_px"], f["_py"], f["_bytesPerRow"]
        if stride != width:
            pixels = b"".join(pixels[y * stride:y * stride + width] for y in range(height))
        rgba = bytearray(4 * width * height)
        for channel in range(4):
            rgba[channel::4] = pixels.translate(palette[channel::4])
        return width, height, bytes(rgba)


def read(spec):
    return File(load(spec))


def write_png(path, width, height, rgba):
    def chunk(kind, body):
        body = kind + body
        return struct.pack(">I", len(body) - 4) + body + struct.pack(">I", zlib.crc32(body))
    rows = b"".join(b"\0" + rgba[4 * width * y:4 * width * (y + 1)] for y in range(height))
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))


def check(archive):
    """Every .igb file of the archive reads to its last byte, and every reference is to an object or block of the file."""
    files = bad = 0
    for i in range(entry_count(archive)):
        data = load("%s:%d" % (archive, i))
        if not is_igb(data):
            continue
        files += 1
        try:
            f = File(data)
            for o in f.objects:
                for name, kind in o.types.items():
                    want = {"igObjectRef": Object, "igMemoryRef": Block}.get(kind)
                    if want and o.fields[name] != -1 and not isinstance(f.items[o.fields[name]], want):
                        raise ValueError("%s %d: %s is %d" % (o.cls, o.id, name, o.fields[name]))
        except (ValueError, IndexError, struct.error) as e:
            bad += 1
            print("entry %d: %s" % (i, e))
    print("%s: %d .igb files, %d of them do not read" % (os.path.basename(archive), files, bad))
    return bad == 0


def show_lights(f):
    for light in f.of("igLightAttr"):
        print("%d  %s" % (light.id, ("directional", "point", "spot")[light.fields["_lightType"]]))
        for name, value in light.fields.items():
            if isinstance(value, (tuple, float)):
                print("    %-16s %s" % (name, " ".join("%g" % x for x in (value if isinstance(value, tuple) else (value,)))))


def show_names(f):
    """The files NDMW.IGB, the disc's own list, puts into the two archives."""
    rows = [(("NDMW.AFS", "AREA.AFS")[o.fields["_ptNumber"]], o.fields["_fileNumber"], o.name)
            for o in f.of("igAdxAfsFile") if o.name]
    for archive, entry, name in sorted(rows, key=lambda row: row[:2]):
        print("%s\t%s\t%d" % (name, archive, entry))


def show(f, item):
    if isinstance(item, Block):
        print("%6d  %d bytes of %s at 0x%x  %s" % (item.id, item.size, item.type, item.offset, f.bytes(item)[:32].hex(" ")))
        return
    print("%6d  %s at 0x%x, %d bytes" % (item.id, item.cls, item.offset, item.size))
    for name, value in item.fields.items():
        target = f.ref(value) if item.types[name] in ("igObjectRef", "igMemoryRef") else None
        note = "" if target is None else "  -> %s" % (("%s %s" % (target.cls, target.name)) if isinstance(target, Object)
                                                       else "%d bytes" % target.size)
        print("          %-28s %s%s" % (name, value if not isinstance(value, bytes) else value.hex(), note))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", help="a file, or archive:entry")
    ap.add_argument("--classes", action="store_true")
    ap.add_argument("--class", dest="cls")
    ap.add_argument("--id", type=int)
    ap.add_argument("--textures", action="store_true")
    ap.add_argument("--texture", metavar="NAME")
    ap.add_argument("--png", metavar="OUT")
    ap.add_argument("--lights", action="store_true")
    ap.add_argument("--names", action="store_true")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    if a.check:
        return 0 if check(a.file) else 1
    archive = os.path.basename(a.file).upper()
    if a.names and archive.endswith(".AFS"):
        for entry, (folder, name) in enumerate(developers_names(archive)):
            print("%s\t%s\t%d" % ("/".join(filter(None, (folder, name))), archive, entry))
        return 0
    f = read(a.file)
    if a.classes:
        for i, c in enumerate(f.classes):
            print("%4d  %s%s" % (i, c.name, " : %s" % f.classes[c.parent].name if c.parent >= 0 else ""))
            for kind, slot, size in c.fields:
                print("          %3d  %-28s %s, %d" % (slot, f.slot_name(c, slot), f.types[kind], size))
    elif a.cls:
        for o in f.of(a.cls):
            show(f, o)
    elif a.id is not None:
        show(f, f.items[a.id])
    elif a.textures:
        for o in f.of("igImage"):
            clut = f.get(o, "_pClut")
            print("%-28s %4d x %-4d image %-6d palette %s" % (o.fields["_pNameString"], o.fields["_px"], o.fields["_py"],
                                                             o.fields["_pImage"], clut and clut.fields["_pData"]))
    elif a.lights:
        show_lights(f)
    elif a.names:
        show_names(f)
    elif a.texture:
        image = next((o for o in f.of("igImage") if o.fields["_pNameString"] == a.texture), None)
        if image is None or not a.png:
            ap.error("no such texture" if image is None else "--texture needs --png")
        write_png(a.png, *f.texture(image))
    else:
        for name, at, size in f.sections:
            print("0x%06x  %8d  %s" % (at, size, name))
        for name, n in collections.Counter(o.cls for o in f.objects).most_common():
            print("%8d  %s" % (n, name))
    return 0


if __name__ == "__main__":
    sys.exit(main())
