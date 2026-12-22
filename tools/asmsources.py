"""asmsources.py — the owner-approved hand-written assembly sources under `src/`.

Some retail routines were written in assembly, not compiled: their source is a `.S` file, and no C
reproduces them. Such a file may sit in `src/` only once the project owner has reviewed the evidence
that the routine is hand-written and added its row to config/assembly-sources.tsv. Every other `.S`
file in `src/` is refused, so an agent cannot turn an unmatched function into assembly on its own
(CLAUDE.md, docs/engine/assembly-sources.md).

A row is `symbol <TAB> path <TAB> evidence`: the function, the repository-relative `.S` file that
defines it, and the anchor of its evidence in docs/engine/assembly-sources.md. A `.S` file's
definitions are its `.globl` symbols that it also labels, and the first argument of each `SYSCALL(name, number)`
line, the macro libkernl's system-call stubs are written with.

An EE GCC whole-file C unit keeps an assembly function in its own file instead, as a file-scope
`__asm__("...");` block starting a line, in address order among the C (`gcc_functions`). The block
defines exactly one function, the `.globl` name its text also labels; any other count stops every
tool that reads `src/`. Such a function is approved by an `asm-function` row in
config/source-approvals.tsv, as an MWCC `asm` function is (tools/sourceapprovals.py), and without
the row it is `unapproved`.
"""
import argparse
import functools
import os
import re
import sys

import srctext

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, "config", "assembly-sources.tsv")
EXT = ".S"
# The renderer's VU1 programs: the one folder of game code as assembly the owner granted (22 December 2026)
VU_EXT, VU_FOLDER = ".vsm", "src/engine/gfx/vu1/"
VU_SYMBOL, VU_PROGRAMS, VU_BYTES = "p2VuMicrocode", VU_FOLDER + "programs.tsv", 109184

_GLOBL_RE = re.compile(r"^(?:\s*\.globl\s+|SYSCALL\(\s*)([A-Za-z_.$][\w.$]*)", re.M)
_STUB_RE = re.compile(r"^SYSCALL\(\s*([A-Za-z_.$][\w.$]*)", re.M)
_LABEL_RE = re.compile(r"^([A-Za-z_.$][\w.$]*):", re.M)
_COMMENT_RE = re.compile(r"/\*.*?\*/", re.S)
# an instruction line, to tell the words ahead of the first function from the directives there
_INSTRUCTION_RE = re.compile(r"^[ \t]+[a-z][\w.]*(?=[ \t]|$)[^\n]*", re.M)
# a preprocessor macro with its continuation lines, whose instructions belong to the functions that use it
_MACRO_RE = re.compile(r"^#[ \t]*define(?:[^\n\\]|\\.|\\\n)*", re.M)
# where a file's data starts behind a function: it runs to the next function
_DATA_RE = re.compile(r"^[ \t]*\.(?:bss|data|rdata|section)\b", re.M)


def load(path=TABLE):
    """{symbol: (path, evidence)} from the approval table."""
    rows = {}
    if not os.path.exists(path):
        return rows
    for n, line in enumerate(open(path), 1):
        if not line.strip() or line.startswith("#"):
            continue
        cols = line.rstrip("\n").split("\t")
        if len(cols) != 3 or not all(c.strip() for c in cols):
            raise ValueError("%s:%d: expected `symbol<TAB>path<TAB>evidence`" % (path, n))
        symbol, source, evidence = (c.strip() for c in cols)
        if symbol in rows:
            raise ValueError("%s:%d: %s is listed twice" % (path, n, symbol))
        rows[symbol] = (source, evidence)
    return rows


def definitions(text):
    """The symbols an assembly file defines: `.globl` names it also labels, in file order."""
    text = _COMMENT_RE.sub(" ", text)
    labels = set(_LABEL_RE.findall(text)) | set(_STUB_RE.findall(text))
    return [name for name in _GLOBL_RE.findall(text) if name in labels]


