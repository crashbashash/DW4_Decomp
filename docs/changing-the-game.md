# Changing the game

From an edited line of source to a disc that starts. You need what the [README](../README.md#quick-start) asks for: Linux, the
compilers, and your own disc image in `orig/SLUS-20836/`.

`make check` and `make link` are for proving that the source is the original's. They stop at the first function that differs, so
they are of no use for a changed game. `make mod` builds the same source without comparing it: every function and
variable stands where the last one ends, so anything may get longer and new things may be added.

## A first change

A blow of the player's weapon does `(strength * 6 + skill * 4) / defence` damage. The line is in
`src/game/beNDMWGameRam.cpp`, in the part that answers `P2EDAMAGE`:

```cpp
damage = (strength * 6 + skillValue * 4) / defense;
```

To make every blow ten times as strong and add the player's level, put this line behind it:

```cpp
damage = damage * 10 + player->searchInt("LEVEL")->getData();
```

Then:

```sh
make mod
```

It compiles what you changed and tells you what is different now:

```
modbuild: compiling 1 of 535 files
build/mod/SLUS_208.36: 535 files, the program is 4541181 bytes
Functions changed: 1
    Gap::Bec::beNDMWGameRam::onMessage(...): 41896 bytes, before 41864 (game/beNDMWGameRam.cpp)
The program is as long as the original's.
```

Read that list. It should name what you meant to change and nothing else. A change in a header can reach many functions.

```sh
make mod-iso                    # or: make mod-iso DISC=/path/to/your.iso
```

This writes `build/mod/SLUS-20836.iso`, a copy of your disc with the changed program on it. Start it in an emulator like any other disc.
Your own image is only read.

**Start the game from the beginning.** A savestate holds the old program and puts it back.

The first `make mod` compiles all 535 files and takes some minutes. After that only what you touch is compiled.

## Where the rules are

| You want to change | Look at |
|---|---|
| damage, healing, experience, skills, what a level gives | `src/game/beNDMWGameRam.cpp`, [combat](systems/combat-damage.md) |
| items and what they do | `src/game/beNDMWGameRam.cpp`, [items](systems/items.md) |
| the menus of the hub, shops | `src/game/beNDMWShopCtrl00.cpp`, `src/game/beNDMWListCtrl.cpp`, [the hub](systems/hub.md) |
| the title and starting a game | `src/game/beNDMWTitle2.cpp`, `src/game/beNDMWLoadCtrl2.cpp` |
| anything else | [the game's rules](systems/README.md); most pages name the file |

Much is not in the program. Enemy values, item lists, texts and stages are tables and scripts in the game's two
[archives](engine/afs-archives.md). `make mod` does not write those: the program can only treat what it reads from them differently.

## Adding something

**A function or a variable:** write it into the file that uses it. Other files can use it once a header declares it.

**A new file:** add a line to `config/SLUS-20836/link-order.tsv`, the list of all files of the program:

```
src/game/myRules.cpp	bec_be
```

The second word, behind a tab, is a unit of `config/SLUS-20836/units.tsv`: your file is compiled with the same compiler and
settings. Take a neighbour's. The place in the list decides where the code stands in memory, which does not matter for how the game runs.

**What nothing uses is left out.** A new function that no one calls does not appear in the program or in the list of changes.

**Replacing a function of a library** (Sony's, CRI's, the C library): define one with the same name in a file of the game. It is used
instead.

## When it does not build

| Message | Means |
|---|---|
| `src/... does not compile:` | what the compiler said follows. Metrowerks' compiler for the game is from 2003: no C++11, so no `auto`, `nullptr` or lambda |
| `X is used in ..., but no file defines it` | a function or variable is declared and used, but not written; or its declaration and its definition differ in a parameter. Behind it stands the name as the compiler writes it |
| `... both define X; the first one is used` | two files have the same global. Give one another name or make it `static` |

## What to watch for

* **The layout of a class.** Many classes are filled from the game's files, field by field. A new field in the middle moves the others.
  Put new values into a variable of your own, or behind the last field of a class that no file describes ([the classes](engine/classes.md)).
* **Memory.** The console has 32 MB, and the game's own memory begins where the program ends. `make mod` says how much less is
  left. A few kilobytes do no harm; a large table can.
* **Speed.** What runs for every enemy in every frame should stay short.
* **The scripts call functions by name.** Changing what such a function does changes it for all stages
  ([the scripts' functions](engine/script-engine-lua.md)).

## Going back, and sharing

`git diff` shows what you changed. Without changes `make mod` says `It is the original, byte for byte.` `make mod-check` fails when
that is not so.

Share the changed source or a patch file, never the disc image or the executable: they are the game itself.

## How the program is put together

For those who work on the build itself. The original was linked file by file in the order of `link-order.tsv`. `tools/gamelink.py`
follows the original linker's rules, and `config/SLUS-20836/game.ld` gives the sections and their alignment:

* The copy of an inline function that stays is the first file's.
* What cannot be reached from the start-up code is left out. The functions of Sony's compiler always stay.
* The exception records are sorted by the address of their function.
* Float and double constants are collected on the way from the start-up code, each value once, with a table of 256 places in which a
  new value pushes out an old one.
* A piece starts at a multiple of 8 at least, of 4 among the small variables.

So the link needs no address, and unchanged source gives the original's bytes. Where the source does not show the order, `link-exceptions.tsv`
says it by name: mostly small inline functions and texts at another place in their own file. After a change to the matched source,
`python3 tools/modbuild.py --exceptions` measures that list again. Never do that with a changed game.

A changed program needs no correction elsewhere: no address of a function or variable is written as a number in code or data. That was tested with the
whole program moved: it starts, and plays into the first dungeon.
