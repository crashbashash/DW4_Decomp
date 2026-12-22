#!/usr/bin/env python3
"""Diff DW4 save story-state (BASE_FLAG / BASE_FLAGFOLDER / BASE_COUNTER).

Usage: diff_story.py <save_a> <save_b>
Inputs are extracted 81920-byte saves or PS2 memory-card images (optional ps2mc).
Prints byte diffs in the story regions between two saves.
"""
import argparse
from pathlib import Path

BLOCK = 0xA000          # a save is two copies of one block
NBLOCKS = 2
SAVE_NAME = "BASLUS-20836savedata"
REGIONS = {
    'flags':   (0x320, 1024),      # BASE_FLAG (1024 x u8, ids 0..936)
    'folder':  (0x720, 12),        # BASE_FLAGFOLDER (12 x u8)
    'counter': (0x72c, 0x50),      # BASE_COUNTER + gap
}


def find_entry(mc, dirname, filename):
    for e in mc.find_sub_entries(mc.get_root_entry()):
        if e.name == dirname and e.is_dir():
            for f in mc.find_sub_entries(e):
                if f.is_file() and f.name == filename:
                    return f
    return None


def read_save_payload(path):
    """Read an extracted USA save or its memory-card entry without modifying it."""
    path = Path(path)
    if path.stat().st_size == BLOCK * NBLOCKS:
        return path.read_bytes()
    from ps2mc_extract import SB_MAGIC, open_card
    with path.open("rb") as stream:
        if not stream.read(len(SB_MAGIC)).startswith(SB_MAGIC):
            raise ValueError("expected an 81920-byte DW4 save or a PS2 memory-card image")
    try:
        card, _ = open_card(path)
    except ModuleNotFoundError as exc:
        if exc.name != "ps2mc":
            raise
        raise ValueError("memory-card images require the optional ps2mc package; "
                         "an extracted 81920-byte save needs no extra package") from exc
    try:
        entry = find_entry(card, SAVE_NAME, SAVE_NAME)
        if entry is None:
            raise ValueError("memory card has no USA DW4 savedata entry")
        payload = card.read_data_cluster(entry)
        if len(payload) != BLOCK * NBLOCKS:
            raise ValueError("DW4 savedata entry must contain 81920 bytes")
        return bytes(payload)
    finally:
        card.file.close()


def story_state(path):
    raw = read_save_payload(path)
    return {region: raw[off:off + size] for region, (off, size) in REGIONS.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("save_a")
    parser.add_argument("save_b")
    parser.add_argument("--full", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    a_path, b_path = args.save_a, args.save_b
    try:
        a, b = story_state(a_path), story_state(b_path)
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    print(f"# {a_path}  ->  {b_path}")
    for region in ('flags', 'folder', 'counter'):
        ba, bb = a[region], b[region]
        base = REGIONS[region][0]
        for i, (x, y) in enumerate(zip(ba, bb)):
            if x != y:
                off = base + i
                print(f"{region} +{i:03x} (off 0x{off:04x}): 0x{x:02x} -> 0x{y:02x}")


if __name__ == '__main__':
    main()
