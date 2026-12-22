#!/usr/bin/env python3
"""versiontables.py — the address tables of a version other than the USA one.

One source tree builds three versions, and nearly every function and datum is the same in all of them, at another
address. So the tables with addresses in them (symbols, units, unit rows, data names, ...) are kept by hand for the USA
version only, in config/SLUS-20836/. This program writes another version's complete set into build/<GAMEID>/config/ from

  * the USA version's tables,
  * config/<GAMEID>/address-map.tsv: `USA address, address in this version`, one row for each stretch over which the
    difference between the two stays the same. A row holds up to the next one;
  * config/<GAMEID>/<table>: the rows of a table that differ in this version, in the table's own form and with this
    version's addresses. A row replaces the one with its key and is added when there is none: the key is a function's
    or datum's name in symbols.txt and data-names.tsv, elsewhere the address of the row. A name of data-names.tsv
    has its value in the unit rows too: the sizes the linker defines as symbols are no addresses the map could know.

The tables the tools read out of an executable are made from this version's own: the jump tables, the exception
records, the layout, the owners of the data and its shape. The dumps in data/ that name data are translated into
build/<GAMEID>/data/.

Usage (DW4_VERSION names the version; `make` runs it):
  versiontables.py           # write what changed
  versiontables.py --keep    # copy the unit rows measured for this version (tools/whole_file_rows.py --write changes
                             # them in build/<GAMEID>/config/) into config/<GAMEID>/
"""
import argparse
import bisect
import json
import os
import re
import subprocess
import sys

import project

ROOT = project.ROOT
HERE = os.path.dirname(os.path.abspath(__file__))
USA = project.DEFAULT_VERSION
# the version's number for include/dw4/support/version.h; the USA is its default and gets no flag
VERSION_FLAGS = {"SLES-53405": " -DVERSION=VERSION_EUR", "SLPS-25453": " -DVERSION=VERSION_JPN"}
WORD = re.compile(r"\b0x([0-9a-fA-F]{6,8})\b")
SPELLED = re.compile(r"_(00[1-5][0-9a-f]{5})\b")                      # DAT_00585be0: a name that holds an address
COPIED = ("kernel-patches.tsv", "authoritative-fields.tsv")
DUMPS = ("strings.json", "vtables.json", "reflection.json", "vtables-getvtable.json")


class Map:
    """The address map: `at(x)` is where the USA version's address x lies in this version."""

    def __init__(self, rows, image_start, end):
        self.starts = [usa for usa, _here in rows]
        if self.starts[:1] != [image_start] or self.starts != sorted(set(self.starts)):
            raise ValueError("the address map does not run in order from the image's start")
        self.shifts = [here - usa for usa, here in rows]
        self.end = end

    def at(self, address):
        if not self.starts[0] <= address <= self.end:
            return address                              # hardware, the kernel, a size
        return address + self.shifts[bisect.bisect_right(self.starts, address) - 1]

    def name(self, name):
        return SPELLED.sub(lambda m: "_%08x" % self.at(int(m[1], 16)), name)

    def text(self, text):
        """`text` with every hexadecimal address in it translated, in the form it had."""
        def word(m):
            digits = "%0*x" % (len(m[1]), self.at(int(m[1], 16)))
            return "0x" + (digits.upper() if m[1] != m[1].lower() else digits)
        return self.name(WORD.sub(word, text))


def rows(path):
    """The data rows of a table, split at its tabs."""
    if not os.path.exists(path):
        return []
    return [line.rstrip("\n").split("\t") for line in open(path) if line.strip() and not line.startswith("#")]


def read_map(version):
    pairs = [(int(p[0], 16), int(p[1], 16)) for p in rows(os.path.join(ROOT, "config", version, "address-map.tsv"))]
    cfg = project.read_config(USA)
    return Map(pairs, project.numbers(cfg["image"])["start"], project.numbers(cfg["sections"])["end"])


def overlaid(translated, own, key):
    """The rows of `translated` with those of `own` in the place of the row with the same key, or added."""
    kept = {key(row): row for row in own}
    out = [kept.pop(key(row), row) for row in translated]
    return out + list(kept.values())


def place(row):
    """What tells a row of units.tsv or regions.tsv from the others: its address, or the compiler it names."""
    return row[0] if row[0] != "@compiler" else " ".join(row[:2])


def symbol_rows(usa, own, addresses):
    """The symbol map: a changed function's own row gives its size, a function only this version has is a row more."""
    out = [["%08x" % addresses.at(int(p[0], 16)), p[1], addresses.name(p[2])] + p[3:] for p in usa]
    return sorted(overlaid(out, own, lambda row: row[2]), key=lambda row: int(row[0], 16))


