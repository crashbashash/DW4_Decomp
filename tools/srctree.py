"""srctree.py — resolve a filename to its path when `src/` is not flat.

The filename is taken as the symbol, which holds for a file of one function. A translation unit
defines many, so to go from a symbol to its definition use `tools/units.py:scan`.

`index()` walks once and returns the whole `{filename: path}` map.  Callers that
loop over the whole layout must use it: one tree walk per symbol would
dominate `make check`.
"""
import os

import kpatch

EXTS = (".c", ".cpp")


def index(src_dir="src"):
    """{filename-without-extension: path} for every file under `src_dir`.

    Deterministic (directories sorted); skips the dot-named one-function splits
    `tools/units.py` writes and the kernel patches' sources (tools/kpatch.py), which
    are not image units.
    """
    out = {}
    for root, dirs, files in os.walk(src_dir):
        if kpatch.is_patch_source(root):
            dirs[:] = []
            continue
        dirs.sort()
        for f in sorted(files):
            if f.endswith(EXTS) and not f.startswith("dw4u_"):
                out[os.path.splitext(f)[0]] = os.path.join(root, f)
    return out


def find(src_dir, name):
    """The path for `name`, or None.  For one-off lookups; loops should use index()."""
    for ext in EXTS:
        p = os.path.join(src_dir, name + ext)
        if os.path.exists(p):
            return p
    return index(src_dir).get(name)
