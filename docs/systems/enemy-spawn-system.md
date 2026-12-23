# Generators: how enemies appear

A generator is a place that makes enemies or things that break. A stage's generators are data, in three files for the three difficulties; its scripts start and stop them.

```sh
python3 scripts/igb_database.py NDMW.AFS:623 --generators      # the generators of stag0102, normal
```

In the archive the three follow each other in the order hard, normal, very hard.
`generatorn.igb`, `generatorh.igb` and `generatorv.igb` have the same generators at the same places and differ in the lines of the [enemy table](enemy-data.md) they use. The code is [beGenerater.cpp](../../src/game/beGenerater.cpp).

## The data

`beGeneraterData`, 10,296 in the whole game:

| Field | |
| --- | --- |
| `_name` | `GENE-00` for enemies; `GBOX-`, `GBRL-`, `GWCS-` for boxes, barrels, crates |
| `_geneEnemyId` | line of the enemy table |
| `_genePosList`, `_geneRotYRadianList` | places and directions, used in turn |
| `_genePosIsGlobal` | whether the places are in the stage; else they are relative to `_pos`. That is so for about a fifth |
| `_startModeStr`, `_startData` | when to begin |
| `_fillModeStr`, `_fillData` | when to make more |
| `_geneEnemySeq` | the action a new enemy starts with; `SQ_ENTR` when empty |
| `_callLua` | a script to run when all are dead |
| `_playerDataList` | for [one to four players](#how-many-players): `_geneCount` how many in all, `_geneMaxCount` how many at a time, and the [drops](drop-tables.md) |

| Start | |
| --- | --- |
| `direct` | at once. `_startData` is then not used |
| `radar` | when a player is within a distance of `_pos`. `_startData` is its square |
| `timer` | after `_startData` frames |

| Fill | |
| --- | --- |
| `wipeout` | when all are dead, the next group |
| `add` | one as soon as there is room |
| `timer` | one every `_fillData` frames |

## What happens

A script sends `START` with the generator's name to `GENERATER`. 732 of the 10,296 need none: they run from the start, because the file has `_isRun` of their `beGeneraterInfoRam` true ([values from the files](../engine/values-from-files.md#does-it-run-from-the-start-_isrun)). From then on it goes through these steps, looked at once a frame:

1. **Wait** for the start condition. The enemy's line is read now, once: its model, its name and its HP. The players are counted now, too. While nobody is alive, nothing begins.
2. **First group**: `_geneMaxCount` at once, whatever the fill mode.
3. **Keep up** by the fill mode, until `_geneCount` have been made. Whatever died in the meantime drops its item.
4. **End** when the last is dead: `_callLua` runs. `START` does nothing afterwards; `RESTART` begins anew, `RESET` makes it wait for a `START` ([what each leaves as it was](../engine/values-from-files.md#generators)).

A new enemy is made with a message to its model (`MODELCTRL <model> GENERATE`), which takes a free place among the models of its kind ([model controller](../engine/model-controller.md)). When there is none, the group stays smaller and the rest comes later. That is the limit on how many of a kind can be about: the length of `_ramList` in the model's `beModelCtrlInfo`, in the stage's file. In `stag0102` it is 10 for `e_goburi` and 9 for `e_ogre`.
`beNDMWMdlEnemy::onGenerate` then gives it line, HP and crown.

Other messages: `STOP` keeps it from making more, `STOPREVERS` also removes the living and counts them back, `ONFREEZE` and `OFFREEZE` are sent for all at once when the world stops.

## How many players

The entry of `_playerDataList` is chosen by the number of players **alive** when the generator begins. An enemy's strength and HP never change with it, only how many come:

* 95 of 100 generators keep the number at a time and only send more groups one after the other;
* summed over the stages of Death Valley, four players meet about twice as many enemies as one. The fortress hardly grows;
* boxes, barrels, crates and bosses stay the same.

[Experience](combat-damage.md#what-a-kill-and-a-death-bring) is shared so that each of four gets about as much as one alone. The finds are not: twice the enemies and the same boxes are for four.

## Crowns

A crown is a stronger line of the table and nothing the generator knows about. Seven stages have several generators in one place, `GENE-a00` to `GENE-a05`, with the plain enemy and the five crowns. When the stage starts, its script draws a number and starts one of them:

| Number | from 61 | 41–60 | 25–40 | 13–24 | 5–12 | 0–4 |
| --- | --- | --- | --- | --- | --- | --- |
| Crown | none | green | blue | pink | white | yellow |

How large the number can be depends on the second armour of the first player: below 420 without a Rack Board, 300 with Rack Board α, 240 with β, 180 with γ. So the chance of any crown is 15, 20, 25 or 34 %. That is the luck the board is said to bring
([example](../../lua/02-valley-overworld/02-stag0102-valley-crossroads_e621/022-layer-setup-msg-63024.lua)). Some groups have narrower limits.

The marks above the heads are four at most, because the mark's model `i_rareicon` has four places in the stage's file. With more crowned enemies the others go without, and get one when a place is free.

## Putting another enemy into a stage

`_geneEnemyId` decides, in the file or in the memory of a running game. Two things to know:

* A running generator has read the line already. It reads anew only after its state is thrown away (`beGeneraterInfoRam._work` set to 0 in memory, or `RESET`).
* The model must be in the stage's file. Another line of `e_goburi` or `e_ogre` works in `stag0102`; a mummy there gives a generator that runs and makes nothing. To bring one in, its model, textures, animation, sounds and scripts have to go into the stage's file.

On the disc the three difficulties are three files, and all have to be changed.

Places and directions are read for each enemy, so a change in memory moves the next one.

**Height.** Enemies and players find their floor in the same way ([`checkWallAndFloor`](../../src/game/beModelCtrl.cpp), [`beHitLandDeliv`](../../src/game/beHitLandDeliv.cpp)): a ray around the place looks for it, and the model is put on what it finds. How far it looks is in the model's data. Without a floor the model falls, and
below height 0 it is put on 0.
