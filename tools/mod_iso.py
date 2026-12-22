#!/usr/bin/env python3
"""mod_iso.py — a copy of your disc image with the changed game on it (`make mod-iso`, docs/changing-the-game.md).

Copies the disc and changes five things in the copy:

  * the program, build/mod/<boot file>. With --data-only the disc keeps its own;
  * the scripts of `lua/` that say something else than the disc's (tools/mod_scripts.py), only for the USA version, whose
    scripts they are;
  * the values and texts of `tables/` that differ from the disc's (tools/mod_tables.py);
  * the pictures of `pictures/` that were painted over (tools/mod_pictures.py);
  * the music of `sounds/` that was replaced (tools/mod_sounds.py).

Whatever gets longer takes room from OUTER.DAT, the 200 MB of zeros that fill the disc: the archives, which stand
before it, from its start, a longer program from its end. So no other file moves and the disc keeps its size. Both
directories of the disc (ISO 9660 and UDF) are changed. The disc you supply is only read, and the copy is game data:
it stays in build/.

    python3 tools/mod_iso.py [--version GAMEID] [--disc PATH] [--out PATH] [--data-only]
"""
import argparse
import fcntl
import os
import shutil
import struct
import sys

import make_iso
import mod_pictures
import mod_scripts
import mod_sounds
import mod_tables
import project
from extract_iso import SECTOR
from mod_archive import Archive, ModError, folder as folder_of, put, root_record

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ARCHIVES = ("AREA.AFS", "NDMW.AFS")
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


def place(disc, name, sector, size, end):
    """Say in both directories that the file `name` is at `sector` now, with `size` bytes."""
    at, old_sector, old_size = root_record(disc, name)
    write_root_record(disc, at, sector, size)
    write_udf_entry(disc, old_sector, old_size, sector, size, end)


def first_file(disc):
    """The sector where the directories end and the files begin."""
    return root_record(disc, "SYSTEM.CNF")[1]


def put_program(disc, boot_file, data):
    """Put `data` into the disc image as its boot file -> its first sector."""
    end = first_file(disc)
    _at, sector, size = root_record(disc, boot_file)
    if len(data) > -(-size // SECTOR) * SECTOR:
        _at, filler, filler_size = root_record(disc, FILLER)
        left = filler_size // SECTOR - -(-len(data) // SECTOR)
        if left <= 0:
            raise SystemExit("the program is too long for the space of %s" % FILLER)
        sector = filler + left
        place(disc, FILLER, filler, left * SECTOR, end)
    place(disc, boot_file, sector, len(data), end)
    disc.seek(sector * SECTOR)
    disc.write(data + bytes(-len(data) % SECTOR))
    return sector


def put_archives(original, disc, changes):
    """Write archives with other files into the disc image, {name of the archive: {number: bytes}}; `original` is the
    image it was copied from. They stand one behind the other, the filler file last."""
    end, moved = first_file(disc), 0
    _at, filler, filler_size = root_record(original, FILLER)
    for name in ARCHIVES:
        _at, sector, size = root_record(original, name)
        following = root_record(original, dict(zip(ARCHIVES, ARCHIVES[1:] + (FILLER,)))[name])[1]
        if following != sector + -(-size // SECTOR):
            raise SystemExit("something stands behind %s on this disc that it must not write over" % name)
        if changes.get(name) or moved:
            longer = put(Archive(original, sector), disc, changes.get(name, {}), sector * SECTOR + moved)
            place(disc, name, sector + moved // SECTOR, size + longer, end)
            moved += longer
            if moved >= filler_size:
                raise SystemExit("the archives are too long for the space of %s" % FILLER)
    place(disc, FILLER, filler + moved // SECTOR, filler_size - moved, end)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", default=project.VERSION)
    ap.add_argument("--disc", help="the disc image to copy (default: the *.iso in orig/<GAMEID>/)")
    ap.add_argument("--out", help="the new disc image (default: build/mod/<GAMEID>.iso)")
    ap.add_argument("--data-only", action="store_true", help="leave the disc's own program on it")
    a = ap.parse_args(argv)
    boot_file = project.read_config(a.version)["boot_file"]
    folder = os.path.join(ROOT, project.build("mod", a.version))
    disc = a.disc or make_iso.find_disc(a.version)
    out = a.out or os.path.join(folder, a.version + ".iso")
    if os.path.exists(out) and os.path.samefile(disc, out):
        raise SystemExit("the output must not be the disc itself")
    os.makedirs(folder, exist_ok=True)
    try:
        with open(disc, "rb") as original:
            scenes = Archive(original, root_record(original, "NDMW.AFS")[1])
            # lua/ has the USA version's scripts, so what differs from another version's need not be anybody's change
            scripts = {} if a.version != project.DEFAULT_VERSION else mod_scripts.changed_scripts(
                scenes, os.path.join(folder, "scripts.json"))
            changes, tables = {"NDMW.AFS": mod_scripts.files(scenes, scripts)}, []
            if os.path.isdir(folder_of("tables", a.version)):
                held = mod_tables.Tables(original, a.version)
                tables, cells, texts = mod_tables.changed_tables(held)
                changes["AREA.AFS"] = mod_tables.new_packs(held, cells, texts)
                if held.shops & cells.keys():
                    shops = changes["NDMW.AFS"].get(mod_tables.SHOPS) or scenes.read(mod_tables.SHOPS)
                    changes["NDMW.AFS"][mod_tables.SHOPS] = mod_tables.with_tables(shops, cells, {})
            sounds = []
            if os.path.isdir(folder_of("sounds", a.version)):
                sounds, pieces = mod_sounds.changed_sounds(scenes, folder_of("sounds", a.version))
                changes["NDMW.AFS"].update(pieces)
            pictures = {}
            if os.path.isdir(folder_of("pictures", a.version)):
                pictures = mod_pictures.changed_pictures(folder_of("pictures", a.version))
            copy(disc, out)
            with open(out, "r+b") as image:
                put_archives(original, image, changes)
                mod_pictures.put_pictures(image, pictures)
                if not a.data_only:
                    with open(os.path.join(folder, boot_file), "rb") as fh:
                        put_program(image, boot_file, fh.read())
    except ModError as error:
        raise SystemExit("mod_iso: %s" % error)
    paths = sorted(os.path.relpath(path, ROOT) for held in scripts.values() for path, _script in held.values())
    paths += ["%s: %d value%s" % (os.path.relpath(path, ROOT), count, "s" * (count > 1)) for path, count in tables]
    paths += [os.path.relpath(path, ROOT) for path, _rgba, _files in pictures.values()]
    paths += sounds
    print("%s: your disc with %s program and %s" % (
        os.path.relpath(out, ROOT), "its own" if a.data_only else "the changed",
        "%d changed file%s" % (len(paths), "s" * (len(paths) > 1)) if paths else "nothing else changed"))
    for path in paths:
        print("    " + path)
    return 0


if __name__ == "__main__":
    sys.exit(main())
