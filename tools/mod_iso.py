#!/usr/bin/env python3
"""mod_iso.py — a copy of your disc image with the changed game on it (`make mod-iso`, docs/changing-the-game.md).

Copies the disc and puts build/mod/<boot file> into the copy. A file that still fits stays where the original is. A
longer one goes to the end of OUTER.DAT, the 200 MB of zeros that fill the disc, which gets shorter by as much: so no
other file moves and the disc keeps its size. Both directories of the disc (ISO 9660 and UDF) are changed. The disc
you supply is only read, and the copy is game data: it stays in build/.

    python3 tools/mod_iso.py [--version GAMEID] [--disc PATH] [--out PATH]
"""
import argparse
import fcntl
import os
import shutil
import struct
import sys

import make_iso
import project
from extract_iso import SECTOR

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FILLER = "OUTER.DAT"
CLONE = 0x40049409              # Linux: share the blocks of a file until one copy changes


def copy(source, target):
    """Copy a disc image; on a file system that can, without writing its gigabytes again."""
    with open(source, "rb") as old, open(target, "wb") as new:
        try:
            fcntl.ioctl(new, CLONE, old.fileno())
            return
        except OSError:
            pass
    shutil.copyfile(source, target)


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


def write_root_record(disc, at, sector, size):
    for offset, value in ((2, sector), (10, size)):
        disc.seek(at + offset)
        disc.write(struct.pack("<I", value) + struct.pack(">I", value))


def crc(data):
    """The checksum of UDF's descriptors (CRC-CCITT)."""
    value = 0
    for byte in data:
        value ^= byte << 8
        for _bit in range(8):
            value = (value << 1 ^ 0x1021 if value & 0x8000 else value << 1) & 0xFFFF
    return value


def write_udf_entry(disc, old_sector, old_size, sector, size, end):
    """Change the UDF entry of the file that is at `old_sector`; the entries stand before the sector `end`. A disc
    without UDF has none."""
    disc.seek(0)
    data = disc.read(end * SECTOR)
    start = next((struct.unpack_from("<I", data, at + 188)[0] for at in range(0, len(data), SECTOR)
                  if struct.unpack_from("<H", data, at)[0] == 5 and data[at + 25:at + 31] in (b"+NSR02", b"+NSR03")), None)
    if start is None:
        return False
    for at in range(start * SECTOR, len(data), SECTOR):
        if struct.unpack_from("<H", data, at)[0] != 261:
            continue
        entry = bytearray(data[at:at + SECTOR])
        extent = 176 + struct.unpack_from("<I", entry, 168)[0]
        held, place = struct.unpack_from("<II", entry, extent)
        if (held, place) != (old_size, old_sector - start):
            continue
        struct.pack_into("<QQ", entry, 56, size, -(-size // SECTOR))
        struct.pack_into("<II", entry, extent, size, sector - start)
        length, = struct.unpack_from("<H", entry, 10)
        struct.pack_into("<H", entry, 8, crc(entry[16:16 + length]))
        entry[4] = sum(entry[:4] + entry[5:16]) & 0xFF
        disc.seek(at)
        disc.write(entry)
        return True
    raise SystemExit("the disc's UDF directory does not have the file at sector %d" % old_sector)


def put(path, boot_file, data):
    """Put `data` into the disc image `path` as its boot file -> its first sector."""
    with open(path, "r+b") as disc:
        at, sector, size = root_record(disc, boot_file)
        first = min(sector, root_record(disc, "SYSTEM.CNF")[1])
        place = sector
        if len(data) > -(-size // SECTOR) * SECTOR:
            filler_at, filler, filler_size = root_record(disc, FILLER)
            needed = -(-len(data) // SECTOR)
            left = filler_size // SECTOR - needed
            if left <= 0:
                raise SystemExit("the program is too long for the space of %s" % FILLER)
            place = filler + left
            write_root_record(disc, filler_at, filler, left * SECTOR)
            write_udf_entry(disc, filler, filler_size, filler, left * SECTOR, first)
        write_root_record(disc, at, place, len(data))
        write_udf_entry(disc, sector, size, place, len(data), first)
        disc.seek(place * SECTOR)
        disc.write(data + bytes(-len(data) % SECTOR))
    return place


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", default=project.DEFAULT_VERSION)
    ap.add_argument("--disc", help="the disc image to copy (default: the *.iso in orig/<GAMEID>/)")
    ap.add_argument("--out", help="the new disc image (default: build/mod/<GAMEID>.iso)")
    a = ap.parse_args(argv)
    boot_file = project.read_config(a.version)["boot_file"]
    folder = os.path.join(ROOT, "build", "mod")
    with open(os.path.join(folder, boot_file), "rb") as fh:
        data = fh.read()
    disc = a.disc or make_iso.find_disc(a.version)
    out = a.out or os.path.join(folder, a.version + ".iso")
    if os.path.exists(out) and os.path.samefile(disc, out):
        raise SystemExit("the output must not be the disc itself")
    copy(disc, out)
    sector = put(out, boot_file, data)
    if make_iso.read_file(out, make_iso.boot_entry(out, boot_file)) != data:
        raise SystemExit("%s: the executable does not read back as written" % out)
    print("%s: your disc with the changed %s (%d bytes, sector %d)" % (os.path.relpath(out, ROOT), boot_file, len(data), sector))
    return 0


if __name__ == "__main__":
    sys.exit(main())
