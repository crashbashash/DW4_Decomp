# Original Compiler (Metrowerks CodeWarrior for PS2)

The compilers are identified and running, and every function of the game matches under them: MWCCPS2 3.0b52 (build
`030722`) for the game, its engine, Lua and the C++ runtime, 3.0b38 (`030307`) for zlib and libpng, and two builds of
Sony EE GCC for the libraries Metrowerks did not compile. Which unit takes which, and the flags, are in
[build profiles](build-profiles.md#what-each-library-was-built-with). Builds next to b52 that behave alike on
everything measured (b50) are not ruled out.

## Summary

`game.elf` was built with **Metrowerks CodeWarrior for PlayStation 2**. This is the
proprietary (never open-sourced) MWCCPS2 toolchain, discontinued ~2005 and now owned
by NXP (via Motorola → Freescale). It is *not* legally redistributable, but the decomp
community (decomp.me ecosystem) archives it as abandonware, exactly like the IDO/SGI
compilers the SM64/OOT decomp projects use.

The compiler is **not** in this repo (proprietary, and the rule here is that only
analysis text is committed). Put your copy under the gitignored `local/mwcps2`, or,
anywhere else, with `DW4_MWCC` pointing at it.

## Evidence in the binary

| Signal | Value | Where |
| --- | --- | --- |
| `.comment` section | `MW MIPS C Compiler (2.4.1.01)` + `PlayStation2` | `readelf -p .comment game.elf`; not identifying, see below |
| Linker layout | single merged `main` section (unnamed PROGBITS, `WAX`) at `0x00100000`: text+data+rodata joined | `readelf -S` section [4] |
| Overlays | none (`MWo` header absent); whole 4.5 MB in one section, fits in RAM | `strings -a game.elf | grep MWo` → empty |
| ISA | `e_flags` `0x20924000` (`EF_MIPS_MACH_5900`, eabi64, mips3) | `readelf -h` |

The `.comment` string is written by the **linker (MWLD)**, and (per
[decomp.wiki/compilers/MWCC](https://decomp.wiki/compilers/MWCC)) a version
number can be shared across multiple MWCCPS2 releases. The `2.4.1.01` string is
therefore necessary-but-not-sufficient evidence; see "Fingerprinting" below.

## Local archive (gitignored)

```
local/
├── wibo                                    ← the Win32 loader that works
└── mwcps2/
    ├── 3.0b52-030722/mwccps2.exe               <- the game and its engine
    ├── combat/    mwccps2.exe                  <- 3.0b38, zlib and libpng
    ├── 3.0-011126/mwccps2.exe   CRC32 C82F0A93   <- the tools' default outside every unit
    ├── 3.0.3-020716/mwccps2.exe
    ├── 2.4/       mwccps2.exe   CRC32 D37D90D4   <- .comment matches, code generation does not
    └── 2.3.3/     mwccps2.exe
```

`python3 tools/download_tools.py` fetches the pinned builds. Source of the older ones (GitHub releases of `decompme/compilers`):
```
https://github.com/decompme/compilers/releases/download/compilers/mwcps2-3.0-011126.tar.gz
https://github.com/decompme/compilers/releases/download/compilers/mwcps2-2.4-001213.tar.gz
https://github.com/decompme/compilers/releases/download/compilers/mwcps2-2.3.3-000906.tar.gz
```
And the loader: `https://github.com/decompals/wibo/releases/download/1.2.0/wibo-x86_64`

SHA-256:
```
0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e  mwcps2-2.4-001213.tar.gz
c2a4e463f8f7b324350d6bfb26d6daed83f4d5cb46df8b20dcfec8617b22ad5d  mwcps2-2.3.3-000906.tar.gz
```

All executables are **PE32 console binaries for x86 Windows** (`file` confirms),
so they must run under a Win32 loader. Use **wibo**, not Wine (see "Running it").

## Move-idiom fingerprint: useful exclusion, incomplete identity

`.comment` is `MW MIPS C Compiler (2.4.1.01)`, and that string is emitted by more
than one release (2.4 *and* 3.0 both produce it), and `mwldps2.exe` reports it in
every version. It is a **backend/linker version string, not a build id**. Verified by
compiling a fingerprint function and diffing `.comment`:

| Build | `mwccps2.exe` CRC32 | fingerprint `int f1(int a){return a;}` | object `.comment` |
| --- | --- | --- | --- |
| 2.3.3 (000906) | - | `paddub v0,a0,zero` | `2.3.1.01` |
| 2.4 (001213) | `D37D90D4` | `paddub v0,a0,zero` | `2.4.1.01` |
| 3.0.1b87 / b119 / b145 | - | other | `3.0.0` |
| **3.0 (011126)** | **`C82F0A93`** | **`move v0,a0`** | **`2.4.1.01`** |
| `game.elf` (retail) | - | **`move v0,a0`** (413×) and **`paddub` 0×** | `2.4.1.01` |

The register-move comparison rejects incompatible candidates for this source
spelling: the retail ELF contains **zero** `paddub v0,a0,zero` and 413
`daddu v0,a0,zero` (what `move` encodes as). A compiler that emits the former for
the simple identity function fails this fingerprint. Agreement alone does not identify the build: 3.0
(011126) passes it and is still not the build the game was compiled with.

## Running it

```sh
# wibo is the transport that works; Wine fails on the FLEXlm license check
local/wibo local/mwcps2/3.0b52-030722/mwccps2.exe -c -O4,p -sdatathreshold 2 -Iinclude f.c -o f.o
```

**Wine does not work.** Under Wine the compiler aborts with
`License check failed: Cannot find license file ... Feature: Win32_Plugins_MIPS_PS2`
(FLEXlm). The decompme archives ship no `license.dat`, and the community's
`archive.org/details/compilers-no-license` collection is explicitly *"compilers …
[that] don't contain licenses needed to activate them, so they need to be cracked"*.
Under **wibo** (the N64/PS2 decomps' loader; `decompals/wibo`, one static binary) the
same binary compiles with no license prompt at all; no patching needed. Other real
PS2 decomps do the same (`WIBO := $(BIN_DIR)/wibo` in 3s-decomp's Makefile).

A compile under wibo costs time in proportion to the entries of the folder its object is
written to: with about 178,000 files there, one small compile took up to 2.7 s against 8 ms in
a near-empty folder, mostly in the kernel's `iterate_dir`. The tools therefore keep temporary
files in one private folder per process, removed at exit (`tools/cc.py`).

## Telling builds apart

Compile a function whose code differs between the candidates and compare it with the ELF. `0x151090` with `int f1(int a){return a;}` is the move test above. A
differing result rules a build out for that spelling only, and a trivial leaf says nothing about the flags, since every
level compiles it alike; whole files settle it.

Signs that a whole family of functions shows:

| Seen in | 3.0 build 52 | Older builds |
| --- | --- | --- |
| the function that returns a class's vtable: an object on the stack, read at an offset | the frame's offset is folded into the load, `lw v0,16(v0)` | 3.0-011126, 2.4 and 2.3.3: `addiu v0,v0,16; lw v0,0(v0)`, whatever the source says |
| the accessor of a metaobject, `if (!meta \|\| !valid(meta)) make();` | the same source gives 18 instructions built for size and 19 with a `nop` for speed | 3.0-011126: the `nop` never comes |

| Seen in | C++ | C |
| --- | --- | --- |
| `void f(void) { g(); }` | keeps its frame: 28 bytes | becomes a jump of two instructions |
| any function with a frame or a call, exceptions on | has an exception record of 12 bytes | has none |

When hundreds of functions of one form resist every spelling, the compiler or its options are wrong, not the source.

The `.init`/`.ctor` static-initialiser layout is reproduced: b52 emits a file's initialiser into `.init` and its table entry
into `.ctor`, as retail laid them out ([static initialisers](emitted-functions.md#static-initialisers)). How the original
linker merged everything into the one `main` section is not.

## Legal note

CodeWarrior for PS2 is proprietary (Metrowerks / NXP). These archives circulate
as abandonware; using them to *understand* the original codegen is the same
gray area as the N64 decomp scene, not a clean open-source tool. The compiler
itself should not be redistributed further from here.

## References

- https://decomp.wiki/compilers/MWCC: MWCCPS2 codegen quirks, `main` section, overlay headers, active PS2 MWCC decomp projects
- https://github.com/decompme/compilers: compiler archive source
- https://github.com/Raikaru/mwccps2-debugger: matching-decomp tooling
- https://daniel-mccarthy.github.io/MW/: Metrowerks CodeWarrior release catalog
