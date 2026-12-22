#!/usr/bin/env python3
"""lint.py — what the comparison with retail cannot see: `make lint [SRC=src/<file>] [GAMEID=<version>]`.

A function that returns nothing where it should, an array one element too short, a value read before it is set: the bytes can be
right all the same. clang reads every source file and warns; it also refuses what only the original compilers accept, which
a native build would trip over. Fails on a file clang cannot compile, on a finding config/lint-reasons.tsv gives no
reason for, and on a reason that no longer fits anything. Needs clang and nothing else: no game, no compiler of the time.

src/third_party/ is left out: that is other people's published text. A file only another version has is left out too.

clang gets a copy of src/ and include/ in which these are put into words it knows, line for line:

  assembly              each variable an asm statement or block writes counts as set; an asm function is declared only
  long                  64 bits wide on the EE: `long long`
  *((T *)p)++ = v;      a cast that MWCC takes as a variable
  #pragma cplusplus off a function in C among C++: declared only
"""
import argparse
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
import tempfile

import changedunits
import project
import versiontables

ROOT = project.ROOT
REASONS = "config/lint-reasons.tsv"
WARNINGS = """return-type uninitialized sometimes-uninitialized conditional-uninitialized array-bounds array-bounds-pointer-arithmetic
return-stack-address dangling sizeof-pointer-memaccess sizeof-array-argument shift-count-overflow shift-count-negative
tautological-constant-out-of-range-compare tautological-compare self-assign unsequenced infinite-recursion format
incompatible-pointer-types int-conversion implicit-function-declaration""".split()
FLAGS = ["-fsyntax-only", "--target=x86_64-linux-gnux32", "-nostdinc", "-iquote", "include", "-iquote", ".", "-Iinclude", "-I.",
         "-ferror-limit=0", "-fno-caret-diagnostics", "-Wno-everything",
         *("-W" + w for w in WARNINGS), "-Wno-return-type-c-linkage", "-D__MWERKS__=0x3000", "-D__PS2__", "-D__MIPSEL__", "-DLINT_SET(x)=((x) = 0)",
         # names the original compilers know by themselves
         "-D__exception_magic=(*(char *)0)", "-D__builtin_args_info(x)=0", "-D__builtin_next_arg(x)=((char *)0)",
         "-D__memcpy=__builtin_memcpy"]
CXX = ["-x", "c++", "-std=gnu++98", "-fpermissive"]
C = ["-x", "c", "-std=gnu99", "-fgnu89-inline"]
FOLDERS = ["-Isrc/third_party/libc", "-Isrc/third_party/lua"]

NOT_CODE = r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'|/\*.*?\*/|//[^\n]*'
LONG = re.compile(NOT_CODE + r"|\blong[ \t]+long\b|\blong[ \t]+double\b|\b(?P<word>long)\b"
                  r"|\b(?P<number>(?:0[xX][0-9a-fA-F]+|\d+)[uU]?)[lL]\b", re.S)
ASM = re.compile(r"\b(?:__)?asm(?:__)?\b\s*(?:(?:__)?volatile(?:__)?\b)?\s*([{(])")
ASM_FUNCTION = re.compile(r'(?ms)^[ \t]*(?:extern "C"[ \t]+)?(?:static[ \t]+)?asm[ \t]+((?:[\w*]+[ \t]+)+\**\w+[ \t]*\([^)]*\))\s*\{.*?^\}')
NO_RESULT = re.compile(r"b\w*|j\w*|s[bhwdq]|sd[lr]|sw[lr]|swc1|sqc2|q?mt\w*|ctc2|sync\S*|cache|mult\w*|div\w*|pref|v\w*|nop\w*")
MESSAGE = re.compile(r"(\S+?):(\d+):\d+: (warning|(?:fatal )?error): (.*?)(?: \[-W([\w+-]+)[^\]]*\])?$")


def lines_of(text):
    """The line ends of `text`, with the backslashes of a macro."""
    return "".join("\\\n" if line.endswith("\\") else "\n" for line in text.split("\n")[:-1])


def closing(text, at):
    """The index after the bracket that closes the one before `at`; strings are stepped over."""
    depth = 1
    while depth and at < len(text):
        if text[at] == '"':
            at = re.compile(r'"(?:\\.|[^"\\])*"', re.S).match(text, at).end()
            continue
        depth += (text[at] in "({[") - (text[at] in ")}]")
        at += 1
    return at


def statement_outputs(body):
    """The variables a GCC asm statement writes: `"insn" : "=r"(x), "+m"(y) : ...`."""
    names, body = [], re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
    for m in re.finditer(r'"[=+][^"]*"\s*\(', body):
        name = " ".join(body[m.end():closing(body, m.end()) - 1].replace("\\", " ").split())
        while re.match(r"\((?:[A-Za-z_]\w*[ *]*)+\)\s*[\w(*]", name):       # casts in front
            name = re.sub(r"^\([^)]*\)\s*", "", name)
        names.append(name)
    return names


