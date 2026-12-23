# How the program starts, and its frame loop

## Before `main`

[crt0.S](../../src/runtime/crt0.S) clears the registers and the empty data, sets up stack and heap by system calls, starts the EE runtime, and runs the constructors of all static objects. Then it calls
`main` and after it the destructors.

A file's static objects are constructed by its `__sinit_` function, and the linker's order of the files is the order of these functions ([data regions](data-regions.md)).

## `main`

[GameMain.cpp](../../src/game/GameMain.cpp) does, in this order:

1. gives the engine its settings, a text in the program itself, so there is no `alchemy.ini` on the disc; among them the [memory pools](memory-pools.md#the-games-pools);
2. sets the size of the first four pools: bootstrap 262,144 bytes, system 16,384, metadata 655,360, strings 430,080;
3. starts the engine. An `igAlchemy` object counts the users of the one `igArkCore`; the first one starts it, the last one ends it. Starting makes the classes everything else needs, then reads the settings, loads the driver database and the
   resource manager;
4. registers the engine's classes, and makes the pools for animation states;
5. makes the viewer and runs it.

The game is an Alchemy viewer. `igStandaloneViewer` comes from Alchemy's sample viewer, with its menu, its options and its way to load a file by name. The game leaves these empty and loads its stages itself.

## The loop

`igStandaloneViewer::run` registers the game's libraries, opens the window, asks for the first stage and then repeats:

```
handleEvents    reads the clock, then updates every manager once
drawFrame       draws the scene
```

It leaves the inner loop when a stage change has been asked for (`_isStageLoop` is 0), clears the scene, and goes on with the next stage. It ends when `_isShutDown` is set or no next stage is known.

`runBench` is the other way through `main`: it draws a number of frames as fast as it can, updating only at the start. The option `benchmark` chooses it, and nothing in the game sets that.

The first frames show Alchemy's logo: `handleEvents` removes its renderer after four seconds.

### Order of the managers

`handleEvents` calls each manager's `update` in the order they were scheduled. That order, what each does in its turn and what follows from it are in [what happens in which order in one tick](tick-order.md).

It is **not** the order in which the plug-ins register the managers: a manager is scheduled when it gets its first info from the stage's file, and taken out again when the stage goes.

## Leftovers of development

When the program is started from a development host (its path begins with `atfile`), a thread reads commands from the stream `atstream:` and `autoReload` loads a file named there into the viewer. On a disc neither runs.
