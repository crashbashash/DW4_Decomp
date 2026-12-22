# Changing the game

From an edited line of source to a disc that starts. You need what the [README](../README.md#quick-start) asks for: Linux, the
compilers, and your own disc image in `orig/SLUS-20836/`.

`make check` and `make link` are for proving that the source is the original's. They fail when a function differs, so they
are of no use for a changed game. `make mod` builds the same source without comparing it: every function and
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

**Start the game from the beginning.** A savestate holds the old program and puts it back. Saves on a memory card work with a changed
program.

The first `make mod` compiles all 535 files and takes some minutes. After that only what you touch is compiled.

## Where the rules are

| You want to change | Look at |
|---|---|
| damage, healing, experience, skills, what a level gives | `src/game/beNDMWGameRam.cpp`, [combat](systems/combat-damage.md) |
| items and what they do | `src/game/beNDMWGameRam.cpp`, [items](systems/items.md) |
| the menus of the hub, shops | `src/game/beNDMWShopCtrl00.cpp`, `src/game/beNDMWListCtrl.cpp`, [the hub](systems/hub.md) |
| the title and starting a game | `src/game/beNDMWTitle2.cpp`, `src/game/beNDMWLoadCtrl2.cpp` |
| anything else | [the game's rules](systems/README.md); most pages name the file |

Much is not in the program but in the game's two [archives](engine/afs-archives.md): the [scripts](#changing-a-script), the
[tables and texts](#changing-a-table-or-a-text), the [pictures](#changing-a-picture) and the [music](#changing-the-music), which you can change too, and the models and
the effects' sounds, which no tool here writes yet.

## Changing a table or a text

The values of items, enemies, attacks, techniques and shops are tables, and all texts are lists. Get them from your disc:

```sh
make mod-tables
```

That writes `tables/`, one file for each table, tab-separated, for a text editor or a spreadsheet. Git ignores the folder: it is the game's data, so
do not pass it on. A file that is there already stays as it is; to start again, delete it.

| File | |
| --- | --- |
| `weapon.tsv`, `armor1.tsv`, `armor2.tsv`, `abChip.tsv`, `conItem.tsv`, `insItem.tsv`, `impItem.tsv` | [items](systems/items.md): price to buy `HANBAI`, to sell `KAITORI`, strength `TSUYOSA` |
| `enemy.tsv`, `eneatk.tsv` | [enemies](systems/enemy-data.md) and their attacks |
| `pcTech.tsv`, `wazaPanel.tsv` | [techniques](systems/techniques.md), names of the states they cause |
| `shinka.tsv` | the playable Digimon: first values and how they grow |
| `shop….tsv` | [what the shops have](systems/items.md#shops) |
| `texts/everywhere.tsv` | texts that read the same in every stage that has them |
| `texts/<number>.tsv` | the other texts of one stage: find yours with `grep -r "Our role is" tables/texts` |

Change a cell and write a disc:

```sh
make mod-data                   # or: make mod-iso, for the changed program as well
```

```
build/mod/SLUS-20836.iso: your disc with its own program and 2 changed files
    tables/weapon.tsv: 2 values
    tables/texts/674.tsv: 1 value
```

A value that cannot be is refused, and no disc is written:

```
mod_iso: tables/conItem.tsv line 2: HANBAI: 99999 does not fit: -32768 to 32767
```

* A new line in a text is `\r\n`. A text may get longer, but its window does not.
* The first column says which line of the table it is. No line can be added.
* Only signs that some text of the game has can be used. The game leaves out others, `/` and `%` for example.
* What grows by a formula is in the program: [damage and the share of experience](systems/combat-damage.md), the [price of a revision](systems/items.md#prices).

## Changing a picture

```sh
make mod-pictures
```

writes all 1,690 pictures of the game into `pictures/` as PNG files: what is painted on Digimon, items and landscapes, the menus, the signs. Each is there once.
`list.tsv` says which files of the game have it. A name is the artist's, `P_agumon01`, and six signs that tell pictures of the same name apart. Git ignores
the folder: it is the game's data, so do not pass it on.

Paint over a file, keep its name, and write a disc with `make mod-data`, or `make mod-iso` for the changed program as well. The picture changes everywhere it is used.

* The size stays, and a picture has at most 256 colours, transparency included. Soft brushes make more: let your painting program reduce them at the end (in
  GIMP: Image, Mode, Indexed). What does not fit is refused with a sentence that says why.
* Save with 8 bits for each colour and without interlacing, as programs do if not told otherwise.
* The landscape has each picture twice, for the two settings of the light, with its shadows painted in ([textures](engine/textures.md)).
* To get the original back, delete the file and call `make mod-pictures` again.

## Changing the music

```sh
make mod-sounds
```

writes the 79 pieces the game plays from the disc into `sounds/` as WAV files, about 930 MB: music, ambience and a few long effects. The files have
[the developers' names](engine/afs-archives.md#names); `list.tsv` says what the scripts call each one and which stages play it. Git ignores the folder: it is the game's data, so do not pass it on.

Replace a file, keep its name, and write a disc with `make mod-data`, or `make mod-iso` for the changed program as well.

* The new piece needs as many channels and samples a second as `list.tsv` says, 16 bits each. It may be longer or shorter; all changed files together
  have room for 200 MB more than the disc had, about half an hour of music.
* `from` and `to` in the list are the part that repeats, counted in samples; `end` is the piece's end. Both empty: it plays once. Set
  them anew for a new piece: `make mod-data` tells how long each one is and from where it repeats. What comes after `to` is never
  heard and is left out. `from` is rounded down to a multiple of 32.
* It needs a C compiler for your computer, `cc`.
* Swings, steps, voices and the menus' clicks are not covered. They are in [banks](engine/sound-format.md#banks) of the stages. The movies have their own sound.

## Changing a script

What happens in a stage is told by scripts: who stands where, what is said when, which flags open a door, what a boss does. All 5,291 are
in [`lua/`](../lua) as text, one folder for each stage ([index](engine/lua-tree-layout.md)). Edit one and write a disc:

```sh
make mod-data                   # or: make mod-iso, for the changed program as well
```

It compiles all scripts, compares them with your disc's and puts those that say something else into the copy. It names them:

```
build/mod/SLUS-20836.iso: your disc with its own program and 1 changed file
    lua/01-lobby-hub/02-lobby-quests_e820/009-layer-setup-sq-demowait.lua
```

This needs no compiler for the program, only `luac`, which `python3 tools/download_tools.py` builds.

For example, one more elf in the first hub, beside the player's place. Behind the line with `g_cytrerp2` in that file:

```lua
be:sd("MODELCTRL", "n_digilff", 10, "GENERATE", "V<85,10,-40>/V<0,180,0>")
```

The number behind the name tells the copies of a model apart, then follow the place and the direction it faces.

* The language is Lua 4.0, older than most books: no `for k, v in pairs(t)` but `for k, v in t`, no `#t`, no `//`. What `be:` can do is
  in [the scripts' functions](engine/script-engine-lua.md).
* A script may get longer. A new file is not loaded by anything: put new functions into a script the stage has.
* A model can only appear in a stage that loads it. Take a name that the stage's scripts use already. A stage has a limit to
  how many copies of a model appear, and nobody has looked up yet what sets it: of eight more elves in the first hub, two did.
* Many stages have the same script, each its own copy. `grep -r` finds them.
* The texts of the dialogues are not in the scripts: `mswk61129 = "…/I<266>"` stands for the
  line `mswk61129` of the [stage's texts](#changing-a-table-or-a-text).

## Europe's and Japan's disc

All the commands on this page work on them too, with `GAMEID=SLES-53405` for Europe and `GAMEID=SLPS-25453` for Japan and that
version's disc in `orig/<GAMEID>/` or `DISC=path`:

```sh
make mod GAMEID=SLES-53405
make mod-tables GAMEID=SLES-53405
make mod-iso GAMEID=SLES-53405
```

* The same source gives all three programs. What differs inside a file is chosen by `VERSION` ([`version.h`](../include/dw4/support/version.h)).
* The results are in `build/<GAMEID>/mod/`.
* All three take their files from `config/SLUS-20836/link-order.tsv`, so a new file there is in each of them.
  `config/<GAMEID>/link-order.tsv` names the files that only one version has, each with the file it stands behind.
* The tables, pictures and sounds are in a folder of their own, `tables/SLES-53405/` and so on, so discs do not mix.
* Europe's game is in English, German, Spanish and Italian. Values are the same for all. Where the languages differ, a table has a column for each
  (`NAME_eng`, `NAME_ger`, `NAME_spn`, `NAME_ita`), and `texts/` has a folder for each. Change all four, or the other languages keep the old text.
* A French console gets the English texts. The disc also has French, American and Japanese ones that the game never shows.
* Scripts are for the USA disc only: `lua/` holds that version's. For the others `lua/` is left out.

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
says it by name: mostly small inline functions and texts at another place in their own file ([why](engine/emitted-functions.md#what-stands-elsewhere-in-the-original)). After a change to the matched source,
`python3 tools/modbuild.py --exceptions` measures that list again. Europe uses the
same list; Japan has its own, because the keyboard and mouse classes stand in between: measure it with `--version SLPS-25453`. Never do that with a changed game.

A changed program needs no correction elsewhere: no address of a function or variable is written as a number in code or data. That was tested with the
whole program moved: it starts, and plays into the first dungeon.
