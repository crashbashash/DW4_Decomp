"""mod_scripts.py — the game's Lua scripts, changed and back in the archive (`make mod-iso`, docs/changing-the-game.md).

`lua/` holds every script of NDMW.AFS as text. This compiles each one and compares it with the one on the disc. A
script that says something else goes into its stage's file (an .igb file, docs/engine/igbinary-format.md) in the
form the game reads: Lua 4.0.1's, with 32-bit sizes. It may be longer or shorter than before.
"""
import hashlib
import json
import os
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import igb
import lua_roundtrip
import lua_tree
from lua_decompile import luac_text, parse_chunk
from mod_archive import Changes, ModError

ARCHIVE = "NDMW.AFS"
LUAC = os.path.join(ROOT, "local", "lua-4.0.1", "bin", "luac")
# what every script of the game starts with: Lua 4.0, little-endian, 32-bit numbers, sizes and instructions, and a
# number to test the form of the 64-bit ones with
HEADER = b"\x1bLua\x40\x01\x04\x04\x04\x20\x06\x09\x08" + struct.pack("<d", 3.14159265358979323846e8)


def compiled(luac, path, folder):
    """The function luac makes of the script `path`."""
    with open(path, encoding="utf-8") as fh:
        source = luac_text(fh.read())
    out = os.path.join(folder, "script.luac")
    result = subprocess.run([luac, "-s", "-o", out, "-"], input=source, capture_output=True, text=True)
    if result.returncode:
        raise ModError("%s does not compile: %s" % (
            os.path.relpath(path, ROOT), (result.stderr.strip().splitlines() or ["luac failed"])[0]))
    with open(out, "rb") as fh:
        return lua_roundtrip.HostChunk(fh.read()).function()


def for_the_game(function):
    """The script as the game reads it."""
    return HEADER + _function(function)


def _function(function):
    def text(value):
        if value is None:
            return struct.pack("<I", 0)
        raw = value.encode("latin1") + b"\0"
        return struct.pack("<I", len(raw)) + raw

    out = text(function["source"]) + struct.pack(
        "<iiBi", 0, function["numparams"], function["is_vararg"], function["maxstack"])
    out += struct.pack("<ii", 0, 0)                                 # no names of locals, no line numbers
    out += struct.pack("<i", len(function["kstr"])) + b"".join(map(text, function["kstr"]))
    out += struct.pack("<i%dd" % len(function["knum"]), len(function["knum"]), *function["knum"])
    out += struct.pack("<i", len(function["kproto"])) + b"".join(map(_function, function["kproto"]))
    return out + struct.pack("<i%dI" % len(function["code"]), len(function["code"]), *function["code"])


def with_scripts(data, scripts):
    """The .igb file `data` with other scripts, {number of the script in the file: its bytes}."""
    held = igb.File(data)
    owners = sorted(held.of("beLuaDataObject"), key=lambda o: held.get(o, "_data").offset)
    changes = Changes(held)
    for number, script in scripts.items():
        if number >= len(owners):
            raise ModError("the stage has %d scripts, so there is no place for number %d" % (len(owners), number))
        changes.block(held.get(owners[number], "_data"))[:] = script
        changes.field(owners[number], "_dataSize", len(script))
    return changes.data()


def changed_scripts(archive, state, luac=LUAC):
    """{file of the archive: {number of the script in it: (path, the script's bytes)}} of the scripts in `lua/` that
    say something else than the disc's. `state` is a file that remembers the ones that do not."""
    if not os.path.exists(luac):
        raise ModError("%s is missing: python3 tools/download_tools.py builds it" % os.path.relpath(luac, ROOT))
    disc = hashlib.sha1(repr(archive.files).encode()).hexdigest()
    try:
        with open(state) as fh:
            same = json.load(fh)
    except (OSError, ValueError):
        same = {}
    if same.get("disc") != disc:
        same = {"disc": disc}
    out, now = {}, {"disc": disc}
    with tempfile.TemporaryDirectory() as folder:
        for number in sorted(lua_tree.stage_dirs()):
            open_ones = []
            for script, path in lua_tree.chunks(number):
                with open(path, "rb") as fh:
                    digest = hashlib.sha1(fh.read()).hexdigest()
                name = os.path.relpath(path, ROOT)
                if same.get(name) == digest:
                    now[name] = digest
                else:
                    open_ones.append((script, path, name, digest))
            if not open_ones:
                continue
            data, originals, at = archive.read(number), [], 0
            while (at := data.find(HEADER[:5], at)) >= 0:
                function, size = parse_chunk(data, at)
                originals.append(function)
                at += size
            for script, path, name, digest in open_ones:
                function = compiled(luac, path, folder)
                if script < len(originals) and not lua_roundtrip.compare(originals[script], function):
                    now[name] = digest
                else:
                    out.setdefault(number, {})[script] = (path, for_the_game(function))
    os.makedirs(os.path.dirname(state), exist_ok=True)
    with open(state, "w") as fh:
        json.dump(now, fh, indent=0)
    return out


def files(archive, scripts):
    """{number: the changed file} of the archive for what changed_scripts found."""
    out = {}
    for number, held in scripts.items():
        try:
            out[number] = with_scripts(archive.read(number), {script: data for script, (_path, data) in held.items()})
        except ModError as error:
            raise ModError("%s: %s" % (os.path.relpath(next(iter(held.values()))[0], ROOT), error))
    return out
