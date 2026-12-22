#!/usr/bin/env python3
"""
progress.py — the repo's progress numbers, computed from committed files only.

Why a separate tool: `make check` is the oracle, but it needs the retail ELF and the proprietary
compiler, so it cannot run in CI and cannot be run by a reader. This reads what *is* committed —
`config/SLUS-20836/symbols.txt` for the layout, `src/` for what has been decompiled — and writes:

  PROGRESS.md        the detailed page (coverage, size bands, where in the binary, metadata)
  docs/progress.json the same numbers, machine-readable
  README.md          a one-line block between `<!-- progress:start -->` / `<!-- progress:end -->`

A function counts as decompiled when `src/<symbol>.c` or `.cpp` defines it as C/C++. That is the
same set `tools/check.py` reports, and every one of those files was written only after `tools/verify.py`
proved its bytes identical to retail — so the numbers are honest, but they are a *record* of that
verification, not a re-verification. Re-run `make check` to prove it again.

An `asm` body (the retail instructions wrapped in an MWCC `asm` function under `#pragma
optimization_level 0`, see docs/engine/asm-body-matches.md) counts as neither decompiled nor
matched, and asm bodies are reported on their own line. The test is the file's content, not its
folder, so an asm body anywhere under `src/` is one. An owner-approved assembly source, whose
original was written in assembly (docs/engine/assembly-sources.md), is matched: the matched
figures are C/C++ plus those sources, and each figure labelled C/C++ leaves them out.

The output is a pure function of the tree: it carries no date, revision or commit count, so a
re-run with no source changes produces no changes (and `--check` is idempotent).

Usage:
  progress.py                 # print the summary, write nothing
  progress.py --write         # write PROGRESS.md, docs/progress.json, README.md block (`make progress`)
  progress.py --json          # dump docs/progress.json to stdout
  progress.py --check         # exit 1 if the committed outputs are stale (for CI linting)
  progress.py --debt-check    # exit 1 naming each debt counter above config/debt-baseline.json
  progress.py --debt-baseline [--allow-increase "<reason>"]   # re-record the debt floor
"""
import argparse
import bisect
import collections
import functools
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import regions
import units
import inline_asm
from unitprofiles import asm_body_names
import asmsources
import sourceapprovals
import datamap
import kpatch
import srctext
import declarations
import reflectedclasses
import forkpool
import re
import statistics
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYMBOLS = os.path.join(ROOT, "config", "SLUS-20836", "symbols.txt")
SRC = os.path.join(ROOT, "src")
JUMPTABLES = os.path.join(ROOT, "config", "SLUS-20836", "jumptables.txt")
CATEGORIES_TSV = os.path.join(ROOT, "data", "check-categories.tsv")
PROGRESS_MD = os.path.join(ROOT, "PROGRESS.md")
PROGRESS_JSON = os.path.join(ROOT, "docs", "progress.json")
README = os.path.join(ROOT, "README.md")

# The one file-backed section `make link` rebuilds and `tools/linkcheck.py` compares:
# 0x454B00 = 4,541,184 bytes. The loader also maps a zero-initialised `.bss` tail to
# 0x58d280, which the link only allocates, so "fully linked" is measured over the
# section, not over the mapped image.
SECTION_LO, SECTION_HI = 0x100000, 0x100000 + 0x454B00
SECTION_BYTES = SECTION_HI - SECTION_LO
REGIONS = 16
BANDS = [(1, 32), (33, 64), (65, 128), (129, 256), (257, 512), (513, 1024),
         (1025, 4096), (4097, 10 ** 9)]
BAR = 24


def bar(percent, width=BAR):
    """A unicode progress bar for a percentage (0-100)."""
    filled = int(round(percent / 100.0 * width))
    filled = max(0, min(width, filled))
    return "\u2588" * filled + "\u2591" * (width - filled)


def load_symbols():
    out = []
    for ln in open(SYMBOLS):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.split()
        out.append((int(p[0], 16), int(p[1], 16), p[2]))
    return out


def have_src_paths():
    # `src/` holds translation units, so a symbol is resolved by reading the
    # definitions, not by filename (tools/units.py) — `src/lua/api.c` is 47
    # functions and must count as 47, not as one file called `api`.
    return units.scan(SRC)


def have_src():
    return set(have_src_paths())


def is_asm_body(name, path):
    return name in asm_body_names(path)


def named(name):
    """A recovered name, as opposed to an address-derived one (`FUN_<va>`, `thunk_<…>`)."""
    return not name.startswith(("FUN_", "thunk_"))


# Role names are mechanical: the vtable slot number, the class-boilerplate suffixes that the
# reflection records and `tools/apply_names.py` generate for every registered class. They are
# real names, but they say nothing about what the function *does*.
ROLE_NAME_RE = re.compile(
    r"(?:_(?:GetMetaObject|GetVTable|Register|InitFields)|vfunc_\d+)(?:__[0-9a-f]{8})?$")


def semantic_named(name):
    """A recovered name that says what the function does: not an address, not a role name."""
    return named(name) and not ROLE_NAME_RE.search(name)


# ---- verification categories (what `make check` proved about each decompiled unit) ----
# tools/check.py classifies every unit and commits the table as data/check-categories.tsv
# (`va name category diagnostic`). Only `match` is fully verified; the others are code
# bytes identical with a debt still to settle, or not matched at all.
CATEGORY_ORDER = ["match", "code-only", "name-defect", "inventory-gap", "foreign-profile", "unapproved", "asm-body", "assembly",
                  "mismatch", "compile"]
CATEGORY_EXPLAIN = {
    "match": "code bytes, exception metadata and symbol rules all pass; fully verified",
    "code-only": "code bytes identical; exception metadata not reproduced (compile mode or cleanup scope)",
    "name-defect": "code bytes identical; a symbol name is wrong for its address",
    "inventory-gap": "code bytes identical; a reference lands in a symbol-map gap or inside another extent",
    "foreign-profile": "code bytes identical only under a provisional per-function override whose compiler, flags or "
                       "exception mode differ from the unit's profile (config/SLUS-20836/units.tsv; docs/engine/build-profiles.md)",
    "unapproved": "code bytes identical, but the source uses inline `asm` or `volatile` the owner has not approved "
                  "(config/source-approvals.tsv; docs/engine/source-approvals.md)",
    "asm-body": "the retail instructions in an `asm` function: links identically, recovers nothing, counted in no "
                "figure above (docs/engine/asm-body-matches.md)",
    "assembly": "owner-approved assembly, byte-identical: a hand-written `.S` source (config/assembly-sources.tsv), or an "
                "MWCC `asm` function or EE GCC file-scope `__asm__` function with an `asm-function` row "
                "(config/source-approvals.tsv); matched, though not C (docs/engine/assembly-sources.md)",
    "mismatch": "code bytes, size, tables or object shape differ",
    "compile": "does not compile",
}
EXC_REASONS = ["missing", "extra", "differ", "other"]
EXC_EXPLAIN = {
    "missing": "retail keeps an exception record the unit does not produce",
    "extra": "the unit emits exception metadata retail lacks (compiled with exceptions off, or as C)",
    "differ": "both have exception metadata and it differs",
    "other": "the unit's first diagnostic line does not name the exception reason (a deferred duplicate, "
             "or a table/index line comes first); see its row in data/check-categories.tsv",
}


def exc_reason(diagnostic):
    """Which exception-metadata debt a code-only unit carries, read from its diagnostic."""
    d = diagnostic or ""
    if not d.startswith("exception metadata"):
        return "other"
    if "retail keeps no" in d:
        return "extra"
    if "retail keeps an" in d or "emits 0 .exception" in d or "does not reproduce" in d:
        return "missing"
    return "differ"


def load_categories():
    """{va: (category, diagnostic)} from data/check-categories.tsv, or None when absent."""
    if not os.path.exists(CATEGORIES_TSV):
        return None
    out = {}
    for ln in open(CATEGORIES_TSV, errors="replace"):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.rstrip("\n").split("\t")
        if len(p) < 3:
            continue
        out[int(p[0], 16)] = (p[2], p[3] if len(p) > 3 else "-")
    return out


def categorise(matched):
    """The verified/debt split of the decompiled units, or why it is not recorded.

    `matched` is the list of (va, size, name) symbols that have a definition in src/, asm bodies
    included because they have rows too. The
    table must cover exactly those units: a missing file or a row count that differs
    (a check run older or newer than the tree) makes the figures unreliable, so they are
    marked "(categories not recorded)" rather than published.
    """
    rows = load_categories()
    by = {k: dict(functions=0, bytes=0) for k in CATEGORY_ORDER}
    exc = {k: dict(functions=0, bytes=0) for k in EXC_REASONS}
    result = dict(recorded=False, warning=None, by=by, code_only_by_exc=exc, foreign_orphan_bytes=0,
                  fully_verified=dict(functions=0, bytes=0), fully_matched=dict(functions=0, bytes=0),
                  source="data/check-categories.tsv")
    if rows is None:
        result["warning"] = ("data/check-categories.tsv is missing: run `make check` to record the "
                             "verification categories")
        return result
    if len(rows) != len(matched):
        result["warning"] = ("data/check-categories.tsv has %d rows but %d units are decompiled: "
                             "the table is from another tree state; run `make check` to regenerate it"
                             % (len(rows), len(matched)))
        return result
    unknown = 0
    for va, size, _name in matched:
        if va not in rows:
            unknown += 1
            continue
        kind, diagnostic = rows[va]
        if kind not in by:
            by[kind] = dict(functions=0, bytes=0)
        by[kind]["functions"] += 1
        by[kind]["bytes"] += size
        if kind == "code-only":
            r = exc_reason(diagnostic)
            exc[r]["functions"] += 1
            exc[r]["bytes"] += size
        elif kind == "foreign-profile" and "; orphan " in (diagnostic or ""):
            # the override compile emits exception metadata retail lacks: orphan bytes like exc=extra
            result["foreign_orphan_bytes"] += size
    if unknown:
        result["warning"] = ("%d decompiled unit(s) have no row in data/check-categories.tsv: "
                             "run `make check` to regenerate it" % unknown)
        return result
    result["recorded"] = True
    result["fully_verified"] = dict(by["match"])
    result["fully_matched"] = {k: by["match"][k] + by["assembly"][k] for k in ("functions", "bytes")}
    return result


def pct(part, whole):
    return 100.0 * part / whole if whole else 0.0


def covered(spans, start=0):
    """How many bytes from address `start` on the spans [(lo, hi)] hold, a byte in two of them counted once."""
    total = 0
    for lo, hi in sorted(spans):
        lo = max(lo, start)
        if hi > lo:
            total, start = total + hi - lo, hi
    return total


