# Third-party libraries

The game links five stock libraries. Each `.c` and upstream header here is **byte-identical to the
published text**, and each compiles whole to retail's bytes ([whole-file units](../../docs/engine/emitted-functions.md#whole-file-units)).
Do not edit them: a difference from retail is a build setting to find, not a source change. Each
library keeps its own licence, not the project's.

| Folder | Release | SHA-256 of the upstream archive | Licence | Retail range |
| --- | --- | --- | --- | --- |
| `zlib/` | zlib 1.1.3 | `cae5847bc0e1cf113d3f70d037400da3e47c2e2b7b1c96b0b08447a5fbb906f4` | zlib licence, in `zlib/zlib.h` and `zlib/README` | `0x221870`-`0x2252d8` |
| `libpng/` | libpng 1.0.8 | `a324c3ba03e1f1c6bfd6c74a09ed91dc9b1964dfc4350919c50f56a86f8e255c` | `libpng/LICENSE` | `0x20e750`-`0x221870` |
| `lua/` | Lua 4.0.1 | `df746e149cf6939e90009d2e540eee918d585b4d1bc6d68b19316a050d484d2a` | `lua/COPYRIGHT` | `0x246d30`-`0x2590c0` |
| `newlib/` | snapshots of 2000 and 2001 ([README](newlib/README.md)) | commit ids there | several, in `newlib/COPYING.NEWLIB` and the files | `0x11acc0`-`0x130000` |
| `libgcc/` | GCC 2.96 20000910 ([README](libgcc/README.md)) | commit id there | GPL 2 with a linking exception, in `libgcc/COPYING` | `0x22e440`-`0x230f50` |

Only files the game linked are here. `lua/lib/` keeps upstream's split, and `lua/` holds upstream's
`src/` and `include/` headers together.

## What is ours

- `libc/` declares only what the game, zlib, libpng and Lua include; the game links Sony's newlib-based libc. It is
  part of the build, not a libc: `abs` must stay declared for libpng to match.
- `libpng/libpng_prefix.h`, `lua/dw4_lualib_config.h` and `lua/dw4_lvm_config.h` are the game's build
  configuration, passed with `-prefix` so upstream's text stays untouched. A `-prefix` file is named
  bare and found through `-I`.

## Lua's two game files

The game rewrote `lmem.c` and `lstate.c`: `lua_open` takes a memory pool, and `luaM_realloc` calls
that pool's virtual functions. Those two files are therefore not stock and not here. They live in
`src/lua/lmem.c` and `src/lua/lstate.c`, keep upstream's text wherever the game did, and build as
whole-file units under the library's profile. `include/dw4/lua/lua_game_state.h` adds the pool to
`lua_State` without touching `lstate.h`.

## Published code inside other files

The authors of the engine and of Sony's libraries also took published code and changed it. It stays where they put it,
in our words where the licence does not allow copying, with one line there that names its origin.

| Where | Origin | Licence | How near |
| --- | --- | --- | --- |
| `src/engine/core/igArenaMemoryPool.inc`, `igArenaChunk.h` | dlmalloc 2.7.2 by Doug Lea, 17 August 2002 | public domain | 14 functions keep its statements and their order. New: the chunk header (4 or 12 bytes, with the pool's number), the list of system blocks, the pre-size, the error texts. 2.7.2 and not 2.7.1, because the bin map has the extra word only 2.7.2 has |
| `src/sony/libmpeg/mpc.c`, `ext.c`, `sequence.c` | mpeg2decode 1.2 by the MPEG Software Simulation Group, July 1996 | copyrighted, free to use, no warranty | the slices, macroblock modes, motion vectors and headers have its statements, names and even messages. The bits, the inverse transform and the prediction are Sony's, on the image processing unit |
| `src/engine/datapump/igMersenneTwisterRandomNumber.inc` | MT19937 by Matsumoto and Nishimura, their C program of 1998 and 1999 (`sgenrand` with the factor 69069; the version of 2002 has another) | GNU Library GPL 2 | the same statements, with the state in the object; the default seed is 5150, not 4357 |
| `igQuaternionf::setMatrix`, `src/engine/maths/igQuaternionf.inc` | `Qt_FromMatrix` by Ken Shoemake, Graphics Gems IV | free to use | the same statements, the macro written out |
| `igBoundingSphereMaker::createBoundingSphere`, `src/engine/collision/` | `find_bounding_sphere` by Jack Ritter, Graphics Gems | free to use | the same steps, over the vertices of a geometry |
| `igAABoxIntersectSphere`, `src/engine/maths/igAABox.inc` | `Box_Sphere_Intersect` by Jim Arvo, Graphics Gems | free to use | its case of a solid box and a solid sphere |
| `igStringTable::hash`, `src/engine/core/` | `hash_s` in Lua's `lstring.c` | Lua's | one line, the mixing step |
| `src/lua/lmem.c`, `lstate.c` | Lua 4.0.1 | Lua's | see above |

Looked for and not found: cyclic redundancy checks outside zlib and libpng, message digests, colour quantisers, DXT
decoders, and a published binding such as tolua (`igLuaGlue` is the engine's own). The u-law table in `src/cri/adxau.c` and the
quantiser matrices are the standards' values. The slerp in `igQuaternionf.inc` uses the method of US patent 7,219,114
(William Budge, 3DO, filed 10 April 2002): a polynomial in the factor and the cosine for each of the two weights. The
patent prints no coefficients, so whether ours come from there is open. No published source was found for libmpeg's
motion compensation; ps2sdk's kernels for the same job are written differently.

## How each library is built

- **zlib** is built as C by MWCC 3.0b38 (`combat`) with `-O4,p -sdatathreshold 1 -lang c`, one profile
  for the whole library. `deflate.c` contributes only `deflateEnd` at `0x221bf0`; the retail linker
  dropped the rest.
- **libpng** uses the same profile: eleven files, 126 functions. The block runs to `0x221870` because
  `0x221670` and `0x221750` are stock `pngwrite.c`. Every line of `libpng_prefix.h` is needed: no
  setjmp, user memory, no iCCP, no progressive read, `long` as int after `zlib.h`, no read interlacing.
- **Lua** is built by MWCC 3.0b52 as C++ with `-O4,s -sdatathreshold 1 -str readonly -lang c++`, and
  `-Dlong=int` on the core only. `0x246d30` is `luaA_index`, the first function `lapi.c` keeps;
  `0x246b30` is the game's own `lua_dofile`, and `0x2590c0` has a retail exception record where the Lua
  range has none. Lua 4.0 text fails `traceexec`, `luaS_newudata`, `retstat`, `luaB_rawget`, `luaB_rawset`
  and `luaB_dostring` where 4.0.1 fits.

The game's libraries narrowed `luaL_check_long` and `luaL_opt_long` to int, so `str_sub`, `str_byte` and
`str_find` need `dw4_lualib_config.h`. `luaV_gettable` re-reads `hvalue(t)` before `luaH_get`; reaching it
through a const lvalue reproduces that (`dw4_lvm_config.h`), though whether the original read it that way
is an inference.

The library ranges and flags were first reported by the dw4-ps2-ai project.

## Rows

The rows in `config/SLUS-20836/unit-objects.json` and `units.tsv` are measured by
`tools/whole_file_rows.py`, never typed. Where stock text fits several retail starts, its `--at`
arguments carry the evidence: `png_get_uint_32` and `png_get_int_32` by caller counts, and
`png_set_gray_1_2_4_to_8` and `png_set_tRNS_to_alpha` by how `FUN_001681c0` calls them.