def block_outputs(before, body):
    """The locals an MWCC asm block writes: an instruction's first operand, when a local without a value has that name."""
    names = []
    for line in re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S).split("\n"):
        m = re.match(r"\s*(?:\w+:)?\s*([a-z][\w.]*)\s+([A-Za-z_]\w*)\s*,", line)
        if m and not NO_RESULT.fullmatch(m[1]) and m[2] not in names:
            names.append(m[2])
    return [name for name in names
            if re.search(r"(?m)^[ \t]+[A-Za-z_][\w \t]*[ \t*][^;=(\n]*\b%s\b[^;=(\n]*;" % name, before[-6000:])]


def without_assembly(text):
    out, done = [], 0
    for m in ASM.finditer(text):
        if m.start() < done:
            continue
        end = closing(text, m.end())
        inside, before = text[m.end():end - 1], text[:m.start()]
        block = m[1] == "{"
        names = block_outputs(before, inside) if block else statement_outputs(inside)
        code = " ".join("LINT_SET(%s);" % n for n in names) if block else ", ".join("LINT_SET(%s)" % n for n in names)
        if not block and before[-1:] in ("", "\n"):                         # at file scope, a function of its own
            code, end = "", re.compile(r"\s*;?").match(text, end).end()
        elif not block and re.search(r"\bregister\b[^;{}()]*$", before[-120:]):         # register int i asm("$25");
            code = ""
        elif not block:
            code = "(%s)" % (code or "(void)0")
        out += [text[done:m.start()], ";" + code if block else code, lines_of(text[m.start():end])]
        done = end
    return "".join(out) + text[done:]


def long_is_64_bits(text):
    def put(m):
        if m["word"]:
            return "long long"
        if m["number"]:
            return m["number"] + "LL"
        return re.sub(r"%([-+ #0-9.*]*)l(?=[diouxX])", r"%\1ll", m[0]) if m[0][0] == '"' else m[0]
    return LONG.sub(put, text)


def declared_only(m):
    """The functions between `#pragma cplusplus off` and `reset`, which have no prototypes, as declarations."""
    heads = re.findall(r"(?m)^(?:static[ \t]+)?(?:inline[ \t]+)?((?:\w+[ \t*]+)+\w+)\(", m[1])
    return " ".join('extern "C" %s(...);' % head for head in heads) + lines_of(m[0])


def readable_by_clang(text, name):
    text = re.sub(r"(?ms)^#pragma cplusplus off$(.*?)^#pragma cplusplus reset$", declared_only, text)
    text = re.sub(r"(?m)^[ \t]*#pragma .*$", "", text)
    text = re.sub(r"\*\(\((\w+) \*\)(\w+)\)\+\+ = ([^;]*);", r"{ *(\1 *)\2 = \3; \2 = (__typeof__(\2))((\1 *)\2 + 1); }", text)
    text = ASM_FUNCTION.sub(lambda m: (m[1].replace("(...)", "()") if name.endswith(".c") else m[1]) + ";" + lines_of(m[0]), text)
    return long_is_64_bits(without_assembly(text))


def copy_tree(root, folder):
    """src/ and include/ of `root` for clang. The kernel patches' bytes, which the build makes, are one 0 here."""
    for top in ("src", "include"):
        for where, _dirs, files in os.walk(os.path.join(root, top)):
            to = os.path.join(folder, os.path.relpath(where, root))
            os.makedirs(to, exist_ok=True)
            for name in files:
                path = os.path.join(where, name)
                if name.endswith((".c", ".cpp", ".h", ".inc")) and "/third_party" not in where:
                    with open(path, encoding="utf-8", errors="replace") as fh, open(os.path.join(to, name), "w") as out:
                        out.write(readable_by_clang(fh.read(), name))
                elif name.endswith((".c", ".h", ".inc")):
                    shutil.copy(path, to)
    for row in versiontables.rows(os.path.join(root, project.table("kernel-patches.tsv", project.DEFAULT_VERSION))):
        with open(os.path.join(folder, "include", row[0] + ".inc"), "w") as out:
            out.write("0\n")


def sources(root, version):
    """The source files of a version. One that only another version has is known by its row in that version's units.tsv."""
    names = {v: {row[2] for row in versiontables.rows(os.path.join(root, "config", v, "units.tsv"))} for v in project.VERSIONS}
    foreign = set().union(*(names[v] - names[project.DEFAULT_VERSION] - names[version] for v in project.VERSIONS))
    foreign = {name.split("_", 1)[1] for name in foreign}
    found = [os.path.relpath(os.path.join(where, name), root) for where, _dirs, files in os.walk(os.path.join(root, "src"))
             if "/third_party" not in where for name in files if name.endswith((".c", ".cpp"))]
    return sorted(path for path in found if os.path.basename(path).rsplit(".", 1)[0] not in foreign)


def own_flags(root):
    """{library: {unit: its folders, macros, first header and language}} from units.tsv. Only what has third-party text beside it needs them."""
    out = {}
    for row in versiontables.rows(os.path.join(root, "config", project.DEFAULT_VERSION, "units.tsv")):
        if len(row) < 5:
            continue                                    # the row of a stretch without settings of its own
        library, _, unit = row[2].partition("_")
        flags = " ".join(re.findall(r"-include \S+|-I(?!-)\S+|-D(?!long=)\S+", row[4])).split()
        out.setdefault(library, {})[unit] = (CXX if "-lang c++" in row[4] else C) + flags
    return out


