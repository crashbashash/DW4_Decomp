# Which script is where: the folders of `lua/`

`lua/` holds every Lua chunk of `NDMW.AFS`, decompiled and filed by stage. A stage folder's `_e<N>` suffix is the pack entry and a file's numeric prefix its chunk index in that entry (`scripts/lua_tree.py` resolves the pair to a path). The column "stage" has the developers' name ([files](afs-archives.md#names)). This file is the index for the tree.

## Layout

### 00: Title screens & menus

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 800 | `menu-database` | `stagis07` | DBBase + font database load |
| 802 | `bandai-logo` | `stagis08` | Bandai logo + rating splash |
| 804 | `opening` | `stagis09` | Opening movie setup |
| 806 | `title-screen` | `stagis10` | Title screen (AM_TITLE) |
| 808 | `character-select-1` | `stagis11` | Character select + shop cards |
| 810 | `character-select-2` | `stagis12` | Character select / difficulty |
| 812 | `character-select-3` | `stagis13` | Character select / difficulty |
| 814 | `endroll` | `stagis20` | End roll / staff credits |

### 01: Digimon City (lobby)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 816 | `lobby-ofanimon-seraphimon` | `stagml02` | Lobby cutscene (n_ofanim, n_seraph) |
| 820 | `lobby-quests` | `stagml11` | Lobby quest giver (n_leomon) |
| 824 | `lobby-quest-board` | `stagml12` | Lobby quest board dialogue |
| 828 | `lobby-shops` | `stagml13` | Lobby shops: bank + disk (bankshop.lua, diskshop.lua) |

### 02: Valley overworld (stag0101-0104)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 614 | `stag0101-valley-entrance` | `stag0101` | Leads to dungeon 1 (dng101b1) + Goblimon fortress (stagGF01) |
| 621 | `stag0102-valley-crossroads` | `stag0102` | Leads to dng102b1 |
| 628 | `stag0103-valley-river` | `stag0103` | River (AM_RIVER), boat, n_digilfm |
| 635 | `stag0104-valley-cliff` | `stag0104` | Leads to dng103f1 |

### 03: Desert overworld (stag0201-0205)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 642 | `stag0201-desert-entrance` | `stag0201` | Leads to dungeon 2 (dng204b1) |
| 649 | `stag0202-desert-ruins` | `stag0202` | Leads to dng205b1 |
| 658 | `stag0203-desert-crossroads` | `stag0203` | Crossroads / turnstyle |
| 665 | `stag0204-desert-canyon` | `stag0204` | Leads to dng206f1 |
| 672 | `stag0205-desert-oasis` | `stag0205` | Leads to Goblimon fortress (stagGF04) |

### 04: Forest overworld (stag0301-0304)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 679 | `stag0301-forest-entrance` | `stag0301` | Leads to dng307b1 / dng309b1 |
| 686 | `stag0302-forest-grove` | `stag0302` | Leads to dng308b1 |
| 695 | `stag0303-forest-cave` | `stag0303` | Connector between grove and deep forest |
| 702 | `stag0304-forest-deep` | `stag0304` | Leads to dng310f1 |

### 05: City overworld (stag0401-0404)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 709 | `stag0401-city-quest-hub` | `stag0401` | Teleports to dungeon 4 + quests q1-q8 |
| 716 | `stag0403-city-magnet-flower` | `stag0403` | Magnet-flower puzzle (g_magnetflore) |
| 723 | `stag0404-city-boss4-approach` | `stag0404` | Approach to boss 4 (stagBS04) |

### 06: Dungeon 1, Valley dungeon (dng1xx)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 179 | `dng101b1` | `dng101b1` | block 1 (entrance) |
| 187 | `dng101b2` | `dng101b2` | block 1 (security gate; e_blosso, e_scum) |
| 195 | `dng102b1` | `dng102b1` | block 2 (entrance) |
| 203 | `dng102b2` | `dng102b2` | block 2 (security gate) |
| 210 | `dng102b3` | `dng102b3` | block 2 (e_mammos) |
| 218 | `dng103f1` | `dng103f1` | final area 1 |
| 226 | `dng103f2` | `dng103f2` | final area 2 -> boss stagBS01 |

