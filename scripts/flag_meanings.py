#!/usr/bin/env python3
"""
flag_meanings.py — every flag the game's scripts use: where it is read and written,
and what it means. The meanings of story flags are curated from manual analysis; the
others are guessed (device name for stage-local flags, cross-region for globals).

Output (written to the second argument; default docs/systems/flags):
  * flag-xref.tsv      — one row per operation: be:FLGset, be:FLGisOn, be:SYSctlFlagFolder
                         (the memory card's flags) and be:COUNTERset/get
                         (columns: docs/systems/flags/README.md)
  * flag-meanings.md   — curated story flags organized by category + a
                         full per-flag table with confidence.
  * flag-meanings.tsv  — one row per flag: id, meaning, confidence, evidence.

Usage:
  python3 scripts/flag_meanings.py lua docs/systems/flags
"""
import os
import re
import sys
from collections import defaultdict, Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build_lua_tree import ENTRY_MAP  # noqa: E402
import lua_tree  # noqa: E402

SRC = sys.argv[1] if len(sys.argv) > 1 else "lua"
OUTDIR = sys.argv[2] if len(sys.argv) > 2 else "docs/systems/flags"

ENTRY_INFO = {e: (stage, region, desc) for (e, region, stage, desc) in ENTRY_MAP}
REGION_BY_ENTRY = {e: region for (e, region, stage, desc) in ENTRY_MAP}


