#!/usr/bin/env python3
"""permuter_one.py — turn one function into a decomp-permuter project and run it.

Given a function's address and a C source of it, this builds the project from the retail bytes:

    <dir>/base.c    the source (the permuter mutates this)
    <dir>/target.o  the retail function, assembled symbolically
    <dir>/compile.sh  the compiler and flags the build uses for the function

`--base` is a self-contained file that defines the function: the permuter parses it as plain C, so it
needs its declarations written out instead of included. A `.cpp` file is compiled as C++.

Two things have to line up or every run scores 0 forever:

* **the target must carry relocations against the same symbol names the C does.**
  `retailasm.asm_for` emits `%hi(SYM)`/`%lo(SYM)` and named `jal` targets, so assembling its listing
  produces exactly the HI16/LO16/26 relocations MWCC emits for the same identifiers;
* **`as` pads every section to 16 bytes**, and the permuter disassembles the whole
  object, so `sh_size` is rewritten down to the real function size.

The permuter's score is a diff, not proof (it ignores branch targets): put a result at 0 into the
function's own file and run `tools/check.py` on that.

Usage:
  permuter_one.py 0x100240 --base draft.c --budget 120     # build + search 120 s
  permuter_one.py 0x100240 --base draft.c --build-only     # just the project dir
  permuter_one.py 0x100240                                 # search again from the project's own base.c

Projects default to build/permuter/, which Git ignores. --outdir
selects that project root; each function has its own named subdirectory.
"""
import argparse
import os
import re
import shlex
import shutil
import signal
import struct
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

import cc                         # noqa: E402
import retailasm                  # noqa: E402
import unitobjects                # noqa: E402
import unitprofiles               # noqa: E402
import verify                     # noqa: E402

PERMUTER = os.environ.get("DW4_PERMUTER", os.path.join(ROOT, "local", "decomp-permuter"))
VENV_PY = os.environ.get("DW4_PERMUTER_PY",
                         os.path.join(ROOT, "local", "permuter-venv", "bin", "python"))
ELF = os.path.join(ROOT, "orig", "SLUS-20836", "SLUS_208.36")
SYMBOLS = os.path.join(ROOT, "config", "SLUS-20836", "symbols.txt")

# The permuter hands over preprocessed C text: any `extern "C"` is gone, so C++ gets it back here, and the
# `typedef _Bool bool;` its parser needs goes, since MWCC's C++ rejects it. The flags' paths are relative to the repository.
COMPILE_SH = """#!/bin/bash
# Driven by decomp-permuter as:  bash compile.sh <source.c> -o <out.o>
set -u
out=$(realpath -m "$3")
tmp=$(mktemp --suffix=%(suffix)s)
{
    printf '#ifdef __cplusplus\\nextern "C" {\\n#endif\\n'
    sed '/^typedef .* bool;$/d' "$1"
    printf '\\n#ifdef __cplusplus\\n}\\n#endif\\n'
} > "$tmp"
cd %(root)s
%(command)s
rc=$?
rm -f "$tmp"
exit $rc
"""

SETTINGS = 'compiler_type = "mwcc"\n'


def as_to_gnu_as(listing, name):
    """`retailasm.asm_for`'s listing -> something GNU `as` accepts."""
    out = [".set arch=r5900", ".set noat", ".set noreorder", ".set nomacro", ".text",
           ".globl %s" % name, "%s:" % name]
    for line in listing.splitlines():
        s = line.strip()
        if not s or s.startswith(".set"):
            continue
        if s.startswith("glabel ") or s.startswith("endlabel "):
            continue
        out.append(line)
    return "\n".join(out) + "\n"


def compile_script(va, suffix):
    """compile.sh for the function at `va`: the compiler and flags of its unit."""
    group = unitobjects.group_for(va, None)
    found = unitprofiles.resolve(group.owner if group else va, verify.FLAGS_DEFAULT, verify.MWCC_DEFAULT, symbols=SYMBOLS)
    profile = found.override or found.profile
    argv = cc.compile_argv(verify.WIBO_DEFAULT, profile.compiler, unitprofiles.command_flags(profile), "SOURCE" + suffix, "OBJECT")
    places = {"SOURCE" + suffix: '"$tmp"', "OBJECT": '"$out"'}
    return COMPILE_SH % {"suffix": suffix, "root": shlex.quote(ROOT), "command": " ".join(places.get(a) or shlex.quote(str(a)) for a in argv)}


def build(va, outdir, table, names, bysym, base=None):
    """-> (name, None), or (None, why not). Without `base` the project's own base.c is kept."""
    size, name = bysym[va]
    kept = os.path.join(outdir, "base.c")
    if not base and not os.path.exists(kept):
        return None, "%s does not exist: give a source with --base" % kept
    os.makedirs(outdir, exist_ok=True)
    text = retailasm.asm_for(va, name, size, table, names, bounds=retailasm.load_bounds(ELF))
    open(os.path.join(outdir, "target.s"), "w").write(as_to_gnu_as(text, name))
    r = subprocess.run(["mipsel-linux-gnu-as", "-march=r5900", "-G0", "-o",
                        os.path.join(outdir, "target.o"), os.path.join(outdir, "target.s")],
                       capture_output=True, text=True)
    if r.returncode:
        return None, "assemble failed: " + (r.stderr or r.stdout).strip()[:200]
    _shrink_text(os.path.join(outdir, "target.o"), size)
    if base:
        shutil.copyfile(base, kept)
        script = os.path.join(outdir, "compile.sh")
        open(script, "w").write(compile_script(va, os.path.splitext(base)[1] or ".c"))
        os.chmod(script, 0o755)
        open(os.path.join(outdir, "permuter_settings.toml"), "w").write(SETTINGS)
    return name, None