def range_rows(usa, addresses, ends):
    """The rows of a table that starts with `lo, hi`. The end of a range is where the next range starts, when the
    USA's is; else it follows from the function that ends the range, whose size may differ (`ends`), or the last byte."""
    starts = {int(row[0], 16) for row in usa}
    out = []
    for row in usa:
        lo, hi = int(row[0], 16), int(row[1], 16)
        end = addresses.at(hi) if hi in starts else ends.get(hi, addresses.at(hi - 1) + 1)
        out.append(["0x%08x" % addresses.at(lo), "0x%08x" % end] + row[2:])
    return out


def unit_row(row, addresses, named):
    """A unit-objects.json row with this version's addresses; `named` holds those of the version's own names."""
    out = dict(row)
    for part in ("data", "emitted", "externals", "duplicates"):
        if part in out:
            out[part] = {addresses.name(name): named.get(name) or "0x%08x" % addresses.at(int(address, 16))
                         for name, address in out[part].items()}
    if "anon" in out:
        out["anon"] = ["0x%08x" % address for address in sorted({addresses.at(int(a, 16)) for a in out["anon"]})]
    return out


def unit_rows(usa, own, addresses, named):
    out = {"0x%08x" % addresses.at(int(owner, 16)): unit_row(row, addresses, named) for owner, row in usa.items()}
    out.update(own)
    return dict(sorted(out.items(), key=lambda item: int(item[0], 16)))


def flagged(row, flags):
    """A units.tsv row whose MWCC unit names the version to version.h."""
    return row if row[3].startswith("ee-gcc") or row[3] == "vuasm" else row[:4] + [row[4] + flags] + row[5:]


def translated(value, addresses):
    """A JSON value with every address in it, keys included, translated."""
    if isinstance(value, dict):
        return {translated(k, addresses): translated(v, addresses) for k, v in value.items()}
    if isinstance(value, list):
        return [translated(v, addresses) for v in value]
    if isinstance(value, str) and re.fullmatch(r"0x[0-9a-fA-F]+", value):
        return addresses.text("0x" + value[2:].rjust(6, "0")) if len(value) < 8 else addresses.text(value)
    return value


def write(path, text):
    """Write `text` when it differs, so that what depends on the file is not made again for nothing."""
    path = os.path.join(ROOT, path)
    if os.path.exists(path) and open(path).read() == text:
        return False
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as fh:
        fh.write(text)
    return True


def load_json(path):
    return json.load(open(path)) if os.path.exists(path) else {}


