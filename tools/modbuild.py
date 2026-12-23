#!/usr/bin/env python3
"""modbuild.py — build the changed game (`make mod`): docs/changing-the-game.md.

Compiles the files of link-order.tsv, each with its unit's compiler and settings (units.tsv), links them with
tools/gamelink.py and writes to build/mod/, for another version than the USA one to build/<GAMEID>/mod/:

    SLUS_208.36     the executable, in the shape of the original's
    game.elf        the same program with its symbols, for a debugger
    game.elf.map    where everything stands

A file is compiled again only when it, something it includes or its settings changed. Nothing is compared to pass or
fail: the original executable is read to say what is different, function by function. Unchanged source gives the
original's bytes, which --check demands.

The three versions share the order, the exceptions and the linker script of config/SLUS-20836/. A version with files of
its own names them in config/<GAMEID>/link-order.tsv; one whose link differs says in what in config/<GAMEID>/link-exceptions.tsv.
"""
import argparse
import os
import struct
import subprocess
import sys

import buildcache
import cc
import changedunits
import forkpool
import gamelink
import kpatch
import originalplaces
import project
import unitprofiles
import vuasm

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBRARIES = ("src/third_party/", "src/newlib/", "src/libgcc/", "src/sony/", "src/cri/")
# settings that shape an object for the matching build's comparison
COMPARISON_FLAGS = ("--data-only", "--allocate-common")


def read_order(path, columns, expected):
    """The rows of a link-order.tsv, whose first column is a source file."""
    rows = []
    with open(path) as fh:
        for number, line in enumerate(fh, 1):
            if line.strip() and not line.startswith("#"):
                fields = line.rstrip("\n").split("\t")
                if len(fields) != columns or not os.path.isfile(os.path.join(ROOT, fields[0])):
                    raise gamelink.LinkError("%s, line %d: expected %s" % (os.path.relpath(path, ROOT), number, expected))
                rows.append(fields)
    return rows


def link_order(path, own=None):
    """[(source, unit name, the name the link gives the file)] of link-order.tsv. `own` is a version's list of the
    files only it has, each with the file it stands behind."""
    rows = read_order(path, 2, "an existing source file, a tab and a unit of units.tsv")
    for source, unit, before in read_order(own, 3, "an existing source file, a unit of units.tsv and the file in front "
                                                   "of it, with tabs between them") if own else []:
        at = [i for i, row in enumerate(rows) if row[0] == before]
        if not at:
            raise gamelink.LinkError("%s: %s is to stand behind %s, which is not in the list"
                                     % (os.path.relpath(own, ROOT), source, before))
        rows.insert(at[-1] + 1, [source, unit])
    sources = [source for source, _unit in rows]
    return [(source, unit, source[len("src/"):] + ("@" + unit if sources.count(source) > 1 else ""))
            for source, unit in rows]


def profiles(table):
    """{unit name: its compiler and settings}. An assembly file has a second row for its data alone."""
    out = {}
    for unit in table.units:
        if unit.name not in out or "--data-only" in out[unit.name].flags:
            out[unit.name] = unit
    return out


def included(source, graph):
    """`source` and every file it includes, directly or not."""
    seen, todo = set(), [source]
    while todo:
        path = todo.pop()
        if path in seen:
            continue
        seen.add(path)
        if path not in graph:
            graph[path] = [p for p in dict.fromkeys(changedunits._includes(path, ROOT))
                           if os.path.isfile(os.path.join(ROOT, p))]
        todo += graph[path]
    return sorted(seen)