def extract(text, name):
    """`text` with every function except `name` blanked: a function runs from its `.globl` line to
    the next function's `.globl` line (or `SYSCALL` line, for both), and what precedes the first one
    (`.set` modes, includes, macros) is kept for all. The data behind a function and the instructions ahead of the first one belong to
    none: they are the file's own data-only unit (tools/eegcc_compile.py, `--data-only`). Line breaks survive, so the assembler's line numbers
    still point into the file."""
    names = definitions(text)
    if name not in names:
        raise KeyError("%s is not defined here" % name)
    starts = []
    for found in _GLOBL_RE.finditer(text):
        if found.group(1) in names and _COMMENT_RE.sub(" ", text[:found.start()]).count("/*") == 0:
            starts.append((found.start(), found.group(1)))
    out = list(text)
    comments = [found.span() for pattern in (_COMMENT_RE, _MACRO_RE) for found in pattern.finditer(text)]
    for found in _INSTRUCTION_RE.finditer(text, 0, starts[0][0]):
        if not any(lo <= found.start() < hi for lo, hi in comments):
            out[found.start():found.end()] = " " * (found.end() - found.start())
    for k, (start, symbol) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else len(text)
        data = _DATA_RE.search(text, start, end)
        if symbol != name or data:
            for i in range(data.start() if symbol == name else start, end):
                if out[i] != "\n":
                    out[i] = " "
    return "".join(out)


def check_vu_source(path, root=ROOT):
    """Refuse a VU assembly source outside the VU1 microcode's folder, the only one the owner approved."""
    rel = os.path.relpath(os.path.abspath(path), root).replace(os.sep, "/")
    if not rel.startswith(VU_FOLDER):
        raise ValueError("%s is VU assembly outside %s: only the VU1 microcode is written in it" % (rel, VU_FOLDER))


def check_vu_programs(path, root=ROOT, table=None):
    """Refuse a list of VU programs (a data-only row's `.tsv` source) other than the one the owner's row names."""
    rel = os.path.relpath(os.path.abspath(path), root).replace(os.sep, "/")
    row = (load() if table is None else table).get(VU_SYMBOL)
    if rel != VU_PROGRAMS or row is None or row[0] != rel:
        raise ValueError("%s is a list of VU programs; config/assembly-sources.tsv approves %s alone, for %s"
                         % (rel, VU_PROGRAMS, VU_SYMBOL))


# the assembler and its tests spell instructions, as every other file outside the folder must not
VU_SPELLERS = ("tools/vuasm.py", "tools/test_vuasm.py")
_VU_RE = re.compile(r"\.[xyzw]{1,4}[ \t]+[\w\[\]]+[ \t]*,")
_VU_NAME_RE = re.compile(r"(?<![\w.$])(\w+)(?:\[\w+\])?$")


def vu_instructions(text):
    """The offsets of the VU instructions `text` spells: a mnemonic of tools/vuasm.py with its components."""
    import vuasm
    names = {name for table in (vuasm.UPPER, vuasm.LOWER) for name, (_b, components, _o) in table.items() if components}
    names = {name.upper() for name in names}
    found = []
    for components in _VU_RE.finditer(text):
        name = _VU_NAME_RE.search(text, max(0, components.start() - 40), components.start())
        if name and name.group(1).upper() in names:
            found.append(name.start())
    return found


def vu_problems(files, root=ROOT):
    """What keeps the VU source among `files` (repository-relative) from being the owner's exception exactly: VU code
    outside the folder under any name, a file in the folder no program is made of, or an image of another size."""
    import vuasm
    problems = []
    inside = {path for path in files if path.startswith(VU_FOLDER)}
    for path in sorted(set(files) - inside - set(VU_SPELLERS)):
        try:
            with open(os.path.join(root, path), encoding="utf-8") as handle:
                text = handle.read()
        except (OSError, UnicodeDecodeError):
            continue                                    # deleted, or no text
        found = vu_instructions(text)
        if found or path.endswith(VU_EXT):
            problems.append("%s:%d: VU assembly outside %s" % (path, text.count("\n", 0, found[0]) + 1 if found else 1,
                                                              VU_FOLDER))
    if inside:
        try:
            check_vu_programs(os.path.join(root, VU_PROGRAMS), root)
            image = vuasm.Image(os.path.join(root, VU_PROGRAMS))
        except (OSError, ValueError, vuasm.VuError) as error:
            return problems + [str(error.args[0])]
        used = {os.path.relpath(path, root).replace(os.sep, "/") for path in image.files}
        problems += ["%s: no VU1 program is made of it" % path for path in sorted(inside - used)]
        problems += ["%s: used by a VU1 program, but not in the repository" % path for path in sorted(used - inside)]
        if len(image.code) != VU_BYTES:
            problems.append("%s gives %d bytes; the owner approved %d" % (VU_PROGRAMS, len(image.code), VU_BYTES))
    return problems


def is_assembly(path):
    return str(path).endswith(EXT)


