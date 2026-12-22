#!/usr/bin/env python3
"""readable.py -- the gate `make readable-check`: no more matched functions may fail the readability test than recorded.

It stops source that still makes the right bytes but has gone back to reaching fields by number, or to names and types that
say nothing. The tests are `READABLE_CHECKS` of tools/progress.py, one pass over the matched functions of every file; what they
cannot see is in docs/engine/debt-ratchet.md. No compiler and no game are needed.

config/readable-baseline.tsv holds the functions that fail and the tests each fails. More than recorded is refused, and every
function that is not in the list is named with its file and its tests. Fewer pass, and the new list is worth recording.

    readable.py                                          the gate
    readable.py --list                                   every function that fails
    readable.py --baseline [--allow-increase "<reason>"] records the list; a rise needs the reason, which stays in the file
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress  # noqa: E402

BASELINE = os.path.join(progress.ROOT, "config", "readable-baseline.tsv")
HEAD = """\
# The matched functions that fail the readability test, and the tests each one fails (tools/readable.py, make readable-check).
# Their number may only fall. Record with `make readable-baseline`; a rise needs a reason, kept here as `# rise:`.
"""


def load(path=BASELINE):
    """({function: tests}, [the reasons recorded]) of the baseline, or None when there is none."""
    if not os.path.exists(path):
        return None
    rows, reasons = {}, []
    with open(path) as handle:
        for line in handle:
            if line.startswith("# rise: "):
                reasons.append(line[len("# rise: "):].rstrip("\n"))
            elif line.strip() and not line.startswith("#"):
                name, _, tests = line.rstrip("\n").partition("\t")
                rows[name] = tests
    return rows, reasons


def compare(failed, matched, recorded):
    """(exit code, the lines to print) of the gate; its own line is the last one."""
    if recorded is None:
        return 1, ["readable: no baseline at config/readable-baseline.tsv; record it with make readable-baseline  REFUSED"]
    if not matched:
        return 1, ["readable: data/check-categories.tsv names no matched function; run make check first  REFUSED"]
    rows = recorded[0]
    out = ["readable: new: %s (%s): %s" % (name, os.path.relpath(path, progress.ROOT), ", ".join(tests))
           for name, (path, tests) in sorted(failed.items(), key=lambda row: (row[1][0], row[0])) if name not in rows]
    line = "readable: %d of %d matched functions fail the readability test, baseline %d" % (len(failed), matched, len(rows))
    if len(failed) > len(rows):
        return 1, out + [line + "  REFUSED"]
    if {name: ",".join(tests) for name, (_path, tests) in failed.items()} != rows:
        return 0, out + [line + "  OK, record it with make readable-baseline"]
    return 0, out + [line + "  OK"]


def record(failed, recorded, reason, path=BASELINE):
    """Writes the list; returns the exit code. More functions than recorded need `reason`."""
    before, reasons = recorded or ({}, [])
    if recorded is not None and len(failed) > len(before):
        if not reason:
            print("readable: %d functions fail, %d are recorded; a rise needs --allow-increase \"<reason>\"  REFUSED"
                  % (len(failed), len(before)))
            return 1
        reasons = reasons + ["%d to %d: %s" % (len(before), len(failed), " ".join(reason.split()))]
    with open(path, "w") as handle:
        handle.write(HEAD + "".join("# rise: %s\n" % text for text in reasons) +
                     "".join("%s\t%s\n" % (name, ",".join(failed[name][1])) for name in sorted(failed)))
    print("readable: recorded %d functions in %s" % (len(failed), os.path.relpath(path, progress.ROOT)))
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--baseline", action="store_true")
    parser.add_argument("--allow-increase", metavar="REASON")
    args = parser.parse_args(argv)
    result = progress.readable()
    failed, matched = result["failed"], result["matched_functions"]
    if args.list:
        for name, (path, tests) in sorted(failed.items(), key=lambda row: (row[1][0], row[0])):
            print("%s\t%s\t%s" % (name, os.path.relpath(path, progress.ROOT), ",".join(tests)))
        return 0
    if args.baseline:
        if not matched:
            print(compare(failed, matched, ({}, []))[1][-1])
            return 1
        return record(failed, load(), args.allow_increase)
    code, lines = compare(failed, matched, load())
    print("\n".join(lines))
    return code


if __name__ == "__main__":
    sys.exit(main())