def collect():
    syms = load_symbols()
    paths = have_src_paths()
    approvals = sourceapprovals.load()
    # once per file: a library unit's thousands of members share one answer, and each call stats its fragments
    asm_names = {path: asm_body_names(path) for path in set(paths.values())}
    asm_body_all = [s for s in syms if s[2] in paths and s[2] in asm_names[paths[s[2]]]]
    asm_functions = {s[2] for s in syms
                     if s[2] in paths and ("asm-function", s[2]) in approvals
                     and sourceapprovals.approved_asm_function(paths[s[2]], s[2], approvals)}
    asm_body = [s for s in asm_body_all if s[2] not in asm_functions]
    asm_body_names_set = {s[2] for s in asm_body}
    # an owner-approved assembly source (tools/asmsources.py), or an MWCC `asm` function or an EE GCC
    # unit's file-scope `__asm__` function with an `asm-function` row, is matched, but it is not C: it
    # stays out of `matched` and the C/C++ figures
    assembly = [s for s in syms if s[2] in paths and (asmsources.is_assembly(paths[s[2]])
                                                       or s[2] in asm_functions)]
    have = set(paths) - asm_body_names_set - {s[2] for s in assembly}
    matched = [s for s in syms if s[2] in have]
    cats = categorise(matched + asm_body + assembly)
    if cats["warning"]:
        sys.stderr.write("progress: warning: %s — figures marked (categories not recorded)\n"
                         % cats["warning"])

    total_b = sum(s[1] for s in syms)
    done_b = sum(s[1] for s in matched)
    have_or_assembly = have | {s[2] for s in assembly}
    sizes_done = [s[1] for s in matched + assembly]
    sizes_left = [s[1] for s in syms if s[2] not in have_or_assembly]

    bands = []
    for lo, hi in BANDS:
        b = [s for s in syms if lo <= s[1] <= hi]
        m = [s for s in b if s[2] in have_or_assembly]
        bands.append(dict(lo=lo, hi=hi, total=len(b), matched=len(m),
                          total_bytes=sum(s[1] for s in b),
                          matched_bytes=sum(s[1] for s in m)))

    span = SECTION_HI - SECTION_LO
    regions = []
    for i in range(REGIONS):
        lo = SECTION_LO + span * i // REGIONS
        hi = SECTION_LO + span * (i + 1) // REGIONS
        b = [s for s in syms if lo <= s[0] < hi]
        m = [s for s in b if s[2] in have_or_assembly]
        regions.append(dict(lo=lo, hi=hi, total=len(b), matched=len(m),
                            total_bytes=sum(s[1] for s in b),
                            matched_bytes=sum(s[1] for s in m)))

    biggest = sorted(matched, key=lambda s: -s[1])[:10]

    # ---- recovered metadata, from the committed dumps ----
    meta = {}
    try:
        v = json.load(open(os.path.join(ROOT, "data", "vtables.json")))
        meta["rtti_records"] = len(v.get("rtti", {}))
        meta["vtables"] = len(v.get("vtables", {}))
        meta["vfunc_names"] = len(v.get("names", {}))
    except Exception:
        pass
    try:
        r = json.load(open(os.path.join(ROOT, "data", "reflection.json")))
        c = r.get("counts", {})
        meta["metaobjects"] = c.get("metaobjects")
        meta["classes_with_fields"] = c.get("with_fields")
        meta["fields"] = c.get("fields")
    except Exception:
        pass
    try:
        tabs = {}
        for ln in open(JUMPTABLES):
            if ln.startswith("#") or not ln.strip():
                continue
            p = ln.split()
            tabs.setdefault(int(p[0], 16), []).append(int(p[2], 16))
        meta["table_functions"] = len(tabs)
        meta["tables"] = sum(len(v) for v in tabs.values())
        meta["table_entries"] = sum(sum(v) for v in tabs.values())
    except FileNotFoundError:
        pass
    n_lua = sum(1 for _ in _walk(os.path.join(ROOT, "lua"), ".lua"))
    if n_lua:
        meta["lua_chunks"] = n_lua
    # asm/ is generated from the symbol map and not committed: one unit per symbol
    meta["asm_units"] = len(syms)

    # ---- the data half of the image (`tools/datamap.py`) ----
    # Decomp projects are read on code *and* data. The data headline is the bytes the source
    # defines and `make check` proved equal to retail (`source`); the other kinds say what the
    # rest is from the recovered metadata. `datamap` explains the classification.
    dm = datamap.summarise(datamap.build())
    # libkernl's kernel patches are programs the kernel runs, built from src/sony/libkernl/kpatch/ into their
    # owner files' .data (tools/kpatch.py): their bytes count in the data figures above, their functions in
    # no function figure, and the patches on a line of their own
    patches = kpatch.status()
    kernel_patches = dict(total=len(patches), matched=sum(1 for _p, good, _w in patches if good),
                          awaiting_approval=sum(1 for _p, good, waiting in patches if good and waiting))

    # ---- "fully linked" (what the link step actually emits from source) ----
    # Two numbers are published: *decompiled* (bytes matched) and *fully linked*
    # (bytes inside units so complete that the build links C instead of the asm stub).
    # They differ for a translation-unit build (TP: 12.07 % / 8.12 %, and "100 %
    # decompiled but not fully linked") because a unit's stub can only be dropped when
    # the *whole* unit is done. Here `tools/layout.py` tiles per function, so
    # `tools/linkgen.py` replaces retail one function at a time and the two coincide.
    # Reported anyway, because it is the number a WIP decomp is read on -- and it is
    # *measured* by the link (`make link` prints this same accounting).
    #
    # Two honesty rules. (1) The denominator is the 4,541,184-byte section the link emits
    # and `tools/linkcheck.py` compares, not the 4,772,480-byte mapped image: the `.bss`
    # tail has no bytes, the link only allocates it. (2) An asm body is linked from `src/`, but it is
    # the retail instructions, not recovered C, so it is reported in its own column and
    # never folded into "from C/C++".
    jtbl_b = 0            # compiler-regenerated jump tables of C/C++ owners
    jtbl_asm_b = 0        # jump tables owned by an asm body (its retail words carry them)
    code_laid_b = 0       # the functions' bytes of the layout: the rest of the section is data
    linked_data = []      # [(lo, hi)] data the link places from C: those tables and the units' data
    try:
        for ln in open(os.path.join(ROOT, "config", "SLUS-20836", "layout.txt")):
            if ln.startswith("#") or not ln.strip():
                continue
            p = ln.split()
            if p[2] == "code":
                code_laid_b += int(p[1], 16)
            if p[2] == "jtbl":
                owner = p[4] if len(p) > 4 else ""
                if owner in asm_body_names_set:
                    jtbl_asm_b += int(p[1], 16)
                elif owner in have:
                    jtbl_b += int(p[1], 16)
                    linked_data.append((int(p[0], 16), int(p[0], 16) + int(p[1], 16)))
    except FileNotFoundError:
        pass
    # tools/linkgen.py places every data section a unit verified, whatever debt its code carries
    # (data/check-data.tsv); only what lies inside the linked section counts here
    unlinked = ("mismatch", "compile", "asm-body")
    # A zeroed datum inside the image has no bytes to place there: the link keeps retail's zeros until its source
    # compiles into retail's section
    placed = [(lo, hi, align) for lo, hi, section, kind, align in datamap.check_rows() if kind not in unlinked
              and not (section in (".bss", ".sbss") and lo < SECTION_HI)]
    linked_data += [(lo, hi) for lo, hi, _align in placed if hi <= SECTION_HI]
    # the alignment between what the link places, which its fill makes (linkgen.leave_alignment); what is left is
    # retail data, which `make link` refuses to copy
    linked_functions = {name: kind for name, kind in datamap.categories().items() if kind not in unlinked}
    gaps = datamap.alignment_spans(
        placed + datamap.SECTION_STARTS + datamap.linker_words() + datamap.owned_functions(linked_functions),
        datamap.recorded_zeros(), datamap.recorded_starts())
    data_b = covered(linked_data)
    # the jump tables of one function are one span of the layout, with the alignment between them
    alignment_b = covered(linked_data + [gap for gap in gaps if gap[1] <= SECTION_HI]
                          + [(lo, hi) for lo, hi, _align in datamap.linker_words()]) - data_b
    # behind the section the link allocates the units' zeroed data, up to the end of retail's memory: what neither
    # a unit's data nor the alignment between them covers there is defined by nobody
    zeroed_b = datamap.IMG_HI - SECTION_HI - covered([(lo, hi) for lo, hi, _align in placed] + gaps, SECTION_HI)
    asm_body_b = sum(s[1] for s in asm_body)
    assembly_b = sum(s[1] for s in assembly)
    from_c = done_b + data_b                    # the compiler regenerates the tables and the units' data
    from_asm_body = asm_body_b + jtbl_asm_b
    link = dict(section_bytes=SECTION_BYTES,
                from_c_bytes=from_c, from_c_units=len(matched),
                from_asm_body_bytes=from_asm_body, from_asm_body_units=len(asm_body),
                from_assembly_bytes=assembly_b, from_assembly_units=len(assembly),
                jtbl_bytes=jtbl_b, jtbl_asm_body_bytes=jtbl_asm_b, data_bytes=data_b,
                alignment_bytes=alignment_b, undefined_zeroed_bytes=zeroed_b,
                retail_data_bytes=SECTION_BYTES - code_laid_b - data_b - alignment_b - jtbl_asm_b,
                asm_bytes=total_b - done_b - asm_body_b - assembly_b,
                image_bytes=dm["image_bytes"],
                from_c_pct=round(100.0 * from_c / SECTION_BYTES, 2),
                alignment_pct=round(100.0 * alignment_b / SECTION_BYTES, 2),
                linked_bytes=from_c + assembly_b + alignment_b,
                linked_pct=round(100.0 * (from_c + assembly_b + alignment_b) / SECTION_BYTES, 2),
                from_assembly_pct=round(100.0 * assembly_b / SECTION_BYTES, 2),
                from_asm_body_pct=round(100.0 * from_asm_body / SECTION_BYTES, 2))

    # Deliberately no revision, date or commit count: the outputs must be a function of the CODE
    # state alone, so a push that changes no C produces no diff and the workflow publishes nothing.
    # (A sha in the file would make every push churn one, and leave the operator's next push
    # non-fast-forward.) The workflow puts the revision in its run summary instead.
    # `matched` is a C/C++ definition in src/ whose code bytes are retail's, never an asm body;
    # `fully_verified` is the subset `make check` classifies as `match`, the oracle's count;
    # `fully_matched` adds the approved assembly sources and is the headline. Both are None when
    # the categories are not recorded.
    fv = cats["fully_verified"] if cats["recorded"] else None
    fm = cats["fully_matched"] if cats["recorded"] else None
    d = dict(
        functions=dict(matched=len(matched), total=len(syms),
                       fully_verified=fv["functions"] if fv else None,
                       fully_matched=fm["functions"] if fm else None,
                       named=sum(1 for s in syms if named(s[2])),
                       named_semantic=sum(1 for s in syms if semantic_named(s[2])),
                       named_semantic_matched=sum(1 for s in matched if semantic_named(s[2]))),
        code_bytes=dict(matched=done_b, total=total_b,
                        fully_verified=fv["bytes"] if fv else None,
                        fully_matched=fm["bytes"] if fm else None,
                        asm_body=asm_body_b,
                        functions_asm_body=len(asm_body),
                        assembly=assembly_b,
                        functions_assembly=len(assembly)),
        categories=cats,
        data_bytes=dict(matched=dm["matched_data_bytes"], matched_pct=dm["matched_data_pct"],
                        alignment=dm["alignment_data_bytes"], alignment_pct=dm["alignment_data_pct"],
                        owned=dm["matched_data_bytes"] + dm["alignment_data_bytes"], owned_pct=dm["owned_data_pct"],
                        kind_mismatch=dm["kind_mismatch_bytes"],
                        identified=dm["identified_data_bytes"],
                        start_only=dm["start_only_data_bytes"], start_only_pct=dm["start_only_data_pct"],
                        total=dm["data_bytes"],
                        pct=dm["identified_data_pct"], kinds=dm["kinds"]),
        link=link,
        kernel_patches=kernel_patches,
        median_size=dict(matched=int(statistics.median(sizes_done)) if sizes_done else 0,
                         unmatched=int(statistics.median(sizes_left)) if sizes_left else None),
        bands=bands, regions=regions,
        largest=[dict(va="0x%08x" % s[0], size=s[1], name=s[2]) for s in biggest],
        metadata=meta,
    )
    # The slowest parts read only committed files: they run side by side in forked workers (tools/forkpool.py).
    clear, (inline,) = readable(syms, paths, others=(inline_asm.counts,))
    d["debt"] = debt_summary(d, syms, matched, asm_body, paths, inline)
    d["readable"] = dict(functions=clear["functions"], bytes=clear["bytes"],
                         matched_functions=clear["matched_functions"], failing=clear["failing"])
    return d


# ---- the debt ratchet: every debt counter may only go down -------------------------------
# Each counter is read from committed files alone (no compiler, no game), so the gate can run
# anywhere. The recorded floor lives in config/debt-baseline.json; `--debt-check` fails when
# a counter rises above it, `--debt-baseline` re-records it and refuses an increase unless
# `--allow-increase "<reason>"` is given, in which case the reason is stored next to the
# value. docs/engine/debt-ratchet.md explains each counter.
DEBT_BASELINE = os.path.join(ROOT, "config", "debt-baseline.json")
M2C_IDIOM_RE = re.compile(r"\b(?:temp_\w+|var_\w+|arg[0-9])\b")
FUN_DAT_RE = re.compile(r"\b(?:FUN|DAT)_[0-9a-fA-F]{6,8}\b")

