#!/usr/bin/env python3
"""mod_pictures.py — the game's pictures as PNG files to paint, and back (`make mod-pictures`, docs/changing-the-game.md).

    python3 tools/mod_pictures.py [--version GAMEID] [--disc PATH]

writes them from your disc into pictures/, each once, though many stages have a copy of the same; a file it finds there
stays as it is. pictures/list.tsv says how large each is and which files of the archives have it.

tools/mod_iso.py compares the PNG files with the list and paints what differs into all of those files. On the disc a
picture has a byte for each pixel and a palette of 256 colours with transparency (docs/engine/textures.md), so size and
number of colours are limited. The files are game data: git ignores the folder.
"""
import argparse
import collections
import csv
import hashlib
import multiprocessing
import os
import re
import struct
import sys
import zlib

import forkpool
import make_iso
import project
from mod_archive import Archive, ModError, folder as folder_of, root_record

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import igb

LIST = "list.tsv"
COLUMNS = ("picture", "width", "height", "colours", "print", "files")
ARCHIVES = ("AREA.AFS", "NDMW.AFS")
Picture = collections.namedtuple("Picture", "labels width height rgba files")
CHANNELS = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}       # of a PNG pixel, by the file's kind of colours


def colours_of(rgba):
    return {rgba[i:i + 4] for i in range(0, len(rgba), 4)}


def fingerprint(width, height, rgba):
    return hashlib.sha1(struct.pack("<2I", width, height) + rgba).hexdigest()