class Tables:
    """The tables of one version, from the USA's, the map and the version's own rows."""

    def __init__(self, version):
        self.version, self.map = version, read_map(version)

    def usa(self, name):
        return os.path.join(ROOT, project.table(name, USA))

    def own(self, name):
        return os.path.join(ROOT, "config", self.version, name)

    def symbols(self):
        def read(path):
            lines = open(path) if os.path.exists(path) else ()
            return [line.rstrip("\n").split(" ", 3) for line in lines if line.strip() and not line.startswith("#")]
        return symbol_rows(read(self.usa("symbols.txt")), read(self.own("symbols.txt")), self.map)

    def unit_objects(self, own=True):
        return unit_rows(load_json(self.usa("unit-objects.json")),
                         load_json(self.own("unit-objects.json")) if own else {}, self.map,
                         {row[1]: row[0] for row in rows(self.own("data-names.tsv"))})

    def ends(self, symbols):
        """{where the USA version ends a function or its file image: where this version does}."""
        size = {row[2]: int(row[1], 16) for row in symbols}
        ends = {project.numbers(project.read_config(USA)["sections"])["sbss"]:
                project.numbers(project.read_config(self.version)["sections"])["sbss"]}
        for line in open(self.usa("symbols.txt")):
            if not line.startswith("#"):
                va, length, name = line.split()[:3]
                va, length = int(va, 16), int(length, 16)
                ends[va + length] = self.map.at(va) + size[self.map.name(name)]
        return ends

    def units(self, ends):
        """The rows of units.tsv without the version's own: the compilers, then the units in address order."""
        usa = rows(self.usa("units.tsv"))
        units = range_rows([row for row in usa if not row[0].startswith("@")], self.map, ends)
        return ([row for row in usa if row[0].startswith("@")]
                + [flagged(row, VERSION_FLAGS[self.version]) for row in units])

    def write(self):
        """Write every table; the names of those that changed."""
        table = lambda name: project.table(name, self.version)              # noqa: E731
        note = "# GENERATED by tools/versiontables.py from the USA version's; do not edit.\n"
        tabbed = lambda out: note + "".join("\t".join(row) + "\n" for row in out)   # noqa: E731
        symbols = self.symbols()
        files = {"symbols.txt": note + "".join(" ".join(row) + "\n" for row in symbols)}
        ends = self.ends(symbols)
        files["units.tsv"] = tabbed(sorted(overlaid(self.units(ends), rows(self.own("units.tsv")), place),
                                          key=lambda row: (not row[0].startswith("@"), row[0] if row[0][0] != "@" else "")))
        files["regions.tsv"] = tabbed(sorted(
            overlaid(range_rows(rows(self.usa("regions.tsv")), self.map, ends), rows(self.own("regions.tsv")), place)))
        named = [[self.map.text(row[0]), self.map.name(row[1])] + row[2:] for row in rows(self.usa("data-names.tsv"))]
        files["data-names.tsv"] = tabbed(sorted(overlaid(named, rows(self.own("data-names.tsv")), lambda row: row[1])))
        files["compiler-runtime-symbols.tsv"] = self.map.text(open(self.usa("compiler-runtime-symbols.tsv")).read())
        bare = lambda word: "%08x" % self.map.at(int(word, 16))             # noqa: E731
        files["rodata-pools.tsv"] = note + "".join(
            "%s %s %s\n" % (bare(p[0]), bare(p[1]), p[2])
            for p in (row[0].split() for row in rows(self.usa("rodata-pools.tsv"))))
        files["syscalls.txt"] = note + "".join(
            "%s %s\n" % (bare(p[0]), p[1]) for p in (row[0].split(" ", 1) for row in rows(self.usa("syscalls.txt"))))
        files["unit-objects.json"] = json.dumps(self.unit_objects(), indent=2) + "\n"
        for name in COPIED:
            files[name] = open(self.usa(name)).read()
        changed = [name for name, text in files.items() if write(table(name), text)]
        for name in DUMPS:
            text = json.dumps(translated(load_json(os.path.join(ROOT, project.data(name, USA))), self.map)) + "\n"
            if write(project.data(name, self.version), text):
                changed.append(name)
        return changed

    def read_executable(self):
        """The tables the tools read out of this version's executable, and the layout and names made from the rest."""
        elf = project.read_config(self.version)["object"]
        table = lambda name: project.table(name, self.version)              # noqa: E731
        common = ["--elf", elf, "--symbols", table("symbols.txt")]
        for tool, arguments in (
                ("jumptables.py", common + ["--out", table("jumptables.txt"), "--write"]),
                ("exceptions.py", common + ["--out", table("exceptions.txt"), "--write"]),
                ("layout.py", ["--symbols", table("symbols.txt"), "--jumptables", table("jumptables.txt"),
                               "--out", table("layout.txt")]),
                ("../scripts/data_owners.py", ["--out", table("data-owners.tsv")]),
                ("compiler_names.py", ["--symbols", table("symbols.txt"), "--unit-objects", table("unit-objects.json"),
                                       "--write"]),
                ("../scripts/data_layout.py", [])):
            run = subprocess.run([sys.executable, os.path.join(HERE, tool)] + arguments, cwd=ROOT, capture_output=True,
                                 text=True, env=dict(os.environ, DW4_VERSION=self.version))
            if run.returncode:
                raise SystemExit("versiontables: %s failed for %s:\n%s" % (tool, self.version, run.stdout + run.stderr))

    def keep(self):
        """Write the units.tsv and unit-objects.json rows that differ from the translated ones to the version's own
        files; the number of the latter."""
        plain = {place(row): row for row in self.units(self.ends(self.symbols()))}
        own = [row for row in rows(os.path.join(ROOT, project.table("units.tsv", self.version)))
               if plain.get(place(row)) != row]
        write(os.path.relpath(self.own("units.tsv"), ROOT),
              "# The units that differ in this version, and those only it has (tools/versiontables.py --keep).\n"
              + "".join("\t".join(row) + "\n" for row in own))
        plain = self.unit_objects(own=False)
        written = load_json(os.path.join(ROOT, project.table("unit-objects.json", self.version)))
        own = {owner: row for owner, row in written.items() if plain.get(owner) != row}
        write(os.path.relpath(self.own("unit-objects.json"), ROOT), json.dumps(own, indent=2) + "\n")
        return len(own)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--keep", action="store_true", help="keep the unit rows measured for this version")
    a = ap.parse_args(argv)
    if project.VERSION == USA:
        print("versiontables: the tables of %s are kept by hand" % USA)
        return 0
    tables = Tables(project.VERSION)
    if a.keep:
        print("versiontables: %d unit rows of %s kept" % (tables.keep(), project.VERSION))
        return 0
    changed = tables.write()
    if changed or not os.path.exists(os.path.join(ROOT, project.table("layout.txt"))):
        tables.read_executable()
    print("versiontables: %s: %s" % (project.VERSION, "wrote " + ", ".join(changed) if changed else "up to date"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