### 07: Dungeon 2, Desert dungeon (dng2xx)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 233 | `dng204b1` | `dng204b1` | block 1 (entrance) |
| 241 | `dng204b2` | `dng204b2` | block 1 (e_minotaru, e_skulgrey) |
| 249 | `dng205b1` | `dng205b1` | block 2 (entrance) |
| 257 | `dng205b2` | `dng205b2` | block 2 (e_mummy, e_pharaoh) |
| 265 | `dng205b3` | `dng205b3` | block 2 (e_anomalo, e_mecha1/2) |
| 273 | `dng206f1` | `dng206f1` | final area 1 |
| 281 | `dng206f2` | `dng206f2` | final area 2 -> boss stagBS02 |

### 08: Dungeon 3, Forest dungeon (dng3xx)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 288 | `dng307b1` | `dng307b1` | block 1 (entrance) |
| 296 | `dng307b2` | `dng307b2` | block 1 (e_tonogeko) |
| 304 | `dng308b1` | `dng308b1` | block 2 (entrance) |
| 312 | `dng308b2` | `dng308b2` | block 2 (security gate) |
| 319 | `dng308b3` | `dng308b3` | block 2 (e_mecha4) |
| 327 | `dng309b1` | `dng309b1` | block 3 (entrance) |
| 335 | `dng309b2` | `dng309b2` | block 3 (security gate) |
| 342 | `dng309b3` | `dng309b3` | block 3 (security gate) |
| 349 | `dng309b4` | `dng309b4` | block 3 (e_diabolo) |
| 357 | `dng310f1` | `dng310f1` | final area 1 |
| 365 | `dng310f2` | `dng310f2` | final area 2 |
| 372 | `dng310f3` | `dng310f3` | final area 3 -> boss stagBS03 |

### 09: Dungeon 4, City dungeon (dng4xx)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 379 | `dng411b1` | `dng411b1` | block 1 (entrance) |
| 387 | `dng411b2` | `dng411b2` | block 1 (security gate) |
| 394 | `dng411b3` | `dng411b3` | block 1 (e_mecha5, e_rare) |
| 402 | `dng412b1` | `dng412b1` | block 2 (entrance) |
| 410 | `dng412b2` | `dng412b2` | block 2 (security gate) |
| 417 | `dng412b3` | `dng412b3` | block 2 (security gate) |
| 425 | `dng412b4` | `dng412b4` | block 2 (e_ldknight = LordKnightmon) |

### 10: Quest dungeons (dngq1-q8)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 433 | `dngq1b1e` | `dngq1b1e` | quest 1 stage 1 |
| 441 | `dngq1b2e` | `dngq1b2e` | quest 1 stage 2 (e_mammos) |
| 449 | `dngq2b1e` | `dngq2b1e` | quest 2 stage 1 (timed) |
| 457 | `dngq2b2e` | `dngq2b2e` | quest 2 stage 2 easy (mummy puzzle) |
| 464 | `dngq2b2h` | `dngq2b2h` | quest 2 stage 2 hard (timed, e_mummy) |
| 471 | `dngq3b1e` | `dngq3b1e` | quest 3 stage 1 |
| 479 | `dngq3b2e` | `dngq3b2e` | quest 3 stage 2 (n_dorumon) |
| 486 | `dngq4b1e` | `dngq4b1e` | quest 4 stage 1 easy |
| 494 | `dngq4b1h` | `dngq4b1h` | quest 4 stage 1 hard |
| 502 | `dngq4b1v` | `dngq4b1v` | quest 4 stage 1 very hard |
| 510 | `dngq4b2e` | `dngq4b2e` | quest 4 stage 2 easy |
| 518 | `dngq4b2h` | `dngq4b2h` | quest 4 stage 2 hard |
| 526 | `dngq4b2v` | `dngq4b2v` | quest 4 stage 2 very hard |
| 534 | `dngq5b1e` | `dngq5b1e` | quest 5 easy: plaza where all NPCs gather (item change) |
| 536 | `dngq5b1h` | `dngq5b1h` | quest 5 hard: item change NPC (n_bwargrey) |
| 538 | `dngq5b1v` | `dngq5b1v` | quest 5 very hard: item change NPC (n_agumon) |
| 540 | `dngq6b01` | `dngq6b01` | quest 6: six-door puzzle, rare enemies (e_rare) |
| 548 | `dngq7b1e` | `dngq7b1e` | quest 7 stage 1 |
| 556 | `dngq7b2e` | `dngq7b2e` | quest 7 stage 2 (e_tonogeko) |
| 564 | `dngq8b1e` | `dngq8b1e` | quest 8 stage 1 |
| 572 | `dngq8b2e` | `dngq8b2e` | quest 8 stage 2 |
| 579 | `dngq8b3e` | `dngq8b3e` | quest 8 stage 3 easy |
| 587 | `dngq8b3h` | `dngq8b3h` | quest 8 stage 3 hard |
| 595 | `dngq8b3v` | `dngq8b3v` | quest 8 stage 3 very hard (e_ldknight) |

