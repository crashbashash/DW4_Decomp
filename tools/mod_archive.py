"""mod_archive.py — write the game's archives and .igb files (`make mod-iso`, docs/changing-the-game.md).

An archive (docs/engine/afs-archives.md) is rewritten inside a disc image. The game keeps only the sizes of its files
and adds them up to find one, so they follow each other without a gap, each at a sector's start, and a longer file moves
all behind it. Of an .igb file (docs/engine/igbinary-format.md) single blocks are replaced and objects added.
"""
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import igb
import project
from extract_iso import SECTOR


class ModError(Exception):
    """What keeps a changed file from being used, one sentence per line."""


def folder(name, version):
    """The folder of files to edit: `name`, or for another version than the repository's a folder in it."""
    return os.path.join(ROOT, name, "" if version == project.DEFAULT_VERSION else version).rstrip(os.sep)


def root_record(disc, name):
    """(where the ISO 9660 record of `name` in the root directory is, its first sector, its size)."""
    disc.seek(16 * SECTOR + 156)
    root = disc.read(34)
    first, size = struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0]
    disc.seek(first * SECTOR)
    data, at = disc.read(size), 0
    while at < len(data):
        if not data[at]:                            # a record does not cross a sector
            at = (at // SECTOR + 1) * SECTOR
            continue
        held = data[at + 33:at + 33 + data[at + 32]].split(b";")[0].decode("ascii", "replace")
        if held == name:
            return first * SECTOR + at, *struct.unpack_from("<I", data, at + 2), *struct.unpack_from("<I", data, at + 10)
        at += data[at]
    raise SystemExit("the disc has no %s" % name)


class Archive:
    """An AFS archive inside a disc image."""

    def __init__(self, image, sector):
        self.image, self.start = image, sector * SECTOR
        image.seek(self.start)
        count, = struct.unpack_from("<I", image.read(8), 4)
        # the last place is that of the list of names and dates behind the files
        self.files = list(struct.iter_unpack("<II", image.read(8 * (count + 1))))

    def read(self, number):
        offset, size = self.files[number]
        self.image.seek(self.start + offset)
        return self.image.read(size)


def put(archive, target, new, start=None):
    """Write the archive with other files, {number: bytes}, into the image `target`, a copy of the one `archive` is
    read from -> how many bytes longer it is than before. `start` is where it begins there, if not at the same place.
    What stands behind it is written over."""
    start = archive.start if start is None else start
    files, moved = [], 0
    if start != archive.start:
        copy(archive.image, archive.start, target, start, archive.files[0][0])
    for number, (offset, size) in enumerate(archive.files):
        at, content = offset + moved, new.get(number)
        if content is not None:
            sectors = -(-len(content) // SECTOR)
            target.seek(start + at)
            target.write(content + bytes(sectors * SECTOR - len(content)))
            moved += (sectors - -(-size // SECTOR)) * SECTOR
            size = len(content)
        elif moved or start != archive.start:
            copy(archive.image, archive.start + offset, target, start + at, -(-size // SECTOR) * SECTOR)
        files.append((at, size))
    target.seek(start + 8)
    target.write(b"".join(struct.pack("<II", *place) for place in files))
    return moved


def copy(source, at, target, to, size):
    source.seek(at)
    target.seek(to)
    while size:
        part = source.read(min(size, 1 << 24))
        target.write(part)
        size -= len(part)


class Changes:
    """What is to be different in an .igb file, `held` (scripts/igb.py)."""

    def __init__(self, held):
        self.held, self.blocks, self.fields, self.added = held, {}, [], []

    def block(self, block):
        """The contents of a memory block, to be changed in place."""
        return self.blocks.setdefault(block.id, bytearray(self.held.bytes(block)))

    def field(self, record, name, value):
        """Another number in a 32-bit field of an object."""
        self.fields.append((self.held.place(record, name), value))

    def named(self, like, name):
        """A new object of the class and pool of `like`, with the name `name` (bytes) -> its number."""
        held, at = self.held, self.held.place(like, "_name")
        old, = struct.unpack_from("<I", held.data, at)
        text = name + bytes(4 - len(name) % 4)
        record = held.data[like.offset:at] + struct.pack("<I", len(text)) + text + held.data[
            at + 4 + old:like.offset + like.size]
        self.added.append((held.index[like.id], record[:4] + struct.pack("<I", len(record)) + record[8:]))
        return len(held.items) + len(self.added) - 1

    def data(self):
        """The changed file."""
        held, entries = self.held, b""
        out, index, count = bytearray(held.data), list(held.index), len(held.entries)
        for at, value in self.fields:
            struct.pack_into("<i", out, at, value)
        for number, content in self.blocks.items():
            if len(content) == held.items[number].size:
                continue
            # several blocks of one size share a directory entry, so another size gets an entry of its own
            entry = held.entries[index[number]]
            copy = bytearray(held.data[entry.offset:entry.offset + entry.size])
            struct.pack_into("<i", copy, held.place(entry, "_memSize") - entry.offset, len(content))
            index[number], count = count, count + 1
            entries += copy
        index += [entry for entry, _record in self.added]
        objects = b"".join(record for _entry, record in self.added)
        memory = bytearray()
        for item in held.items:
            if isinstance(item, igb.Block):
                content = self.blocks.get(item.id)
                memory += (content + bytes(-len(content) % 4) if content is not None and len(content) != item.size else
                           (content or held.bytes(item)) + held.data[item.offset + item.size:
                                                                     item.offset + igb.align4(item.size)])
        head = held.header
        struct.pack_into("<8I", out, 0, head.entry_bytes + len(entries), count, head.class_bytes, head.classes,
                         head.object_bytes + len(objects), head.objects + len(self.added), len(memory), head.blocks)
        parts = []
        for name, at, size in held.sections:
            part = bytes(out[at:at + size])
            parts.append({"entries": part + entries, "objects": part + objects, "memory": bytes(memory),
                          "entry index": struct.pack("<2I%dH" % len(index), 8 + 2 * len(index), len(index), *index)
                          }.get(name, part))
        return bytes(out[:48]) + b"".join(parts)
