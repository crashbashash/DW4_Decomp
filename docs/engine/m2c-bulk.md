# Drafting functions with m2c

Every function of this version has its source, so nothing here is part of the build. This page is for the
person who decompiles another version of the game, or wants a fresh draft of a function: how
[`m2c`](https://github.com/matt-kempster/m2c) is fed, what its output gets wrong, which source shapes the
residue comes from, and which routes are known to lead nowhere. Why one spelling compiles to one shape is in
[understanding a resisting shape](understanding-shapes.md).

m2c has a **`mipsee-mwcc-c` target**: it knows the Emotion Engine's CodeWarrior ABI. It is kept outside the
repository (`DW4_M2C_DIR`, default `local/m2c`).

## The pipeline

```sh
python3 tools/m2c_one.py 0xVA                # one function -> m2c's C
python3 tools/m2c_context.py                 # build/m2c_context.c, the recovered types
python3 tools/m2c_batch.py --report 200      # sample the yield, write nothing
python3 tools/m2c_batch.py --max-size 64 --write --jobs 8 --worklist build/m2c_worklist.tsv
python3 tools/m2c_errors.py --all            # group the compile failures by MWCC's message
```

`tools/m2c_one.py` builds the assembly from the retail bytes and `config/<GAMEID>/symbols.txt`: registers get
their `$`, branch and jump targets become labels or symbol names, data addresses become `%hi`/`%lo` symbols, and
a `switch` gets its jump table as `.word` rows (m2c finds a table only through a name starting with `jtbl`).
`tools/m2c_batch.py` runs m2c in-process (starting it once per function costs 2 s each), cleans its output into C
that compiles, tries several spellings, and keeps one only when `tools/verify.py` finds the bytes identical. The
draft is a starting point, never an authority. A draft lands by joining its whole file
([whole-file units](emitted-functions.md#whole-file-units)); the kernel's `syscall` stubs are skipped, since they
are assembly in the original.

Before drafting, the function's extent has to be right: a missing delay slot, a `switch` whose case bodies lie
outside the symbol, or a label no symbol owns makes a function impossible to match. `tools/split.py` repairs
these ([the function inventory](function-inventory.md)).

## What m2c needs to be told

* **Arguments 5 to 8 are in `t0`-`t3`.** The EE ABI passes eight integer arguments in registers. m2c's EE arch
  names the last four `a4`-`a7`, so the pipeline renames `t0`-`t3` to them in the assembly. Without that a call
  with eleven arguments, like a class registration, shows four. Floats go in `f12`-`f19`.
* **Data must have names.** From a raw `lui`/`lw` pair m2c invents an anonymous literal that no declaration can
  match. With `%hi(SYM)`/`%lo(SYM)` it writes the global, and only then does a `--context` file have any effect.
* **`%lo` halves are already sign-extended.** objdump prints an `addiu` immediate and a load displacement signed,
  so only the `ori` case needs a correction. Correcting all three names every address whose low half has bit 15
  set 0x10000 too low, and such a relocation can never match. The rule lives in one place,
  `automatch.eff_addr`.
* **A `lui` register keeps its high half until it is written.** Every later load or store through it completes a
  `%lo`, across branches too, not only the first. The `addiu $dst,$dst,lo` that completes it must be recognised
  before that instruction's write ends the lifetime, and an `addu $dst,$dst,$idx` in between (the indexed switch
  form) is allowed.
* **`gp`-relative operands name a global too.** `off($gp)` becomes `%gp_rel(GPR_<addr>)($gp)`, with `gp` from the
  ELF's `.reginfo` (`0x0055c870`). The `GPR_` name keeps the object small data; a `DAT_` one is declared as an
  array and reached absolutely.
* **Instructions m2c does not know** are rewritten first: `adda.s`/`madd.s` become a sum of products
  (`a + b + c * d`), `c1` with function 4 is `sqrt.s`, `ldl`/`ldr` and `sdl`/`sdr` pairs are 64-bit moves, really
  a whole-struct copy of a type under 8-byte alignment. The MMI set (`lq`/`sq`, `qfsrv`, `pextlb`) has no model.
* **Division by a constant.** m2c folds a multiply-high and shift into a division before it sees the sign
  correction, and `x / 10000 + ((u32)x >> 31)` is wrong for negative `x`. `tools/m2c_compat.py` keeps the partial
  product until the whole signed pattern is there, for the divisors 3, 5, 10, 20, 40, 50, 80, 100, 400, 1000 and
  10000 (`testing/test_m2c_compat.py` proves each over all 32-bit inputs). Partial products merged across branches
  stay `MULT_HI` and need the complete quotient written in each branch.
* **Known call signatures** remove arguments m2c takes from stale registers, and stop it from giving a call's
  result the type of another call's receiver. `scripts/gen_combat_context.py` is an example of a context written
  by hand for one large function; contexts do not follow `#include`.

`--materialize-calls` gives every call result a temporary of its own, and `--materialize-boundaries` does so for
named calls and used remainders only, leaving a virtual call nested in its expression. Both show the lifetimes that
nested calls hide.

## What the cleaner repairs

m2c's output is not compilable C. `tools/m2c_batch.py` repairs it mechanically; the rules that matter when
reading or changing it:

| Problem | Repair |
| --- | --- |
| `?`, `?32`, `s32` | C types by width; `?` is also the ternary operator, so what precedes it decides |
| a function whose address is taken, declared `extern int FUN_x;` | declared as a function, else MWCC reaches it `gp`-relative |
| `(long long) &X` | the cast goes: it makes MWCC zero-extend the address with `dsll32`/`dsrl32` |
| arithmetic on a `void *`, in every spelling (`p + N`, `N + p`, `p += N`) | through `(char *)`; MWCC rejects all of them |
| `arg0->unk8->unk8`, `f(x)->unkC`, `slot->unk28(args)` | the innermost member first, then rescan; a pass from the left drops the inner load and gives C that means something else |
| an assignment whose sides disagree about being a pointer | the value is cast to the type the draft declares for the target |
| `arg->unk10 = (s8) x` | the cast is the width of the access: a `char` store, not an `int` one |
| a global declared both by m2c and by the cleaner | declared once |

**The form of an address cannot be read from the source, so each is tried.** MWCC builds a literal address through a
scratch register with `ori`, and a symbol's straight into the destination with `addiu`. Data addresses run to the
end of the loaded image including `.bss` (`0x58d280`), not of the linked section.

**A plain `extern T DAT_x;` of four bytes is small data** and reached through `gp`; retail's absolute `lui`/`lw` needs
the array form, `extern T DAT_x[4];` used as `DAT_x[0]`.

A repair that only changes how the C is *spelled* turns compile failures into comparable candidates, rarely into
matches. A repair of what the C *means* (a dropped load, a lost argument, a wrong width) does produce matches, so
look for wrong C first.

## The arguments m2c drops

m2c names a parameter after its register and leaves out what the body never reads, so a call or definition loses
an argument and everything after it moves one register down. Most differences of one or two instructions are this:

* a leading parameter the body does not read, or a gap between two it does: fill the slots with unused parameters;
* a wrapper that shifts its registers and jumps (`move a0,a1; j T; move a1,a2`) has an unused first parameter:
  `void f(int unused, int a, int b) { T(a, b); }`;
* an argument set in the delay slot of `j` or `jal`, or a constant loaded for the call;
* a value left in `a0` for the callee: the function's own first parameter, forwarded.

`tools/restore_dropped_args.py` and `tools/args_search.py` try these.

## Virtual calls are C++

`lw t9,0(a0); lw t9,K(t9); jalr t9` comes only from MWCC's C++ front end; C gives `jalr v0`. A slot at `+K` needs
`K/4 - 2` virtual functions before it, the object is `this` (not an explicit argument as well), and callee
prototypes need their parameters, since C++ reads `f()` as taking none. When the vtable is loaded from **`a1`**, the
method returns a class by value: MWCC passes the hidden result buffer in `a0`, for a struct of any size, and the
buffer's size sets the frame offset. `tools/m2c_batch.py` writes both forms with a synthesized class; in the source the
call goes through the class's real declaration ([dispatch views](rtti-and-vtables.md#7-virtual-calls-the-dispatch-views)).

The front ends also differ on a function that only calls another: C turns `void f(void) { g(); }` into a tail jump
and C++ keeps the frame ([one-call wrappers](guard-family.md#4-the-one-call-wrappers)). No optimiser flag changes
either.

## The per-function loop

`tools/m2c_loop.py` drafts one function in every address form, writes the closest to `build/m2c/<name>.c` and prints
an instruction diff aligned with retail. `tools/queue_diag.py` groups a set of drafts by the shape of their
difference, `tools/retype_struct_member.py` tries the four commonest repairs below, and `tools/m2c_batch.py --jobs N`
scores drafts in parallel. How many instructions differ says little about how hard a function is: the comparison runs
over the shorter of the two bodies, so a truncated draft looks close.

| Shape | Retail against the draft | Spelling |
| --- | --- | --- |
| struct | the base pointer is kept (`move sX,aN; sb K(sX)`) where the draft adds the offset once | a struct type for the base, with a field at each offset |
| width | `sb`/`sh`/`lbu`/`lhu`/`ld` where the draft has `sw`/`lw` | the access's real type |
| parameter shift | the body reads `a1` where the draft reads `a0` | an unused leading parameter |
| call prefix | an argument register is loaded before the `jal` | the missing leading arguments |

## Repairing a draft by hand

**Calls and arguments.** Give float parameters to floats m2c prints as `int` arguments. Read an old value after the
call, not hoisted above it as m2c prints it, which costs a saved register. A `thunk_*` symbol is a function; as data
it goes `gp`-relative.

**Widths and addresses.** Take the width and sign of every load and store from the retail opcode. m2c writes
`(int *)DAT_x + (i * N)`, which C scales again: use a typed element array. A byte cursor of a list is a pointer to its
element type and advances by one. An address spelled as a number gives `lui`+`ori`; `&symbol` gives `lui`+`addiu`.

**Control flow.**

* `loop: if (c) { ...; goto loop; }` is a `while`, and MWCC lays the two out differently; m2c's
  `do { } while` is often a `for`.
* An `if`/`else` with duplicated tails is `if (c) { A; return; } B;`, and `if (x) {} else y = F` is a ternary.
* `0 < cnt` gives the fused `slt at,zero,cnt` loop entry.
* A `switch` needs `break`, not `return`, to reach the shared epilogue. A one-case `switch` gives a `beq` and `b` pair.
* A bare `switch (x)` over cases 32 to 41 adjusts with `addi`; retail's `addiu` is `switch ((unsigned)(x - 32))`.

**Values.** m2c's `temp_*` and `var_*` locals change register allocation; a value it keeps in a temporary is usually an
expression or an inline accessor's result. Where the value stays in `v0` to the end, the function may return it.
`MetaObject` handles are pointers: as an `int` the loaded handle goes through `a0` instead of the saved register.
Under 3.0b52 the first-declared local takes the highest saved register.

**Varargs.** `__builtin_next_arg(x)` returns the frame top whatever `x` is. Passing a local array keeps it in the frame, and
its size sets the frame: `void f(int a0,...) { char d[48]; __builtin_next_arg(d); }` gives 128 bytes and does not
store `a0`; passing `a0` does. `__builtin_args_info(1)` is an internal compiler error, and `(3)` is wrong for one named
parameter.

**Symbols.** A function that matches every word but draws m2c's `missing jr $ra` warning has a short extent: the fix is a
reviewed extent row, not source.

## What didn't work

| Tried | Result |
| --- | --- |
| recovered types as m2c's `--context` | makes the C readable; changes almost no match, since m2c already reads the offsets from the instructions |
| random mutation (the permuter) on small differences | almost nothing: a dropped argument or a wrong type is outside its mutations |
| sorting the local declarations by a rule | none holds in general |
| `s128` as a scalar | MWCC has no 128-bit scalar; a 16-byte struct copies with `lq`/`sq`, but m2c's frame for such a value is wrong either way. After an undefined `s128 x;` MWCC reports every later declaration of the scope as undefined |
| spelling m2c's `sp0`/`sp4` as a local | m2c models the outgoing argument slot as a value where retail passes its address, so the frame differs whatever the type |
| merging m2c's repeated `case` labels | sound, but a stray label means the `switch` was rebuilt wrongly, and the compile failure says so |

## Traps

* **`objdump` needs `-z`**, or it prints a run of zero words as `...` and every function holding one looks cut short.
* **Scratch paths must be unique per process and thread.** Two runs sharing a `/tmp` name fail in disguise (`object
  defines no symbol`). The tools use `verify.TMP_TAG()`. `objcopy -I binary` names its symbols after the path, so a
  changing path also changes the symbol.
* **In-process m2c is not thread-safe**: it changes `sys.argv` and the global standard output. Serialise it and
  parallelise the compiles.
* **m2c folds a shift of 32 or more into a crash**; `tools/m2c_compat.py` guards against it, and `tools/m2c_run.py` runs m2c
  with that guard.
* **The permuter's score 0 ignores branch targets**, so verify its result. Its `--print-diffs` reads standard input; use
  `--better-only` in the background.
* **`build/m2c/` holds whatever was prepared last.** To count a kind of draft, prepare the whole set first.
* **A worklist's columns are as good as the pipeline that wrote them**, and `diffs = -1` means the draft did not compile.
