#!/usr/bin/env python3
"""mod_tables.py — the game's tables and texts as files to edit, and back (`make mod-tables`, docs/changing-the-game.md).

    python3 tools/mod_tables.py [--version GAMEID] [--disc PATH]

writes them from your disc into tables/, tab-separated, a file it finds there stays as it is:

    <table>.tsv             items, enemies, attacks, techniques, shops: a line for each record
    texts/everywhere.tsv    texts that read the same in all stages that have them
    texts/<number>.tsv      the other texts of one stage; the number is its language pack's in AREA.AFS

tools/mod_iso.py compares these files with the disc and writes what differs. A table stands in the language pack of
every stage, and a change goes into all of them. The files are game data: git ignores the folder.
"""
import argparse
import collections
import csv
import os
import struct
import sys

import make_iso
import project
from extract_iso import SECTOR
from mod_archive import Archive, Changes, ModError, root_record

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import igb
import igb_database

FOLDER = os.path.join(ROOT, "tables")
EVERYWHERE = "everywhere"
SHOPS = 828             # the file of NDMW.AFS with the shops' tables: the Shop Area's
RANGES = {"char": (-128, 127), "short": (-32768, 32767), "int": (-2 ** 31, 2 ** 31 - 1), "bool": (0, 1)}
ESCAPES = {"\\": "\\\\", "\r": "\\r", "\n": "\\n", "\t": "\\t"}


class Tables:
    """What the disc has: `tables` {name: ([(column, kind)], [record])}, `texts` {file of texts/: {name: text}}."""

    def __init__(self, disc):
        """`disc` is the disc image, open for reading."""
        self.area = Archive(disc, root_record(disc, "AREA.AFS")[1])
        self.scenes = Archive(disc, root_record(disc, "NDMW.AFS")[1])
        _at, sector, size = root_record(disc, "NDMW.IGB")
        disc.seek(sector * SECTOR)
        names = igb.File(disc.read(size)).of("igAdxAfsFile")
        packs = sorted(o.fields["_fileNumber"] for o in names
                       if o.fields["_ptNumber"] == 1 and (o.name or "").lower().startswith("usa_pack"))
        self.tables = igb_database.tables(igb.File(self.scenes.read(SHOPS)))
        self.shops = set(self.tables)
        texts, readings = {}, collections.defaultdict(list)
        for number in packs:
            held = igb.File(self.area.read(number))
            if not self.tables.keys() > self.shops:
                self.tables.update(igb_database.tables(held))
            texts[number] = {o.name: text_of(held, o) for o in held.of("beUnicodeObj")}
            for name, text in texts[number].items():
                readings[name].append(text)
        common = {name for name, found in readings.items() if len(found) > 1 and len(set(found)) == 1}
        self.packs = {number: set(held) for number, held in texts.items()}
        self.texts = {EVERYWHERE: {name: readings[name][0] for name in sorted(common)}}
        for number, held in texts.items():
            own = {name: text for name, text in held.items() if name not in common}
            if own:
                self.texts["%03d" % number] = dict(sorted(own.items()))
        # the game leaves out a sign its fonts do not have, and the line ends behind it move: `/` is one of those
        self.signs = {sign for found in readings.values() for text in found for sign in text}


def text_of(held, o):
    return held.bytes(held.get(o, "_buffer")).decode("utf-16le").split("\0")[0]


def written(value, kind):
    """A value as the cell of a file."""
    if kind == "string":
        return "".join(ESCAPES.get(sign, sign) for sign in value)
    return "%.9g" % value if kind == "float" else str(int(value))


def parsed(cell, kind, signs):
    """The value a cell stands for. Raises ValueError with what is wrong with it."""
    if kind == "string":
        value, rest = "", iter(cell)
        for sign in rest:
            if sign == "\\":
                pair = sign + next(rest, "")
                sign = next((s for s, escape in ESCAPES.items() if escape == pair), None)
                if sign is None:
                    raise ValueError("`%s` means nothing; a backslash is written `\\\\`" % pair)
            if sign not in signs:
                raise ValueError("the sign `%s` is in none of the game's texts" % sign)
            value += sign
        return value
    if kind == "float":
        try:
            return struct.unpack("<f", struct.pack("<f", float(cell)))[0]
        except (ValueError, OverflowError):
            raise ValueError("`%s` is not a number" % cell) from None
    try:
        value = int(cell)
    except ValueError:
        raise ValueError("`%s` is not a whole number" % cell) from None
    low, high = RANGES[kind]
    if not low <= value <= high:
        raise ValueError("%d does not fit: %d to %d" % (value, low, high))
    return value


def write_file(path, header, rows):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="") as fh:
        out = csv.writer(fh, delimiter="\t", lineterminator="\n")
        out.writerow(header)
        out.writerows(rows)