# (counter, explanation) in report order; the value of every counter is an int or None when
# its source is unavailable (which `--debt-check` treats as a failure, never as zero).
DEBT_COUNTERS = [
    ("code_only.functions", "units whose code bytes match but exception metadata is unproven (data/check-categories.tsv)"),
    ("code_only.bytes", "code bytes of those units"),
    ("code_only.missing.functions", "code-only: retail keeps an exception record the unit does not produce"),
    ("code_only.missing.bytes", "bytes of those"),
    ("code_only.extra.functions", "code-only: the unit emits exception metadata retail lacks"),
    ("code_only.extra.bytes", "bytes of those"),
    ("code_only.differ.functions", "code-only: both have exception metadata and it differs"),
    ("code_only.differ.bytes", "bytes of those"),
    ("code_only.other.functions", "code-only: the diagnostic line does not name the exception reason"),
    ("code_only.other.bytes", "bytes of those"),
    ("name_defect.functions", "code bytes match, a symbol name is wrong for its address"),
    ("name_defect.bytes", "bytes of those"),
    ("inventory_gap.functions", "code bytes match, a reference lands in a symbol-map gap or inside another extent"),
    ("inventory_gap.bytes", "bytes of those"),
    ("mismatch.functions", "decompiled units whose bytes differ from retail"),
    ("mismatch.bytes", "bytes of those"),
    ("compile.functions", "decompiled units that do not compile"),
    ("compile.bytes", "bytes of those"),
    ("asm_body.functions", "functions kept as an `asm` body (content classification)"),
    ("asm_body.bytes", "bytes of those"),
    ("inline_asm.other", "`asm` statements other than `sync` and `ei` without an owner's approval row for each function they reach (tools/inline_asm.py)"),
    ("unmatched.functions", "functions in the layout with no definition in src/"),
    ("unmatched.bytes", "bytes of those"),
    ("struct.a", "struct-report groups: same view name, clashing layouts across units (scripts/check_struct_conflicts.py)"),
    ("struct.b", "struct-report groups: receiver view disagrees with the reflected class"),
    ("struct.c", "struct-report groups: offset-named member whose number is not its offset"),
    ("m2c_idiom.units", "source files (asm bodies excluded) still carrying decompiler names: `temp_*`, `var_*` or `argN`"),
    ("fun_dat_refs", "FUN_/DAT_-named references in matched units' code (comments and strings excluded, definitions subtracted)"),
    ("foreign_profile.functions", "code bytes match only under a provisional per-function override that differs from the unit's profile in config/SLUS-20836/units.tsv (data/check-categories.tsv)"),
    ("foreign_profile.bytes", "bytes of those"),
    ("unapproved.functions", "code bytes match, but the source uses inline `asm` or `volatile` with no owner approval (config/source-approvals.tsv)"),
    ("unapproved.bytes", "bytes of those"),
    ("orphan.bytes", "exception-metadata orphan bytes: code-only `extra` + `differ` bytes, plus foreign-profile units whose override emits metadata retail lacks"),
    ("inventory.unsymbolised_bytes", "instruction-shaped bytes in layout `data` units that no symbol owns (data/inventory-scan.tsv, scripts/inventory_scan.py)"),
    ("profile_split.units", "units whose compiler, optimisation level, -sdatathreshold or -inline setting differs from their library's main profile (config/SLUS-20836/units.tsv; a library was one build)"),
    ("profile_split.bytes", "bytes of those"),
    ("opt_pragma.statements", "optimiser, inlining, code-generation and data pragmas in src/ (`peephole`, `optimize_for_size`, `schedule`, `pool_strings`, ...; docs/engine/mwcc-pragmas.md): a flag change written in the source"),
    ("decl.local_externs", "declarations, in a unit's own text (its file, its `.inc` fragments, a header only it includes), of a symbol another unit defines; FUN_/DAT_ placeholders, assembly symbols one unit uses, and copies the owner approved (`local-decl` rows, config/source-approvals.tsv) are exempt (tools/declarations.py)"),
    ("decl.varargs", "prototypes that leave out a symbol's parameters: `(...)` unless the C definition is variadic (counted with no C definition too), or a C `()` for a definition that takes parameters"),
    ("decl.type_conflicts", "declarations whose type differs from the symbol's C definition: data type, array against scalar, return type, parameters"),
    ("decl.header_conflicts", "symbols declared in two or more headers that disagree on the type"),
    ("decl.named_placeholders", "`FUN_<va>`/`DAT_<va>` identifiers in src/ and include/ whose address config/SLUS-20836/symbols.txt or data-names.tsv names: a copy of a named symbol the build binds by address and a rename passes by"),
    ("decl.member_conflicts", "members defined out of their class (`T Class::name(...) {`) that no declaration in the class body states the same way: parameters, constness, return or data type, or another view of the class declaring the name otherwise (tools/declarations.py)"),
    ("free_methods.functions", "functions of C++ units written as `<Class>_<Method>` free functions with C linkage, for a class reflection names, where the original was most likely a member function"),
    ("free_methods.bytes", "bytes of those"),
    ("vfunc_slots.functions", "virtual methods known only by their slot (`Gap__<Lib>__<Class>__vfunc_N`)"),
    ("virtual_views.types", "stand-in classes for virtual dispatch (`…DispatchView`, `DW4VC_*`) instead of the real class declarations"),
    ("virtual_views.slots", "placeholder virtual slots in stand-in classes (`virtual void d21();`, `vX(...)`)"),
    ("boilerplate.functions", "reflection plumbing written out as function definitions (`<Class>_GetMetaObject`, `_Register`, `_EnsureRegistered`, `_InitFields`, `_GetVTable`, `_GetMeta`, ...) where the kit generates it with its declare/define macros"),
    ("reflected.untyped_refs", "object-reference fields include/dw4/support/reflected.h types as `int` instead of a typed reference"),
    ("layout.tail_fragments", "`.inc` fragments of src/ named `_tail` after how the work was split, not after the original's per-class files"),
    ("matching_constructs", "`matching construct` comments in src/: shapes chosen from the compiler's output, not from evidence of the original"),
    ("views.local", "local `…View` structs standing in for real types (dispatch views counted apart)"),
    ("members.offset_named", "struct members still named by offset (`fNN`) in src/ and include/"),
    ("link.retail_data.bytes", "data bytes no unit defines, which `make link` would have to copy from retail and refuses "
                               "(tools/linkgen.py prints the same number)"),
    ("link.undefined_zeroed.bytes", "bytes of the `.bss` behind the linked section that no unit's data covers "
                                    "(tools/linkgen.py prints the same number)"),
    ("strings.externs", "strings declared as `text_…` externs instead of written as literals"),
]


# Readability is a separate job from matching, so these are tracked and never refuse a change. The free-method and
# source-accuracy counters measure how far the matched code is from the original's form (member functions, class
# declarations, the kit's macros, per-class files); they refuse nothing until the owner rules on those conventions.
READABILITY_COUNTERS = {"m2c_idiom.units", "fun_dat_refs",
                        "free_methods.functions", "free_methods.bytes", "vfunc_slots.functions",
                        "virtual_views.types", "virtual_views.slots", "boilerplate.functions",
                        "reflected.untyped_refs", "layout.tail_fragments", "matching_constructs",
                        "views.local", "members.offset_named", "strings.externs"}

# The debt counters tools/check.py's category table (data/check-categories.tsv) gives: per category, the
# code-only units per exception reason, and the orphan bytes. A table from another tree state leaves them unknown.
CATEGORY_KINDS = (("code-only", "code_only"), ("name-defect", "name_defect"), ("inventory-gap", "inventory_gap"),
                  ("foreign-profile", "foreign_profile"), ("unapproved", "unapproved"), ("mismatch", "mismatch"),
                  ("compile", "compile"))
CATEGORY_COUNTERS = frozenset(["%s.%s" % (key, what) for _kind, key in CATEGORY_KINDS for what in ("functions", "bytes")]
                              + ["code_only.%s.%s" % (r, what) for r in EXC_REASONS for what in ("functions", "bytes")]
                              + ["orphan.bytes", "link.retail_data.bytes", "link.undefined_zeroed.bytes"])

_DISPATCH_VIEW = re.compile(r"\b(?:struct|class)\s+(?:\w*DispatchView\w*|DW4VC_\w+)\s*(?::[^{;]*)?\{")
_SLOT_PLACEHOLDER = re.compile(r"\bvirtual\s+[\w\s\*&]+?\b(?:d\d+|vX)\s*\(")
_BOILERPLATE_DEF = re.compile(r"\b\w+_(?:GetMetaObject|GetOrCreateMetaObject|GetMetaObjectFunction|GetPublishedMetaObject|"
                              r"Register|EnsureRegistered|InitFields|GetVTable|GetMeta)\s*\([^;{)]*\)\s*\{")
_LOCAL_VIEW = re.compile(r"\b(?:struct|class)\s+(?!\w*DispatchView)\w+View(?![a-z])\w*\s*(?::[^{;]*)?\{")
_OFFSET_MEMBER = re.compile(r"\bf\d+\s*(?:\[[^\]]*\]\s*)*;")
_TEXT_EXTERN = re.compile(r"\bextern\b[^;{}]*\bchar\s+text_\w+\s*\[\s*\]")


def source_accuracy():
    """{counter: n} for the source-accuracy counters, read from src/ (stock src/third_party/ aside) and include/dw4/."""
    c = dict.fromkeys(("virtual_views.types", "virtual_views.slots", "boilerplate.functions", "layout.tail_fragments",
                       "matching_constructs", "views.local", "members.offset_named", "strings.externs"), 0)
    reflected = os.path.join(ROOT, "include", "dw4", "support", "reflected.h")
    for top in (SRC, os.path.join(ROOT, "include", "dw4")):
        for root, _dirs, files in os.walk(top):
            if os.sep + "third_party" in root:
                continue
            for f in files:
                if not f.endswith((".c", ".cpp", ".h", ".inc", ".hpp")) or f.startswith("dw4u_"):
                    continue
                path = os.path.join(root, f)
                if os.path.abspath(path) == os.path.abspath(reflected):
                    continue
                raw = open(path, errors="replace").read()
                code = srctext.strip_comments_and_strings(raw)
                if f.endswith(".inc") and "_tail" in f:
                    c["layout.tail_fragments"] += 1
                c["matching_constructs"] += raw.count("matching construct")
                c["virtual_views.types"] += len(_DISPATCH_VIEW.findall(code))
                c["virtual_views.slots"] += len(_SLOT_PLACEHOLDER.findall(code))
                c["boilerplate.functions"] += len(_BOILERPLATE_DEF.findall(code))
                c["views.local"] += len(_LOCAL_VIEW.findall(code))
                c["members.offset_named"] += len(_OFFSET_MEMBER.findall(code))
                c["strings.externs"] += len(_TEXT_EXTERN.findall(code))
    try:
        c["reflected.untyped_refs"] = untyped_refs(reflectedclasses.load(reflected))
    except OSError:
        c["reflected.untyped_refs"] = None
    return c


def untyped_refs(classes):
    """Object-reference fields the `classes` of reflected.h still declare as an `int`."""
    return sum(1 for cls in classes.values() for f in cls.fields
               if f.kind == "igObjectRefMetaField" and f.type == "int" and f.offset != 0)


def method_shaped(syms, paths, classes):
    """(free functions, their bytes, slot-named virtuals) among the definitions in C++ units: a free function is
    named `<Class>_<Method>` for one of `classes` (any `_`-separated prefix) and defined under that name, not as a
    member function (the compiler name a whole-file row gives it, `setVisualContext__10igRendererFP15igVisualContext`,
    demangles to a member); a virtual is `Gap__*__vfunc_N`."""
    free = size = slots = 0
    for _va, n, name in syms:
        path = paths.get(name)
        if not path or not path.endswith(".cpp"):
            continue
        if name.startswith("Gap__") and "__vfunc_" in name:
            slots += 1
            continue
        if member_class(units.unitobjects.source_name(name)) is not None:
            continue
        cuts = [i for i, ch in enumerate(name) if ch == "_" and 0 < i < len(name) - 1]
        if "__" not in name and any(name[:i] in classes for i in cuts):
            free += 1
            size += n
    return free, size, slots


def member_class(compiled):
    """The class of a compiler name that names a member function (`setVisualContext__10igRendererFP15igVisualContext`
    -> 'igRenderer'), else None (a plain symbol, or a mangled free function such as `igRelease__FP8igObject`)."""
    member = demangle_member(compiled)
    return member[0] if member else None


def reflected_classes():
    """The class names include/dw4/support/reflected.h defines."""
    try:
        return set(reflectedclasses.load(os.path.join(ROOT, reflectedclasses.HEADER)))
    except OSError:
        return None


def _unit_files(paths, asm_body_names):
    """The distinct source files of the matched units, minus files that are asm bodies only."""
    files = {}
    for name, path in paths.items():
        files.setdefault(path, set()).add(name)
    return {p: names for p, names in files.items() if not names <= asm_body_names}


def debt_struct_counts():
    """(a)/(b)/(c) group counts from scripts/check_struct_conflicts.py, or None if it cannot run."""
    try:
        sys.path.insert(0, os.path.join(ROOT, "scripts"))
        import check_struct_conflicts as csc
        import glob
        reflected = csc.parse_reflected(os.path.join(ROOT, "include", "dw4", "support", "reflected.h"))
        src, inc = os.path.join(ROOT, "src"), os.path.join(ROOT, "include", "dw4")
        files = sorted(glob.glob(os.path.join(src, "**", "*.c"), recursive=True)
                       + glob.glob(os.path.join(src, "**", "*.cpp"), recursive=True)
                       + glob.glob(os.path.join(src, "**", "*.inc"), recursive=True)
                       + [f for f in glob.glob(os.path.join(inc, "**", "*"), recursive=True) if os.path.isfile(f)])
        files = [f for f in files if "/asmbody/" not in f and not os.path.basename(f).startswith("dw4u_")
                 and os.path.abspath(f) != os.path.abspath(os.path.join(inc, "support", "reflected.h"))]
        views = csc.collect(files, reflected)
        sink = []
        return dict(a=csc.report_a(views, sink, reflected), b=csc.report_b(views, reflected, sink), c=csc.report_c(views, sink))
    except Exception as exc:               # the report is optional input; say so, do not fake zeros
        sys.stderr.write("progress: warning: struct report unavailable (%s)\n" % exc)
        return None


