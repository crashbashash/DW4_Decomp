#!/usr/bin/env python3
"""igb_database.py: the game's databases (beDataBase: weapons, enemies, techniques ...), and a stage's enemies and drops.

    igb_database.py AREA.AFS:9                            the databases, their columns and sizes
    igb_database.py AREA.AFS:9 enemy                      a database as tab-separated text, a line for each record
    igb_database.py NDMW.AFS:622 --generators             the generators of a stage and what their enemies drop
    igb_database.py NDMW.AFS:622 --generators --json OUT
    igb_database.py NDMW.AFS:774 --pools AREA.AFS:9       the drop lists with chances, and names from a language pack

Entry 9 is the first `usa_pack.igb`, a language pack. Texts are Shift-JIS with the game's own icons among the signs.
The drops of a generator:

    beGeneraterData ._playerDataList -> beGeneraterPlayerData ._itemDataList, ._itemLastDataList
        -> beGeneraterItemData (a drop category) ._dataList -> beGeneraterItemDataOne (_id, _rank, _rate)
"""
import argparse
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import igb  # noqa: E402

KINDS = (("char", "b"), ("short", "h"), ("int", "i"), ("float", "f"), ("bool", "?"), ("string", None))


# In Europe's version the font has Latin letters with accents where Shift-JIS has the first kanji (src/game/beFont.cpp).
LETTERS = {}


def accents():
    """Read and write such letters from now on."""
    with open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "src/game/beFont.cpp")) as fh:
        table = fh.read().split("#if VERSION >= VERSION_EUR", 1)[1].split("#endif", 1)[0]
    branch = [part for part in table.split("#else") if "{0x00e9," in part][0]
    LETTERS.update((bytes.fromhex(code).decode("cp932"), chr(int(sign, 16)))
                   for sign, code in re.findall(r"\{0x(00[0-9a-f]{2}), 0x(8[0-9a-f]{3})\}", branch))


def text(o):
    return "" if o is None else o.name.encode("latin1").decode("cp932", "replace").translate(str.maketrans(LETTERS))


def as_bytes(words):
    """The bytes text() reads as `words`."""
    return words.translate({ord(letter): kanji for kanji, letter in LETTERS.items()}).encode("cp932")


def tables(f):
    """{name: ([column], [record])}. The values of a kind lie record after record, a column beside the other."""
    out = {}
    for info in f.of("beDBManagerInfo"):
        base, columns, parts = f.get(info, "_dataBase"), [], []
        for kind, form in KINDS:
            names = [text(o) for o in f.refs(f.get(base, "_%sOffsetList" % kind))]
            if not names:
                continue
            data = f.get(base, "_%sData" % kind)
            values = f.refs(data) if form is None else f.words(f.get(data, "_data"), form)[:data.fields["_count"]]
            values = [text(v) for v in values] if form is None else values
            columns += [(n, kind) for n in names]
            parts.append([values[i:i + len(names)] for i in range(0, len(values), len(names))])
        out[info.name] = (columns, [[v for part in parts for v in part[i]] for i in range(len(parts[0]))])
    return out


def drops(f, item_list):
    """Each row an item list leads to, once."""
    rows = {row.id: row for category in f.refs(item_list) for row in f.refs(f.get(category, "_dataList"))}
    return [{"id": i, "category": r.name, "itemId": r.fields["_id"], "rank": r.fields["_rank"], "rate": r.fields["_rate"]}
            for i, r in rows.items()]


def generators(f):
    out = []
    for g in f.of("beGeneraterData"):
        players = {p.id: p for p in f.refs(f.get(g, "_playerDataList"))}
        v = g.fields
        out.append({"name": g.name, "enemyId": v["_geneEnemyId"], "pos": [round(x, 3) for x in v["_pos"]],
                    "posIsGlobal": v["_genePosIsGlobal"], "startData": v["_startData"], "startMode": v["_startModeStr"],
                    "fillMode": v["_fillModeStr"], "callLua": v["_callLua"],
                    "drops": [d for _, p in sorted(players.items()) for field in ("_itemDataList", "_itemLastDataList")
                              for d in drops(f, f.get(p, field))],
                    "id": g.id})
    return out


def show_pools(f, databases):
    """Each drop list once: the chance of any drop, then each row's. The first row has a chance of one in 10,000 more."""
    found = tables(igb.read(databases))
    for name, pool in sorted({c.name: c for c in f.of("beGeneraterItemData")}.items()):
        rows = f.refs(f.get(pool, "_dataList"))
        total = sum(r.fields["_rate"] for r in rows)
        print("%s: %.2f%%" % (name, min(total + 1, 10000) / 100 if rows else 0))
        for r in rows:
            columns, records = found[r.name]
            record = records[r.fields["_id"]]
            print("  %6.2f%%  %-8s %-4d %s" % (r.fields["_rate"] / 100, r.name, r.fields["_id"],
                                              record[[c for c, _ in columns].index("NAME")]))


def show_generators(f):
    for g in generators(f):
        print("%-10s enemy %-4d at %s, %s/%s" % (g["name"], g["enemyId"], g["pos"], g["startMode"], g["fillMode"]))
        for d in g["drops"]:
            print("    %-12s item %-4d rank %-3d rate %s" % (d["category"], d["itemId"], d["rank"], d["rate"]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", help="a file, or archive:entry")
    ap.add_argument("name", nargs="?")
    ap.add_argument("--generators", action="store_true")
    ap.add_argument("--json", metavar="OUT", help="with --generators: write them as JSON")
    ap.add_argument("--pools", metavar="LANGUAGE_PACK")
    a = ap.parse_args()
    f = igb.read(a.file)
    if a.pools:
        show_pools(f, a.pools)
        return 0
    if a.generators and a.json:
        with open(a.json, "w") as out:
            json.dump({"file": a.file, "generators": generators(f)}, out, indent=1)
        return 0
    if a.generators:
        show_generators(f)
        return 0
    found = tables(f)
    if a.name is None:
        for name, (columns, records) in found.items():
            print("%s, %d records: %s" % (name, len(records), " ".join("%s:%s" % c for c in columns)))
        return 0
    columns, records = found[a.name]
    print("\t".join(["record"] + [c for c, _ in columns]))
    for i, record in enumerate(records):
        print("\t".join([str(i)] + [str(int(v) if isinstance(v, bool) else v).replace("\n", " / ") for v in record]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