def changed_cells(path, key, kinds, original, signs):
    """{(key, column): value} of the cells of the file `path` that differ from `original`, {key: {column: value}}.
    `key` is the name of the column that says which line it is. Everything wrong with the file is told at once."""
    name, wrong, out, seen = os.path.relpath(path, ROOT), [], {}, set()
    with open(path, encoding="utf-8-sig", newline="") as fh:
        rows = csv.reader(fh, delimiter="\t")
        header = next(rows, [])
        if key not in header or set(header) - {key} - set(kinds) or len(set(header)) != len(header):
            raise ModError("%s line 1: the columns are %s" % (name, ", ".join([key] + list(kinds))))
        for row in rows:
            if not row:
                continue
            where = "%s line %d: " % (name, rows.line_num)
            if len(row) != len(header):
                wrong.append(where + "%d cells, not %d" % (len(row), len(header)))
                continue
            cells = dict(zip(header, row))
            line = cells.pop(key)
            if line not in original or line in seen:
                wrong.append(where + "%s `%s` %s" % (key, line, "is there twice" if line in seen else
                                                     "is not on the disc, and none can be added"))
                continue
            seen.add(line)
            for column, cell in cells.items():
                if cell == written(original[line][column], kinds[column]):
                    continue
                try:
                    value = parsed(cell, kinds[column], signs)
                except ValueError as error:
                    wrong.append(where + "%s: %s" % (column, error))
                    continue
                if value != original[line][column]:
                    out[line, column] = value
    if wrong:
        raise ModError("\n".join(wrong))
    return out


def files(disc):
    """(path, name of the key column, {column: kind}, {key: {column: value}}, table or None, file of texts or None) of
    everything there is to edit."""
    for table, (columns, records) in disc.tables.items():
        # the name first, so that a line says at once what it is
        order = sorted(columns, key=lambda column: column[0] != "NAME")
        names = [column for column, _kind in columns]
        yield (os.path.join(FOLDER, table + ".tsv"), "line", dict(order),
               {str(i): dict(zip(names, record)) for i, record in enumerate(records)}, table, None)
    for name, texts in disc.texts.items():
        yield (os.path.join(FOLDER, "texts", name + ".tsv"), "name", {"text": "string"},
               {key: {"text": text} for key, text in texts.items()}, None, name)


def with_tables(data, tables, texts):
    """The .igb file `data` with other values, `tables` {table: {(line, column): value}}, and `texts` {name: text}."""
    held = igb.File(data)
    changes, added = Changes(held), {}
    for info in held.of("beDBManagerInfo"):
        base = held.get(info, "_dataBase")
        for kind, form in igb_database.KINDS if info.name in tables else ():
            columns = [igb_database.text(o) for o in held.refs(held.get(base, "_%sOffsetList" % kind))]
            for (line, column), value in tables[info.name].items():
                if column not in columns:
                    continue
                values = changes.block(held.get(held.get(base, "_%sData" % kind), "_data"))
                at = len(columns) * int(line) + columns.index(column)
                if form is None:
                    # lines with the same text share an object, so another text gets an object of its own
                    if value not in added:
                        old, = struct.unpack_from("<i", values, 4 * at)
                        added[value] = changes.named(held.items[old], value.encode("cp932"))
                    struct.pack_into("<i", values, 4 * at, added[value])
                else:
                    struct.pack_into("<" + form, values, struct.calcsize(form) * at, value)
    for o in held.of("beUnicodeObj"):
        if o.name in texts:
            changes.block(held.get(o, "_buffer"))[:] = texts[o.name].encode("utf-16le") + b"\0\0"
    return changes.data()


def changed_tables(disc):
    """[(path, number of changed values)] and what they change: {table: ...}, {file of texts: {name: text}}."""
    paths, tables, texts, wrong = [], {}, {}, []
    for path, key, kinds, original, table, name in files(disc):
        if not os.path.exists(path):
            continue
        try:
            own = {sign for cells in original.values() for column, kind in kinds.items() if kind == "string"
                   for sign in cells[column]}
            cells = changed_cells(path, key, kinds, original, disc.signs | own)
        except ModError as error:
            wrong.append(str(error))
            continue
        if cells:
            paths.append((path, len(cells)))
            if table:
                tables[table] = cells
            else:
                texts[name] = {line: text for (line, _column), text in cells.items()}
    if wrong:
        raise ModError("\n".join(wrong))
    return paths, tables, texts


def new_packs(disc, tables, texts):
    """{number: the changed file} of AREA.AFS."""
    everywhere, out = texts.get(EVERYWHERE, {}), {}
    tables = {name: cells for name, cells in tables.items() if name not in disc.shops}
    for number, names in disc.packs.items():
        own = dict(texts.get("%03d" % number, {}), **{name: text for name, text in everywhere.items() if name in names})
        if tables or own:
            out[number] = with_tables(disc.area.read(number), tables, own)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", default=project.DEFAULT_VERSION)
    ap.add_argument("--disc", help="the disc image to read (default: the *.iso in orig/<GAMEID>/)")
    a = ap.parse_args(argv)
    new, kept = 0, 0
    with open(a.disc or make_iso.find_disc(a.version), "rb") as image:
        for path, key, kinds, original, _table, _name in files(Tables(image)):
            if os.path.exists(path):
                kept += 1
                continue
            new += 1
            write_file(path, [key] + list(kinds), ([line] + [written(cells[column], kind) for column, kind in
                                                             kinds.items()] for line, cells in original.items()))
    print("tables/: %d files written%s" % (new, ", %d were there and stay as they are" % kept if kept else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
