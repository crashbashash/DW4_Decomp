# Changing and loading a stage

## Asking for a stage

A script or a manager sends `NEXTSTAGE` with the stage's name to `STAGECTL` (`beNDMWStageCtl`, [source](../../src/game/beNDMWStageCtl.cpp)). That stores the name plus `.igb` in the system and ends the [frame loop](engine-boot.md#the-loop) for the present stage. The
scene and every manager's infos are cleared ([in which order, and what stays](ownership.md#what-a-stage-change-does)), and the loop starts anew.

`STAGECTL` also switches the players' input off and on (`PADINPUT`). Its own update has nothing to do with the change: it is the **soft reset**. START pressed while SELECT is held stops the sound, closes an open menu, freezes
everything and goes to `stagis10`. The stages `stagIS08`, `stagIS09`, `stagIS10` and `stagIS12` do not allow it.

## Loading it

The file of a stage is only a list of files. Two managers do the loading, both while frames are drawn:

- `beSystem::update` loads the stage's file and offers each info in it to the managers. The very first is `ndmw.igb`; its one info lists the archives, and taking it leads on to `stagis08`.
- `beFileListInfoManager::update` ([source](../../src/game/beFileListInfoManager.cpp)) takes the list and goes through these steps:

| Step | |
| --- | --- |
| 1 | load and show the loading card, below |
| 2 | the first time only: add `BecText.igb` and `_common/sbiallse.igb` to the list |
| 3 | load the sound banks, those files whose name begins with `s`, and wait until they are in the sound memory |
| 4 | load the other files |
| 5 | clear the Lua state; run `func.lua` and `boot.lua` of the stage |
| 6 | load the files `boot.lua` asked for. Go on when they are there **and** the card has been shown for its smallest time |
| 7 | wait two frames, then offer all infos to their managers |
| 8 | order the scene's [layers](layer-control.md) |
| 9 | run `start.lua`, set the system active, and one frame later run `first.lua` |

A read error of the disc holds all of this.

## The loading card

The card is a small scene with a picture of the stage and its name. Picture and name are one texture, so no text is drawn. The file's name is made from the stage's: `stagML11` loses its first two letters and becomes `loadingUSA/ldagML11.igb`.
The folder is fixed in the code of this version.

The archive has the same file names in several folders. `AREA.AFS` entry 1321 is `ldagml11.igb` of the folder `loadingusa`, entry 831 the one of `loadingeng`. A search by the bare name can find the wrong one; the folder is in the list
`igFileName._pathList` of `NDMW.IGB`.

## The card's clock

The card's animation must not jump when loading makes a frame long. A `beLoadingNode` ([bePadData.cpp](../../src/game/bePadData.cpp)) therefore has a clock of its own, that of `beNodeAnim`:

- It starts at the scene's start time and repeats the part between two times (`_loop1Time`, `_loop2Time`).
- When more than 33,333,333 ns have passed since the last frame, the animation goes on by that much only. The time the card has been shown (`_playTime`) still counts all of it.
- The loop jumps back when its end is passed, not when it is reached.
- `lock` sets the time at which the animation stops for good.

The card of the first stage has: start 16,666,666 ns, loop from 1,666,666,666 to 4,666,666,666 ns, end 4,733,333,333 ns, smallest time 1,666,666,666 ns.

The clock's arithmetic is that of [the model actions](model-actions.md#the-clocks).

## The scene

Entry 1321 has one texture of 256 by 256 points, twelve meshes and 17 instances. Two of the animations are ordinary ones, the other 15 are `igCompressedAnimationSequenceQS`:

- Every number is `base + value * step`, with one base and step for all places and one for all turns.
- A time is 15 bits in units of 2^23 ns and a sign bit. Reading it as a part of the duration is wrong: the last key would come at 42 ms in place of 4.8 s.
- Target 9 means that the texture moves, not the mesh.
- The meshes lie one behind the other by their own depth. Sorting by the matrices alone gives a wrong picture.
- The hexagons, bands and edges are added to the picture (blend 4, 1); preview, name and cover are drawn over it (4, 5).
