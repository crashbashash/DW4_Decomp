#!/usr/bin/env python3
"""Every class named in config/typed-scope.tsv is declared in include/dw4/support/reflected.h.

The scope list names a class per function; `FUN` (unnamed helpers) and `bePlayer` (the helper `bePlayer_GetStruct`, no reflected
class) are not classes and are excluded, as docs/engine/typed-game-layer.md records. Exits 1 and lists the classes that are not.
"""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import reflectedclasses  # noqa: E402

NOT_CLASSES = {"FUN", "bePlayer"}


def main():
    scope = set()
    with open(os.path.join(ROOT, "config", "typed-scope.tsv")) as f:
        for line in f:
            if line.strip() and not line.startswith("#"):
                c = line.rstrip("\n").split("\t")[1]
                if c not in NOT_CLASSES and not c.startswith("FUN_"):
                    scope.add(c)
    have = set(reflectedclasses.load(os.path.join(ROOT, reflectedclasses.HEADER)))
    missing = sorted(scope - have)
    print("scope headers: %d in-scope classes, %d declared" % (len(scope), len(scope) - len(missing)))
    if missing:
        print("missing: " + ", ".join(missing))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