def read_png(path):
    """(width, height, RGBA bytes) of a PNG file. Raises ValueError with what keeps it from being read."""
    with open(path, "rb") as fh:
        data = fh.read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("this is not a PNG file")
    at, chunks = 8, collections.defaultdict(bytes)
    while at + 8 <= len(data):
        size, kind = struct.unpack_from(">I4s", data, at)
        chunks[kind] += data[at + 8:at + 8 + size]
        at += size + 12
    width, height, depth, colours, _method, _filter, interlaced = struct.unpack(">2I5B", chunks[b"IHDR"])
    if interlaced or depth != 8 and not (colours == 3 and depth < 8):
        raise ValueError("save it with 8 bits for each colour and without interlacing")
    channels = CHANNELS[colours]
    stride, step = -(-width * channels * depth // 8), channels
    try:
        rows = zlib.decompress(chunks[b"IDAT"])
    except zlib.error:
        raise ValueError("the PNG file is damaged") from None
    out, above = [], bytes(stride)
    for y in range(height):
        kind, row = rows[y * (stride + 1)], bytearray(rows[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        if kind == 2:
            row = bytearray((a + b) & 255 for a, b in zip(row, above))
        elif kind:
            for i in range(stride):
                left, up = row[i - step] if i >= step else 0, above[i]
                if kind == 4:
                    corner = above[i - step] if i >= step else 0
                    far = abs(up - corner), abs(left - corner), abs(left + up - 2 * corner)
                    guess = left if far[0] <= far[1] and far[0] <= far[2] else up if far[1] <= far[2] else corner
                else:
                    guess = left if kind == 1 else (left + up) // 2
                row[i] = (row[i] + guess) & 255
        above = row
        if depth < 8:
            row = bytearray(row[i * depth // 8] >> (8 - depth - i * depth % 8) & (1 << depth) - 1 for i in range(width))
        out.append(row)
    pixels = b"".join(out)
    if colours == 6:
        return width, height, pixels
    rgba = bytearray(b"\xff" * (4 * width * height))
    if colours == 3:
        alpha = chunks[b"tRNS"].ljust(256, b"\xff")
        for c in range(3):
            rgba[c::4] = pixels.translate(chunks[b"PLTE"].ljust(768, b"\0")[c::3])
        rgba[3::4] = pixels.translate(alpha)
    else:
        for c in range(3):
            rgba[c::4] = pixels[c if colours == 2 else 0::channels]
        if colours == 4:
            rgba[3::4] = pixels[1::2]
    return width, height, bytes(rgba)


def painted(palette, rgba):
    """(a byte for each pixel, the palette) of a picture of at most 256 colours. A colour the old palette has keeps
    its place."""
    entries = [palette[i:i + 4] for i in range(0, len(palette), 4)]
    places, wanted = {colour: i for i, colour in enumerate(entries)}, colours_of(rgba)
    taken = {places[colour] for colour in wanted if colour in places}
    free = (i for i in range(len(entries)) if i not in taken)
    for colour in sorted(wanted - places.keys()):
        places[colour] = i = next(free)
        entries[i] = colour
    return bytes(places[rgba[i:i + 4]] for i in range(0, len(rgba), 4)), b"".join(entries)


def pictures_of(job):
    """[(name, width, height, RGBA bytes, fingerprint)] of a file of the disc."""
    disc, sector, number = job
    with open(disc, "rb") as image:
        data = Archive(image, sector).read(number)
    if not igb.is_igb(data):
        return []
    held, out = igb.File(data), []
    for o in held.of("igImage"):
        picture = held.texture(o)
        if picture:
            out.append((o.fields["_pNameString"], *picture, fingerprint(*picture)))
    return out


def write_pictures(disc, folder):
    """Write every picture that is not in the folder yet, and the list -> (how many written, how many kept)."""
    listed = os.path.join(folder, LIST)
    with open(disc, "rb") as image:
        sectors = {name: root_record(image, name)[1] for name in ARCHIVES}
        jobs = [(name, number) for name in ARCHIVES for number in range(len(Archive(image, sectors[name]).files) - 1)]
    found, new, kept = {}, 0, 0
    with multiprocessing.Pool(forkpool.default_jobs()) as pool:
        for (name, number), held in zip(jobs, pool.imap(pictures_of, [(disc, sectors[n], i) for n, i in jobs], 8)):
            for label, width, height, rgba, mark in held:
                picture = found.setdefault(mark, Picture([], width, height, rgba, []))
                picture.labels.append(label)
                if "%s:%d" % (name, number) not in picture.files[-1:]:
                    picture.files.append("%s:%d" % (name, number))
    os.makedirs(folder, exist_ok=True)
    rows = []
    for mark, picture in found.items():
        # some copies have lost their name
        label = re.sub(r"\.png$", "", next(filter(None, picture.labels), "unnamed"), flags=re.I)
        file = "%s-%s.png" % (re.sub(r"[^\w.-]", "_", label), mark[:6])
        rows.append((file, picture.width, picture.height, len(colours_of(picture.rgba)), mark, " ".join(picture.files)))
        if os.path.exists(os.path.join(folder, file)):
            kept += 1
        else:
            igb.write_png(os.path.join(folder, file), picture.width, picture.height, picture.rgba)
            new += 1
    with open(listed, "w", encoding="utf-8", newline="") as fh:
        out = csv.writer(fh, delimiter="\t", lineterminator="\n")
        out.writerow(COLUMNS)
        out.writerows(sorted(rows, key=lambda row: row[0].lower()))
    return new, kept


def changed_pictures(folder):
    """{fingerprint on the disc: (path, RGBA bytes, its files)} of the PNG files that are not what the list says."""
    listed = os.path.join(folder, LIST)
    if not os.path.exists(listed):
        raise ModError("%s is missing: `make mod-pictures` writes it" % os.path.relpath(listed, ROOT))
    with open(listed, encoding="utf-8", newline="") as fh:
        rows = {row["picture"]: row for row in csv.DictReader(fh, delimiter="\t")}
    out, wrong = {}, []
    for file in sorted(os.listdir(folder)):
        if not file.lower().endswith(".png"):
            continue
        path, row = os.path.join(folder, file), rows.get(file)
        try:
            if row is None:
                raise ValueError("no picture of the game has this name; nothing would show it")
            width, height, rgba = read_png(path)
            mark = fingerprint(width, height, rgba)
            if mark == row["print"]:
                continue
            if (width, height) != (int(row["width"]), int(row["height"])):
                raise ValueError("it is %d x %d and has to be %s x %s: scale it" % (width, height, row["width"],
                                                                                   row["height"]))
            count = len(colours_of(rgba))
            if count > 256:
                raise ValueError("it has %d colours, and 256 are possible: let your program reduce them (in GIMP: Image, "
                                 "Mode, Indexed)" % count)
        except ValueError as error:
            wrong.append("%s: %s" % (os.path.relpath(path, ROOT), error))
            continue
        out[row["print"]] = path, rgba, row["files"].split()
    if wrong:
        raise ModError("\n".join(wrong))
    return out


def put_pictures(image, changed):
    """Paint the pictures into the disc image. Their size stays, so nothing moves."""
    archives = {name: Archive(image, root_record(image, name)[1]) for name in ARCHIVES}
    wanted = {place for _path, _rgba, files in changed.values() for place in files}
    for place in sorted(wanted):
        name, number = place.split(":")
        archive, number = archives[name], int(number)
        held, start = igb.File(archive.read(number)), archive.start + archive.files[number][0]
        for o in held.of("igImage"):
            picture = held.texture(o)
            change = changed.get(fingerprint(*picture)) if picture else None
            if change:
                blocks = held.get(o, "_pImage"), held.get(held.get(o, "_pClut"), "_pData")
                for block, content in zip(blocks, painted(held.bytes(blocks[1]), change[1])):
                    image.seek(start + block.offset)
                    image.write(content)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", default=project.VERSION)
    ap.add_argument("--disc", help="the disc image to read (default: the *.iso in orig/<GAMEID>/)")
    a = ap.parse_args(argv)
    new, kept = write_pictures(a.disc or make_iso.find_disc(a.version), folder_of("pictures", a.version))
    print("pictures/: %d pictures written%s" % (new, ", %d were there and stay as they are" % kept if kept else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