### 11: Boss stages (stagBS01-06)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 730 | `boss01-apocalymon` | `stagbs01` | f_apocaly (Apocalymon) + f_bit |
| 737 | `boss02-belialvamdemon` | `stagbs02` | f_belvam (BelialVamdemon) |
| 744 | `boss03-lucemon` | `stagbs03` | f_luce |
| 751 | `boss04-devimon-1` | `stagbs04` | f_devl1 (Devimon form 1) |
| 758 | `boss05-devimon-2` | `stagbs05` | f_devl2x (Devimon form 2) |
| 765 | `boss06-devimon-3` | `stagbs06` | f_devl3 (Devimon final, AM_DEVI3) |

### 12: Goblimon fortress (stagGF01-04)

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 772 | `fortress-gate` | `staggf01` | Breaking gate (stagGF02) |
| 779 | `fortress-hub` | `staggf02` | Fortress hub (stagGF01/03/04) |
| 786 | `fortress-leomon` | `staggf03` | Leomon encounter (AM_LEOMN, n_leomon) |
| 793 | `fortress-exit` | `staggf04` | Fortress exit (stag0205, stagGF02) |

### 13: Digivolution

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 832 | `digivolution` | `stagml14` | Digivolution stage (AM_EVOLV) |

### 14: Misc / shared

| entry | folder | stage | description |
| --- | --- | --- | --- |
| 603 | `stage-select-list` | `stag0000` | Master stage list + quest/time script refs |
| 607 | `stage-clear-sequence` | `stag0001` | Stage clear sequence (stageend, stag0001) |

## Chunk naming

The first line of a script has the developers' names for it, by which the game and the other scripts call it ([how to read a script](../../lua/README.md)). The file names are ours: each chunk is named by what it does (`chunk_name` in `scripts/build_lua_tree.py`), e.g.:
- `layer-setup`: `funcStartLayerSet` / `funcFirstLayerSet`; `function-library`: the chunk that defines the stage's `func*` globals
- `exit-to-dng204b2`: `funcStageChange("dng204b2", ...)`
- `npc-agumon`: an NPC (`n_agumon`) talk/interaction script
- `enemy-mammos` / `boss-devl1`: enemy / boss behavior
- `flag-110-set`: the first literal `be:FLGset(110, 1)` (`clear` for a 0), or the flag's curated meaning from `scripts/flag_meanings.py` when it has one (`flag-409-quest-act-in-progress-marker`)
- `generator-gene-04`, `model-g-ddamagefloor`, `sets-fall0`: for a chunk no named rule covers, the generator it starts, the model it drives, the native command it sends or the global it sets
- `door-d1`, `heal-hp`, `security-gate`, `damage-calc`, `bullet-hit`, ...

Chunks of one stage that share a name get the first detail that no other chunk of the group has: their first message work global (`npc-agumon-msg-61240` / `npc-agumon-msg-61618`), stage target, main sequence (`layer-setup-sq-clear`), model, flag, counter test, native command or controller, then any string. A chunk with no such detail keeps the bare name; the numeric prefix keeps the original concatenation order and the files apart. Each stage folder also has a `_origin.txt` with its pack entry, stage and chunk count.

## Local names

The chunks carry no local names, so a local is named from how the bytecode uses it (`scripts/lua_names.py`): a closure by its body (`showText`), a value by the native getter it comes from (`ramNo`, `isCritical`), a counter (`count`), an argument by the engine's parameter name (`playerIndex`, `flagNo`), a numeric-for variable `i` / `j` / `k`. These names are inferred, not recovered; a local with no such use keeps its slot name `local_N` (parameters `arg_N`). Globals, methods and strings are the bytecode's own.