# Every pragma b52 accepts that changes the code or data the compiler emits (the names of its pragma table,
# checked with `#pragma warn_illpragma on`), except the free (`push`, `pop`, `cplusplus`) and runtime
# (`exception_*`) ones: docs/engine/mwcc-pragmas.md. A name b52 does not know (`scheduling`, `opt_peephole`)
# is ignored by the compiler and is not counted.
OPT_PRAGMAS = frozenset((
    # the optimiser
    "optimization_level optimize_for_size global_optimizer peephole "
    "opt_classresults opt_common_subs opt_loop_invariants opt_propagation opt_unroll_loops opt_lifetimes "
    "opt_strength_reduction opt_strength_reduction_strict opt_dead_code opt_dead_assignments opt_vectorize_loops "
    "opt_pointer_analysis opt_scalarize opt_prelinearize opt_treetransformation opt_arithtransformation "
    "opt_rebuildconditionals opt_rebuildlogicals opt_generateconditionalassignments opt_removeemptyloops "
    "opt_alwaysdumpopts opt_rotateloops opt_optimizenonregaccess opt_movepostops opt_findoptimalunrollfactor "
    "opt_findoptimalvectorunrollfactor opt_unrollpostloop opt_unrollvectorpostloop opt_createvectortemps "
    "opt_unpromotetypes opt_dumptypes opt_scalarizebitfields opt_propagatemultiplydivideassignments "
    "opt_moveinvariantsinaddressexpr opt_convertfpconsts opt_markcounterloops opt_markvariablecounterloops "
    "opt_pulloutconstants opt_defineargorder opt_useexpressioncostswhenlinearizingassignments "
    "opt_intelcompareoplinearizationhack opt_rearrangemultiplesubscripts opt_returnloopdepthinstatementvalue "
    "opt_marknonregtemps opt_addgotounrolledlooptest opt_addtogetherconstantpartsoftreeexpressions "
    "opt_propagateequivalentscalartypes opt_unpromoteenumtointconversions opt_unpromotemultipliestochartype "
    "opt_dospecialmultiplyunpromotion opt_docrossconversionofinductionreference "
    "opt_intrinsicfunctioncallscanhavesideeffects opt_collapselogicalselectionintobittest "
    "opt_collapselogicalselectionintobittest_uselonglong opt_reverseloops opt_foldconstants "
    "opt_optimizecontrolflow opt_serializeassignments opt_branchlessexpensivethandiv opt_repositioncode "
    "opt_decomposeaggregates opt_recomposeaggregates opt_scalarizeliveranges "
    # inlining
    "auto_inline dont_inline always_inline inline_depth inline_bottom_up inline_bottom_up_once defer_codegen "
    "inline_intrinsics "
    # the MIPS back end
    "schedule conditional_move tailcall far_call interrupt padloop usefloatacc fast_fptosi fastmath prefetch "
    "longlong fp_library gencvtcheck trunc sqrt floatsp32 nofpregforblkmv divbyzerocheck nomacro dividefix "
    "irocseglobaladdresses enable_vu0_registers vu0_register_number cats "
    # data placement and types
    "readonly_strings pool_strings dont_reuse_strings explicit_zero_data const_strings reverse_bitfields "
    "unsigned_char enumsalwaysint").split())
PRAGMA_LINE_RE = re.compile(r"^\s*#\s*pragma\s+(\w+)", re.M)
# allowed by rule between `#pragma push` and `#pragma pop` (understanding-shapes.md, "String literals are read-only")
SCOPED_PRAGMAS = {"readonly_strings"}
# The static initialisers are collected from every library's units, so no one profile is theirs.
PROFILE_SPLIT_EXEMPT = {"static-initialisers"}


def _profile_key(compiler, flags):
    """What makes two units one build: the compiler, the optimisation level, -sdatathreshold and -inline."""
    level = re.search(r"(?:^|\s)(-O\S*)", flags)
    threshold = re.search(r"-sdatathreshold\s+(\d+)", flags)
    inline = re.search(r"-inline\s+(\S+)", flags)
    return (compiler, level[1] if level else "", threshold[1] if threshold else "",
            inline[1] if inline else "")


def profile_split():
    """(units, bytes) of units off their library's main profile, by config/SLUS-20836/regions.tsv. A
    unit whose every function is an owner-approved assembly source is assembled, not compiled, so no
    compiler profile is its own, and one without a function (the words ahead of crt0.S's first) has no
    code at all: both are left out, as the static initialisers are."""
    import regions
    assembled = set(asmsources.load())
    starts = sorted((va, name) for va, _size, name in load_symbols())
    addresses = [va for va, _ in starts]
    by_region = collections.defaultdict(list)
    with open(os.path.join(ROOT, "config", "SLUS-20836", "units.tsv")) as fh:
        for line in fh:
            f = line.rstrip("\n").split("\t")
            if line[0] in "#@" or len(f) < 6 or not f[0].startswith("0x"):
                continue
            lo, hi = int(f[0], 16), int(f[1], 16)
            region = regions.of(lo)
            if region is None or region.build == "data" or region.id in PROFILE_SPLIT_EXEMPT:
                continue
            members = [name for _, name in starts[bisect.bisect_left(addresses, lo):bisect.bisect_left(addresses, hi)]]
            if set(members) <= assembled:
                continue
            by_region[region.id].append((_profile_key(f[3], f[4]), hi - lo))
    units = size = 0
    for rows in by_region.values():
        main = collections.Counter(key for key, _ in rows).most_common(1)[0][0]
        off = [n for key, n in rows if key != main]
        units, size = units + len(off), size + sum(off)
    return units, size


def count_opt_pragmas(text):
    """OPT_PRAGMAS lines in one source; a SCOPED_PRAGMAS line counts only outside a closed push/pop."""
    n, open_scopes = 0, []
    for name in PRAGMA_LINE_RE.findall(text):
        if name == "push":
            open_scopes.append(0)
        elif name == "pop":
            if open_scopes:
                open_scopes.pop()
        elif name in OPT_PRAGMAS:
            if name in SCOPED_PRAGMAS and open_scopes:
                open_scopes[-1] += 1
            else:
                n += 1
    return n + sum(open_scopes)       # a push never popped leaks the setting to the end of the file


def opt_pragmas():
    """Optimiser and code-generation pragma lines under src/ (count_opt_pragmas)."""
    n = 0
    for root, _dirs, files in os.walk(os.path.join(ROOT, "src")):
        for f in files:
            # a build's temporary copies (`dw4u_*`) come and go while it runs
            if f.endswith((".c", ".cpp", ".h", ".inc")) and not f.startswith("dw4u_"):
                try:
                    n += count_opt_pragmas(open(os.path.join(root, f), errors="replace").read())
                except FileNotFoundError:
                    continue
    return n


def debt_summary(d, syms, matched, asm_body, paths, inline):
    """{counter: int|None} for every DEBT_COUNTERS entry, plus the recorded baseline. `inline` is
    `inline_asm.counts()`."""
    cats = d["categories"]
    by, exc = cats["by"], cats["code_only_by_exc"]
    rec = cats["recorded"]
    c = {}

    def cat(kind, what):
        return by.get(kind, {}).get(what, 0) if rec else None
    for kind, key in CATEGORY_KINDS:
        c[key + ".functions"] = cat(kind, "functions")
        c[key + ".bytes"] = cat(kind, "bytes")
    for r in EXC_REASONS:
        c["code_only.%s.functions" % r] = exc[r]["functions"] if rec else None
        c["code_only.%s.bytes" % r] = exc[r]["bytes"] if rec else None
    c["asm_body.functions"] = len(asm_body)
    c["asm_body.bytes"] = sum(s[1] for s in asm_body)
    c["inline_asm.other"] = inline["other"]
    left = [s for s in syms if s[2] not in paths]
    c["unmatched.functions"] = len(left)
    c["unmatched.bytes"] = sum(s[1] for s in left)
    st = debt_struct_counts()
    for k in ("a", "b", "c"):
        c["struct." + k] = st[k] if st else None
    # decompiler names and FUN_/DAT_ references: over the matched units' source, asm bodies excluded,
    # comments and string literals blanked so prose never counts. Stock source (src/third_party/) is its
    # authors' text, where `arg1` is Lua's own name, so it is not counted.
    asm_names = {s[2] for s in asm_body} | {n for n, p in paths.items() if asmsources.is_assembly(p)}
    idiom_units, refs = 0, 0
    for path, names in _unit_files(paths, asm_names).items():
        try:
            text = srctext.strip_comments_and_strings(open(path, errors="replace").read())
        except FileNotFoundError:
            continue
        if M2C_IDIOM_RE.search(text) and not os.path.relpath(path, ROOT).startswith("src/third_party/"):
            idiom_units += 1
        n = sum(1 for _ in FUN_DAT_RE.finditer(text))
        # A FUN_ function the file defines is not an unnamed *reference*: subtract every
        # occurrence of its own name (the definition and, in a C++ unit, the `extern "C"`
        # prototype that gives it C linkage).
        own = sum(len(re.findall(r"\b%s\b" % re.escape(nm), text))
                  for nm in names if nm.startswith("FUN_"))
        refs += max(0, n - own)
    c["m2c_idiom.units"] = idiom_units
    c["fun_dat_refs"] = refs
    classes = reflected_classes()
    if classes is None:
        c["free_methods.functions"] = c["free_methods.bytes"] = c["vfunc_slots.functions"] = None
    else:
        c["free_methods.functions"], c["free_methods.bytes"], c["vfunc_slots.functions"] = \
            method_shaped(syms, paths, classes)
    c.update(source_accuracy())
    c["link.retail_data.bytes"] = d["link"]["retail_data_bytes"] if rec else None      # read from the categories
    c["link.undefined_zeroed.bytes"] = d["link"]["undefined_zeroed_bytes"] if rec else None
    c["orphan.bytes"] = (exc["extra"]["bytes"] + exc["differ"]["bytes"] + cats["foreign_orphan_bytes"]) if rec else None
    # The function inventory's own debt: code the symbol map does not own, read from the
    # committed scan (`scripts/inventory_scan.py --write`; `make inventory-check` keeps it fresh).
    try:
        sys.path.insert(0, os.path.join(ROOT, "scripts"))
        import inventory_scan
        c["inventory.unsymbolised_bytes"] = inventory_scan.unsymbolised_bytes()
    except Exception as exc_:                # the scan table is optional input; say so, never fake a zero
        sys.stderr.write("progress: warning: inventory scan unavailable (%s)\n" % exc_)
        c["inventory.unsymbolised_bytes"] = None
    c["profile_split.units"], c["profile_split.bytes"] = profile_split()
    c["opt_pragma.statements"] = opt_pragmas()
    c.update(declarations.index(ROOT).counts())
    return dict(counters={k: c.get(k) for k, _ in DEBT_COUNTERS},
                baseline=load_debt_baseline())


def load_debt_baseline():
    """{counter: {"value": int, "reason": str|None}} from config/debt-baseline.json, or None."""
    if not os.path.exists(DEBT_BASELINE):
        return None
    raw = json.load(open(DEBT_BASELINE))
    out = {}
    for k, v in raw.get("counters", {}).items():
        if isinstance(v, dict):
            out[k] = dict(value=v.get("value"), reason=v.get("reason"))
        else:
            out[k] = dict(value=v, reason=None)
    return out


def debt_check(d):
    """Exit status and the few lines the pre-push hook prints. The counters data/check-categories.tsv gives are
    not checked against a table from another tree state (`categorise`): the run says to refresh it instead."""
    cur, base = d["debt"]["counters"], d["debt"]["baseline"]
    if base is None:
        print("debt: no baseline at config/debt-baseline.json — run `tools/progress.py --debt-baseline`")
        return 1
    cats = d["categories"]
    stale = not cats["recorded"]
    rose, unavailable, new = [], [], []
    for k, _ in DEBT_COUNTERS:
        if stale and k in CATEGORY_COUNTERS:
            continue
        v = cur.get(k)
        if v is None:
            unavailable.append(k)
            continue
        if k not in base:
            new.append(k)
            continue
        if v > base[k]["value"] and k not in READABILITY_COUNTERS:
            rose.append((k, base[k]["value"], v))
    if stale:
        print("debt: %s; the %d counters it gives are not checked: run tools/check.py (`make check`) to refresh "
              "data/check-categories.tsv, then --debt-check again"
              % (cats["warning"], sum(1 for k, _ in DEBT_COUNTERS if k in CATEGORY_COUNTERS)))
    for k in unavailable:
        print("debt: %s unavailable (its source is missing or stale; see the warning above)" % k)
    for k in new:
        print("debt: %s has no baseline value yet — re-record with --debt-baseline" % k)
    for k, old, v in rose:
        print("debt: %s rose %s → %s" % (k, format(old, ","), format(v, ",")))
    n = len(rose) + len(unavailable) + len(new)
    if n:
        print("debt: %d counter(s) rose" % n if not (unavailable or new) else
              "debt: %d counter(s) rose or could not be checked" % n)
    if n or stale:
        return 1
    print("debt: OK — %d counters at or below config/debt-baseline.json" % len(DEBT_COUNTERS))
    return 0


