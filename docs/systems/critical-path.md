# The way to the end

What the scripts ask before they open the next part of the game. This is read from the scripts, not from play.

## Key items

A key item is one of twelve switches (`FLAGFOLDER`) that are saved with the game. Picking one up sets the switch of its number, and scripts ask for it with `SYSctlFlagFolder("IS", number)`. The status menu's list shows those that are set.

A game that starts from the title clears all twelve and sets 0 to 10 again from the copies for its difficulty ([what a load does](#what-a-load-does)). The Offering has copies too, but nothing reads them: it is gone after a load, together with the quest it belongs to. Who takes the quest again gets it again, so nothing is lost for good.
The Save Keeper does not ask whether a quest is under way, and no text warns of it.

| | Item | From | Opens |
| ---: | --- | --- | --- |
| 0 | Blosso ID | Blossomon, `dng101b2` | with 1, the gate to Goblin Fortress in `stag0101` |
| 1 | Mammothmon ID | Mammothmon, `dng102b3` | |
| 2 | Boat Key | Ophanimon, in the lobby | the boat from `stag0102` to `stag0103` |
| 3 | Ophanimon ID | Ophanimon | the protection of the Home Server, in the lobby |
| 4 | SkullGrey ID | SkullGreymon, `dng204b2` | with 5, the gate to Station X in `stag0202` |
| 5 | Scorpio ID | Scorpiomon, `dng205b3` | |
| 6 | Shogun ID | ShogunGekomon, `dng307b2` | with 7 and 8, the way through Mangrove Forest: a Gekomon in `stag0302` |
| 7 | MRδ04 ID | `dng308b3` | |
| 8 | Diaboro ID | Diaboromon, `dng309b4` | |
| 9 | MRε05 ID | `dng411b3` | with 10, the last way in `stag0403` |
| 10 | LordKnight ID | LordKnightmon, `dng412b4` | |
| 11 | Offering | the quests of the Forbidden Shrine and of the Trader Hall, when they begin | the way on in `dngq3b2e`, where a pedestal [takes it](digivolution-and-sidequests.md#the-offering); in the Trader Hall it is the first thing to trade |

The bosses drop their items always ([drop lists](drop-tables.md#the-lists)).

At the gate of Goblin Fortress the two items switch on the floor buttons, as many as there are players in the game, fallen ones too. A button is down only while somebody stands on it, and the gate opens when all are down at once. It stays open after that.

The other changes of stage ask for a switch, a flag or a fallen boss in the same stage, not for a key item.

## Flags a boss leaves

| Boss | Flag kept | Flag of the round |
| --- | ---: | ---: |
| Apocalymon, `stagBS01` | 67 | 600 |
| MaloMyotismon, `stagBS02` | 68 | 603 |
| Lucemon, `stagBS03` | 69 | 607 |
| LordKnightmon, `dng412b4` | 83 | 609 |
| the last one, `stagBS06` | 70 | 610 |

All flags are in the [flag map](flags/flag-map.md). Thirteen of them, 598 to 610, stand for the bosses beaten since the game was started from the title, which clears them. They are set on hard and very hard only. With all of them set a [special enemy](drop-tables.md#the-lists) appears at the start of `stag0101`.

## The last fight

`stagBS04`, `stagBS05` and `stagBS06` follow each other. Each fight's end makes a gate (`g_dbossgate`, then `g_dreturngate`), and stepping into it is what counts; no flag is asked. After the third come the ending and its credits in `stagIS20`.

## What a load does

The script of the [title screen](../../lua/00-title-menus/04-title-screen_e806/006-flag-82-clear.lua) clears the flags and key items and puts back those that are kept for the difficulty chosen: each has copies elsewhere among the 1,024 flags, one set for each difficulty ([the list](flags/flag-map.md#what-a-load-does)). So the difficulties have their own progress.
