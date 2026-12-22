# Units: the files of the original

A *unit* is one source file of the original: what one run of the compiler made. The compiler writes more into an object than the functions one sees in the file, such as destructors, vtables and initialisers, and the linker leaves some of it out. Each unit has a row that says what is in it and where it belongs. This page is about those rows.

| Table | Says |
| --- | --- |
| `config/SLUS-20836/units.tsv` | from where to where, with which compiler and settings ([build profiles](build-profiles.md)) |
| `config/SLUS-20836/unit-objects.json` | what the object contains |

**Rows are measured, not written.** After a change to what a file contains:

```sh
python3 tools/whole_file_rows.py --unit-va 0xVA --cxx --write
```

It compiles the unit, finds each part in the original and writes the row. Where two parts look alike it asks, and `--at name=0xVA` answers. For a file that still lacks functions, as in another version, there is `--partial`.

## Whole-file units

The key of a row is the address of the unit's first function.

```json
"0x00223ec0": {
  "whole_file": true,
  "emitted": {"inflateEnd": "0x00223f30", "inflate": "0x00224150"},
  "duplicates": {},
  "stripped": ["inflateSync"],
  "externals": {"calloc": "0x00123730"},
  "data": {"inflate_mask": "0x00497b20"},
  "anon": ["0x004e7490"]
}
```

| Field | Lists |
| --- | --- |
| `symbol` | the first function's name for the compiler, if it is not the one in `symbols.txt` |
| `emitted` | the other functions of the unit that are in the program |
| `duplicates` | functions the compiler wrote here too, but the program has only once, from another unit |
| `stripped` | functions the linker left out |
| `externals` | functions elsewhere that no other table knows |
| `data` | variables with a name, defined or used here |
| `anon` | variables without one: texts, tables of a `switch`, local statics |
| `exceptions` | rarely: which [exception record](exception-unwind.md) belongs to it |

Everything in the object has to be in the row; an unknown function or variable makes the unit fail. So nothing the source produces is overlooked.

Why a file is compiled as a whole: both compilers use what they know of the functions above. GCC knows that they do not throw. Metrowerks' compiler knows which registers a `static` function above uses, and leaves a value in a register across the call. Such calls prove that two functions were in one file.

## Duplicates, switch tables and exception data

* **A duplicate is compared, but not placed.** Its bytes have to be those of the one copy in the program. That copy was compiled with the settings of *its* unit. When they differ, the same source is compiled a second time with those, and that is compared.
* **A copy can be lent.** The one copy may lie in a unit whose own source does not make it any more, because the function that needed it was left out. Then the unit that does make it lists it under `emitted`, at an address outside its range.
* **An inline virtual function** is never stripped as long as a vtable names it.
* **The tables of a `switch`** and the exception data are compared like code.

## The compiler-name map

The compiler calls a member `setVisualContext__10igRendererFP15igVisualContext`; `symbols.txt` calls it `igRenderer_SetVisualContext`. The unit that defines it connects the two in its row, and the check proves it. `config/SLUS-20836/compiler-names.tsv` collects all these pairs, so other units need no row to call it. It is generated (`python3 tools/compiler_names.py --write`), and `make hygiene` fails
when it is old.

## The fragments of a library

Most libraries of the engine were compiled as one unit: one file that includes all others. Here `src/engine/<library>/<Library>.cpp` does the same, with a fragment for each file of the original, in its order:

| Fragment | Holds |
| --- | --- |
| `odl/<Library>.inc`, `odl/<Class>.inc` | what the engine's generator wrote: the description and registration of each class |
| `<File>.inc` | the functions of `<File>.cpp`, named after the kit's header that declares the class. A small class is often in the file of a larger one |
| `psx2/<File>.inc` | in `gfx`, the platform's files, divided by subject |
| `HeaderInlines.inc` | inline functions of the headers, which the compiler writes at the end |

Files with the same subject stand in alphabetical order, folder by folder; that is how a border is confirmed. An inline function stands behind the first one that uses it. Includes name the path from the repository's root. MWCC does not tell capitals apart in file names, so of two such classes one fragment has a suffix. Tools that read the source put the fragments
together first (`tools/srctext.py`).

## A unit's own data

A variable counts as decompiled when its unit defines it. Rules for finding which unit, and in what order:

* A unit's data stand together, in the order of the code that uses them, and the units follow each other.
* Each variable starts where the last ends, rounded up to its alignment, at least 8 (4 for small ones). MWCC aligns 16 bytes and more to 16.
* Texts and tables that belong to a function come directly before its code, a file's own variables in the order of their definition. **In C, MWCC writes uninitialised variables from the last to the first**, in C++ from the first.
* Where they go: with a value into `.data`; `const` into `.rodata`; zero into `.bss`; up to two bytes into `.sdata` and `.sbss`. Texts are read-only, which is a setting (`-str readonly`).
* GCC keeps a variable that is set to 0 explicitly in `.data`. It has one section for all of a kind, so a unit owns all of it or nothing. A variable without `static` and without a value has to be `static` to be placed.
* An unnamed zero in `.data` is a literal handed to a `const T &` parameter.
* A word inside a block that nothing reads is defined all the same and called `…_reserved`.

## Data-only units

Of some files the linker kept the data and no function, because another file uses it. Such a unit's key is the address of its first variable, and it lists the functions that were left out under `stripped` and its file under `source`. The source holds the variables alone: code that is in no version of the program cannot be checked. An assembly file's data are such a unit as
well; its row in `units.tsv` has `--data-only`.

## Static initialisers

Global objects with a constructor are built by a function `__sinit_<file>` that the compiler makes for the file. The original has 16 of them together (`0x51fd00` to `0x522438`), and a table with their addresses in the order of the link. Each compiles from the file that defines the objects, and is listed under `emitted` of its unit. The objects stand directly behind the
library's header, in the order in which they are built. Nothing else names this function; it changes with the definitions.

Some of those objects are used by nothing on the PlayStation 2. Their classes were read from the GameCube version, which builds the same ones in the same order (`include/dw4/support/unregisteredClasses.h`).

## One reference holder

All references are `igSmartPointer<T>` (`include/dw4/core/igSmartPointer.h`). Its destructor is one text that gives the function of 128 bytes and every release that is put in place. A class with virtual functions derives from `igVirtualObject`, because it has its vtable where a plain `igObject` has its first field. How a release changes with the way a pointer is used is in
[loads](understanding-shapes.md#a-load-store-or-address-too-many-or-too-few-b52).

What a holder needs so that the [exception table](exception-unwind.md) agrees too: it is declared where it is filled, behind any earlier `return`, and each class `T` is the right one, because each has a destructor with an address of its own.

## Open questions

- In six units of the game (`beNDMWLoadIntf2`, `beNDMWGameRam`, `beNDMWMdlPlayer`, `beNDMWWindowTitle`, `beNDMWMdlItem`, `beNDMWMdlPEBase`) the tables are defined before the functions. In the original their texts stand between those of the code, so they were defined elsewhere.
- What the empty objects were that are passed by value in some places (`sb zero` beside a call that makes an object). In the viewer they are the kit's type wrappers.
- Names that rest on use alone: `g_unreadStartupFlag`, set by the start-up and read by nothing; the objects of the initialisers without a user (`g_baseIntList`, `g_guiGraphPath`).
