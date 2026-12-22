# Items

What an item is, how the game writes one down, and the databases all of its values come from.

## Kinds

An item is a kind and a number. The number is the line in the kind's [database](#the-databases). The classes are in [beNDMWItemBase.cpp](../../src/game/beNDMWItemBase.cpp).

| Kind | Database | Lines | |
| ---: | --- | ---: | --- |
| 0 | `weapon` | 277 | weapons, icon `∈` |
| 1 | `armor1` | 32 | cores, the armour, `∋` |
| 2 | `armor2` | 45 | boards, the second armour, `∨` |
| 3 | `abChip` | 186 | chips for the sockets of weapons and cores, `∧` |
| 4 | `conItem` | 12 | [disks and other things to use](#what-the-items-do) |
| 5 | `insItem` | 26 | what works at once when picked up: bits, X-Data, plugs |
| 6 | `impItem` | 12 | [key items](critical-path.md#key-items) |
| 9 | `pcTech` | 100 | [techniques](techniques.md) |

Weapons come in 50 models of five grades (α to ε): line = 5 * model + grade. Then follow 26 weapons without grades (250 to 275). Cores and boards have three grades, line = 3 * model + grade, and then their single pieces (cores from 27, boards from 42). The last line of
each, weapon 276, core 31 and board 44, is `??????`: a found piece that [CNOS](#shops) turns into a random one.

```sh
python3 scripts/igb_database.py AREA.AFS:9            # the databases and their columns
python3 scripts/igb_database.py AREA.AFS:9 weapon     # a line for each weapon
```

## An item as a number

The device folder, the bank and the save file hold an item as 32 bits:

| Bits | |
| --- | --- |
| 0–9 | line |
| 10 | equipped |
| 12–15 | kind |
| 16–19 | weapons and cores: number of sockets. Disks: how many |
| 20–30 | weapons, cores and boards: the revision, 0 to 2047 |

Bits 11 and 31 are not used. So `0x0032` is Dyno Tooth α, `0x2015` Armor Board α, `0x3000` a Wisdom Chip α and `0x3400` the same chip in a socket. `0xffffffff` is an empty place.

**The game does not check a number it loads.** Lines beyond the end of a database read whatever lies there: weapons `0x0515` to `0x051a` are blank, `0x051b` to `0x053e` crash the game, boards from `0x202d` on crash the folder. More than five sockets crash it too.

## Revision and sockets

A weapon, core or board found or bought new is rolled, by the level of the first player, whoever picks it up ([`rollPocket`, `rollRevision`](../../src/game/beNDMWItemBase.cpp), [the draws](rng.md)):

* **Sockets** (weapons and cores): `rand % 620 + 1 - (level / 10 + 10) / 10`. 1 gives five sockets, below 4 four, below 8 three, below 16 two, below 32 one, everything else none. So about one piece in twenty has any. The level makes [four sockets likelier, not five](original-bugs.md#items-and-what-is-left-behind).
* **Revision**: two draws, `a = rand % 6000 + 1` and `b = rand % level + 1`. The revision is `b - a / 10` for `a` up to 3000, at least 0, and else 0. Only when `a` is 1 it is the level plus one. So a piece has a revision in 1 case of 100 at level 12, 4 at level 50, 8 at 100, 25 at 300 and 42 at 999.

The revision is added to the item's main value: strength for a weapon, defence for a core, and for a board the value its column `SHUSEINOURYOKU` names (a Mana Board's [does nothing](original-bugs.md#items-and-what-is-left-behind)). It also sets the colour of the name:

| Revision | 0 | 1–30 | 31–100 | 101–500 | 501–999 | from 1000 |
| --- | --- | --- | --- | --- | --- | --- |
| Colour | grey | light blue | green | yellow | orange | pink |

## Prices

A database has a price to buy (`HANBAI`) and one to sell (`KAITORI`). Each point of the revision adds 100 and 25. Sockets add:

| Sockets | 1 | 2 | 3 | 4 | 5 |
| --- | ---: | ---: | ---: | ---: | ---: |
| buy | 500 | 1,500 | 6,000 | 12,000 | 24,000 |
| sell | 250 | 750 | 3,000 | 6,000 | 12,000 |

## Shops

What a shop has is taken from a table, in the pack of the Shop Area (`NDMW.AFS:828`), when the shop is first opened, and stays until the area is left ([`beNDMWStatus::prepareWork`](../../src/game/beNDMWStatus.cpp)). Weapons, cores and boards are rolled like found ones. The first player's level picks the line:

* weapons (`shopWeapon`): 25 steps, the last from level 148. There are seven sets of them: one for each kind of weapon, taken by what the first player's Digimon is best with, and one with all kinds for two and more players;
* armour and chips (`shopArmor`, `shopChip`): 30 steps, the last from level 198;
* the junk shop (`shopJunk`) goes by the bits it has been given, in all:

| Given | Sells, besides the Filter Board |
| ---: | --- |
| 1,000 | |
| 6,000 | the first cores, γ |
| 26,000 | the first weapons, ε |
| 86,000 | the second weapons |
| 206,000 | the second cores, the third weapons |
| 456,000 | the fourth weapons |
| 956,000 | the fifth weapons |
| 1,956,000 | Rainbow Veil, Mythlandia, Invincible, the third cores, the best weapons |
| 3,956,000 | Talis of Order and Talis of Chaos too |

**CNOS** turns a weapon, core or board into a random one of its kind for 300 bits; sockets and revision stay. The tables `coweapon`, `coarmor1` and `coarmor2` (`NDMW.AFS:824`) have 21, 7 and 15 results for each of six steps of the player's level (to 40, 100, 200, 300, 400 and above), with their chances in ten-thousandths. A
quarter to 60 percent of the weapons become a Battle Hawk α, two thirds and more of the cores a Brave Core α, about half of the boards an Achilles Board α.

What X-Data buys, and how the windows work, is in [shop windows](../engine/shop-windows.md#paying-with-x-data).

**The most one can have:** 36 devices, 96 more in the bank, 9 disks of a sort, 9,999,999 bits, 9,999 X-Data.

## What the items do

**Equipment.** Three weapons, a core and a board. The three weapons share one set of five sockets; the core has five of its own. [`beNDMWGameRam::recomputeStats`](../../src/game/beNDMWGameRam.cpp) adds the columns of the same names:

| From | |
| --- | --- |
| the weapon in hand | strength with the revision, wisdom, spirit, speed; hit rate, critical rate, chance to stun, `DELAY` (the pause between blows, at most 70) |
| its chips | strength, wisdom, spirit, speed, critical rate, HP and MP drain, the element |
| the core | full HP and MP, defence with the revision, wisdom, spirit, speed, the resistances; guard, protection from stun and poison |
| its chips | wisdom, spirit, speed, the resistances, evasion |
| the board | full HP and MP, all values and resistances, more bits, more experience |

A weapon asks for a [skill](techniques.md#skills) (`SKILLPOINT`) and for certain Digimon (`SOUBI`, a bit for each [form](digivolution-and-sidequests.md#the-forms)), cores and boards for a level (`LVPOINT`). The weapons one starts with cannot be thrown away (`ISHAKAI`); they and the single pieces cannot be given to another player (`ISJYOUDO`). Nothing reads
the columns `ISSHUSEI` and `ISPOCKET`.

**Chips** (`WU` and `BLUEAB` say whether one fits a weapon or a core). Wisdom, Spirit and Speed Chips have three grades of five steps each: plain, then the four strengths they can be raised to with X-Data (`NEXTX` is the price, -1 for the last). Medals add strength and an element to a weapon; of the elements only the first one counts. Drain, Dread and Assault Ram take life, take
MP and raise critical hits. Resist ROMs raise a resistance, Defence ROMs evasion.

**Boards** can raise what is found: BIT Board the bits, EXP Board the experience, by 10, 20 or 30 percent. The Rack Board brings luck: with it the first player meets more [crowned enemies](enemy-spawn-system.md#crowns). The scripts look for the board itself; its value `LUCKRITSU` is computed and never read.

**Disks**, by their line:

| | | |
| --- | --- | --- |
| 0–2 | HP Disk | 450, 1,800, 5,400 HP |
| 3–5 | MP Disk | 400, 1,600, 4,800 MP |
| 6 | Cure Disk | takes a poison away with [9 - `GEDOKU` chances in ten](combat-damage.md#techniques-for-the-party) |
| 7 | Raise Disk | brings back those whose backup chips lie near, like the weakest Raise |
| 8 | Gate Disk | leads to the lobby |
| 9 | Recovery | all HP and MP |
| 10, 11 | B. Pack, Key Chain | no use of their own; the lobby takes them |

**At once.** Bits give a random amount by the level of the first player, and more with his BIT Board:

| Level below | 19 | 39 | 60 | 94 | 108 | 144 | 203 | above |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| from | 10 | 55 | 87 | 162 | 232 | 340 | 446 | 566 |
| to | 54 | 99 | 194 | 349 | 519 | 699 | 859 | 1,159 |

`¶ Data` is X-Data, 5, 20 or 100 of it. A plug raises one value of the Digimon for good, by 1 or 2.

## The databases

Twelve tables in every language pack of [`AREA.AFS`](../engine/afs-archives.md#areaafs), the same in all 665 copies but for the texts:

| Table | Lines | |
| --- | ---: | --- |
| `weapon`, `armor1`, `armor2`, `abChip`, `conItem`, `insItem`, `impItem` | | the items |
| `pcTech`, `wazaPanel` | 100, 10 | techniques, names of the states they cause |
| `shinka` | 16 | the playable Digimon |
| `enemy`, `eneatk` | 649, 134 | [enemies](enemy-data.md), their attacks |

A table is a `beDataBase` object. It has the names of its columns sorted by type (char, short, int, float, bool, text) and one long list of values for each type, line after line. A value's place is line * columns + column. The code asks by name, `getRecordInt(line, "HPMAX")`
([beDBManager.cpp](../../src/game/beDBManager.cpp)), and gets it from whichever of the number types has the column. A name that is in none gives 0; a line beyond the end is not noticed.

To change a value on the disc, it has to be changed in all copies the game may load, one for each stage and language: [`make mod-tables`](../changing-the-game.md#changing-a-table-or-a-text) does that for the USA disc's.