def debt_record(d, reason):
    """Re-record the baseline; refuse a counter that went up unless a reason is given."""
    cur, base = d["debt"]["counters"], d["debt"]["baseline"] or {}
    rose = [(k, base[k]["value"], v) for k, _ in DEBT_COUNTERS
            for v in [cur.get(k)] if v is not None and k in base and v > base[k]["value"]
            and k not in READABILITY_COUNTERS]
    if rose and not reason:
        for k, old, v in rose:
            print("debt: %s would rise %s → %s" % (k, format(old, ","), format(v, ",")))
        print("debt: refusing to record an increase; pass --allow-increase \"<reason>\" to record it with the reason")
        return 1
    out = {}
    for k, _ in DEBT_COUNTERS:
        v = cur.get(k)
        if v is None:                       # keep the old value rather than record nothing
            if k in base:
                out[k] = base[k]["value"] if base[k]["reason"] is None else dict(base[k])
            continue
        old = base.get(k)
        if old is not None and v > old["value"] and k in READABILITY_COUNTERS:
            out[k] = v                      # may rise freely; the reason is for the counters that refuse
        elif old is not None and v > old["value"]:
            # keep an earlier reason: the value still includes the increase it explained
            out[k] = dict(value=v, reason=old["reason"] + " " + reason if old["reason"] else reason)
        elif old is not None and old["reason"] and v == old["value"]:
            out[k] = dict(value=v, reason=old["reason"])
        else:
            out[k] = v
        marker = "  (+%s, reason recorded)" % format(v - old["value"], ",") if old is not None and v > old["value"] else ""
        print("debt: %-30s %12s -> %12s%s" % (k, format(old["value"], ",") if old is not None else "-", format(v, ","), marker))
    json.dump({"note": "Debt ratchet baseline for tools/progress.py --debt-check: every counter may only go "
                       "down. Re-record with --debt-baseline; an increase needs --allow-increase \"<reason>\" "
                       "and the reason is kept next to the value. See docs/engine/debt-ratchet.md.",
               "counters": out}, open(DEBT_BASELINE, "w"), indent=1, sort_keys=True)
    open(DEBT_BASELINE, "a").write("\n")
    print("debt: recorded %s" % os.path.relpath(DEBT_BASELINE, ROOT))
    return 0


def _walk(top, ext):
    for dirpath, _dirs, files in os.walk(top):
        for f in files:
            if f.endswith(ext):
                yield os.path.join(dirpath, f)

# The README's breakdown by code region, from config/SLUS-20836/regions.tsv.
REGION_LABELS = collections.OrderedDict([
    ("Game", "Game"), ("Alchemy", "Alchemy engine"), ("Lua", "Lua 4.0.1 interpreter"),
    ("CRI ADX", "CRI ADX"), ("CRI Sofdec", "CRI Sofdec"), ("PNG", "libpng and zlib"),
    ("Sony", "Sony SDK"), ("newlib", "newlib"), ("libgcc", "libgcc"), ("Metrowerks", "Metrowerks runtime")])
REGION_ORDER = list(REGION_LABELS.values())
_SINIT_OWNERS = {}


def _sinit_owner(va):
    """The start of the whole-file unit whose row emits the static initialiser at `va`, or None.

    The linker gathers every file's `.init` at 0x51fd00, but each initialiser compiles from the file
    that defines the objects it constructs, so the README counts it with that file's library."""
    if not _SINIT_OWNERS:
        rows = json.load(open(os.path.join(ROOT, "config", "SLUS-20836", "unit-objects.json")))
        for start, row in rows.items():
            for name, address in row.get("emitted", {}).items():
                if name.startswith("__sinit_"):
                    _SINIT_OWNERS[int(address, 16)] = int(start, 16)
    return _SINIT_OWNERS.get(va)


def region_of(va):
    row = regions.of(va)
    if row is not None and row.group == "Static" and _sinit_owner(va) is not None:
        row = regions.of(_sinit_owner(va))
    if row is None or row.group not in REGION_LABELS:
        raise ValueError("0x%x is outside every code region" % va)
    return REGION_LABELS[row.group]


# ---- readable: the second half of the work -------------------------------------------
# A matched function proves the bytes. It is *readable* when a person can also follow it without the
# disassembly open: every condition below is a mechanical test on the function's own source text
# (comments and string literals blanked), so the figure is a floor, not a judgement of quality.
SLOT_NAME_RE = re.compile(r"vfunc_\d+(?:__[0-9a-f]{8})?$")
# A virtual call that is still a slot number: `Class__vfunc_23(...)`, `->vfunc_23(`, `->slot_4(`, `->vf7(`,
# or a call through a cast to a function-pointer table.
SLOT_REF_RE = re.compile(r"vfunc_\d+\b|(?:->|\.)\s*(?:slot_?\d+|vf\d+|v\d+|vX)\s*\(|\(\s*\*+\s*\(\s*[\w\s\*]+\(\s*\*+\s*\)")
OFFSET_MEMBER_RE = re.compile(r"(?:->|\.)\s*(?:f\d+|unk_?[0-9A-Fa-f]+|field_?[0-9A-Fa-fx]+)\b")
OFFSET_CAST_RE = re.compile(r"\(\s*(?:unsigned\s+|signed\s+)?(?:char|u8|s8|int|u32|s32|void)\s*\*\s*\)\s*\(?\s*\w+\s*\)?"
                            r"\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)")
# A word of an object by its number, `((int *)this)[6]`. The cast is no finding where the thing it is applied to is
# itself declared as numbers (`unsigned int *p`, `float v[4]`, `&width` of an `int width`): then it reads the same words
# as another kind of number, as the packet writers do. `void *` states nothing, so it is no such declaration.
_NUMBER_TYPE = (r"(?:(?:const|volatile|static|extern|register|unsigned|signed)\s+)*"
                r"(?:unsigned|signed|char|short|int|float|double|long(?:\s+long)?(?:\s+int)?|bool|__int128|size_t|"
                r"u_?(?:char|short|int|long)|[usf](?:8|16|32|64|128))\b")
INDEXED_CAST_RE = re.compile(r"\(\s*\(\s*(?:%s|void\s*\*)\s*\*+\s*\)" % _NUMBER_TYPE)
_INDEX_RE = re.compile(r"\s*\[\s*(?:0x[0-9a-fA-F]+|\d+)\s*\]")
_NUMBER_DECL_RE = re.compile(r"(?<![\w(])%s([^;(){}]*)|\(\s*%s([^;(){},]*)(?=[,)])|,\s*%s([^;(){},]*)(?=[,)])"
                             % (_NUMBER_TYPE, _NUMBER_TYPE, _NUMBER_TYPE))
_OTHER_DECL_RE = re.compile(r"(?:^|[;{}(,])\s*(?:const\s+|struct\s+|class\s+)*([A-Za-z_][\w:]*(?:<[^<>;]*>)?)\s*[\s*&]\s*[*&]*(\w+)"
                            r"\s*(?=[;=,)\[])", re.M)
_NUMBER_ONLY_RE = re.compile(_NUMBER_TYPE + "$")
_NUMBER_TYPEDEF_RE = re.compile(r"\btypedef\s+%s\s*(\w+)\s*;" % _NUMBER_TYPE)
_NOT_TYPES = frozenset("return case goto else sizeof delete new throw do typedef using".split())
# A struct a source file defines whose members are at least half padding: a view that reaches one field at an offset
# (`struct Group { char pad[24]; int f; };`), not a type of its own.
_STRUCT_RE = re.compile(r"\b(?:struct|class)\s*(\w*)\s*\{([^{}]*)\}\s*(\w*)")
_PADDING_RE = re.compile(r"(?:unsigned\s+|signed\s+)?(?:char|short|int|u8|s8)\s+_*(?:pad|padding|gap|unk|unknown|fill|filler|skip|reserved)"
                         r"_?[0-9a-fA-F]*\s*(?:\[[^\]]*\])?$|(?:unsigned\s+)?char\s+p\d+\s*\[[^\]]*\]$")
# Leftovers beyond M2C_IDIOM_RE, which the debt ratchet shares: stack-offset locals (`sp5C`, upper-case
# hex so `spec` stays a word) and the other generated spellings of a local.
LOCAL_IDIOM_RE = re.compile(r"\b(?:sp[0-9A-F]{1,4}|phi_\w+|saved_reg_\w+|local_[0-9a-f]+|[a-z]{1,2}Var\d+|"
                            r"a?[a-z]Stack\w+|param_\d+)\b")
# A type defined in a source file, and the shapes that name nothing: one or two letters with any digits
# (`S`, `VC`, `V3`), a word with a size or offset on the end (`Info176`, `Obj0060`), `Obj`, `DW4VC_232_2`.
TYPE_DEFINITION_RE = re.compile(r"\b(?:struct|class|union|enum)\s+([A-Za-z_]\w*)\s*(?::[^{;]*)?\{|\}\s*([A-Za-z_]\w*)\s*;")
PLACEHOLDER_TYPE_RE = re.compile(r"[A-Za-z]{1,2}\d*|[A-Za-z]{3}\d+|\w*[A-Za-z_]\d{3,}|Obj|DW4\w*")
IDENTIFIER_RE = re.compile(r"\b[A-Za-z_]\w*\b")
HEX_PART_RE = re.compile(r"(?:0x)?[0-9a-fA-F]{6,8}$")
IMAGE_LO, IMAGE_HI = 0x100000, 0x600000


def carries_address(identifier):
    """True when a `_`-separated part of `identifier` is an address in the image. An address says
    where something is, not what it is, so a name holding one is not recovered, whatever surrounds
    it: `thunk_FUN_002ed330`, `Memory_FreeBufferAlias_002ed4b0`, `GAMERAM_004f1234`."""
    return any(HEX_PART_RE.fullmatch(part) and IMAGE_LO <= int(part, 16) < IMAGE_HI
               for part in identifier.split("_"))


@functools.lru_cache(maxsize=4096)
def _declared(text, number_types=frozenset()):
    """(names `text` declares as numbers, or as pointers to or arrays of them; names it declares as anything else).
    `number_types` are the typedefs that stand for a number."""
    numbers, others = set(), set()
    for m in _NUMBER_DECL_RE.finditer(text):
        for part in next(g for g in m.groups() if g is not None).split(","):
            name = re.match(r"[\s*&]*(\w+)", part)
            if name:
                numbers.add(name.group(1))
    for kind, name in _OTHER_DECL_RE.findall(text):
        if kind in number_types:
            numbers.add(name)
        elif kind not in _NOT_TYPES and not _NUMBER_ONLY_RE.match(kind):
            others.add(name)
    return numbers, others


def indexed_casts(body, path, whole):
    """The `((int *)x)[6]` of a function `body` whose `x` is not declared as numbers: in the body, else in the file as
    the compiler sees it (`whole`), else in the headers it includes (a member's declaration)."""
    found = []
    for m in INDEXED_CAST_RE.finditer(body):
        close = _paren_end(body, m.start())
        index = _INDEX_RE.match(body, close)
        if not index:
            continue
        names = re.findall(r"[A-Za-z_]\w*", re.sub(r"\([^()]*\*\s*\)|\[[^\]]*\]", " ", body[m.end():close - 1]))
        if not names or not _declared_as_numbers(names[-1], body, path, whole):
            found.append(re.sub(r"\s+", " ", body[m.start():index.end()]))
    return found


def _declared_as_numbers(name, body, path, whole):
    headers = "\n".join(_included_texts(path))
    typedefs = frozenset(_NUMBER_TYPEDEF_RE.findall(headers) + _NUMBER_TYPEDEF_RE.findall(whole))
    for text in (body, whole, headers):
        numbers, others = _declared(text, typedefs)
        if name in numbers or name in others:
            return name not in others
    return False


def _paren_end(text, opened):
    """The position behind the `)` that closes the `(` at `opened`."""
    depth = 0
    for i in range(opened, len(text)):
        depth += (text[i] == "(") - (text[i] == ")")
        if depth == 0:
            return i + 1
    return len(text)


def padding_structs(text):
    """The names (tag and typedef, "" for none) of the structs `text` defines whose members are at least half padding."""
    out = set()
    for tag, body, name in _STRUCT_RE.findall(text):
        members = [m.strip() for m in body.split(";") if m.strip()]
        if members and 2 * sum(1 for m in members if _PADDING_RE.match(m)) >= len(members):
            out.update((tag, name) if tag or name else ("",))
    return out


