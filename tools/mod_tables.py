#!/usr/bin/env python3
"""mod_tables.py — the game's tables and texts as files to edit, and back (`make mod-tables`, docs/changing-the-game.md).

    python3 tools/mod_tables.py [--version GAMEID] [--disc PATH]

writes them from your disc into tables/, tab-separated, a file it finds there stays as it is:

    <table>.tsv             items, enemies, attacks, techniques, shops: a line for each record
    texts/everywhere.tsv    texts that read the same in all stages that have them
    texts/<number>.tsv      the other texts of one stage; the number is its language pack's in AREA.AFS

Europe's game has four languages: a folder for each in texts/, and in the tables a column for each where they differ.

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
from mod_archive import Archive, Changes, ModError, folder, root_record

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import igb
import igb_database

# the languages a version's game shows, by its language packs; the discs have the packs of the others too, unused
LANGUAGES = {"SLUS-20836": ("usa",), "SLES-53405": ("eng", "ger", "spn", "ita"), "SLPS-25453": ("jpn",)}
EVERYWHERE = "everywhere"
SHOPS = 828             # the file of NDMW.AFS with the shops' tables: the Shop Area's
RANGES = {"char": (-128, 127), "short": (-32768, 32767), "int": (-2 ** 31, 2 ** 31 - 1), "bool": (0, 1)}
ESCAPES = {"\\": "\\\\", "\r": "\\r", "\n": "\\n", "\t": "\\t"}


class Tables:
    """What the disc has: `tables` {name: ([(column, kind)], [record])}, `texts` {(language, file): {name: text}}."""

    def __init__(self, disc, version):
        """`disc` is the disc image, open for reading."""
        self.folder, self.languages = folder("tables", version), LANGUAGES[version]
        if len(self.languages) > 1:
            igb_database.accents()
        self.area = Archive(disc, root_record(disc, "AREA.AFS")[1])
        self.scenes = Archive(disc, root_record(disc, "NDMW.AFS")[1])
        _at, sector, size = root_record(disc, "NDMW.IGB")
        disc.seek(sector * SECTOR)
        packs = collections.defaultdict(list)
        for o in igb.File(disc.read(size)).of("igAdxAfsFile"):
            if o.fields["_ptNumber"] == 1:
                packs[(o.name or "").lower()[:8]].append(o.fields["_fileNumber"])
        self.tables = igb_database.tables(igb.File(self.scenes.read(SHOPS)))
        self.shops, self.packs, self.texts, tables = set(self.tables), {}, {}, {}
        for language in self.languages:
            tables[language] = self.read_language(language, sorted(packs[language + "_pack"]))
        # the game leaves out a sign its fonts do not have, and the line ends behind it move: `/` is one of those
        self.signs = {sign for held in self.texts.values() for text in held.values() for sign in text}
        self.columns = {}       # {(table, column of the file): (column on the disc, language or None for all)}
        for name in tables[self.languages[0]]:
            self.tables[name] = self.side_by_side(name, [tables[language][name] for language in self.languages])

    def read_language(self, language, packs):
        """Take in the texts of a language -> its tables."""
        tables, texts, readings = {}, {}, collections.defaultdict(list)
        for number in packs:
            held = igb.File(self.area.read(number))
            tables = tables or igb_database.tables(held)
            texts[number] = {o.name: text_of(held, o) for o in held.of("beUnicodeObj")}
            for name, text in texts[number].items():
                readings[name].append(text)
        common = {name for name, found in readings.items() if len(found) > 1 and len(set(found)) == 1}
        self.packs.update((number, (language, set(held))) for number, held in texts.items())
        self.texts[language, EVERYWHERE] = {name: readings[name][0] for name in sorted(common)}
        for number, held in texts.items():
            own = {name: text for name, text in held.items() if name not in common}
            if own:
                self.texts[language, "%03d" % number] = dict(sorted(own.items()))
        return tables

    def side_by_side(self, table, versions):
        """The table with a column for each language where they differ."""
        columns, out = [], []
        for i, (column, kind) in enumerate(versions[0][0]):
            held = [[record[i] for record in records] for _columns, records in versions]
            if all(values == held[0] for values in held):
                columns.append((column, kind))
                out.append(held[0])
                continue
            for language, values in zip(self.languages, held):
                name = "%s_%s" % (column, language)
                self.columns[table, name] = column, language
                columns.append((name, kind))
                out.append(values)
        return columns, [list(record) for record in zip(*out)]


def text_of(held, o):
    return held.bytes(held.get(o, "_buffer")).decode("utf-16le").split("\0")[0].translate(
        str.maketrans(igb_database.LETTERS))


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
    """(path, name of the key column, {column: kind}, {key: {column: value}}, table or None, (language, file) of texts or None) of
    everything there is to edit."""
    for table, (columns, records) in disc.tables.items():
        # the name first, so that a line says at once what it is
        order = sorted(columns, key=lambda column: not column[0].startswith("NAME"))
        names = [column for column, _kind in columns]
        yield (os.path.join(disc.folder, table + ".tsv"), "line", dict(order),
               {str(i): dict(zip(names, record)) for i, record in enumerate(records)}, table, None)
    for name, texts in disc.texts.items():
        yield (os.path.join(disc.folder, "texts", *name[len(disc.languages) == 1:]) + ".tsv", "name", {"text": "string"},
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
                        added[value] = changes.named(held.items[old], igb_database.as_bytes(value))
                    struct.pack_into("<i", values, 4 * at, added[value])
                else:
                    struct.pack_into("<" + form, values, struct.calcsize(form) * at, value)
    for o in held.of("beUnicodeObj"):
        if o.name in texts:
            changes.block(held.get(o, "_buffer"))[:] = texts[o.name].translate(
                {ord(letter): kanji for kanji, letter in igb_database.LETTERS.items()}).encode("utf-16le") + b"\0\0"
    return changes.data()


def changed_tables(disc):
    """[(path, number of changed values)] and what they change: {table: ...}, {(language, file of texts): {name: text}}."""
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
    out = {}
    for number, (language, names) in disc.packs.items():
        own = dict(texts.get((language, "%03d" % number), {}))
        own.update((name, text) for name, text in texts.get((language, EVERYWHERE), {}).items() if name in names)
        cells = {}
        for table in tables.keys() - disc.shops:
            for (line, column), value in tables[table].items():
                column, only = disc.columns.get((table, column), (column, None))
                if only in (None, language):
                    cells.setdefault(table, {})[line, column] = value
        if cells or own:
            out[number] = with_tables(disc.area.read(number), cells, own)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", default=project.VERSION)
    ap.add_argument("--disc", help="the disc image to read (default: the *.iso in orig/<GAMEID>/)")
    a = ap.parse_args(argv)
    new, kept = 0, 0
    with open(a.disc or make_iso.find_disc(a.version), "rb") as image:
        for path, key, kinds, original, _table, _name in files(Tables(image, a.version)):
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
