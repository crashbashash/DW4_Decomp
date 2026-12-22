# Which compiler built what

Each file of the original was compiled by one compiler with one set of options. `config/SLUS-20836/units.tsv` has a row for each: from, to, name, compiler, options, exceptions on or off, and the evidence in words. All functions of a unit are compiled the same way, always. **If a function matches only with other options than its file, its source
is wrong.**

## What each library was built with

| Code | Compiler | Options |
| --- | --- | --- |
| the game: Bec, Ndmw, `main`, AdxMovie | `b52` | `-O4,p`, exceptions on |
| Alchemy, `p2`, enbaya | `b52` | `-O4,s -RTTI off`, exceptions off |
| Viewer | `b52` | `-O4,p -RTTI off`, exceptions off. It is Alchemy's code with the game's setting; why is not known |
| Lua | `b52` | `-O4,s`, as C++, most files with `-Dlong=int` |
| the Metrowerks runtime | `b52` | `-O4,p -sdatathreshold 0` |
| zlib, libpng | `combat` | `-O4,p`, as C |
| Sony's libraries | `ee-gcc-2.9`, some with a later assembler | `-O2 -G0` ([Sony's compilers](sd-prologue.md)) |
| CRI | `ee-gcc` (2.96) | `-O2 -G0` |
| newlib, libgcc | `ee-gcc` (2.96) | `-O2 -G0 -g`; newlib with `-fno-builtin` |

`b52` is Metrowerks' compiler for the PS2, 3.0 build 52 of 22 July 2003; `combat` is 3.0 build 38. The rows name each by its file and its SHA-256, and a changed one stops the build. `python3 tools/download_tools.py` fetches them ([toolchain](toolchain.md)).

**The options of `b52`:**

| Option | Shows in the code |
| --- | --- |
| `-O4,s`, `-O4,p` | for size or for speed. For speed, loops are turned round and unrolled, and a block with a label begins with an extra `nop` |
| `-sdatathreshold 2` | variables of one and two bytes are reached through `gp`. Hence `extern char x;`, not `char x[4];` |
| `-inline level=8,bottomup` | inline functions are expanded from the inside out, with limits: when one body passes 256 steps, all calls in it stay; when the receiving function passes 10,000, all later ones do. One `igViewerGuiFactory` constructor calls 110 tiny functions for this reason |
| `-str readonly` | texts are in `.rodata`, and `strcpy` of one is a copy |
| `-RTTI off` | vtables begin with a zero instead of a type record |
| `-Cpp_exceptions off` | no [exception records](exception-unwind.md) |
| `-session-prelude` | two units are compiled behind another file in one run, because the compiler [carries something over](understanding-shapes.md#the-same-instructions-in-other-registers-b52) |

One library has a pragma as well: Attrs was built with `#pragma usefloatacc off` ([pragmas](mwcc-pragmas.md)).

The dates are in the program: Alchemy `v3.2 -0810`, 10 August 2004; CRI's libraries, 6 October 2004.

## Finding it out for another version

* **Which compiler.** A function that saves registers with `sq` is Metrowerks', one that saves them with `sd` is GCC's.
* **Exceptions.** On, if the unit's functions have [records](exception-unwind.md); off, if functions that call something have none.
* **Size or speed, and the rest.** Compile functions with a loop, a call and a filled delay slot each way. Short ones match under everything and prove nothing. A whole library always has one setting.
* **A function that matches only under another build** says something about its spelling, not the build. `!(t = g->_validity & 4)` matches only under 3.0, `((g->_validity & 4) != 0) == false` under all.

A first division into units comes from the libraries, from runs of functions with the same class name, and from changes in the exception records.

## When one function resists

There are no options for a single function. When one function of a unit resists, one of three things is wrong, in this order: its source; the unit's border (two files taken for one); the unit's options.

## Changing the table by hand

A unit begins and ends at functions, and units do not overlap. A new compiler gets an `@compiler` line with path and SHA-256. The evidence goes into the last column. Afterwards `make check-fresh link-fresh`.
