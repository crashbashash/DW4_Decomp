#!/usr/bin/env python3
"""order.py — what our files have in another order than the original: docs/engine/emitted-functions.md.

  python3 tools/order.py                    how much of each file stands elsewhere in the original
  python3 tools/order.py src/<file>.cpp     each function, text and variable of that file that does, between its
                                            neighbours in the original

Compiles what changed into build/mod/, as `make mod` does, links nothing and writes no table: to see at once what a change to
a source's order does. `python3 tools/modbuild.py --exceptions` measures the table of the link afterwards.
"""
import argparse
import os
import sys
from collections import Counter

import forkpool
import gamelink
import modbuild
import originalplaces
import project
import unitprofiles

ROOT = modbuild.ROOT
VARIABLES = (".bss", ".sbss", ".common")


def shown(section, beside=None):
    """`section` as a person reads it: a text without a name with its first words, and its file unless it is `beside`'s."""
    if section is None:
        return "nothing"
    name, _, number = section.label.partition("~")
    said = gamelink.spoken(name)
    if number:
        text = section.data.split(b"\0")[0]
        printable = text and all(32 <= c < 127 for c in text)
        said = "%s, used by %s" % ('"%s"' % text[:48].decode() if printable else "a table or value", said)
    return said if beside is not None and beside.unit is section.unit else "%s (%s)" % (said, section.unit.name)


def measured(jobs):
    """{kind: (the kept pieces in our order, those that stand elsewhere)} of the whole program."""
    version = project.DEFAULT_VERSION
    config = os.path.join(ROOT, "config", version)
    original = originalplaces.Original(os.path.join(ROOT, project.read_config(version)["object"]))
    rows = modbuild.link_order(os.path.join(config, "link-order.tsv"))
    table = unitprofiles.load(os.path.join(config, "units.tsv"))
    objects = modbuild.compile_all(rows, table, os.path.join(ROOT, "build", "mod", "obj"), jobs)
    exceptions = gamelink.read_exceptions(os.path.join(config, "link-exceptions.tsv"))
    program = gamelink.Program(modbuild.load_units(rows, objects), [r for r in exceptions if r[0] in ("name", "same")])
    program.reach(gamelink.script_names(os.path.join(config, "game.ld")))
    at = originalplaces.Places(original, rows, table, os.path.join(config, "unit-objects.json"),
                               os.path.join(config, "symbols.txt")).of(program)
    return {kind: (sections, list(gamelink.misplaced(sections, at)))
            for kind, sections in program.order().items() if kind != ".exceptix"}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("source", nargs="?", help="a file of config/SLUS-20836/link-order.tsv, with src/ in front")
    ap.add_argument("--jobs", type=int, default=forkpool.default_jobs())
    a = ap.parse_args(argv)
    try:
        kinds = measured(a.jobs)
    except gamelink.LinkError as error:
        print("order: " + str(error), file=sys.stderr)
        return 1
    if a.source is None:
        count = {}
        for kind, (_sections, found) in kinds.items():
            group = 0 if kind in (".text", ".init") else 2 if kind in VARIABLES else 1
            for section, _before, _after in found:
                count.setdefault(section.unit.name, Counter())[group] += 1
        print("functions  texts, tables  variables without a value")
        for name, c in sorted(count.items(), key=lambda pair: (-sum(pair[1].values()), pair[0])):
            print("%9d  %13d  %9d  src/%s" % (c[0], c[1], c[2], name))
        return 0
    name = os.path.relpath(os.path.abspath(a.source), os.path.join(ROOT, "src"))
    if not any(section.unit.name == name for sections, _found in kinds.values() for section in sections):
        ap.error("%s is no file of the link; a fragment (.inc) belongs to the .cpp that includes it" % a.source)
    for kind, (sections, found) in kinds.items():
        own = [row for row in found if row[0].unit.name == name]
        total = sum(section.unit.name == name for section in sections)
        if total:
            print("%s: %d, of which %d stand elsewhere in the original" % (kind, total, len(own)))
        for section, before, after in own:
            print("  %s\n    behind  %s\n    before  %s" % (shown(section, section), shown(before, section), shown(after, section)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
