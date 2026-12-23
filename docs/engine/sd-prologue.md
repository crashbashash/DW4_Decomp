# Sony's compilers, and how to tell their code

About a seventh of the program is library code that Sony's GCC compiled. One recognises it by its first instructions: GCC saves registers with `sd`, 8 bytes each (16 apart in 2.9), Metrowerks' compiler with `sq`. No option of Metrowerks' makes `sd`.

| Code | Compiler |
| --- | --- |
| `0x1029f8` to `0x11acc0`, `0x2252d8` to `0x225770`: [Sony's libraries](sony.md) | GCC 2.9-ee-991111-01 |
| `0x11acc0` to `0x130000`: newlib; `0x22e440` to `0x230f50`: libgcc | GCC 2.96-ee-001003-1 |
| `0x25b248` to `0x27ede0`, `0x280b98` to `0x2b5d50`: [CRI](cri.md) | GCC 2.96-ee-001003-1 |

Both are in decomp.me's collection, and `python3 tools/download_tools.py` fetches them. `tools/eegcc_compile.py` runs them. What they react to is in [the list](understanding-shapes.md#sonys-gcc-ee-gcc), and what must stay in these files in [spellings](vendor-spellings.md).

## The Sony libraries' compiler

2.9 is told from 2.96 by a jump `j` at the end of a function that calls only one other and has no frame; 2.96 cannot do that. It also multiplies by small constants with `mult` and leaves more delay slots empty.

**Two assemblers.** The compiler leaves the slot behind a call to the assembler when a `volatile` access stands before it. The one from the 2.96 kit (2.10) moves the access into the slot; 2.9's own leaves a `nop`. libmpeg, libgraph, libdma and libcdvd need the newer one (`ee-gcc-2.9-as210` in `units.tsv`), libkernl the older.

### Sony's prebuilt libraries

The libraries are release 2.8.0, which is not public. Release 3.0.3 of July 2005 is (Internet Archive, `PlayStation2July2005SDKversion3.0.3`). 173 of its functions with 64 bytes or more are the same as here, but for addresses, and gave the names. Shorter ones prove nothing: with the addresses taken out, small functions look alike.

### libmtap is one file

`src/sony/libmtap/libmtap.c` has seven functions and one block of variables, in the order of their declaration. `debug_printf`, the first, is empty: the release's switched-off messages. The text of the first message stands in each of the five loops that connect to a server, because the compiler joins equal blocks.

## The CRI and newlib compiler

* **newlib** is the published text, in `src/third_party/newlib/` ([its README](../../src/third_party/newlib/README.md)): the C library of early December 2000 and the maths library of April 2001. Sony's few changes are in `src/newlib/`: a lock around each malloc call, one line of `vfprintf.c`, some assembly routines. It was built with `-g`, which leaves a `nop` behind each call, and `-fno-builtin`.
  Names and file borders come from Sony's `libc.a` and `libm.a` of the same compiler. Where a name exists in several files, a copy has the file's name behind it: `__sprint_vfiprintf`.
* **libgcc** is the published text of GCC 2.96 of 10 September 2000, in `src/third_party/libgcc/` ([its README](../../src/third_party/libgcc/README.md)): each file is compiled once for every routine. Sony changed packing, multiplying and dividing (`src/libgcc/fp-bit.c`): no rounding, the smallest numbers become zero, and `float` has no infinity or NaN. GCC calls its functions `__adddf3`, `__muldf3`; here they are
  `dpadd`, `dpmul` (`config/SLUS-20836/compiler-runtime-symbols.tsv`).
* **A number written in decimal is cut, not rounded.** So floats are written out in full, `-25.0879993438720703125f`.

### The assembler's overlapping copy

Sony's assembler copies a block onto itself with `memcpy`, which is not allowed, and on some systems the result is wrong: the first instruction of `lui`, `addu`, `lw` comes out as a second `lw`. It depends on the system's C library. The tools therefore set `glibc.cpu.hwcaps=-SSSE3,-SSE2` and `glibc.malloc.mmap_threshold=0` for it, and the container has a small library
that makes the copy safe ([`docker/memmove_shim.c`](../../docker/memmove_shim.c)).

## Open questions

* libipu, libpad, libsdr, libmc and libmtap match with either assembler.
* The second function that only jumps to `free` (`0x2f0050`, beside another).
* The name `__thenan_df` at `0x4e83a8` follows a later libgcc; Sony's 2.96 `libgcc.a` is not available.
* Which of the two arguments of `sceMtapChangeThreadPriority` is the high priority.