READABLE_CHECKS = [
    ("name", "the function has a recovered name, not `FUN_<address>` or a numbered virtual slot"),
    ("addresses", "no name holds an address: not the function's own, nor any function, variable or type it uses"),
    ("types", "the types it uses have real names, not a placeholder such as `S`, `Obj`, `Info176` or `DW4VC_232_2`"),
    ("placed", "it sits in its class or module file"),
    ("references", "what it calls and reads is named: no `FUN_`/`DAT_` references"),
    ("idioms", "no decompiler leftovers: `temp_*`, `var_*`, `argN`, stack-offset locals such as `sp5C`"),
    ("fields", "fields are reached through named struct members: no `fNN`/`unkNN` members, no cast of a pointer plus an offset, no `((int *)x)[6]` unless `x` is declared as numbers, no local struct made of padding"),
    ("virtuals", "virtual calls go through a named method, not a slot number such as `v216` or a cast function pointer"),
    ("declarations", "what it calls and reads is declared once, in a header, with its real type: no local `extern` of another unit's symbol (a copy with an owner `local-decl` row aside), no `(...)` or C `()` prototype in place of the parameters, no type that differs from the definition"),
]
_READABLE = {}


def _function_texts(path):
    """({name: source text of that definition}, whole file, the file's global definitions, the
    placeholder-named types the file defines, its structs made of padding) for one file as the compiler sees it (a whole-file unit's
    `#include "src/..."` fragments expanded), comments and strings blanked; the global definitions are the
    file minus every function definition. The types are the file's, so they are found once per file."""
    try:
        raw = srctext.read(path, errors="replace")
    except OSError:
        return {}, "", "", frozenset(), frozenset()
    out = {}
    whole = srctext.strip_comments_and_strings(raw)
    globals_, at = [], 0
    try:
        for name, start, end in units.definitions(raw):
            out[name] = srctext.strip_comments_and_strings(raw[start:end])
            globals_.append(whole[at:start])
            at = end
    except Exception:                       # an unparsable file is judged whole, which is the stricter reading
        globals_, at = [], 0
    placeholders = frozenset(t for t in (a or b for a, b in TYPE_DEFINITION_RE.findall(whole))
                             if PLACEHOLDER_TYPE_RE.fullmatch(t))
    return out, whole, " ".join(globals_ + [whole[at:]]), placeholders, frozenset(padding_structs(whole)) - {""}


# ---- a compiler-emitted function is judged by the member definition its compiler name points at ------
_EMITTED_NAMES = {}
_SYMBOL_ADDRESS = {}
_HEADER_TEXTS = {}
_INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)


_TEMPLATE_FUNCTION_RE = re.compile(r"([A-Za-z]\w*)<.*>__F")


def demangle_member(mangled):
    """(class, member) of an MWCC compiler name (tools/demangle.py), the class's template arguments dropped:
    `__dt__9ObjRef<5>Fv` -> ('ObjRef', '~ObjRef'), `__ct__14NewDataListRefFRC14AllocatorValue` ->
    ('NewDataListRef', 'NewDataListRef'), `release__9StringRefFPPc` -> ('StringRef', 'release'),
    `igRelease__FP8igObject` -> (None, 'igRelease'), and a function template's instance
    (`evaluate<f>__FRff_v`) its template; None for a plain symbol."""
    from demangle import demangle
    member = demangle(mangled)
    if member is None:
        instance = _TEMPLATE_FUNCTION_RE.match(mangled)
        return (None, instance.group(1)) if instance else None
    return (member.class_base if member.class_name else None), member.name


def _emitted_names(va):
    """The compiler names whole-file rows give the function at `va`: the emitting unit's first."""
    if not _EMITTED_NAMES:
        rows = json.load(open(os.path.join(ROOT, "config", "SLUS-20836", "unit-objects.json")))
        for address, row in rows.items():       # the unit's first function is its row's `symbol`
            if row.get("symbol"):
                _EMITTED_NAMES[int(address, 16)] = [row["symbol"]]
        for key in ("emitted", "duplicates"):
            for row in rows.values():
                for name, address in (row.get(key) or {}).items():
                    if isinstance(address, str):
                        _EMITTED_NAMES.setdefault(int(address, 16), []).append(name)
    return _EMITTED_NAMES.get(va, [])


def _symbol_address(name):
    if not _SYMBOL_ADDRESS:
        _SYMBOL_ADDRESS.update((n, va) for va, _size, n in load_symbols())
    return _SYMBOL_ADDRESS.get(name)


def _header_texts(path, raw, seen):
    """[(path, comment-and-string-blanked text)] of the headers `raw` includes, recursively."""
    out = []
    for inc in _INCLUDE_RE.findall(raw):
        for base in (os.path.dirname(path), os.path.join(ROOT, "include"), ROOT):
            full = os.path.normpath(os.path.join(base, inc))
            if os.path.isfile(full):
                break
        else:
            continue
        if full in seen:
            continue
        seen.add(full)
        if full not in _HEADER_TEXTS:
            text = open(full, errors="replace").read()
            _HEADER_TEXTS[full] = (text, srctext.strip_comments_and_strings(text))
        out.append((full, _HEADER_TEXTS[full][1]))
        out.extend(_header_texts(full, _HEADER_TEXTS[full][0], seen))
    return out


_BRACE_RE = re.compile(r"[{}]")
_CLASS_HEAD_RE = re.compile(r"\b(?:struct|class)\s+(?:\w+\s*::\s*)*(\w+)\b(?!\s*::)")     # a nested class by its last name
_C_ARM_RE = re.compile(r"^#ifdef __cplusplus\n((?:(?!#).*\n)*)#else\n(?:(?!#).*\n)*#endif\n", re.M)
_CLASS_OPEN_RE = re.compile(r"\s*(?::[^;{()]*)?\{")


def _block_end(text, brace):
    depth = 0
    for m in _BRACE_RE.finditer(text, brace):
        if m.group() == "{":
            depth += 1
        else:
            depth -= 1
            if depth == 0:
                return m.end()
    return len(text)


@functools.lru_cache(maxsize=None)
def _words(text):
    return frozenset(re.findall(r"\w+", text))


@functools.lru_cache(maxsize=None)
def _class_bodies(text):
    """{class: [the bodies `struct|class NAME ... {` opens in `text`]}, found in one pass: a library unit's
    thousands of members would each scan it again. Of a head written once for C++ and once for C, C++'s counts."""
    text = _C_ARM_RE.sub(r"\1", text)
    out, last = {}, {}
    for m in _CLASS_HEAD_RE.finditer(text):
        opened = _CLASS_OPEN_RE.match(text, m.end())
        if opened and m.start() >= last.get(m.group(1), 0):
            last[m.group(1)] = opened.end()
            out.setdefault(m.group(1), []).append(text[opened.end() - 1:_block_end(text, opened.end() - 1)])
    return out


def _matches(pattern, literal, text):
    """`pattern.finditer(text)` for a pattern whose every match starts with `literal`, tried only where that is."""
    at = text.find(literal)
    while at >= 0:
        m = pattern.match(text, at)
        if m:
            yield m
        at = text.find(literal, m.end() if m else at + 1)


@functools.lru_cache(maxsize=None)
def _member_patterns(cls, member):
    """(the words a text needs to define `cls::member`, how the definition starts, its pattern in the class body or as a
    free function, its pattern out of the class)."""
    head = r"(?<![\w~])%s\s*\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)\s*(?:const\s*)?(?::[^;{}]*)?\{" % \
        re.escape(member).replace(r"\~", r"~\s*")
    words = frozenset(re.findall(r"\w+", member)) | ({cls} if cls else frozenset())
    return (words, "~" if member.startswith("~") else member, re.compile(head if cls else r"\b" + head),
            re.compile(r"\b%s\s*(?:<[^<>{};]*>)?\s*::\s*%s" % (re.escape(cls), head)) if cls else None)


def _member_definitions(text, cls, member):
    """The definitions of `cls::member` in `text`: inside the class body, or written out of it; with no
    class, the free function's."""
    words, start, inside, outside = _member_patterns(cls, member)
    if not _words(text).issuperset(words):
        return []
    if not cls:
        return [text[d.start():_block_end(text, d.end() - 1)] for d in _matches(inside, start, text)
                if not re.search(r"(?:::|\.|->)\s*$", text[max(0, d.start() - 4):d.start()])]
    found = []
    for body in _class_bodies(text).get(cls, ()):
        found += [body[d.start():_block_end(body, d.end() - 1)] for d in _matches(inside, start, body)]
    return found + [text[d.start():_block_end(text, d.end() - 1)] for d in _matches(outside, cls, text)]


@functools.lru_cache(maxsize=None)
def _included_texts(path):
    """The texts of the headers the source `path` reads, in its order (`_header_texts`)."""
    return [text for _header, text in _header_texts(path, srctext.read(path, errors="replace"), set())]


def emitted_member_text(name, path, whole):
    """The source a compiler-emitted function compiles from, or None: it has no definition under its
    symbol, so its unit-objects.json compiler name (`__dt__25igSmartPointer<8igObject>Fv`) points at the
    member that defines it, found in the file as the compiler sees it or in a header it includes; a member no
    text defines is an implicit one, which the class definition stands for."""
    va = _symbol_address(name)
    for mangled in _emitted_names(va) if va is not None else ():
        member = demangle_member(mangled)
        if member is None:
            continue
        found = _member_definitions(whole, *member)
        if not found:
            for text in _included_texts(path):
                found = _member_definitions(text, *member)
                if found:
                    break
        if not found and member[0]:
            # an implicit member (a destructor, what IG_OBJECT_DEFINE declares) compiles from the class definition;
            # a C view of the class spells its vtable pointer as a field
            for text in [whole] + _included_texts(path):
                found = [body for body in _class_bodies(text).get(member[0], ()) if "_vtable" not in _words(body)]
                if found:
                    break
        if found:
            return "\n".join(found)
    return None


def readable_failures(name, path, cache):
    """The READABLE_CHECKS keys `name` fails; an empty list means the function is readable.
    Stock library source under src/third_party/ is its authors' own text (never edited here), so it
    is readable as it stands: its identifiers (`arg1`, `var_or_func`) are not decompiler leftovers.
    A compiler-emitted function with no definition under its own name is judged by the member its
    compiler name points at (`emitted_member_text`), and by the whole file when that is not found."""
    if "/third_party/" in path.replace(os.sep, "/"):
        return []
    if path not in cache:
        cache[path] = _function_texts(path)
    texts, whole, globals_, placeholders, padded = cache[path]
    # a static initialiser has no source text of its own: it is the file's global definitions
    if name.startswith("__sinit_"):
        text = globals_
    elif name in texts:
        text = texts[name]
    else:
        text = emitted_member_text(name, path, whole)
        text = whole if text is None else text
    body = re.sub(r"\b%s\b" % re.escape(name), " ", text)            # its own name is not a reference
    failed = []
    if not named(name) or SLOT_NAME_RE.search(name):
        failed.append("name")
    if "/unmatched/" in path.replace(os.sep, "/"):
        failed.append("placed")
    identifiers = IDENTIFIER_RE.findall(body)
    if carries_address(name) or any(carries_address(i) for i in identifiers):
        failed.append("addresses")
    if placeholders and not placeholders.isdisjoint(identifiers):
        failed.append("types")
    if FUN_DAT_RE.search(body):
        failed.append("references")
    if M2C_IDIOM_RE.search(body) or LOCAL_IDIOM_RE.search(body):
        failed.append("idioms")
    if (OFFSET_MEMBER_RE.search(body) or OFFSET_CAST_RE.search(body)
            # file-wide text (a static initialiser's, or a function not found) says nothing about this function's code
            or text is not whole and text is not globals_
            and (indexed_casts(body, path, whole) or padded and not padded.isdisjoint(identifiers) or padding_structs(body))):
        failed.append("fields")
    if SLOT_REF_RE.search(body):
        failed.append("virtuals")
    if declarations.used_bad(body, declarations.index(ROOT).bad_names(path)):
        failed.append("declarations")
    return failed


def assembly_failures(name):
    """The READABLE_CHECKS keys an approved assembly source fails. Its row says no C reproduces it, so
    the tests of C source do not apply, and only its name can fail."""
    failed = []
    if not named(name) or SLOT_NAME_RE.search(name):
        failed.append("name")
    if carries_address(name):
        failed.append("addresses")
    return failed