def approved_definitions(path, root=ROOT, table=None):
    """The symbols `path` defines, after checking every one of them is approved for that file.

    Raises ValueError naming the first symbol without a row, or with a row for another file."""
    rows = load() if table is None else table
    rel = os.path.relpath(os.path.abspath(path), root)
    names = definitions(open(path).read())
    if not names:
        raise ValueError("%s defines no `.globl` function" % rel)
    for name in names:
        row = rows.get(name)
        if row is None:
            raise ValueError("%s defines %s, which config/assembly-sources.tsv does not approve as "
                             "hand-written assembly (only the project owner approves a row)" % (rel, name))
        if os.path.normpath(row[0]) != os.path.normpath(rel):
            raise ValueError("%s defines %s, approved in config/assembly-sources.tsv for %s"
                             % (rel, name, row[0]))
    return names


def approved_names(src_index):
    """The symbols of a `units.scan` index whose source is an assembly file."""
    return {name for name, path in src_index.items() if is_assembly(path)}


# a file-scope GCC `asm` block: `__asm__(` at the start of a line (a statement inside a function is indented)
_GCC_BLOCK_RE = re.compile(r"^__asm__\s*\(", re.M)
_C_COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
_ESCAPES = {"n": "\n", "t": "\t", '"': '"', "\\": "\\", "'": "'"}


def _blank_comments(text):
    """`text` with C comments spaced out (newlines kept), so offsets still index it."""
    return _C_COMMENT_RE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text)


def _gcc_block(text, at):
    """(end, assembler text) of the `__asm__(` block whose `(` is at `at`: the block runs to its closing
    parenthesis and `;`, and its text is its string literals joined and unescaped."""
    depth, i, parts = 0, at, []
    while i < len(text):
        c = text[i]
        if c == '"':
            j, part = i + 1, []
            while text[j] != '"':
                if text[j] == "\\":
                    j += 1
                    part.append(_ESCAPES.get(text[j], "\\" + text[j]))
                else:
                    part.append(text[j])
                j += 1
            parts.append("".join(part))
            i = j
        elif c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                end = i + 1
                while end < len(text) and text[end] in " \t":
                    end += 1
                return (end + 1 if text[end:end + 1] == ";" else end), "".join(parts)
        i += 1
    raise ValueError("an `__asm__(` block at offset %d is not closed" % at)


@functools.lru_cache(maxsize=256)
def gcc_functions(text):
    """[(name, start, end)] of the assembly functions a C source defines in file-scope `__asm__("...");`
    blocks, in file order. Raises ValueError for a block that defines no function or several."""
    clean = _blank_comments(text)
    out = []
    for found in _GCC_BLOCK_RE.finditer(clean):
        end, asm = _gcc_block(clean, found.end() - 1)
        names = definitions(asm)
        if len(names) != 1:
            line = clean.count("\n", 0, found.start()) + 1
            raise ValueError("the file-scope `__asm__` block at line %d defines %s: such a block defines exactly "
                             "one function (tools/asmsources.py)"
                             % (line, "no `.globl` function" if not names else "%d (%s)" % (len(names), ", ".join(names))))
        out.append((names[0], found.start(), end))
    return tuple(out)


def gcc_function_names(path):
    """The assembly functions C source `path` defines in file-scope `__asm__` blocks (`gcc_functions`)."""
    if is_assembly(path):
        return frozenset()
    try:
        stamp = os.stat(path).st_mtime_ns
    except OSError:
        return frozenset()
    hit = _GCC_NAMES.get(path)
    if hit is None or hit[0] != stamp:
        text = srctext.read(path, errors="replace")
        names = frozenset(name for name, _s, _e in gcc_functions(text)) if "__asm__" in text else frozenset()
        hit = _GCC_NAMES[path] = (stamp, names)
    return hit[1]


_GCC_NAMES = {}


def main():
    parser = argparse.ArgumentParser(description="Checks that VU assembly is in the repository as the owner granted it.")
    parser.add_argument("--check-vu", action="store_true", required=True)
    parser.parse_args()
    import changedunits
    listed = changedunits.git(ROOT, "ls-files", "-z", "--cached", "--others", "--exclude-standard").split("\0")
    problems = vu_problems({path for path in listed if path and os.path.exists(os.path.join(ROOT, path))})
    for problem in problems:
        print("asmsources: " + problem)
    if not problems:
        print("asmsources: VU assembly only in %s, %d bytes" % (VU_FOLDER, VU_BYTES))
    return bool(problems)


if __name__ == "__main__":
    sys.exit(main())