def commands(path, units):
    """The settings to read a source file with. fp-bit.c has several: each unit takes one routine out of it by a macro."""
    library, name = path.split("/")[1], os.path.basename(path)
    if library not in ("lua", "newlib", "libgcc"):
        return [(CXX if name.endswith(".cpp") else C) + FOLDERS]
    if name == "fp-bit.c":
        return [flags for flags in units[library].values() if "-Isrc/third_party/libgcc/config" in flags]
    return [units[library].get(name.rsplit(".", 1)[0], C + FOLDERS)]


def leaves_the_value(text, line):
    """Whether the function that ends at `line` is one asm statement, which leaves its value in the result register."""
    body = "\n".join(text.split("\n")[:line - 1])
    return bool(re.search(r"\{\s*(?:__)?asm(?:__)?\s*(?:(?:__)?volatile(?:__)?)?\s*\([^{}]*\);\s*\Z", body))


def always_runs(text, line, message):
    """Whether the variable is set by the first statement of a loop over a constant count that begins at 0."""
    name = re.search(r"variable '(\w+)'", message)
    if not name:
        return False
    loops = re.finditer(r"for \([^;]*= 0; \w+ < (?:[1-9]\d*|[A-Z][A-Z0-9_]*); [^)]*\)\s*\{?\s*%s = " % name[1], text)
    return any(0 <= line - text.count("\n", 0, m.start()) - 1 < 120 for m in loops)


def read_reasons(path):
    """[(warning, file, piece of the message or of the source line, reason)]"""
    table = versiontables.rows(path)
    for row in table:
        if len(row) != 4 or not all(row):
            sys.exit("lint: %s: expected four columns: %s" % (REASONS, "\t".join(row)))
    return [tuple(row) for row in table]


def check(root, paths, version, reasons):
    """Run clang over the sources -> ([message that has no reason], how many have one, {reasons that fitted})."""
    define = versiontables.VERSION_FLAGS.get(version, "").split()

    def run(call):
        path, flags = call
        r = subprocess.run(["clang", *FLAGS, *define, *flags, path], cwd=folder, capture_output=True, text=True, errors="replace")
        messages = {m.groups() for m in map(MESSAGE.match, r.stderr.split("\n")) if m}
        if r.returncode and not any("error" in m[2] for m in messages):
            messages.add((path, "1", "error", r.stderr.strip() or "clang failed", None))
        return {m for m in messages if "error" in m[2] or "third_party/" not in m[0]}

    units = own_flags(root)
    calls = [(path, flags) for path in paths for flags in commands(path, units)]

    with tempfile.TemporaryDirectory(prefix="dw4-lint-") as folder:
        copy_tree(root, folder)
        with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
            messages = set().union(*pool.map(run, calls))
    failures, used, explained, texts = [], set(), 0, {}
    for path, line, kind, message, warning in sorted(messages, key=lambda m: (m[0], int(m[1]), m[3])):
        path, line = os.path.normpath(path), int(line)
        if path not in texts:
            with open(os.path.join(root, path), encoding="utf-8", errors="replace") as fh:
                texts[path] = fh.read()
        text = texts[path]
        here = text.split("\n")[line - 1]
        fits = {r for r in reasons if r[0] == warning and r[1] == path and (r[2] in message or r[2] in here)}
        used |= fits
        if fits or warning == "return-type" and leaves_the_value(text, line) \
                or warning == "conditional-uninitialized" and always_runs(text, line, message):
            explained += 1
        else:
            failures.append("%s:%d: %s%s" % (path, line, "cannot be compiled: " if "error" in kind else "", message)
                            + (" [%s]" % warning if warning else ""))
    return failures, explained, used


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source", nargs="*", help="only these; for an .inc file or a header, the sources that include it")
    args = ap.parse_args(argv)
    if not shutil.which("clang"):
        sys.exit("lint: clang is not installed (package `clang` on most systems)")
    paths = everything = sources(ROOT, project.VERSION)
    if args.source:
        wanted = {os.path.normpath(path) for path in args.source}
        for path in wanted:
            if not os.path.isfile(os.path.join(ROOT, path)):
                sys.exit("lint: no file " + path)
        paths = sorted(changedunits.affected(everything, wanted))
        if not paths:
            sys.exit("lint: nothing to check: third-party text, or a file %s does not have" % project.VERSION)
    reasons = read_reasons(os.path.join(ROOT, REASONS))
    failures, explained, used = check(ROOT, paths, project.VERSION, reasons)
    if not args.source and project.VERSION == project.DEFAULT_VERSION:
        failures += ["%s: fits nothing any more: %s" % (REASONS, "  ".join(r[:3])) for r in reasons if r not in used]
    print("\n".join(failures + ["lint: %d files, %d findings with a reason, %d problems" % (len(paths), explained, len(failures))]))
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