# ---------------------------------------------------------------------------
# Curated meanings (confidence: high/medium)
# ---------------------------------------------------------------------------
CURATED = {
    # ---- chapters (lobby, e0816) ------------------------------------------
    1: ("chapter: the lessons at the beginning", "high", "one of 1 to 6 is set at a time; set in e0816"),
    2: ("chapter: Death Valley is open", "high", "one of 1 to 6 is set at a time; set in e0816"),
    3: ("chapter: Death Valley's boss is beaten", "high", "one of 1 to 6 is set at a time; set in e0816"),
    4: ("chapter: Dry Land is open", "high", "one of 1 to 6 is set at a time; set in e0816"),
    5: ("chapter: Venom Jungle is open", "high", "one of 1 to 6 is set at a time; set in e0816"),
    6: ("chapter: Machine Pit is open", "high", "one of 1 to 6 is set at a time; set in e0816"),
    22: ("intro sub-step", "medium", "set in e0816"),
    20: ("Leomon is free, Goblin Fortress is done", "high", "set in e0786 at the end of his scene"),
    85: ("lobby story beat", "medium", "set in e0816"),

    # ---- boss defeat / story milestones -----------------------------------
    67: ("Boss 1 (Apocalymon) defeated", "high", "set=1 in boss stage e0730"),
    68: ("Boss 2 (BelialVamdemon) defeated", "high", "set=1 in e0737"),
    69: ("Boss 3 (Lucemon) defeated", "high", "set=1 in e0744"),
    70: ("Final boss (Devimon) defeated", "high", "set=1 in e0765"),
    86: ("Final boss / main story cleared", "high", "set=1 in e0765; checked with 6 in e0709"),
    83: ("Dungeon 4 (LordKnightmon) cleared", "high", "set=1 in e0425 (dng412b4)"),
    600: ("Boss 1 story scene done", "high", "set=1 in e0730"),
    603: ("Boss 2 story scene done", "high", "set=1 in e0737"),
    607: ("Boss 3 story scene done", "high", "set=1 in e0744"),
    610: ("Final boss story scene done", "high", "set=1 in e0765"),
    609: ("Dungeon 4 story scene done", "high", "set=1 in e0425"),

    # ---- quest chain (Digilfmon quest giver, e0820) -----------------------
    362: ("city intro battle (Infermon/Megadramon) done", "high", "set=1 in e0709"),
    376: ("quest under way: Barbarian Cave", "high", "set when taken, cleared at the reward (e0820, e0824)"),
    377: ("quest under way: Undead Yard", "high", "set when taken, cleared at the reward (e0820, e0824)"),
    378: ("quest under way: Forbidden Shrine", "high", "set when taken, cleared at the reward (e0820, e0824)"),
    379: ("quest under way: Captive Dungeon", "high", "set when taken, cleared at the reward (e0820, e0824)"),
    380: ("quest under way: Trader Hall", "high", "set when taken, cleared at the reward (e0820, e0824)"),
    381: ("quest under way: Dungeon of Doom", "high", "set when taken, cleared at the reward (e0820, e0824)"),
    384: ("the middle of the quest Barbarian Cave", "high", "set in the quest's dungeon"),
    385: ("the middle of the quest Undead Yard", "high", "set in the quest's dungeon"),
    386: ("the middle of the quest Forbidden Shrine", "high", "set in the quest's dungeon"),
    387: ("the middle of the quest Captive Dungeon", "high", "set in the quest's dungeon"),
    388: ("the middle of the quest Trader Hall", "high", "set in the quest's dungeon"),
    389: ("the middle of the quest Dungeon of Doom", "high", "set in the quest's dungeon"),

    # ---- quests done, for each difficulty --------------------------------
    426: ("quest done, normal: Barbarian Cave", "high", "set at the reward"),
    427: ("quest done, normal: Undead Yard", "high", "set at the reward"),
    428: ("quest done, normal: Forbidden Shrine", "high", "set at the reward"),
    429: ("quest done, normal: Captive Dungeon", "high", "set at the reward"),
    431: ("quest done, normal: Dungeon of Doom", "high", "set at the reward"),
    433: ("quest done, hard: Barbarian Cave", "high", "set at the reward"),
    434: ("quest done, hard: Undead Yard", "high", "set at the reward"),
    435: ("quest done, hard: Forbidden Shrine", "high", "set at the reward"),
    436: ("quest done, hard: Captive Dungeon", "high", "set at the reward"),
    437: ("quest done, hard: Trader Hall", "high", "set at the reward"),
    438: ("quest done, hard: Dungeon of Doom", "high", "set at the reward"),
    440: ("quest done, very hard: Barbarian Cave", "high", "set at the reward"),
    441: ("quest done, very hard: Undead Yard", "high", "set at the reward"),
    442: ("quest done, very hard: Forbidden Shrine", "high", "set at the reward"),
    443: ("quest done, very hard: Captive Dungeon", "high", "set at the reward"),
    444: ("quest done, very hard: Trader Hall", "high", "set at the reward"),
    445: ("quest done, very hard: Dungeon of Doom", "high", "set at the reward"),
    432: ("quest done, normal: Item Road", "high", "set at the reward (e0824)"),
    439: ("quest done, hard: Item Road", "high", "set at the reward (e0824)"),
    446: ("quest done, very hard: Item Road", "high", "set at the reward (e0824)"),
    447: ("Item Road: its boss is beaten, normal", "high", "set in e0556"),
    448: ("Cursed Dungeon: its boss is beaten, normal", "high", "set in e0579, e0587, e0595"),
    449: ("Item Road: its boss is beaten, hard", "high", "set in e0556"),
    450: ("Cursed Dungeon: its boss is beaten, hard", "high", "set in e0579, e0587, e0595"),
    451: ("Item Road: its boss is beaten, very hard", "high", "set in e0556"),
    452: ("Cursed Dungeon: its boss is beaten, very hard", "high", "set in e0579, e0587, e0595"),

    # ---- quest attempt state (reset on fail, set 0 in 902/906 chunks) ----
    409: ("quest/act in-progress marker (1=done, 0=reset)", "high", "reset in 902/906 fail chunks"),
    571: ("quest/act in-progress marker", "high", "reset with 409"),
    424: ("quest/act in-progress marker", "high", "reset with 409"),

    # ---- quest board (e0824) ----------------------------------------------
    931: ("quest board slot 1 availability", "medium", "e0824"),
    932: ("quest board slot 2 availability", "medium", "e0824"),
    933: ("quest board slot 3 availability", "medium", "e0824"),
    934: ("quest board slot 4 availability", "medium", "e0824"),
    572: ("quest board chain progress 1", "medium", "e0820/e0824"),
    573: ("quest board chain progress 2", "medium", "e0820/e0824"),
    574: ("quest board chain progress 3", "medium", "e0820/e0824"),
    575: ("quest board chain progress 4", "medium", "e0820/e0824"),
    576: ("quest board chain progress 5", "medium", "e0824"),
    415: ("quest board completion sub-flag", "medium", "e0824"),
    416: ("quest board completion sub-flag", "medium", "e0824"),
    417: ("quest board completion sub-flag", "medium", "e0824"),
    418: ("quest board completion sub-flag", "medium", "e0824"),
    419: ("quest board completion sub-flag", "medium", "e0824"),
    420: ("quest board completion sub-flag", "medium", "e0824"),
    430: ("quest done, normal: Trader Hall", "high", "set at the reward (e0824)"),
    469: ("quest board reward 1", "medium", "e0824"),
    471: ("quest board reward 2", "medium", "e0824"),
    473: ("quest board reward 3", "medium", "e0824"),

    # ---- city hub (e0709) -------------------------------------------------
    71:  ("city gate/lever state 1", "medium", "e0709; also set on quest completion"),
    72:  ("city gate/lever state 2", "medium", "e0709"),
    905: ("city entryway state", "medium", "set in e0709 from persistent folder 8/9"),

    # ---- shops / NPC / level gates (e0828) --------------------------------
    908: ("level gate: player Lv >= 16", "high", "e0828"),
    909: ("level gate: player Lv >= 46", "high", "e0828"),
    910: ("level gate: player Lv >= 76", "high", "e0828"),
    98:  ("valley river story event done", "high", "set in e0628; checked in shops e0828"),
    371: ("shop quest state", "medium", "checked in e0828"),
    64:  ("shop counter interaction", "medium", "e0828"),
    375: ("shop story event", "medium", "e0828"),
    392: ("shop event sub-flag", "medium", "e0828"),
    393: ("shop event sub-flag", "medium", "e0828"),
    594: ("shop story flag", "medium", "e0828"),
    27:  ("shop NPC dialogue (bank)", "medium", "e0828"),
    28:  ("shop NPC dialogue (disk)", "medium", "e0828"),
    30:  ("shop NPC dialogue", "medium", "e0828"),
    31:  ("shop NPC dialogue", "medium", "e0828"),
    32:  ("shop NPC dialogue", "medium", "e0828"),
    35:  ("shop NPC dialogue", "medium", "e0828"),

    # ---- valley river events (e0628) --------------------------------------
    89:  ("valley river event", "medium", "e0628"),
    90:  ("valley river event", "medium", "e0628"),
    91:  ("valley river event", "medium", "e0628"),
    92:  ("valley river event", "medium", "e0628"),
    93:  ("valley river event", "medium", "e0628"),
    94:  ("valley river event", "medium", "e0628"),
    95:  ("valley river event", "medium", "e0628"),
    96:  ("valley river event", "medium", "e0628"),
    97:  ("valley river event", "medium", "e0628"),

    # ---- maps of the dungeons ---------------------------------------------
    291: ("the map of a dungeon's floor 1 has been shown", "high", "set by the recorder (n_recorderdng)"),
    292: ("the map of a dungeon's floor 2 has been shown", "high", "set by the recorder (n_recorderdng)"),
    293: ("the map of a dungeon's floor 3 has been shown", "high", "set by the recorder (n_recorderdng)"),
    294: ("the map of a dungeon's floor 4 has been shown", "high", "set by the recorder (n_recorderdng)"),

    # ---- one-time stage-intro tutorial gate -------------------------------
    508: ("the first death still brings an explanation", "high", "set in the first talk (e0820), cleared by it and by a beaten boss"),

    # ---- once ---------------------------------------------------------------
    37: ("the gate of Goblin Fortress is open", "high", "set in e0614 when all buttons are down"),
    960: ("keeps the people out of the developers' stage", "high", "set in every new save; checked in e0603"),
    935: ("one player", "high", "worked out by every lobby stage"),
    936: ("at most two players", "high", "worked out by every lobby stage"),

    # ---- key items (separate numbers 0-11) --------------------------------
    # keyed as "folder:N"
    "folder:0": ("key item: Blosso ID", "high", "line 0 of impItem"),
    "folder:1": ("key item: Mammothmon ID", "high", "line 1 of impItem"),
    "folder:2": ("key item: Boat Key", "high", "line 2 of impItem"),
    "folder:3": ("key item: Ophanimon ID", "high", "line 3 of impItem"),
    "folder:4": ("key item: SkullGrey ID", "high", "line 4 of impItem"),
    "folder:5": ("key item: Scorpio ID", "high", "line 5 of impItem"),
    "folder:6": ("key item: Shogun ID", "high", "line 6 of impItem"),
    "folder:7": ("key item: MRδ04 ID", "high", "line 7 of impItem"),
    "folder:8": ("key item: Diaboro ID", "high", "line 8 of impItem"),
    "folder:9": ("key item: MRε05 ID", "high", "line 9 of impItem"),
    "folder:10": ("key item: LordKnight ID", "high", "line 10 of impItem"),
    "folder:11": ("key item: Offering", "high", "line 11 of impItem"),
}