def _shrink_text(path, want):
    d = bytearray(open(path, "rb").read())
    shoff, = struct.unpack_from("<I", d, 0x20)
    entsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    strtab = shoff + shstrndx * entsize
    strbase, = struct.unpack_from("<I", d, strtab + 16)
    for i in range(shnum):
        o = shoff + i * entsize
        nameoff, = struct.unpack_from("<I", d, o)
        end = d.find(b"\0", strbase + nameoff)
        if d[strbase + nameoff:end].decode() == ".text":
            struct.pack_into("<I", d, o + 20, want)
            break
    open(path, "wb").write(d)


def permuter_env():
    """The environment the permuter runs in. It looks for `mips-linux-gnu-objdump`; a host whose
    binutils are installed under the little-endian name gets a link to that one on PATH (the tool
    reads the object's own endianness)."""
    env = dict(os.environ)
    if shutil.which("mips-linux-gnu-objdump") is None:
        have = shutil.which("mipsel-linux-gnu-objdump")
        if have:
            shim = os.path.join(ROOT, "build", "permuter-bin")
            os.makedirs(shim, exist_ok=True)
            link = os.path.join(shim, "mips-linux-gnu-objdump")
            if not os.path.exists(link):
                os.symlink(have, link)
            env["PATH"] = shim + os.pathsep + env.get("PATH", "")
    return env


def run(dirpath, budget, stop_on_zero=True, jobs=1):
    """-> (score, source). score 0 means the permuter thinks it matched."""
    cmd = [VENV_PY, os.path.join(PERMUTER, "permuter.py"), dirpath,
           "-j", str(jobs)] + (["--stop-on-zero"] if stop_on_zero else [])
    log_path = os.path.join(dirpath, "permuter.log")
    started = time.time()
    with open(log_path, "w") as log:
        p = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL,
                             env=permuter_env(), start_new_session=True)
        try:
            p.wait(timeout=budget)
        except subprocess.TimeoutExpired:
            os.killpg(p.pid, signal.SIGTERM)    # the whole group: its workers outlive it otherwise
            try:
                p.wait(timeout=10)
            except subprocess.TimeoutExpired:
                pass
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
    if p.returncode not in (0, None, -15) and time.time() - started < min(budget, 5):
        # it died at once: that is a setup fault (no objdump, no toml, a bad project), not a search result
        lines = [line for line in open(log_path, errors="replace").read().splitlines() if line.strip()]
        print("permuter failed to start in %s: %s" % (os.path.basename(dirpath), lines[-1][:200] if lines else "no output"),
              file=sys.stderr, flush=True)
    best, src = None, None
    for d in sorted(os.listdir(dirpath)):
        m = re.match(r"output-(\d+)-\d+$", d)
        if not m:
            continue
        s = int(m.group(1))
        if best is None or s < best:
            sp = os.path.join(dirpath, d, "source.c")
            if os.path.exists(sp):
                best, src = s, open(sp).read()
    return best, src


def project_root(outdir=None):
    """Keep target objects and search artifacts out of Git by default."""
    return os.path.abspath(outdir or os.path.join(ROOT, "build", "permuter"))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("address")
    ap.add_argument("--base", help="the C or C++ source to start from (default: the project's base.c)")
    ap.add_argument("--outdir", default=None, help="project root (default: build/permuter)")
    ap.add_argument("--budget", type=int, default=120, help="seconds to search")
    ap.add_argument("--jobs", type=int, default=4, help="permuter worker threads")
    ap.add_argument("--build-only", action="store_true")
    a = ap.parse_args(argv)

    with open(ELF, "rb") as image_file:
        img = image_file.read()
    syms = retailasm.load_symbols(SYMBOLS)
    names = {v: n for v, s, n in syms}
    bysym = {v: (s, n) for v, s, n in syms}
    va = int(a.address, 0)
    if va not in bysym:
        ap.error("no function starts at %s" % a.address)
    folder = os.path.join(project_root(a.outdir), names[va])
    name, err = build(va, folder, retailasm.disassemble(img, va, va + bysym[va][0]), names, bysym, a.base)
    if err:
        print("%s: %s" % (names[va], err), file=sys.stderr)
        return 1
    print("project: %s" % folder)
    if a.build_only:
        return 0
    score, src = run(folder, a.budget, jobs=a.jobs)
    if src is None:
        with open(os.path.join(folder, "permuter.log"), errors="replace") as log:
            if not re.search(r"base score = 0\b", log.read()):
                print("no improvement found")
                return 1
        with open(os.path.join(folder, "base.c")) as source:
            score, src = 0, source.read()
    with open(os.path.join(folder, "compile.sh")) as script:
        suffix = re.search(r"mktemp --suffix=(\S+)\)", script.read()).group(1)
    best = os.path.join(folder, "best" + suffix)
    with open(best, "w") as out:
        out.write(src)
    print("best score %d: %s" % (score, best))
    if score == 0:
        print("now put it into the function's file and run tools/check.py --function %s --cand FILE" % a.address)
    return 0 if score == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
