# Digimon World 4 decompilation

The source code of *Digimon World 4* for the PS2, worked back from the finished game: C++ and C you can read, which the
original compilers turn into the original program, byte for byte: the American one (`SLUS-20836`), the European (`SLES-53405`) and the
Japanese (`SLPS-25453`). What stands below without a version is about the American one.

<!-- progress:start -->
Matched with the original: **100.0 %** of the 20,576 functions and **100.0 %** of the 3,472,700 bytes of code. 20,576 functions pass the test for readable source.
What is left to do, and the other versions: [PROGRESS.md](PROGRESS.md).
<!-- progress:end -->

**Does it work?** Yes. The whole program is here in source, code and data. The link copies nothing from your own executable; the build only
compares its result with it. On a copy of your disc it starts and plays like the original, because it is the same program.

**What can you do with it?**

- Look up how the game works: how damage is counted, what an enemy drops, what a script does. That needs no build.
- Change the game and play the result ([changing the game](docs/changing-the-game.md)): a rule in the source, a script, the values of an item or an
  enemy, a text, a picture, the music. Models and short sounds cannot be changed yet.
- Bring it to another machine: [what touches the hardware](docs/engine/platform-boundary.md).

To build anything you need your own disc of the game ([quick start](#quick-start)); none of its files are here.

The build makes `build/SLUS-20836/main.bin`, the game as it lies in memory (4,541,184 bytes, SHA-1 `ffad4dab663cb290190bdfa34a8016d616a1652a`).

## Where to start reading

| If you want to know | Read |
|---|---|
| how the game is put together | [architecture](docs/engine/architecture.md), then [`src/README.md`](src/README.md) for the folders |
| what happens when it starts | [engine boot](docs/engine/engine-boot.md) beside [`src/game/GameMain.cpp`](src/game/GameMain.cpp) |
| how a game rule works: damage, drops, saves, enemies | [game data and mechanics](docs/systems/README.md) |
| what the scripts do | [`lua/`](lua/README.md), and [the functions the game gives them](docs/engine/script-engine-lua.md) |
| how a picture is drawn | [drawing](docs/engine/drawing.md) |
| how to read the game's files | [the .igb format](docs/engine/igbinary-format.md) |
| what a port has to replace | [the platform boundary](docs/engine/platform-boundary.md) |
| how the classes are written | [the classes](docs/engine/classes.md) |
| anything else | the [documentation index](docs/README.md) |

## Quick start

You need an x86-64 Linux machine and your own *Digimon World 4* (USA) disc image. The repository contains
neither the game nor the compilers.

**1. Install the prerequisites.** The Sony EE GCC is a 32-bit program, so each list includes the 32-bit C
library.

Ubuntu:

```sh
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install -y binutils-mipsel-linux-gnu gcc make git python3 libc6:i386
```

Fedora has no `mipsel-linux-gnu` binutils package (`mips64-linux-gnu` won't work), so build it from source:

```sh
sudo dnf install -y gcc make texinfo git python3 glibc.i686 tar xz
curl -LO https://ftpmirror.gnu.org/binutils/binutils-2.44.tar.xz
tar xf binutils-2.44.tar.xz
cd binutils-2.44
./configure --target=mipsel-linux-gnu --prefix="$HOME/.local" --disable-nls
make -j"$(nproc)" && make install
cd ..
export PATH="$HOME/.local/bin:$PATH"     # add this to your shell profile too
```

Arch: enable `[multilib]` in `/etc/pacman.conf`, then install binutils from the AUR (`makepkg` checks a
signature; import the key it names, or pass `--skippgpcheck`):

```sh
sudo pacman -Syu --needed base-devel git python lib32-glibc
git clone https://aur.archlinux.org/mipsel-linux-gnu-binutils.git
cd mipsel-linux-gnu-binutils
makepkg -si
cd ..
```

**2. Get the code and the compilers.** The compilers are downloaded from their public releases into
`local/` and checked against pinned SHA-256 hashes.

```sh
git clone https://github.com/crashbashash/DW4_Decomp.git
cd DW4_Decomp
python3 tools/download_tools.py
```

**3. Add your disc image** to `orig/SLUS-20836/` (any file name ending in `.iso`; an unchanged dump of the USA release). A link to it does as well,
except with Docker, which does not see what lies outside the repository.

**4. Build and check.**

```sh
make check       # compile every source file and compare each function with retail
make link        # relink the executable and compare it with retail
```

The first `make check` compiles everything: a minute or two on 16 free cores, ten and more on a small or busy machine. It says little
meanwhile; the lines about `promoted` functions come from cutting up the original and are no errors. At the end the `cover :` line says how many
functions `match byte-for-byte`. It stays a little below 100 %, because the functions in assembly are counted apart; the `progress:` line has both together. A
function that doesn't match is listed with `!!`.

The first `make link` takes about four times as long as the check and is silent until the end, where it should say `BYTE-IDENTICAL`. Let it finish: a
run that is stopped begins again from nothing. Later runs only compile what changed. `DW4_JOBS=4 make check` uses four cores instead of all.

### Docker

If you'd rather not install anything except Docker, [`docker/`](docker/Dockerfile) has an Ubuntu image with
every tool. Clone the repository, add your disc as in step 3, then run from the repository root:

```sh
docker build -t dw4-decomp docker/
docker run --rm --user "$(id -u):$(id -g)" -v "$PWD":/work dw4-decomp \
    sh -c 'python3 tools/download_tools.py && make check && make link'
```

The image only contains the tools; your repository and disc stay on your machine.

## Installation

### Toolchains

The build needs `mipsel-linux-gnu` binutils, Python 3, GNU make, and [wibo](https://github.com/decompals/wibo)
to run the Windows Metrowerks compilers (Wine fails on their FLEXlm licence check). `tools/download_tools.py`
puts these into `local/`:

| Path | What |
|---|---|
| `local/wibo` | wibo 1.2.0 |
| `local/mwcps2/<build>/mwccps2.exe` | Metrowerks CodeWarrior for PS2: 3.0b52 compiles the game and its engine, 3.0b38 compiles zlib and libpng; the other builds are there for comparison |
| `local/ee-gcc2.96/`, `local/ee-gcc2.9-991111-01*/` | Sony EE GCC: 2.96 compiles the CRI middleware, newlib and libgcc, 2.9 the Sony SDK libraries |
| `local/lua-4.0.1/bin/luac` | a host `luac` built from stock Lua 4.0.1, for `make lua-roundtrip` (the decompiled `lua/` recompiled against the game's bytecode) |

Each source file is compiled with the compiler and flags recorded for it in `config/SLUS-20836/units.tsv`
([build profiles](docs/engine/build-profiles.md)). A missing
or changed compiler stops the build instead of falling back to another one. To keep the toolchains
somewhere else, set `DW4_WIBO`, `DW4_MWCC` and the other `DW4_*` variables; each tool's `--help` lists them.

### The game

Copy your disc image into `orig/SLUS-20836/`. `make` extracts `SLUS_208.36` from it and checks its hash, so
any dump of the USA release works. You can delete the image afterwards, or put the executable at
`orig/SLUS-20836/SLUS_208.36` yourself. The build never modifies it.

Nothing from the game is committed. These folders are generated or ignored:

| Folder | Holds |
|---|---|
| `orig/SLUS-20836/` | your disc image and the extracted executable |
| `asm/` | the retail code as assembly, one file per function, generated from your executable (`make asm`) |
| `../local/extracted/` | beside the repository, only for the analysis scripts: the extracted disc files (`python3 tools/extract_iso.py <iso> --out ../local/extracted`) |

### Make targets

```sh
make                      # build and compare (same as make check)
make link                 # relink the executable and compare it with retail
make verify SRC=src/game/beSwitchCtrl.cpp      # one source file; shows the instructions that differ and the lines they come from
make asm                  # regenerate asm/
make iso                  # a disc image with the built executable
make mod                  # a changed game, built without comparing it; make mod-iso puts it on a copy of your disc
make mod-tables           # tables and texts from your disc, to change; also mod-pictures and mod-sounds
make help                 # all of them
```

`make iso` writes the rebuilt executable into a copy of your disc at `build/SLUS-20836/SLUS-20836.iso`
(or `make iso DISC=<path>` for a disc elsewhere). The result boots in an emulator. It is game data, so it
stays in `build/`.

See [build system](docs/build-system.md) for how the build works, and for [the European and the Japanese version](docs/build-system.md#the-other-versions).

## Repository layout

	DW4_Decomp
	├── src        decompiled source
	├── include    shared headers
	├── config     symbol map, build profiles, unit tables (per game version)
	├── tools      build and matching tools
	├── scripts    analysis scripts
	├── data       tables recovered from the game
	├── lua        the game's Lua scripts, decompiled and filed by area
	├── docs       documentation
	├── testing    testing notes and fixtures
	└── docker     container build environment

`src/` is laid out the way the game was built: one file per original source file wherever that is known. An engine library is one file,
`src/engine/<library>/<Library>.cpp`, which includes a fragment for each of the original files. The functions stand in the order they have
in the game ([source layout](src/README.md)).

Names come from the game's own class information and strings, from the public headers of the engine, or describe what the code does
([naming](docs/engine/naming.md)). `PROGRESS.md`, the scripts in `lua/` and most of `data/` are generated: change what they are built from.
For programs that read the game's class data, `data/classes.tsv` lists every registered class with its base, size and header, and
`data/class-fields.tsv` its fields with offset, type, array length and enum.

More: [documentation](docs/README.md), [tools](tools/README.md), [analysis scripts](scripts/README.md), [testing](testing/README.md).

## Licence

This project's own work (the build system, tools, scripts and documentation) is dedicated to the public
domain under [CC0 1.0](LICENSE).

The game-derived material (the decompiled source in `src/`, the data in `data/` and the Lua in `lua/`) is a
derivative of the retail game and is **not** covered by that dedication. Copyright stays with its owners;
it's included for preservation, research and interoperability. See [LICENSE](LICENSE) for the full scope
and [NOTICE](NOTICE) for the non-affiliation and trademark notice. No game files are distributed here.

## Contributing

Pull requests are welcome. Start with [CONTRIBUTING.md](CONTRIBUTING.md).
