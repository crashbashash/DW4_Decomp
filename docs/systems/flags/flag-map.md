# The flags of the story

The game has 1,024 switches (`FLAG`), which scripts set and ask by number, and 12 for the [key items](../critical-path.md#key-items). Both are saved: a byte each, 1 for set, at `0x320` and `0x720` of the [save](../save-format.md). What single flags mean is in the [list of meanings](flag-meanings.md), where they are used in
[flag-xref.tsv](flag-xref.tsv).

## Chapters

One of these is set at a time:

| Flag | |
| --- | --- |
| 1 | the lessons at the beginning. The lobby sets it when none of the others is |
| 2 | Death Valley is open: Ophanimon has been spoken to |
| 3 | its boss is beaten, and Ophanimon has given her ID |
| 4 | Dry Land, from Seraphimon |
| 5 | Venom Jungle, from Seraphimon |
| 6 | Machine Pit, from Ophanimon |
| 86 | the story is finished |

Flag 0 means nothing. Scripts write it and none reads it.

## Bosses

| Flag | |
| --- | --- |
| 67 | Apocalymon |
| 68 | MaloMyotismon |
| 69 | Lucemon |
| 83 | LordKnightmon |
| 70 | the last one |

## Quests

376 to 381 for a quest under way, 384 to 389 for its middle, 426 to 452 for those finished, 409, 424 and 571 to 575 for the people involved ([which is which](../digivolution-and-sidequests.md#quests)). The main story does not ask for them.

## What a load does

Most flags are for the present game only. The [title screen's script](../../../lua/00-title-menus/04-title-screen_e806/006-flag-82-clear.lua) clears these: 23–34, 36–66, 71–73, 84–85, 100–319, 328, 336–391, 409, 415–425, 457–468, 475, 477–500 but 479, 514–517, 562–566, 571–575, 593–594 and 598–610.

Then it restores those of the story from copies, of which each difficulty has its own. The character select makes the copies ([script](../../../lua/00-title-menus/06-character-select-2_e810/004-layer-setup-sq-blout00.lua)).

| Flags | Normal | Hard | Very hard |
| --- | --- | --- | --- |
| 1–6 chapter | 700–705 | 7–12 | 13–18 |
| 19–20 | 706–707 | 741–742 | 771–772 |
| 49 | 801 | 802 | 803 |
| 67–70 bosses | 708–711 | 74–77 | 78–81 |
| 82 | 807 | 808 | 809 |
| 83 | 712 | 743 | 773 |
| 86 | 713 | 87 | 88 |
| 89–99 | 714–724 | 744–754 | 774–784 |
| 320–327 | 725–732 | 755–762 | 785–792 |
| 329–333 | 733–737 | 763–767 | 793–797 |
| 334 | 810 | 811 | 812 |
| 335 | 738 | 768 | 798 |
| 383 | 804 | 805 | 806 |
| key items 0–10 | 518–528 | 530–540 | 542–552 |

So a difficulty goes on where it was left, and one changed flag in a save is lost unless its copy is changed too. The same holds for the key items: a save whose twelve bytes at `0x720` are set and the copies not shows none in the menu. The difficulty itself is asked for at the title screen and not saved.

## Seen in saves

A new game has flag 1 and 24, 501, 508, 931, 935, 936 and 960 for the lobby. 960 is set in every new record (`beNDMWGameRam::resetPlayer`) and keeps most people out of the [developers' stage](../dev-stage-debug-menu.md); 900 to 937 are worked out anew by every stage of the lobby. The gates of the lobby go by the key items. Between two saves a chapter's flags and key items change as the tables say.

## Whose flags

The flags, key items and counters of the **first player** are those of the game. Those of the others stay as they are in their saves. So who has always played second to fourth begins the story from the start when he plays first.

A save with none of the flags 1 to 6 and without 86 begins at the lessons.