def readable(syms=None, paths=None, cats=None, others=None):
    """{"names": set of readable matched functions, "functions", "bytes", "matched_functions",
    "failing": {check: {"functions", "bytes"}}, "failed": {function: (file, [checks])}} over the functions make check
    classifies as `match` and the owner-approved `assembly` sources. One forked worker takes a file at a time
    (tools/forkpool.py), after the declaration index they all read is built once here. With `others`, functions to run
    beside it, the result is (that, [their results])."""
    if _READABLE and others is None:
        return _READABLE
    syms = syms or load_symbols()
    paths = paths or have_src_paths()
    cats = cats if cats is not None else (load_categories() or {})
    files = collections.defaultdict(list)       # path -> [(name, size, is assembly)]
    for va, size, name in syms:
        category = cats.get(va, ("",))[0]
        if name in paths and category in ("match", "assembly"):
            files[paths[name]].append((name, size, category == "assembly"))

    def judge(path):
        if callable(path):
            return path()
        cache = {}
        return [(name, bad) for name, _size, assembly in files[path]
                for bad in [assembly_failures(name) if assembly else readable_failures(name, path, cache)] if bad]
    if any(not assembly for rows in files.values() for _name, _size, assembly in rows):
        declarations.index(ROOT)
    # the files with the most functions first, so that no long one is left for the end
    todo = list(others or ()) + sorted(files, key=lambda path: (-len(files[path]), path))
    results = list(forkpool.imap(judge, todo, min(8, len(todo), forkpool.default_jobs())))       # more only fork longer
    failed = {name: (path, bad) for path, rows in zip(todo[len(others or ()):], results[len(others or ()):])
              for name, bad in rows}
    failing = {key: {"functions": 0, "bytes": 0} for key, _ in READABLE_CHECKS}
    rows = [row for path in files for row in files[path]]
    for name, size, _assembly in rows:
        for key in failed.get(name, ("", ()))[1]:
            failing[key]["functions"] += 1
            failing[key]["bytes"] += size
    names = {name for name, _size, _assembly in rows if name not in failed}
    _READABLE.update(names=names, functions=len(names), bytes=sum(size for name, size, _a in rows if name in names),
                     matched_functions=len(rows), failing=failing, failed=failed)
    return _READABLE if others is None else (_READABLE, results[:len(others)])


def region_table():
    """Markdown rows: per region the code size and the share matched (C/C++ that make check classifies as
    `match`: bytes, exception metadata and symbol rules all pass, plus owner-approved `assembly` sources)."""
    syms = load_symbols()
    paths = have_src_paths()
    cats = load_categories() or {}
    rows = {r: [0, 0] for r in REGION_ORDER}      # total, matched
    for va, size, name in syms:
        row = rows[region_of(va)]
        row[0] += size
        if name in paths and cats.get(va, ("",))[0] in ("match", "assembly"):
            row[1] += size
    out = ["| Region | Size | Matched |",
           "| --- | ---: | ---: |"]
    tot = [0, 0]
    for r in REGION_ORDER:
        t, m = rows[r]
        tot = [x + y for x, y in zip(tot, rows[r])]
        out.append("| %s | %d KB | %.1f %% |" % (r, round(t / 1024), pct(m, t)))
    t, m = tot
    out.append("| **Total** | **%d KB** | **%.1f %%** |" % (round(t / 1024), pct(m, t)))
    return "\n".join(out)



def readme_block(d):
    """The README progress block: the per-region table and a link to PROGRESS.md.

    Generated on every `make progress`, so the README holds no hand-written figure that can go
    stale; `progress --check` fails when it drifts. "Matched" is make check's `match` on C/C++
    source plus owner-approved `assembly` sources; how far the matched source is from readable and from the
    original's form is PROGRESS.md's debt counters. The table is code alone and reads the symbol map, src/ and
    data/check-categories.tsv directly; the data's two parts stand under it, apart.
    """
    data = d["data_bytes"]
    return ("<!-- progress:start -->\n%s\n\nThe table is the code. Of the data, %.1f %% is written or emitted by the "
            "source and %.1f %% is the alignment between it.\nThe full figures, and what is left to do, are in "
            "[PROGRESS.md](PROGRESS.md).\n<!-- progress:end -->"
            % (region_table(), data["matched_pct"], data["alignment_pct"]))


def render_md(d):
    f, b, m = d["functions"], d["code_bytes"], d["metadata"]
    cats = d.get("categories") or {}
    L = []
    A = L.append
    A("# Progress")
    A("")
    A("A snapshot of how much of `game.elf` has been rebuilt as matching source. "
      "Regenerated by `tools/progress.py`; do not edit by hand.")
    A("")
    A("```")
    identical_f = f["matched"] + b["functions_assembly"]
    identical_b = b["matched"] + b["assembly"]
    functions_left = f["total"] - identical_f
    # what the page says about a rest, unmatched functions, unverified ones or asm bodies, it says only while
    # there is one
    all_verified = cats.get("recorded") and f["fully_matched"] == f["total"]
    asm_bodies = b["functions_asm_body"]
    if cats.get("recorded"):
        A("fully matched (C/C++ and approved assembly)")
        A("  functions  %s %5.1f %%   %s / %s" % (bar(pct(f["fully_matched"], f["total"])),
                                                  pct(f["fully_matched"], f["total"]),
                                                  format(f["fully_matched"], ","), format(f["total"], ",")))
        A("  code bytes %s %5.1f %%   %s / %s   (make check `match` and `assembly`: code bytes, exception metadata and symbol rules)"
          % (bar(pct(b["fully_matched"], b["total"])), pct(b["fully_matched"], b["total"]),
             format(b["fully_matched"], ","), format(b["total"], ",")))
        if not all_verified:
            A("code bytes identical (verification debt included; see below)")
    else:
        A("fully matched: (categories not recorded: data/check-categories.tsv missing or stale; run make check)")
        A("code bytes identical")
    if not all_verified:
        A("  functions  %s %5.1f %%   %s / %s" % (bar(pct(identical_f, f["total"])),
                                                  pct(identical_f, f["total"]),
                                                  format(identical_f, ","), format(f["total"], ",")))
        A("  code bytes %s %5.1f %%   %s / %s" % (bar(pct(identical_b, b["total"])),
                                                  pct(identical_b, b["total"]),
                                                  format(identical_b, ","), format(b["total"], ",")))
    lk = d["link"]


    def parts(source, source_pct, alignment, alignment_pct):
        """The two parts of a data-bearing bar, always shown apart: nobody writes alignment."""
        A("  written or emitted by the source  %5.1f %%   %s" % (source_pct, format(source, ",")))
        A("  alignment between it              %5.1f %%   %s" % (alignment_pct, format(alignment, ",")))
    A("fully linked %s %5.1f %%   %s / %s bytes of the section linked from the source, alignment included"
      % (bar(lk["linked_pct"]), lk["linked_pct"], format(lk["linked_bytes"], ","), format(lk["section_bytes"], ",")))
    parts(lk["from_c_bytes"], lk["from_c_pct"], lk["alignment_bytes"], lk["alignment_pct"])
    A("  approved assembly sources         %5.1f %%   %s" % (lk["from_assembly_pct"], format(lk["from_assembly_bytes"], ",")))
    dd = d["data_bytes"]
    A("data bytes %s %5.1f %%   %s / %s   (compared with retail by make check)"
      % (bar(dd["owned_pct"]), dd["owned_pct"], format(dd["owned"], ","), format(dd["total"], ",")))
    parts(dd["matched"], dd["matched_pct"], dd["alignment"], dd["alignment_pct"])
    A("taken from the retail executable by the link: %s"
      % ("%s bytes of data" % format(lk["retail_data_bytes"], ",") if lk["retail_data_bytes"] else
         "nothing (`make link` refuses any: tools/linkgen.py --no-retail-data)"))
    A("data identified %s %5.1f %%   %s / %s   (matched, or classified; %.1f %% of the data only by where a "
      "datum starts)" % (bar(dd["pct"]), dd["pct"], format(dd["identified"], ","), format(dd["total"], ","),
                         dd["start_only_pct"]))
    kp = d.get("kernel_patches")
    if kp:
        A("kernel patches built from source: %d/%d   (their bytes match retail in their owner files' .data%s)"
          % (kp["matched"], kp["total"], "; %d of them await owner approval of an asm, volatile or assembly source"
             % kp["awaiting_approval"] if kp["awaiting_approval"] else ""))
    if asm_bodies:
        A("not counted: %s asm bodies, %s code bytes (%.1f %%): retail instructions kept as source, "
          "in no figure above" % (format(asm_bodies, ","), format(b["asm_body"], ","), pct(b["asm_body"], b["total"])))
    if b.get("functions_assembly"):
        A("assembly   : %s assembly sources, %s code bytes (%.1f %%), in the matched figures above: "
          "owner-approved `.S` routines (config/assembly-sources.tsv) and MWCC `asm` or EE GCC file-scope `__asm__` "
          "functions (`asm-function` rows, config/source-approvals.tsv)"
          % (format(b["functions_assembly"], ","), format(b["assembly"], ","), pct(b["assembly"], b["total"])))
    A("```")
    A("")
    if functions_left:
        A("The function count is flattered by small functions: the ones done have a median size of "
          "**%d bytes** against **%d** for the rest, so byte coverage is the honest headline."
          % (d["median_size"]["matched"], d["median_size"]["unmatched"]))
        A("")

    A("## Verified and debt")
    A("")
    if cats.get("recorded"):
        A("`make check` classifies every decompiled unit (`tools/check.py`, committed as "
          "`data/check-categories.tsv`). **match** and **assembly** are fully matched%s"
          % ("." if all_verified else "; the other rows "
             "are code bytes identical to retail with something still unproven, and they are the "
             "headline's debt, not part of it. An **asm-body** row recovers nothing, so it is in no "
             "matched figure."))
        A("")
        A("| category | functions | code bytes | % of code bytes | meaning |")
        A("| --- | ---: | ---: | ---: | --- |")
        for k in CATEGORY_ORDER:
            row = cats["by"].get(k, dict(functions=0, bytes=0))
            if k != "match" and not row["functions"]:
                continue
            A("| %s`%s`%s | %s | %s | %.1f | %s |"
              % ("**" if k == "match" else "", k, "**" if k == "match" else "",
                 format(row["functions"], ","), format(row["bytes"], ","),
                 pct(row["bytes"], b["total"]), CATEGORY_EXPLAIN.get(k, "")))
        co = cats["code_only_by_exc"]
        if any(v["functions"] for v in co.values()):
            A("")
            A("The `code-only` debt by exception-metadata reason (from each unit's diagnostic):")
            A("")
            A("| reason | functions | code bytes | meaning |")
            A("| --- | ---: | ---: | --- |")
            for k in EXC_REASONS:
                if co[k]["functions"]:
                    A("| `%s` | %s | %s | %s |" % (k, format(co[k]["functions"], ","),
                                                  format(co[k]["bytes"], ","), EXC_EXPLAIN[k]))
    else:
        A("**(categories not recorded)**: %s. The headline above is therefore the decompiled "
          "(code-bytes-identical) figure, not the fully verified one." % cats.get("warning", "no table"))
    A("")
    A("**Fully linked** is the sibling number a decompilation is read on, and the bar above measures "
      "bytes built from the source over the **%s-byte "
      "section** that `make link` emits and `tools/linkcheck.py` compares (`0x100000..0x554b00`, "
      "code + data). Behind it the link allocates the units' zeroed data (`.bss`), which `tools/linkcheck.py` "
      "bounds by retail's end at `0x58d280`; it has no bytes in the file, so it is not in the denominator, and "
      "%s. %sElsewhere the two "
      "headlines differ (Twilight Princess: 12.07 %% decompiled, 8.12 %% fully linked) since "
      "a translation-unit build can only drop a unit's asm stub once the *whole* unit is "
      "decompiled. Counting **code alone**, this repo's two numbers are identical, "
      "**%.1f %%** C/C++, because of how the pipeline works: "
      "`tools/layout.py` tiles the section per function, so `tools/linkgen.py` replaces "
      "retail one function at a time and a match is linked from source immediately. The data a "
      "unit verifies is placed from its object at the same time (`tools/verify.py` "
      "`isolate_unit_data`). The bar counts **%s units / %s bytes from C/C++**, of them **%s bytes "
      "of data** (the units' verified data sections, their exception metadata and literals, and the "
      "compiler-generated jump tables), with the alignment between them shown apart, "
      "beside **%s bytes of assembly sources**%s; `make link` "
      "prints the same accounting from the link itself, and the section then compares "
      "byte-identical, so nothing decompiled is waiting to be linked."
      % (format(lk["section_bytes"], ","),
         "%s bytes of it are defined by no unit yet" % format(lk["undefined_zeroed_bytes"], ",")
         if lk["undefined_zeroed_bytes"] else "the units define all of it",
         "The **asm bodies** are not counted: they link from `src/`, but an `asm` body is the retail instructions "
         "wrapped in a function (docs/engine/asm-body-matches.md), not recovered C, so counting it would overstate "
         "the decompilation. " if asm_bodies else "", pct(b["matched"], b["total"]),
         format(lk["from_c_units"], ","), format(lk["from_c_bytes"], ","),
         format(lk["data_bytes"], ","), format(lk["from_assembly_bytes"], ","),
         "".join([", **%s units / %s bytes of asm bodies**" % (format(lk["from_asm_body_units"], ","),
                                                                format(lk["from_asm_body_bytes"], ","))
                  if asm_bodies else "",
                  ", **%s code bytes from `asm/`**" % format(lk["asm_bytes"], ",") if lk["asm_bytes"] else ""])))
    A("")

    A("## Readable")
    A("")
    rd = d["readable"]
    A("Matching proves the bytes; it does not make the source readable. A matched function counts as "
      "**readable** when it also passes every test below. The tests are mechanical, so this is a floor: "
      "a function can pass them all and still be hard to follow. An owner-approved assembly source "
      "counts as readable when it has a recovered name, because its approval records that no C "
      "reproduces it. A static initialiser (`__sinit_<file>`) has no source text of its own, so the "
      "tests read its file's global definitions: the file without its function definitions.")
    A("")
    A("**%s** of the %s matched functions are readable: **%s** code bytes, **%.1f %%** of the code."
      % (format(rd["functions"], ","), format(rd["matched_functions"], ","), format(rd["bytes"], ","),
         pct(rd["bytes"], d["code_bytes"]["total"])))
    A("")
    A("| A matched function is readable when | matched functions failing it | code bytes |")
    A("| --- | ---: | ---: |")
    for key, text in READABLE_CHECKS:
        fail = rd["failing"][key]
        A("| %s | %s | %s |" % (text, format(fail["functions"], ","), format(fail["bytes"], ",")))
    A("")

    A("## Debt")
    A("")
    A("The debt ratchet ([`docs/engine/debt-ratchet.md`](docs/engine/debt-ratchet.md)): every "
      "counter below is read from committed files and may only go down. `tools/progress.py "
      "--debt-check` fails when one rises above `config/debt-baseline.json`; `--debt-baseline` "
      "re-records it, and an increase is recorded only with `--allow-increase \"<reason>\"`, the "
      "reason kept next to the value.")
    A("")
    debt = d.get("debt") or {}
    cur, base = debt.get("counters") or {}, debt.get("baseline")
    A("| counter | baseline | current | Δ | measures |")
    A("| --- | ---: | ---: | ---: | --- |")
    for k, what in DEBT_COUNTERS:
        v = cur.get(k)
        bv = base.get(k, {}).get("value") if base else None
        reason = base.get(k, {}).get("reason") if base else None
        cur_s = format(v, ",") if v is not None else "n/a"
        base_s = format(bv, ",") if bv is not None else "n/a"
        if v is None or bv is None:
            delta = "n/a"
        else:
            delta = ("%+d" % (v - bv)) if v != bv else "0"
            if v > bv:
                delta = "**" + delta + "**"
        A("| `%s` | %s | %s | %s | %s%s |"
          % (k, base_s, cur_s, delta, what,
             ("; increase recorded: " + reason) if reason else ""))
    A("")
    if base is None:
        A("No baseline recorded yet (`tools/progress.py --debt-baseline`).")
        A("")

    A("## The data half")
    A("")
    A("A decompilation is read on two numbers, code and data: code bytes and data bytes, ")
    A("each with its own bar. The image here is a single ")
    A("merged section, so \"data\" is what `tools/layout.py` tiles *between* the functions. ")
    A("The data bar has two parts, always shown apart. `source` is what the source writes or its compile ")
    A("emits, exception metadata and float literals included, compared byte for byte with retail by ")
    A("`make check` (`data/check-data.tsv`, units classified `match` or `assembly`). `align` is the ")
    A("alignment the linker puts between two such neighbours, data or functions: nobody writes it, and a ")
    A("link of owned data produces it. The bar moves when a unit defines its data instead ")
    A("of naming retail's address. `tools/datamap.py` classifies the other bytes from what the repo has ")
    A("recovered, which says what they are without decompiling them: recorded extents (strings, vtables, ")
    A("pointer tables, exception metadata, the regions `config/SLUS-20836/regions.tsv` describes, ")
    A("alignment padding), and data known only by where it starts (`named`, `ref`, `ptr`), which runs to ")
    A("the next known start and is shown apart in the identified line. Bytes in `?` are what no evidence ")
    A("reaches yet.")
    A("")
    A("A datum compiled into another section kind than the one retail's region holds (a literal in "
      "`.data` at a read-only address, a zero global in `.bss` at a `.data` address) compares equal "
      "and links, but its source still differs from the original: **%s bytes** are such data and are "
      "not counted as matched." % format(dd["kind_mismatch"], ","))
    A("")
    A("| kind | bytes | % of data |")
    A("| --- | ---: | ---: |")
    for k in datamap.KINDS[1:]:
        A("| `%s` | %s | %.1f |" % (k, format(dd["kinds"][k], ","),
                                     100.0 * dd["kinds"][k] / dd["total"]))
    A("")


    A("## By size")
    A("")
    A("| size (bytes) | functions | matched | code bytes | matched | % |")
    A("| --- | ---: | ---: | ---: | ---: | ---: |")
    for band in d["bands"]:
        hi = "∞" if band["hi"] >= 10 ** 9 else format(band["hi"], ",")
        A("| %s–%s | %s | %s | %s | %s | %.1f |"
          % (format(band["lo"], ","), hi, format(band["total"], ","),
             format(band["matched"], ","), format(band["total_bytes"], ","),
             format(band["matched_bytes"], ","), pct(band["matched"], band["total"])))
    A("")

    A("## Where in the binary")
    A("")
    A("The code of the section in %d equal parts. `0x00100000` is the start of everything." % REGIONS)
    A("")
    A("| address range | matched | % |")
    A("| --- | --- | --: |")
    for r in d["regions"]:
        if not r["total"]:
            A("| `0x%06x`–`0x%06x` | data alone | |" % (r["lo"], r["hi"]))
            continue
        A("| `0x%06x`–`0x%06x` | `%s` | %.1f |"
          % (r["lo"], r["hi"], bar(pct(r["matched_bytes"], r["total_bytes"])),
             pct(r["matched_bytes"], r["total_bytes"])))
    A("")

    A("## Largest functions" + (" matched so far" if functions_left else ""))
    A("")
    A("| address | size | function |")
    A("| --- | ---: | --- |")
    for s in d["largest"]:
        A("| `%s` | %s | `%s` |" % (s["va"], format(s["size"], ","), s["name"]))
    A("")

    if m:
        A("## Recovered metadata")
        A("")
        A("| | |")
        A("| --- | --- |")
        A("| functions with a recovered name (any: role names included) | %s of %s |"
          % (format(f["named"], ","), format(f["total"], ",")))
        A("| functions with a **semantic** name (not `FUN_`/`thunk_`, not `::vfunc_NN`, "
          "not `*_GetMetaObject`/`_GetVTable`/`_Register`/`_InitFields`) | %s of %s%s |"
          % (format(f["named_semantic"], ","), format(f["total"], ","),
             " (%s of them matched)" % format(f["named_semantic_matched"], ",") if functions_left else ""))
        if "rtti_records" in m:
            A("| RTTI records / vtables / vfunc names | %s / %s / %s |"
              % (m["rtti_records"], m["vtables"], format(m["vfunc_names"], ",")))
        if "metaobjects" in m:
            A("| reflection MetaObjects (with fields) | %s (%s) |"
              % (format(m["metaobjects"], ","), format(m["classes_with_fields"], ",")))
        if "fields" in m:
            A("| reflection fields with offset and type | %s |" % format(m["fields"], ","))
        if "table_functions" in m:
            A("| switch jump tables recovered | %s tables, %s entries, in %s functions |"
              % (format(m["tables"], ","), format(m["table_entries"], ","), m["table_functions"]))
        if "lua_chunks" in m:
            A("| Lua chunks decompiled | %s |" % format(m["lua_chunks"], ","))
        if "asm_units" in m:
            A("| functions in the retail split (`asm/`, generated) | %s |" % format(m["asm_units"], ","))
        A("")

    A("## How these numbers are produced")
    A("")
    A("A function counts as decompiled when `src/<symbol>.c` or `src/<symbol>.cpp` defines it as C/C++. Every")
    A("file there was written only after `tools/verify.py` had proved its compiled bytes identical")
    A("to retail, so this is a *record* of verification rather than a re-verification: the numbers")
    A("can be computed from the repository alone, which is what lets them be published on every")
    A("push. To prove the tree again, `make check` (needs the retail ELF and the original")
    A("compiler); `make link` then rebuilds the whole section and compares it byte-for-byte.")
    A("")
    A("**Fully verified** is narrower: `make check` also compares each unit's exception metadata")
    A("and symbol rules, and writes the per-unit category to `data/check-categories.tsv` (committed,")
    A("generated). This tool reads that table; when it is missing, or its row count is not the")
    A("number of decompiled units (a check run from another tree state), the figures are marked")
    A("*(categories not recorded)* and the headline falls back to the decompiled figure.")
    A("")
    A("Sizes and addresses come from `config/SLUS-20836/symbols.txt`, which is committed and regenerated by")
    A("`tools/split.py`.")
    A("")
    A("A function is an **asm body**, and is counted in no figure, when its definition is an MWCC `asm` function under")
    A("`#pragma optimization_level 0`, decided from the file's content, wherever the file sits")
    A("(asm bodies are not kept in the repository). A C function that contains an inline")
    A("`asm { sync }` statement is C. A **semantic name** is a recovered name that says what the")
    A("function does; the per-class boilerplate names (`*_GetMetaObject`, `*_GetVTable`,")
    A("`*_Register`, `*_InitFields`) and the vtable-slot names (`Class::vfunc_NN`) are real names")
    A("but mechanical, so they are counted in the first row and excluded from the second.")
    A("")
    return "\n".join(L)