def short_line(s, maxlen=90):
    s = " ".join(s.split())
    return s if len(s) <= maxlen else s[: maxlen - 1] + "…"


def arg_kind(a):
    a = a.strip()
    if re.fullmatch(r"-?\d+", a):
        return ("lit", int(a))
    m = re.fullmatch(r"(?:(\d+)\s*\+\s*)?be:MDLgetRamNo\(\)\s*\+\s*(\d+)", a)
    if m:
        # ramNo + N  (or C + ramNo + N); record the additive constant
        return ("ramno", int(m.group(2)))
    return ("expr", a)


def collect():
    """Every flag and counter operation of the scripts, in file order."""
    ops = []
    for entry in sorted(ENTRY_INFO):
        for index, path in lua_tree.chunks(entry, SRC):
            cname = "chunk_%04d.lua" % index    # the chunk id the tables cite
            with open(path, encoding="utf-8") as fh:
                text = fh.read()
            # device/npc/enemy/stage tokens in the whole chunk, not in the notes above and inside it
            code = re.sub(r"^ *--.*", "", text, flags=re.M)
            tokens = set(re.findall(r'\b(g_[a-z0-9]+|n_[a-z0-9]+|e_[a-z0-9]+|f_[a-z0-9]+)\b', code))
            for lineno, line in enumerate(code.splitlines(), 1):
                def add(op, flag, kind, value=""):
                    ops.append(dict(op=op, flag=flag, kind=kind, value=value, entry=entry, chunk=cname,
                                    line=lineno, text=short_line(line), tokens=tokens))
                for m in re.finditer(r'be:FLGset\(\s*([^,]+?)\s*,\s*([^)]+?)\s*\)', line):
                    kind, val = arg_kind(m.group(1))
                    add("set", val if kind == "lit" else m.group(1).strip(), kind, m.group(2).strip())
                for m in re.finditer(r'be:FLGisOn\(\s*([^)]+?)\s*\)', line):
                    kind, val = arg_kind(m.group(1))
                    add("chk", val if kind == "lit" else m.group(1).strip(), kind)
                for m in re.finditer(r'be:SYSctlFlagFolder\(\s*"([A-Z]+)"\s*,\s*([^)]+?)\s*\)', line):
                    add(f"folder:{m.group(1)}", m.group(2).strip(), "folder")
                for m in re.finditer(r'be:COUNTERset\(\s*([^,]+?)\s*,\s*([^)]+?)\s*\)', line):
                    add("ctr:set", f"COUNTER {m.group(1).strip()}", "counter", m.group(2).strip())
                for m in re.finditer(r'be:COUNTERget\(\s*([^)]+?)\s*\)', line):
                    add("ctr:get", f"COUNTER {m.group(1).strip()}", "counter")
    return ops