def compile_all(rows, table, folder, jobs):
    """Compile what changed -> {name: object}. Raises LinkError with the compiler's words."""
    units, graph, wanted = profiles(table), {}, []
    patches = buildcache.tree_sha(kpatch.PATCH_DIR)
    tools = buildcache.sha(*[buildcache.file_sha(os.path.join(ROOT, "tools", name))
                             for name in ("cc.py", "eegcc_compile.py", "vuasm.py", "kpatch.py")])
    for source, name, label in rows:
        unit = units.get(name)
        if unit is None:
            raise gamelink.LinkError("%s: units.tsv has no unit %s" % (source, name))
        executable, digest = table.compilers[unit.compiler]
        compiler = unitprofiles.checked_executable(executable, digest)
        flags = " ".join(f for f in unitprofiles.command_flags(
            unitprofiles.Profile(compiler, unit.flags, unit.exceptions)).split() if f not in COMPARISON_FLAGS)
        files = included(source, graph)
        preludes = cc.split_session_preludes(flags)[1]
        kernel = patches if source.startswith("src/sony/libkernl/") else ""
        key = buildcache.sha(digest, flags, tools, kernel, *[p + buildcache.file_sha(os.path.join(ROOT, p))
                                                             for p in files + preludes])
        wanted.append((source, label, compiler, flags, os.path.join(folder, label + "." + key[:20] + ".o")))
    missing = [row for row in wanted if not os.path.exists(row[4])]
    if missing:
        print("modbuild: compiling %d of %d files" % (len(missing), len(rows)), flush=True)
    failed = [said for said in forkpool.imap(compile_one, missing, jobs) if said]
    if failed:
        raise gamelink.LinkError("\n".join(failed))
    for _source, label, _compiler, _flags, path in wanted:
        beside, name = os.path.split(path)
        for old in os.listdir(beside):                  # the object of the file's last state
            if old != name and old.startswith(os.path.basename(label) + ".") and len(old) == len(name):
                os.remove(os.path.join(beside, old))
    return {label: path for _source, label, _compiler, _flags, path in wanted}


def compile_one(row):
    source, _label, compiler, flags, path = row
    stage = os.path.join(cc.scratch_dir(), "%d.o" % os.getpid())
    wibo = os.environ.get("DW4_WIBO", os.path.join(ROOT, "local", "wibo"))
    result = subprocess.run(cc.compile_argv(wibo, compiler, flags, source, stage), cwd=ROOT, capture_output=True,
                            text=True, env=dict(os.environ, MWCIncludes=os.path.join(ROOT, "src")))
    if result.returncode or not os.path.exists(stage):
        return "%s does not compile:\n%s" % (source, (result.stdout + result.stderr).strip())
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(stage, "rb") as fh:
        data = fh.read()
    os.remove(stage)
    with open(path + ".tmp", "wb") as fh:
        fh.write(data)
    os.replace(path + ".tmp", path)
    return None


def load_units(rows, objects):
    return [gamelink.Unit(label, objects[label], library=source.startswith(LIBRARIES),
                          vector_unit=vuasm.is_programs(source)) for source, _unit, label in rows]


def linked_program(elf):
    """(the bytes the linker placed from the start of the program, the end of its memory)."""
    with open(elf, "rb") as fh:
        data = fh.read()
    offset, = struct.unpack_from("<I", data, 0x1C)
    _type, at, start, _physical, size, memory = struct.unpack_from("<6I", data, offset)
    return data[at:at + size], start + memory