def write(path, text):
    old = open(path).read() if os.path.exists(path) else None
    if old == text:
        return False
    open(path, "w").write(text)
    return True


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true",
                    help="write PROGRESS.md, docs/progress.json and the README.md block (`make progress`)")
    ap.add_argument("--json", action="store_true", help="dump the JSON to stdout")
    ap.add_argument("--check", action="store_true",
                    help="write nothing; exit 1 if the committed outputs are stale")
    ap.add_argument("--debt-check", action="store_true",
                    help="exit 1 naming every debt counter above config/debt-baseline.json")
    ap.add_argument("--debt-baseline", action="store_true",
                    help="re-record config/debt-baseline.json (refuses an increase without --allow-increase)")
    ap.add_argument("--allow-increase", metavar="REASON", default=None,
                    help="with --debt-baseline: record a counter that went up, keeping this reason next to it")
    a = ap.parse_args(argv)

    d = collect()
    f, b = d["functions"], d["code_bytes"]
    if a.debt_check:
        return debt_check(d)
    if a.debt_baseline:
        return debt_record(d, a.allow_increase)
    if a.json:
        print(json.dumps(d, indent=1, sort_keys=True))
        return 0
    if a.check:
        # Turn "are the committed numbers current?" into an exit code instead of a diff to
        # inspect. Nothing is written on this path.
        stale = [os.path.relpath(p, ROOT) for p, t in
                 ((PROGRESS_MD, render_md(d)),
                  (PROGRESS_JSON, json.dumps(d, indent=1, sort_keys=True) + "\n"))
                 if (open(p).read() if os.path.exists(p) else None) != t]
        if os.path.exists(README):
            rd = open(README).read()
            new = re.sub(r"<!-- progress:start -->.*?<!-- progress:end -->",
                         readme_block(d), rd, count=1, flags=re.S)
            if new != rd:
                stale.append(os.path.relpath(README, ROOT))
        if stale:
            print("progress --check: stale: %s — run `make progress`" % ", ".join(stale))
            return 1
        print("progress --check: up to date")
        return 0
    if not a.write:
        lk = d["link"]
        cats = d["categories"]
        if cats["recorded"]:
            head = ("%.1f %% of the code bytes fully matched (%d/%d functions), %.1f %% identical"
                    % (pct(b["fully_matched"], b["total"]), f["fully_matched"], f["total"],
                       pct(b["matched"] + b["assembly"], b["total"])))
        else:
            head = ("%.1f %% of the code bytes decompiled (categories not recorded)"
                    % pct(b["matched"], b["total"]))
        print("%s — %d/%d functions (%.1f %%); fully linked %.1f %% of the section; "
              "%sdata: %.1f %% written or emitted by the "
              "source, %.1f %% alignment between it"
              % (head, f["matched"] + b["functions_assembly"], f["total"],
                 pct(f["matched"] + b["functions_assembly"], f["total"]), lk["linked_pct"],
                 "%d asm bodies (%.1f %% of the code bytes) not counted; "
                 % (b["functions_asm_body"], pct(b["asm_body"], b["total"])) if b["functions_asm_body"] else "",
                 d["data_bytes"]["matched_pct"], d["data_bytes"]["alignment_pct"]))
        return 0
    changed = [p for p, t in ((PROGRESS_MD, render_md(d)),
                             (PROGRESS_JSON, json.dumps(d, indent=1, sort_keys=True) + "\n"))
               if write(p, t)]
    if os.path.exists(README):
        rd = open(README).read()
        blk = readme_block(d)
        new = re.sub(r"<!-- progress:start -->.*?<!-- progress:end -->", blk, rd, count=1, flags=re.S)
        if new != rd:
            open(README, "w").write(new)
            changed.append(README)
    print("progress: %.1f %% of %s code bytes, %.1f %% of %s functions%s"
          % (pct(b["matched"] + b["assembly"], b["total"]), format(b["total"], ","),
             pct(f["matched"] + b["functions_assembly"], f["total"]), format(f["total"], ","),
             "  (updated %s)" % ", ".join(os.path.basename(c) for c in changed)
             if changed else "  (no change)"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