def write_xref(ops, path):
    with open(path, "w", encoding="utf-8") as fh:
        fh.write("op\tflag\tkind\tvalue\tentry\tstage\tchunk\tline\ttext\n")
        for o in ops:
            fh.write("\t".join([o["op"], str(o["flag"]), o["kind"], o["value"], str(o["entry"]),
                                ENTRY_INFO[o["entry"]][0], o["chunk"], str(o["line"]), o["text"]]) + "\n")
    print(f"wrote {path} ({len(ops)} operations)")


def main():
    ops = collect()
    write_xref(ops, os.path.join(OUTDIR, "flag-xref.tsv"))
    by_flag = defaultdict(list)
    for o in ops:
        if o["kind"] == "folder":
            if o["flag"].isdigit():
                by_flag[f"folder:{o['flag']}"].append(o)
        elif o["kind"] != "counter":
            by_flag[o["flag"]].append(o)

    # build meaning for every flag
    meanings = {}
    for f, olist in by_flag.items():
        if f in CURATED:
            meanings[f] = CURATED[f]
            continue
        if isinstance(f, int) and 100 <= f <= 299:
            # stage-local: name by the most common device token near sets
            devs = Counter()
            for o in olist:
                if o["op"] == "set":
                    for t in sorted(o["tokens"]):  # sorted: ties go the same way every run
                        if t.startswith("g_"):
                            devs[t] += 1
            if devs:
                dev = devs.most_common(1)[0][0]
                meanings[f] = (f"stage-local: {dev}", "low", "heuristic (device name)")
            else:
                meanings[f] = ("stage-local scratch flag", "low", "heuristic")
            continue
        # global/story: cross-region?
        entries = {o["entry"] for o in olist}
        regions = {REGION_BY_ENTRY[e] for e in entries if e in REGION_BY_ENTRY}
        if len(regions) >= 2:
            meanings[f] = (f"global/story flag ({len(regions)} regions)", "low", "heuristic (cross-region)")
        else:
            reg = next(iter(regions), "?")
            meanings[f] = (f"regional flag ({reg})", "low", "heuristic")

    # ---- markdown ---------------------------------------------------------
    md = [
        "# Flag meanings: Digimon World 4",
        "",
        "Curated story/progression flags plus heuristic labels for the rest.",
        "Confidence: **high** = decoded from direct evidence (set-on-defeat,",
        "level gate, quest completion), **medium** = by pattern, **low** = heuristic.",
        "",
        "## Story progression (high value)",
        "",
        "| flag | meaning | evidence |",
        "| --- | --- | --- |",
    ]
    for f in sorted((x for x in meanings if isinstance(x, int)), key=int):
        m, conf, ev = meanings[f]
        if conf in ("high", "medium"):
            md.append(f"| {f} | {m} | {ev} |")

    md += ["", "## Persistent flag folder (memory card, namespace 0-11)", ""]
    md.append("| flag | meaning | evidence |")
    md.append("| --- | --- | --- |")
    for f in sorted((x for x in meanings if isinstance(x, str) and x.startswith("folder:"))):
        m, conf, ev = meanings[f]
        md.append(f"| `{f}` | {m} | {ev} |")

    # ---- TSV: every flag ---------------------------------------------------
    tsv_path = os.path.join(OUTDIR, "flag-meanings.tsv")
    with open(tsv_path, "w", encoding="utf-8") as fh:
        fh.write("flag\tmeaning\tconfidence\tevidence\n")
        for f in sorted(by_flag, key=lambda x: (1, str(x)) if not isinstance(x, int) else (0, x)):
            m, conf, ev = meanings[f]
            fh.write(f"{f}\t{m}\t{conf}\t{ev}\n")

    md_path = os.path.join(OUTDIR, "flag-meanings.md")
    with open(md_path, "w", encoding="utf-8") as fh:
        fh.write("\n".join(md) + "\n")

    hi = sum(1 for m in meanings.values() if m[1] == "high")
    med = sum(1 for m in meanings.values() if m[1] == "medium")
    print(f"flags: {len(meanings)}  (high: {hi}, medium: {med}, low: {len(meanings)-hi-med})")
    print(f"wrote {md_path}")
    print(f"wrote {tsv_path}")


if __name__ == "__main__":
    main()
