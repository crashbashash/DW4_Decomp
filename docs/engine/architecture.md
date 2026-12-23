# The program as a whole: three layers and their managers

Digimon World 4 is three layers in one program:

| Layer | Namespace | Does |
| --- | --- | --- |
| Intrinsic Alchemy 3.2 | `Gap::Core`, `Gap::Gfx`, `Gap::Sg`, `Gap::Insight` and others, names `ig...` | memory, objects, files, scene graph, renderer |
| Bec, the game's own framework | `Gap::Bec`, names `be...` | models, actions, messages, sound, cameras, saving, Lua |
| NDMW, this game | `Gap::Bec`, names `beNDMW...` | players, enemies, items, menus, shops |

On top run the **Lua 4.0.1 scripts**, one set for each stage. Most of what happens in a stage is written there. The scripts call [116 functions](script-engine-lua.md) of the program.

The program carries the text `Intrinsic Alchemy  v3.2 -0810 (Static/Release)`. No copy of the kit 3.2 is known; the headers of later kits (5.0, and the one of September 2023) give names and layouts, and each was compared with this
binary before use. Which stretch of the program is which library is in the [module map](module-map.md).
How large each part is, what it needs from the others and where the thin places between them are is in [the parts of the program](parts.md).

## Everything is a managed object

- Every class describes itself: its fields, their types, its parent ([objects and metadata](objects-and-metadata.md)).
- So any object can be written to a file and read back. The game's data are such files, `.igb` ([format](igbinary-format.md)), packed in two [archives](afs-archives.md).
- **Managers** do the work. Each takes the infos of its kind out of a stage's file: `beModelCtrl` takes models, `beSound` takes sounds. [Two plug-ins](#who-creates-the-managers) create about 60 of them.
- An **info** is what the file says; a **ram** is one running copy of it. A stage has one info for a kind of enemy and a ram for each enemy. The rams, too, come from the file, and are used again and again ([what they start with, and what stays](values-from-files.md)).
- Managers mostly do not call each other. They send [messages](messenger.md) to names such as `MODELCTRL` or `GAMERAM`, and scripts do the same. A few hold another manager they need: `beModelCtrl` has `beLua` and `beTargetObj`, `beGenerater` and `beTimer` have `beLua`, `beSound` has `beCri`.

## Who creates the managers

`libBecRuntimePlugin` ([source](../../src/game/libBecRuntimePlugin.cpp)) creates the 39 managers of Bec, `libNdmwRuntimePlugin` ([source](../../src/game/libNdmwRuntimePlugin.cpp)) the 21 of the game, and `igMoviePlugin` its one. Each manager is a field of its plug-in. `registerPlugin` creates them, then gives them to the core (`igInsightCore::registerManager`), which calls `begin` of each; `unregisterPlugin` takes them back, which calls `end`. The order in which they are given is the order they start in, and it is not the order of the fields. Bec's `_memory` is given to the core too, but created elsewhere.

## Where the state is

| What | Where |
| --- | --- |
| players' values, items, progress | lists of named values in the [game RAM](game-ram.md); this is what is saved |
| story flags | a table of 1,024 bytes ([game state](game-state.md)) |
| a running model | its ram ([model controller](model-controller.md)) |
| the model a script is about | globals `g_mdl...`, set before the script is called |

What the letters before a script's function mean (`SYS`, `MDL`, `BLT`, …) is in [the scripts' engine](script-engine-lua.md#be).
