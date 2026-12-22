# `src/`: the source of the game

Every function of the game is defined here, in C or C++ or, for a few of the libraries' own routines, in
assembly. Compiled with the original compilers it gives the retail bytes: `make check` proves each file, and
`make link` proves the relinked image is byte-identical.

| Folder | Holds |
| --- | --- |
| `engine/` | The Alchemy engine, one folder per library (`core/`, `gfx/`, `scenegraph/`, `gui/`, ...), and its PS2 renderer (`p2*.cpp`) |
| `game/` | The game layer (`Gap::Bec`, the `be*` classes): menus and windows, messengers, models, enemies, saving, camera. `game/bec/` and `game/ndmw/` hold the two game libraries' class boilerplate |
| `audio/`, `movie/` | The game's ADX audio classes and its CRI movie classes |
| `cri/` | CRI's ADX and Sofdec middleware, one file per file of the SDK where that is known |
| `lua/` | The parts of the Lua interpreter the game rewrote |
| `newlib/`, `libgcc/`, `sony/` | The C and maths library, GCC's runtime and Sony's runtime libraries, one file per archive object where the archive is known |
| `runtime/` | The Metrowerks C++ runtime and the start-up code |
| `third_party/` | Stock zlib, libpng and Lua, byte-identical to upstream; see its [README](third_party/README.md) |

## How a file is laid out

A file is one source file of the original build and compiles whole. It is named for the original file where that
is known, otherwise for the class or topic it is about, and its functions stand in retail address order, the order
the original compiler saw them.

An Alchemy library was one translation unit, so it is one here: `engine/<library>/<Library>.cpp` includes one
fragment (`.inc`) per original source file
([the fragments of a library](../docs/engine/emitted-functions.md#the-fragments-of-a-library)). The registration
code of its classes, which the original generated, is in the fragments of `odl/`.

`config/SLUS-20836/units.tsv` gives each file its address range, compiler and flags
([build profiles](../docs/engine/build-profiles.md)). How names are recovered and applied is in
[naming](../docs/engine/naming.md).

## Commands

```sh
make check        # compile everything here and compare it with the retail executable
make link         # relink and compare the section byte for byte
make typed-check  # guard the count of member accesses that go through recovered structs
make verify VA=0x39fc30 SRC=src/game/beSwitchCtrl.cpp      # one file, by the address of its first function
```

A function counts when its compiled bytes are identical to retail, not when the source looks right.
