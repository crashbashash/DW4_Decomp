#!/usr/bin/env python3
"""mod_sounds.py — the game's music as WAV files to replace, and back (`make mod-sounds`, docs/changing-the-game.md).

    python3 tools/mod_sounds.py [--version GAMEID] [--disc PATH]

writes the 79 pieces the game plays from the disc into sounds/: music, ambience and a few long effects, entries 0 to 78
of NDMW.AFS, under the developers' names. A file it finds there stays as it is. sounds/list.tsv says what the scripts
call each piece, which stages play it and which part repeats; `from` and `to`, counted in samples, can be changed there.

tools/mod_iso.py compares them with the disc and encodes what differs (tools/adx.c, built with the host's cc). The files
are game data: git ignores the folder.
"""
import argparse
import collections
import csv
import hashlib
import os
import struct
import subprocess
import sys
import wave

import make_iso
import project
from mod_archive import Archive, ModError, folder as folder_of, root_record

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import igb
import lua_tree

LIST = "list.tsv"
CODER = os.path.join(ROOT, "build", "mod", "adx")
PIECES = 79             # the first files of NDMW.AFS
COLUMNS = ("piece", "seconds", "rate", "channels", "from", "to", "kind", "names", "stages", "print")
KINDS = {1: "music", 2: "ambience", 3: "effect", 4: "effect"}
SECTOR, BLOCK, BLOCK_SAMPLES = 2048, 18, 32
MARK = b"(c)CRI"

Header = collections.namedtuple("Header", "size channels rate samples cutoff history loop")


def header(data):
    """What an ADX file says of itself: `loop` is (first sample, the one behind the last) or None."""
    mark, size, kind, block, bits, channels, rate, samples, cutoff, version, flags = struct.unpack_from(
        ">2H4B2IH2B", data)
    if (mark, kind, block, bits, version, flags) != (0x8000, 3, BLOCK, 4, 4, 0) or data[size - 2:size + 4] != MARK:
        raise ModError("this is not the kind of ADX file the game has")
    history, loop = struct.unpack_from(">4h", data, 24)[:2 * channels], None
    # the loops stand between the fixed part and the mark; a short header has no room for them
    if size + 4 >= 56 + len(MARK) and struct.unpack_from(">H", data, 34)[0]:
        first, _at, last, _end = struct.unpack_from(">4I", data, 40)
        loop = first, last
    return Header(size + 4, channels, rate, samples, cutoff, history, loop)


def coder(*args, data):
    source = os.path.join(ROOT, "tools", "adx.c")
    if not os.path.exists(CODER) or os.path.getmtime(CODER) < os.path.getmtime(source):
        os.makedirs(os.path.dirname(CODER), exist_ok=True)
        try:
            built = subprocess.run(["cc", "-O2", "-o", CODER, source, "-lm"], capture_output=True, text=True)
        except FileNotFoundError:
            raise ModError("the sounds need a C compiler for this computer, `cc`") from None
        if built.returncode:
            raise ModError("tools/adx.c: " + built.stderr)
    return subprocess.run([CODER, *map(str, args)], input=data, capture_output=True, check=True).stdout


def decoded(data):
    """(header, 16-bit samples) of an ADX file."""
    head = header(data)
    pcm = coder("decode", head.channels, head.cutoff, head.rate, *head.history, data=data[head.size:])
    return head, pcm[:2 * head.channels * head.samples]


