# Flag meanings: Digimon World 4

Curated story/progression flags plus heuristic labels for the rest.
Confidence: **high** = decoded from direct evidence (set-on-defeat,
level gate, quest completion), **medium** = by pattern, **low** = heuristic.

## Story progression (high value)

| flag | meaning | evidence |
| --- | --- | --- |
| 1 | chapter: the lessons at the beginning | one of 1 to 6 is set at a time; set in e0816 |
| 2 | chapter: Death Valley is open | one of 1 to 6 is set at a time; set in e0816 |
| 3 | chapter: Death Valley's boss is beaten | one of 1 to 6 is set at a time; set in e0816 |
| 4 | chapter: Dry Land is open | one of 1 to 6 is set at a time; set in e0816 |
| 5 | chapter: Venom Jungle is open | one of 1 to 6 is set at a time; set in e0816 |
| 6 | chapter: Machine Pit is open | one of 1 to 6 is set at a time; set in e0816 |
| 20 | Leomon is free, Goblin Fortress is done | set in e0786 at the end of his scene |
| 22 | intro sub-step | set in e0816 |
| 27 | shop NPC dialogue (bank) | e0828 |
| 28 | shop NPC dialogue (disk) | e0828 |
| 30 | shop NPC dialogue | e0828 |
| 31 | shop NPC dialogue | e0828 |
| 32 | shop NPC dialogue | e0828 |
| 35 | shop NPC dialogue | e0828 |
| 37 | the gate of Goblin Fortress is open | set in e0614 when all buttons are down |
| 64 | shop counter interaction | e0828 |
| 67 | Boss 1 (Apocalymon) defeated | set=1 in boss stage e0730 |
| 68 | Boss 2 (BelialVamdemon) defeated | set=1 in e0737 |
| 69 | Boss 3 (Lucemon) defeated | set=1 in e0744 |
| 70 | Final boss (Devimon) defeated | set=1 in e0765 |
| 71 | city gate/lever state 1 | e0709; also set on quest completion |
| 72 | city gate/lever state 2 | e0709 |
| 83 | Dungeon 4 (LordKnightmon) cleared | set=1 in e0425 (dng412b4) |
| 85 | lobby story beat | set in e0816 |
| 86 | Final boss / main story cleared | set=1 in e0765; checked with 6 in e0709 |
| 89 | valley river event | e0628 |
| 90 | valley river event | e0628 |
| 91 | valley river event | e0628 |
| 92 | valley river event | e0628 |
| 93 | valley river event | e0628 |
| 94 | valley river event | e0628 |
| 95 | valley river event | e0628 |
| 96 | valley river event | e0628 |
| 97 | valley river event | e0628 |
| 98 | valley river story event done | set in e0628; checked in shops e0828 |
| 291 | the map of a dungeon's floor 1 has been shown | set by the recorder (n_recorderdng) |
| 292 | the map of a dungeon's floor 2 has been shown | set by the recorder (n_recorderdng) |
| 293 | the map of a dungeon's floor 3 has been shown | set by the recorder (n_recorderdng) |
| 294 | the map of a dungeon's floor 4 has been shown | set by the recorder (n_recorderdng) |
| 362 | city intro battle (Infermon/Megadramon) done | set=1 in e0709 |
| 371 | shop quest state | checked in e0828 |
| 375 | shop story event | e0828 |
| 376 | quest under way: Barbarian Cave | set when taken, cleared at the reward (e0820, e0824) |
| 377 | quest under way: Undead Yard | set when taken, cleared at the reward (e0820, e0824) |
| 378 | quest under way: Forbidden Shrine | set when taken, cleared at the reward (e0820, e0824) |
| 379 | quest under way: Captive Dungeon | set when taken, cleared at the reward (e0820, e0824) |
| 380 | quest under way: Trader Hall | set when taken, cleared at the reward (e0820, e0824) |
| 381 | quest under way: Dungeon of Doom | set when taken, cleared at the reward (e0820, e0824) |
| 384 | the middle of the quest Barbarian Cave | set in the quest's dungeon |
| 385 | the middle of the quest Undead Yard | set in the quest's dungeon |
| 386 | the middle of the quest Forbidden Shrine | set in the quest's dungeon |
| 387 | the middle of the quest Captive Dungeon | set in the quest's dungeon |
| 388 | the middle of the quest Trader Hall | set in the quest's dungeon |
| 389 | the middle of the quest Dungeon of Doom | set in the quest's dungeon |
| 392 | shop event sub-flag | e0828 |
| 393 | shop event sub-flag | e0828 |
| 409 | quest/act in-progress marker (1=done, 0=reset) | reset in 902/906 fail chunks |
| 415 | quest board completion sub-flag | e0824 |
| 416 | quest board completion sub-flag | e0824 |
| 417 | quest board completion sub-flag | e0824 |
| 418 | quest board completion sub-flag | e0824 |
| 419 | quest board completion sub-flag | e0824 |
| 420 | quest board completion sub-flag | e0824 |
| 424 | quest/act in-progress marker | reset with 409 |
| 426 | quest done, normal: Barbarian Cave | set at the reward |
| 427 | quest done, normal: Undead Yard | set at the reward |
| 428 | quest done, normal: Forbidden Shrine | set at the reward |
| 429 | quest done, normal: Captive Dungeon | set at the reward |
| 430 | quest done, normal: Trader Hall | set at the reward (e0824) |
| 431 | quest done, normal: Dungeon of Doom | set at the reward |
| 432 | quest done, normal: Item Road | set at the reward (e0824) |
| 433 | quest done, hard: Barbarian Cave | set at the reward |
| 434 | quest done, hard: Undead Yard | set at the reward |
| 435 | quest done, hard: Forbidden Shrine | set at the reward |
| 436 | quest done, hard: Captive Dungeon | set at the reward |
| 437 | quest done, hard: Trader Hall | set at the reward |
| 438 | quest done, hard: Dungeon of Doom | set at the reward |
| 439 | quest done, hard: Item Road | set at the reward (e0824) |
| 440 | quest done, very hard: Barbarian Cave | set at the reward |
| 441 | quest done, very hard: Undead Yard | set at the reward |
| 442 | quest done, very hard: Forbidden Shrine | set at the reward |
| 443 | quest done, very hard: Captive Dungeon | set at the reward |
| 444 | quest done, very hard: Trader Hall | set at the reward |
| 445 | quest done, very hard: Dungeon of Doom | set at the reward |
| 446 | quest done, very hard: Item Road | set at the reward (e0824) |
| 447 | Item Road: its boss is beaten, normal | set in e0556 |
| 448 | Cursed Dungeon: its boss is beaten, normal | set in e0579, e0587, e0595 |
| 449 | Item Road: its boss is beaten, hard | set in e0556 |
| 450 | Cursed Dungeon: its boss is beaten, hard | set in e0579, e0587, e0595 |
| 451 | Item Road: its boss is beaten, very hard | set in e0556 |
| 452 | Cursed Dungeon: its boss is beaten, very hard | set in e0579, e0587, e0595 |
| 469 | quest board reward 1 | e0824 |
| 471 | quest board reward 2 | e0824 |
| 473 | quest board reward 3 | e0824 |
| 508 | the first death still brings an explanation | set in the first talk (e0820), cleared by it and by a beaten boss |
| 571 | quest/act in-progress marker | reset with 409 |
| 572 | quest board chain progress 1 | e0820/e0824 |
| 573 | quest board chain progress 2 | e0820/e0824 |
| 574 | quest board chain progress 3 | e0820/e0824 |
| 575 | quest board chain progress 4 | e0820/e0824 |
| 576 | quest board chain progress 5 | e0824 |
| 594 | shop story flag | e0828 |
| 600 | Boss 1 story scene done | set=1 in e0730 |
| 603 | Boss 2 story scene done | set=1 in e0737 |
| 607 | Boss 3 story scene done | set=1 in e0744 |
| 609 | Dungeon 4 story scene done | set=1 in e0425 |
| 610 | Final boss story scene done | set=1 in e0765 |
| 905 | city entryway state | set in e0709 from persistent folder 8/9 |
| 908 | level gate: player Lv >= 16 | e0828 |
| 909 | level gate: player Lv >= 46 | e0828 |
| 910 | level gate: player Lv >= 76 | e0828 |
| 931 | quest board slot 1 availability | e0824 |
| 932 | quest board slot 2 availability | e0824 |
| 933 | quest board slot 3 availability | e0824 |
| 934 | quest board slot 4 availability | e0824 |
| 935 | one player | worked out by every lobby stage |
| 936 | at most two players | worked out by every lobby stage |
| 960 | keeps the people out of the developers' stage | set in every new save; checked in e0603 |

## Persistent flag folder (memory card, namespace 0-11)

| flag | meaning | evidence |
| --- | --- | --- |
| `folder:0` | key item: Blosso ID | line 0 of impItem |
| `folder:1` | key item: Mammothmon ID | line 1 of impItem |
| `folder:10` | key item: LordKnight ID | line 10 of impItem |
| `folder:11` | key item: Offering | line 11 of impItem |
| `folder:2` | key item: Boat Key | line 2 of impItem |
| `folder:3` | key item: Ophanimon ID | line 3 of impItem |
| `folder:4` | key item: SkullGrey ID | line 4 of impItem |
| `folder:5` | key item: Scorpio ID | line 5 of impItem |
| `folder:6` | key item: Shogun ID | line 6 of impItem |
| `folder:7` | key item: MRδ04 ID | line 7 of impItem |
| `folder:8` | key item: Diaboro ID | line 8 of impItem |
| `folder:9` | key item: MRε05 ID | line 9 of impItem |
