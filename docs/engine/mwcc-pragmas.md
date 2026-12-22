# Pragmas of Metrowerks' compiler

What `#pragma` lines `b52` knows and what they change, tried one by one on small functions. In the source there is hardly one: options belong to [the unit](build-profiles.md), and **a pragma that changes the code of a function is not a way to make it match**. A rise in their number needs the owner ([counters](debt-ratchet.md), `opt_pragma.statements`).

## In use

| Pragma | Where | Why |
| --- | --- | --- |
| `usefloatacc off` | `src/engine/attrs/AttrsLibrary.cpp` | the original's Attrs adds products without the accumulator. There is no option for it. Approved for this file only |
| `cpp_extensions on` | `include/dw4/p2/p2texture.h` | an unnamed `struct` in a `union` |
| `cplusplus off` … `reset` | `src/engine/core/igPsx2Thread.inc` | a declaration as in C, for the thread's entry |
| `readonly_strings on` in `push`/`pop` | `src/game/beLua.cpp`, `beLuaState.cpp`, `beWeapon.cpp` | texts into `.rodata` for one function |
| `exception_terminate`, `exception_magic` | `src/runtime/` | Metrowerks' own exception handler |

## How it reads them

* **A pragma it does not know is ignored without a word.** `#pragma scheduling off` does nothing; the name is `schedule`. `#pragma warn_illpragma on` makes it complain.
* **The setting at the closing brace counts for the whole function.** One cannot change a part of a function.
* A `struct` takes the setting where it is defined, an inline function the one of the function it is put into.
* For one function: `#pragma push`, the setting, the function, `#pragma pop`. An `off` before and an `on` behind is not the same, because it changes what the file had set. A missing `pop` is not reported.
* `optimization_level` resets the `opt_…` switches set before it.

## What they do

| Pragma | Effect |
| --- | --- |
| `schedule off` | instructions stay in the order in which they were written out, and no delay slot is filled. **For looking only** |
| `peephole off` | small clean-ups are left out: a second `andi 0xff`, a pair of `xori 1` |
| `optimize_for_size on`, `off` | nearly the same as `-O4,s` and `-O4,p` |
| `optimization_level 0` to `2` | longer code; 3 and 4 are the same |
| `opt_propagation off`, `opt_common_subs off`, `opt_loop_invariants off`, `opt_dead_assignments off`, `opt_strength_reduction off`, `opt_unroll_loops off` | switch off one step of [the optimiser](understanding-shapes.md#the-optimisers-report); the last two change something only with `-O4,p` |
| `conditional_move off` | branches instead of `movz`, `movn` |
| `tailcall off` | a call at the end keeps `jal` |
| `auto_inline on`, `dont_inline on`, `inline_depth(n)` | expand also functions without `inline`; expand none; expand n levels |
| `far_call on`, `interrupt on` | calls through a table; a function for interrupts |
| `pool_strings on`, `dont_reuse_strings on` | texts in one piece; a copy for each function |
| `explicit_zero_data on` | variables set to zero go to `.data` |
| `reverse_bitfields on`, `unsigned_char on`, `enumsalwaysint off` | layout of bit fields, sign of `char`, size of enums |
| `opt_dumptypes on` | more in the optimiser's report |

No change in any trial: `global_optimizer`, `always_inline`, `padloop`, `fastmath`, `prefetch`, `inline_intrinsics`, `const_strings` and the other `opt_…`.

**What is said of other versions of this compiler need not hold here.** Not true for `b52`: that an `asm` function switches the clean-ups off for the rest of the file, that `padloop` adds `nop`s, and that `dont_inline` keeps the function itself from being expanded.
