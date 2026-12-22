# libgcc

GCC's run-time routines that Sony's EE toolchain (2.96-ee-001003-1) links into the game: 64-bit division, conversions, and
`double` in software. Every file here is byte-identical to the published text and compiles to the game's code; do not edit them.

| Files | Published in | State |
| --- | --- | --- |
| `libgcc2.c`, `libgcc2.h`, `longlong.h`, `config/fp-bit.c`, `config/fp-bit.h`, `COPYING` | `https://gcc.gnu.org/git/gcc.git` (mirror `https://github.com/gcc-mirror/gcc`), folder `gcc/` | commit `a746dbf5d7fae0ea6d15500b6aa251a4c6b8da6b`, 10 September 2000, version "2.96 20000910 (experimental)" |

A commit id is the checksum of the whole tree.

**Licence.** GNU General Public License 2 (`COPYING`) with the exception each `.c` file states: linking the compiled code into a program puts
no licence on that program.

**What is ours.** `ee/`: what GCC's makefile for MIPS defines (`libgcc_config.h`, given with `-include`), and stand-ins for the
target headers `libgcc2.c` includes.

**One object, one routine.** Both `.c` files hold many routines, and the macro `L_<routine>` picks one. The unit rows in
`config/SLUS-20836/units.tsv` carry it.

**What Sony changed** lies in `src/libgcc/fp-bit.c`: packing and unpacking a number, and `double`'s multiplication and division.
