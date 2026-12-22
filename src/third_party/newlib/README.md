# newlib

The C and maths library Sony's EE toolchain (2.96-ee-001003-1) links into the game. Every file here is byte-identical
to the published text and compiles to the game's code; do not edit them.

| Files | Published in | State |
| --- | --- | --- |
| `libc/` without `machine/r5900/` | `https://sourceware.org/git/newlib-cygwin.git` | commit `ec270d314840e5f8a2f02ecae43b6d51b174e37b`, 6 December 2000 |
| `libm/`, `COPYING.NEWLIB` | the same | commit `a25b8414aca039dd067de92a30eec17995deaff9`, 13 April 2001 |
| `libc/machine/r5900/` | `https://github.com/GirianSeed/ee-gcc`, the source release of EE toolchain 2.9-ee-991111-01 | commit `3d6b34a8b812a350cf0837df78060253b67dd748` |

A commit id is the checksum of the whole tree. The paths are upstream's, below its `newlib/` folder. No release holds
all of it: the newlib releases before and after are 1.9.0 and 1.10.0, `getenv_r.c` needs a commit of 22 November 2000 or later,
`vfscanf.c` one before 7 December, and the EE's float format (`_FLT_NO_DENORMALS`) was published in April 2001.

**Licences.** `COPYING.NEWLIB` lists them; a notice in a file goes first. A file without one is Red Hat's, under
item 9.

**What is ours.** `ee/`: newlib's configuration for the EE (`newlib_config.h`, given with `-include`) and small stand-ins for
the four headers the compiler itself brings. Only the files here, and Sony's changed ones, see these headers: the game and the other
libraries include `src/third_party/libc`.

**One file, several objects.** newlib compiles `mallocr.c` once for each routine (`-DDEFINE_FREE`, `-DDEFINE_REALLOC`, ...). The unit rows in
`config/SLUS-20836/units.tsv` carry the macro.

**What Sony changed** lies in `src/newlib/`, each file with a comment that names the change: `malloc.c`, `calloc.c`,
`realloc.c`, `mlock.c`, `vfprintf.c`, `setjmp.S` and eight of the R5900 string routines.
