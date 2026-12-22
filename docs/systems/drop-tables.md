# What enemies and boxes drop

A [generator](enemy-spawn-system.md) has the drops of everything it makes, creatures and boxes alike. Things placed by a script (`MODELCTRL … GENERATE`) have none. Those have 100 HP and lose a fixed number with each hit, whoever strikes.

```sh
python3 scripts/igb_database.py NDMW.AFS:623 --generators           # the generators of a stage
python3 scripts/igb_database.py NDMW.AFS:774 --pools AREA.AFS:9    # its drop lists with chances and names
```

The files are the stage's `generatorn.igb`, `generatorh.igb` and `generatorv.igb`, one for each difficulty.

## The roll

When something dies, `beGenerater::dropItemsForDead` ([beGenerater.cpp](../../src/game/beGenerater.cpp)) draws a number from 0 to 9999 and takes the rate of one line after the other off it. The first line that brings it to 0 or below is what drops. If none does, nothing drops.

So a line's chance is its `_rate` in ten-thousandths, and lists rarely add up to 10,000. As 0 counts as well, the first line has one chance in 10,000 more than it says. Five lists add up to more; there the last lines come less often than written.

A generator has six lists for each number of players from one to four: for each of the three difficulties one for ordinary deaths and one for the last enemy (`_itemLastDataList`), used when the generator is empty and one enemy is left. The number of players changes the lists of 225 generators only. In about 40 stages the ordinary and the last list differ. The last one often carries the better list of the same family,
or it is the only one that has anything.

An enemy or a box drops once, whoever killed it and however many play. The message `PERFECTDROP` would repeat the roll until something drops. No script sends it.

Each line also has a `_rank`: 0 for most, and up to 200. Nothing reads it.

## The lists

346 lists serve the whole game. A name says what a list is for, and a list has the same contents in every file:

    n Z1 gobr 3
    |  |  |   variant
    |  |  family
    |  world: Z1 Death Valley, Z2 Dry Land, Z3 Venom Jungle, Z4 Machine Pit; BS01–BS04 a boss's arena; QD the quest dungeons
    difficulty: n normal, h hard, v very hard

| Family | From |
| --- | --- |
| an enemy's name (`gobr`, `ogre`, `mumy`…) | that enemy |
| `cont` | boxes |
| `obje` | crates and barrels |
| `gate`, `reizu`, `bit` | single crates with one purpose: 85 % a Gate Disk, 90 % a Raise Disk, 60 % bits. Normal only; on the other difficulties they are ordinary crates |
| `comonIMPT01`–`09` | bosses that leave a [key item](critical-path.md#key-items), always |
| `comonEPIC01`–`16` | the weapons 250 to 265, one for each playable Digimon in the [order of the forms](digivolution-and-sidequests.md#the-forms), always. A Numemon at the start of `stag0101` has the first player's when all flags from 598 to 610 are set: thirteen bosses beaten on hard or very hard without starting from the title in between ([script](../../lua/02-valley-overworld/01-stag0101-valley-entrance_e614/021-layer-setup-msg-63024.lua)) |
| `comonNOTG01` | nothing |

So it matters what is fought and in which world, and seldom which one of a group. In the first world:

| | Normal | Hard | Very hard |
| --- | ---: | ---: | ---: |
| crates and barrels, `Z1obje1` | 43 % | 61 % | 59 % |
| boxes, `Z1cont1` | 72 % | 43 % | 67 % |
| Goburimon, `Z1gobr3` | 35 % | 32 % | 41 % |

Many bosses' lists add up to 10,000 on normal and not on the other difficulties. The chests that appear after a boss are made by the arena's script and use the arena's `cont1` list. The arenas of `stagBS05` and `stagBS06`, the lobby and the menus have no lists.

## Trying one out

To see what a line gives, set its `_rate` to 10,000 in the memory of a running game and that of all others in the list to 0. The list for the present difficulty is the one that counts.