def executable(original, image, end):
    """The original's executable file with another program in it: its headers say the new sizes."""
    image += bytes(-len(image) % 128)
    held, old = bytearray(original.file), len(original.image)
    program, = struct.unpack_from("<I", held, 0x1C)
    first, = struct.unpack_from("<I", held, program + 4)
    grown = len(image) - old
    out = held[:first] + image + held[first + old:]

    def later(at):
        value, = struct.unpack_from("<I", out, at)
        if value >= first + old:
            struct.pack_into("<I", out, at, value + grown)

    later(0x20)
    struct.pack_into("<II", out, program + 16, len(image), end - original.start)
    later(program + 32 + 4)
    struct.pack_into("<II", out, program + 32 + 8, end, end)
    sections, = struct.unpack_from("<I", out, 0x20)
    count, = struct.unpack_from("<H", out, 0x30)
    for at in range(sections, sections + 40 * count, 40):
        kind, _flags, address = struct.unpack_from("<3I", out, at + 4)
        later(at + 16)
        if kind and address == original.start:
            struct.pack_into("<I", out, at + 20, len(image))
        elif kind and address == original.end:
            struct.pack_into("<I", out, at + 12, end)
    return bytes(out)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", default=project.VERSION)
    ap.add_argument("--elf", help="the original executable (default: the one in orig/<GAMEID>/)")
    ap.add_argument("--out", help="default: build/mod/, build/<GAMEID>/mod/ for the other versions")
    ap.add_argument("--jobs", type=int, default=forkpool.default_jobs())
    ap.add_argument("--check", action="store_true", help="fail unless the program is the original's, byte for byte")
    ap.add_argument("--plain", action="store_true",
                    help="use of link-exceptions.tsv only what names things, to see how far the order alone goes")
    ap.add_argument("--exceptions", action="store_true",
                    help="measure link-exceptions.tsv again: after a change to the matched source, never to a changed game")
    a = ap.parse_args(argv)
    a.out = a.out or os.path.join(ROOT, project.build("mod", a.version))
    shared = os.path.join(ROOT, "config", project.DEFAULT_VERSION)

    def own(name):
        """The version's own file of that name, None without one."""
        path = os.path.join(ROOT, "config", a.version, name)
        return path if a.version != project.DEFAULT_VERSION and os.path.exists(path) else None

    def table(name):
        return os.path.join(ROOT, project.table(name, a.version))

    settings = project.read_config(a.version)
    original = originalplaces.Original(a.elf or os.path.join(ROOT, settings["object"]))
    shared_path, own_path = os.path.join(shared, "link-exceptions.tsv"), own("link-exceptions.tsv")
    try:
        rows = link_order(os.path.join(shared, "link-order.tsv"), own("link-order.tsv"))
        profile = unitprofiles.load(table("units.tsv"))
        units = load_units(rows, compile_all(rows, profile, os.path.join(a.out, "obj"), a.jobs))
        shared_rows = exceptions = gamelink.read_exceptions(shared_path)
        if own_path:
            exceptions = gamelink.read_exceptions(own_path, shared_rows)
        written = [row for row in exceptions if row[0] == "name"]
        script = os.path.join(shared, "game.ld")
        places = originalplaces.Places(original, rows, profile, table("unit-objects.json"), table("symbols.txt"))
        if a.exceptions:
            exceptions = gamelink.measure(units, written, gamelink.script_names(script), places.other_copies(units),
                                          places.of, original.constant_at)
            if a.version == project.DEFAULT_VERSION:
                gamelink.write_exceptions(shared_path, exceptions)
            else:       # measured for this version: a file of its own holds what differs, and the link below reads it back
                own_path = os.path.join(ROOT, "config", a.version, "link-exceptions.tsv")
                gamelink.write_exceptions(own_path, exceptions, shared_rows)
                exceptions = gamelink.read_exceptions(own_path, shared_rows)
            print("modbuild: %s: %d exceptions" % (os.path.relpath(own_path or shared_path, ROOT), len(exceptions)))
        elf = os.path.join(a.out, "game.elf")
        program = gamelink.link(units, written if a.plain else exceptions, script, os.path.join(a.out, "link"), elf)
    except gamelink.LinkError as error:
        print("modbuild: the game was not built:\n" + str(error), file=sys.stderr)
        return 1
    image, end = linked_program(elf)
    new = executable(original, image, end)
    path = os.path.join(a.out, settings["boot_file"])
    with open(path, "wb") as fh:
        fh.write(new)
    for name, first, second in program.clashes:
        print("modbuild: warning: %s and %s both define %s; the first one is used"
              % (first.name, second.name, gamelink.spoken(name)))
    shown = os.path.relpath(path, ROOT)
    print("%s: %d files, the program is %d bytes" % (path if shown.startswith("..") else shown, len(units), len(image)))
    if new == original.file:
        print("It is the original, byte for byte.")
        return 0
    for line in originalplaces.report(program, places, original, image, end):
        print(line)
    return 1 if a.check else 0


if __name__ == "__main__":
    sys.exit(main())
