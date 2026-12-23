# The 16 forms, and the quests that give them

## The forms

The playable Digimon have numbers, and all lists that belong to a form are in this order: the save's `BASE_` arrays, the table `shinka`, the files `p_*.igb`.

| | Name in files | Digimon | | Name in files | Digimon |
| ---: | --- | --- | ---: | --- | --- |
| 0 | `agumon` | Agumon | 8 | `beelzeb` | Beelzemon Blast Mode |
| 1 | `vmon` | Veemon | 9 | `alpha` | Alphamon |
| 2 | `girumon` | Guilmon | 10 | `bwargrey` | BlackWarGreymon |
| 3 | `dorumon` | Dorumon | 11 | `impdrafm` | Imperialdramon Fighter Mode |
| 4 | `weregaru` | WereGarurumon | 12 | `impdrapm` | Imperialdramon Paladin Mode |
| 5 | `hekabut` | HerculesKabuterimon | 13 | `metalgaru` | MetalGarurumon |
| 6 | `wargrey` | WarGreymon | 14 | `dukecrim` | Gallantmon Crimson Mode |
| 7 | `angelr` | ClavisAngemon | 15 | `susanoo` | Susanomon |

The first four can be chosen at the start.

A player can change into a form when `BASE_ISUSE` has a 1 for it. Scripts ask with `SYSisGetShinkaDigimon(player, form)` and give one with `SYSctlShinka("SETSHINKA", player, form)`, which answers 1 when it is new. The same function reads a form's level and experience (`GETLEVEL`, `GETEXP`), -1 for one the player does
not have.

## Quests

A quest is under way while its flag is set. A second flag is its middle, and one flag for each difficulty says that it was finished:

| Flags | Quest dungeon | Finished: normal, hard, very hard | Reward script |
| --- | --- | --- | --- |
| 376, 384 | `dngq1`, Barbarian Cave | 426, 433, 440 | 820, 010 |
| 377, 385 | `dngq2`, Undead Yard | 427, 434, 441 | 820, 011 |
| 378, 386 | `dngq3`, Forbidden Shrine | 428, 435, 442 | 820, 012 |
| 379, 387 | `dngq4`, Captive Dungeon | 429, 436, 443 | 820, 013 |
| 380, 388 | Trader Hall, entries 534 to 538 | 430, 437, 444 | 824, 028 |
| 381, 389 | `dngq6`, Dungeon of Doom | 431, 438, 445 | 824, 112 |
| none | `dngq7`, Item Road | 447, 449, 451 | 824, 029 |
| none | `dngq8`, Cursed Dungeon | 448, 450, 452 | 824, 030 |

The scripts are in the folders of the [Terminal](../../lua/01-lobby-hub/02-lobby-quests_e820) (820) and the [Central Area](../../lua/01-lobby-hub/03-lobby-quest-board_e824) (824).

The flags of a quest under way are cleared when a game is started from the title ([flags](flags/flag-map.md#what-a-load-does)), so an unfinished quest is lost. The others stay. The points of a quest are in the counters 0 and 3 to 6 while it lasts.

Where a quest dungeon has the ending `e`, `h` or `v`, it differs by difficulty.

## What the quests give

Everything goes to the first player. The others get bits, or nothing.

| Quest | Normal | Hard | Very hard |
| --- | --- | --- | --- |
| Barbarian Cave, by the time | a [weapon of one's kind](#by-the-form) or 100 to 1,500 bits | a weapon or 500 to 10,000 bits | a weapon or 2,000 to 20,000 bits |
| Undead Yard, by the points of all players (279 on normal, else 302) | a [form](#by-the-beginners-form) | a form | Speed Chip γ |
| Forbidden Shrine, with 10 of the 15 minutes left | a [core γ](#by-the-form) | a form, or with the [best offering](#the-offering) a core γ | with the best offering a form, else a better core γ |
| Captive Dungeon | bits | a form | a form, or a board γ |
| Trader Hall | the weapon one brings, with more revision and sockets | the same | the same for a board |
| Dungeon of Doom | a weapon | a form | Gallantmon |
| Item Road | a form | a form | a core β |
| Cursed Dungeon | the first weapon of one's kind, with revision 666 | BlackWarGreymon | Imperialdramon Paladin Mode |

Who already has what a quest could give gets bits.

### By the beginner's form

Which form a quest gives depends on the one of the first four with the most experience:

| | Agumon | Veemon | Guilmon | Dorumon |
| --- | --- | --- | --- | --- |
| Undead Yard, normal | WarGreymon | ClavisAngemon | HerculesKabuterimon | WereGarurumon |
| Undead Yard, hard | ClavisAngemon | WarGreymon | WereGarurumon | HerculesKabuterimon |
| Forbidden Shrine, hard | WereGarurumon | HerculesKabuterimon | ClavisAngemon | WarGreymon |
| Item Road, normal | HerculesKabuterimon | WereGarurumon | WarGreymon | ClavisAngemon |
| Captive Dungeon, hard | Alphamon | Beelzemon | Beelzemon | MetalGarurumon |
| Dungeon of Doom, hard | MetalGarurumon | Alphamon | MetalGarurumon | Alphamon |
| Item Road, hard | Beelzemon | MetalGarurumon | Alphamon | Beelzemon |
| Forbidden Shrine, very hard | Susanomon | Imperialdramon Fighter Mode | Susanomon | Imperialdramon Fighter Mode |
| Captive Dungeon, very hard | Imperialdramon Fighter Mode | Susanomon | Imperialdramon Fighter Mode | Susanomon |

### By the form

Weapons, cores and boards go by the form the first player has at the moment. The names are those of normal; harder quests give a better weapon of the same kind.

| Weapon | Forms |
| --- | --- |
| Battle Hawk | Agumon, HerculesKabuterimon, Susanomon |
| Long Sword | Veemon, WereGarurumon, Imperialdramon Paladin Mode |
| Dyno Tooth | Guilmon, ClavisAngemon, Gallantmon |
| Kamikiri Maru | Dorumon, Alphamon |
| Beam Magnum | Beelzemon, Imperialdramon Fighter Mode, MetalGarurumon |
| Mighty Talon | WarGreymon, BlackWarGreymon |

| Core of the Forbidden Shrine | Forms |
| --- | --- |
| Brave Core, very hard: Aegis Core | Agumon, HerculesKabuterimon, Susanomon, Dorumon, Alphamon, Imperialdramon Paladin Mode |
| Cipher Core, very hard: Astral Core | Veemon, ClavisAngemon, Gallantmon, Beelzemon, Imperialdramon Fighter Mode, MetalGarurumon |
| Element Core, very hard: Spirit Core | Guilmon, WereGarurumon, WarGreymon, BlackWarGreymon |

### The offering

In the second part of the Forbidden Shrine a pedestal ([script](../../lua/10-quest-dungeons/07-dngq3b2e_e479/005-layer-setup-msg-61017.lua)) takes something from the first player, which seals the ghost of the dungeon. The quest gives him the Offering for it. It also takes four devices, others on each difficulty. Three of them only start a quake, and on hard and very hard a trap. The
fourth is the best offering: Kamikiri Maru β on normal, BIT Board β on hard, Defence ROM δ on very hard. On normal it changes nothing.

### The four of the beginning

One person in the Central Area (824, 110) teaches whoever talks to him one more form: Agumon learns Dorumon, Dorumon learns Veemon, Veemon learns Guilmon and Guilmon learns Agumon. So who comes back in each new form has all four. The [developers' stage](dev-stage-debug-menu.md) gives all, on request.