def encoded(pcm, channels, rate, cutoff, loop):
    """An ADX file of these samples. A loop's start is put on a block, at most 31 samples earlier, and that block on a
    sector, as the game's own files have it."""
    first, last = loop or (0, len(pcm) // (2 * channels))
    first -= first % BLOCK_SAMPLES
    unit = BLOCK * channels
    start = 56 + len(MARK) + 2
    if loop:
        start += -(start + first // BLOCK_SAMPLES * unit) % SECTOR
    out = bytearray(start)
    struct.pack_into(">2H4B2IH2B", out, 0, 0x8000, start - 4, 3, BLOCK, 4, channels, rate, last, cutoff, 4, 0)
    if loop:
        struct.pack_into(">4H4I", out, 32, 0, 1, 0, 1, first, start + first // BLOCK_SAMPLES * unit,
                         last, start + -(-last // BLOCK_SAMPLES) * unit)
    out[-len(MARK):] = MARK
    out += coder("encode", channels, cutoff, rate, data=pcm[:2 * channels * last])
    rest = -(len(out) + 4) % SECTOR if loop else BLOCK - 4
    return bytes(out) + struct.pack(">2H", 0x8001, rest) + bytes(rest)


def played(scenes):
    """{piece: (kinds, names, stages)} from the sound file of each stage."""
    stages, out = sorted(lua_tree.stage_dirs().items()), {}
    for number in range(PIECES, len(scenes.files) - 1):
        data = scenes.read(number)
        if b"beSoundInfo" not in data[:65536] or not igb.is_igb(data):
            continue
        held = igb.File(data)
        for info in held.of("beSoundInfo"):
            files = [o.name for o in held.refs(held.get(info, "_fnameList"))]
            # a stage's own file follows its sounds
            stage = next((os.path.basename(folder) for entry, folder in stages if entry > number), "")
            for sound in held.of("beSoundData"):
                name = files[sound.fields["_fnameIdx"]]
                if name.startswith("[0."):
                    kinds, names, where = out.setdefault(int(name[3:-1]), (set(), set(), []))
                    kinds.add(KINDS[sound.fields["_type"]])
                    names.add(sound.name)
                    if stage not in where:
                        where.append(stage)
    return out


def fingerprint(channels, rate, pcm):
    return hashlib.sha1(struct.pack("<2I", channels, rate) + pcm).hexdigest()


def write_sounds(disc, folder):
    """Write every piece that is not in the folder yet, and the list -> (how many written, how many kept)."""
    listed = os.path.join(folder, LIST)
    if os.path.exists(listed):
        os.rename(listed, listed + ".old")          # its loops may have been edited
    os.makedirs(folder, exist_ok=True)
    new = 0
    with open(disc, "rb") as image, open(listed, "w", encoding="utf-8", newline="") as fh:
        scenes = Archive(image, root_record(image, "NDMW.AFS")[1])
        uses, called = played(scenes), igb.developers_names("NDMW.AFS")
        out = csv.writer(fh, delimiter="\t", lineterminator="\n")
        out.writerow(COLUMNS)
        for number in range(PIECES):
            head, pcm = decoded(scenes.read(number))
            kinds, names, stages = uses.get(number, ((), (), ()))
            file = "%02d-%s.wav" % (number, os.path.splitext(called[number][1])[0])
            loop = head.loop and (head.loop[0], "end" if head.loop[1] >= head.samples else head.loop[1]) or ("", "")
            out.writerow([file, "%.1f" % (head.samples / head.rate), head.rate, head.channels, *loop,
                          " ".join(sorted(kinds)), " ".join(sorted(names)), " ".join(stages),
                          fingerprint(head.channels, head.rate, pcm)])
            if not os.path.exists(os.path.join(folder, file)):
                with wave.open(os.path.join(folder, file), "wb") as sound:
                    sound.setnchannels(head.channels)
                    sound.setsampwidth(2)
                    sound.setframerate(head.rate)
                    sound.writeframes(pcm)
                new += 1
    return new, PIECES - new


def wanted_loop(row, samples):
    """The loop a line of the list asks for. Raises ValueError with what is wrong with it."""
    first, last = row["from"].strip(), row["to"].strip()
    if not first and not last:
        return None
    try:
        loop = int(first), samples if last == "end" else int(last)
    except ValueError:
        raise ValueError("`from` and `to` are numbers of samples, or `end`, or both empty") from None
    if not 0 <= loop[0] < loop[1] <= samples:
        raise ValueError("it cannot repeat from %d to %d: it has %d samples" % (*loop, samples))
    return loop


def changed_sounds(scenes, folder):
    """([what is new], {number in NDMW.AFS: the ADX file}) of the pieces or loops that are not the disc's."""
    listed = os.path.join(folder, LIST)
    if not os.path.exists(listed):
        raise ModError("%s is missing: `make mod-sounds` writes it" % os.path.relpath(listed, ROOT))
    with open(listed, encoding="utf-8", newline="") as fh:
        rows = {row["piece"]: row for row in csv.DictReader(fh, delimiter="\t")}
    notes, out, wrong = [], {}, []
    for file in sorted(name for name in os.listdir(folder) if name.lower().endswith(".wav")):
        path, row = os.path.join(folder, file), rows.get(file)
        try:
            if row is None:
                raise ValueError("no piece of the game has this name; nothing would play it")
            try:
                with wave.open(path, "rb") as sound:
                    form = sound.getnchannels(), sound.getframerate(), sound.getsampwidth()
                    pcm = sound.readframes(sound.getnframes())
            except (wave.Error, EOFError) as error:
                raise ValueError("this is not a WAV file of whole numbers (%s)" % error) from None
            if form != (int(row["channels"]), int(row["rate"]), 2):
                raise ValueError("it has %d channels, %d samples a second and %d bits, and has to have %s, %s and 16" % (
                    form[0], form[1], 8 * form[2], row["channels"], row["rate"]))
            channels, rate, _width = form
            loop, number = wanted_loop(row, len(pcm) // (2 * channels)), int(file[:2])
            head = header(scenes.read(number)[:2 * SECTOR])
            if fingerprint(channels, rate, pcm) == row["print"] and loop == head.loop:
                continue
            if len(pcm) < 2 * channels * BLOCK_SAMPLES:
                raise ValueError("it is empty")
        except ValueError as error:
            wrong.append("%s: %s" % (os.path.relpath(path, ROOT), error))
            continue
        last = loop[1] if loop else len(pcm) // (2 * channels)
        notes.append("%s: %.1f seconds, %s" % (os.path.relpath(path, ROOT), last / rate, "repeats from %.1f" % (
            loop[0] / rate) if loop else "plays once"))
        out[number] = encoded(pcm, channels, rate, head.cutoff, loop)
    if wrong:
        raise ModError("\n".join(wrong))
    return notes, out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--version", default=project.VERSION)
    ap.add_argument("--disc", help="the disc image to read (default: the *.iso in orig/<GAMEID>/)")
    a = ap.parse_args(argv)
    try:
        new, kept = write_sounds(a.disc or make_iso.find_disc(a.version), folder_of("sounds", a.version))
    except ModError as error:
        raise SystemExit("mod_sounds: %s" % error)
    print("sounds/: %d pieces written%s" % (new, ", %d were there and stay as they are" % kept if kept else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
