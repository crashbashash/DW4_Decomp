# The matching build

Every function of the game is compiled from the source in `src/` with the original compilers and compared with retail
byte for byte (`make check`), and the relinked section is identical to the original (`make link`). This page is how that
proof works, what a change has to keep, and the source idioms that decide MWCC's and GCC's output. The compilers are in
[the toolchain](toolchain.md), each unit's compiler and flags in [build profiles](build-profiles.md).

A changed function matches when its bytes are **identical**: a mismatch prints the differing instructions, and there is no
"close enough". Source that behaves the same but compiles differently is a different program for this build.

`make link` places the compiled code and the data the source defines, and takes the rest of the data from the retail
image. A change that alters the size of a function therefore needs room: the tiling of the section has no gaps, and
[the binary](binary.md) says what lies around it.

## Layout

| Path | What | Committed? |
| --- | --- | --- |
| `config/<GAMEID>/symbols.txt` | the code layout: one `va size name` line per function, sorted. The answer to "what code exists and where" | yes (generated) |
| `config/<GAMEID>/jumptables.txt` | the switches' jump tables: `fn_va jtbl_va count` per table, recovered from the retail image (`tools/jumptables.py`) | yes (generated) |
| `config/<GAMEID>/layout.txt` | the disjoint tiling of the section (code, data, and a `jtbl` unit per table) that the relink places | yes (generated) |
| `config/<GAMEID>/units.tsv`, `unit-objects.json` | the files of the original: address range, compiler, flags; members and data | yes |
| `src/` | the source, one file per original source file | yes |
| `asm/<name>.s` | the retail instruction words of each function, to read and to compare with | no (generated from your executable) |
| `build/` | objects, caches and reports | no |

`asm/` is the game's code as text, so it is never committed: `make asm` writes it from your executable, and `make check` and
`make report` do so when it is missing or stale (`tools/split.py --ensure`, about half a minute). Never edit it. Eight
names occur at several addresses (SDK stubs such as `AddDmacHandler`); `tools/split.py` gives the repeats the suffix
`__<va>`, so linker symbols stay unique.

## Changing a file

```sh
$EDITOR src/<module>/<file>.cpp
python3 tools/check.py --function 0xVA --cand src/<module>/<file>.cpp   # 0xVA: the file's first function
python3 tools/check.py --changed-since main                             # every unit the change reaches
```

A file compiles whole, because both compilers let the functions of a file affect each other
([whole-file units](emitted-functions.md#whole-file-units)); the functions stand in retail address order, which is the order the
compiler saw. `tools/check.py` compiles the file once and compares every placed member, its exception data and the data it
defines. When a change adds or removes a function, a member or a datum, re-measure the file's row with
`tools/whole_file_rows.py` (its help text gives the command).

When a function stops matching, look its difference up with `tools/levers.py --symptom "<the difference>"`, then read
[understanding a resisting shape](understanding-shapes.md).

## Cached gates

A cold `make check-fresh` takes about a minute on the full tree (16 cores) and a cold `make link-fresh` about 4, though
each answer is a pure function of its inputs. `tools/buildcache.py`
stores definite results in `build/cache/` (untracked), keyed by content:

* **`tools/check.py`** caches two sweeps: split integrity per `asm/*.s` unit (key: the assembly bytes, the retail bytes, the
  binutils versions and the tool source), and per-function coverage (key: the exact text the compiler sees, i.e. the file or the one
  function extracted from it, plus flags, compiler binary, `wibo`, the retail ELF, the whole `include/` tree and every non-C file
  under `src/`, the config tables and the source of every tool module `check.py` imports). Only `matched` / `mismatched` are cached,
  never a compile failure.
* **`tools/linkgen.py`** caches each unit's object (compiled C units and the raw-bytes units), keyed the same way plus the layout and
  the owner's jump-table spans. A hit is accepted only when the object file on disk still has the digest recorded with it.
* A rerun after editing a few functions therefore recompiles only those. Any change to a header, the compiler, the ELF, a config
  table or a tool module changes every key (a coarse miss, never a stale hit). A run rewrites the store with only the entries it
  used, so it cannot grow without bound.
* A warm run still works out every key, and a key needs its file split into definitions (and the source-approval verdict
  that grades a cached match needs the file's expanded text and reach plan). `check.py` computes both first, a batch of one
  file's members at a time on every core, so each file is read and planned once per batch rather than once per member; the
  sweep that reads the cache is forked afterwards and inherits the answers.
* **Run uncached before publishing a milestone:** `make check-fresh` / `make link-fresh` (or `--no-cache`, or `DW4_NOCACHE=1`). The
  cached and uncached `.text`/`.rodata` of a 256-unit range were compared and are identical; `testing/test_buildcache.py` covers the
  key and store rules. Whole-file comparison of raw-unit objects is not meaningful (their symbol tables embed a per-run temp path).
* Testing aids, not gates: `check.py --cover-limit N`, `linkgen.py --unit-range LO:HI`.
* **The edit-verify loop of a slice:** `python3 tools/check.py --changed-since main` checks only the units whose source, or a
  file they include (transitively), differs from `main` in the working tree, with the cache as usual
  (`tools/changedunits.py`). After a header edit, which misses every key, it recompiles only the units that include the
  header (a comment added to a header three files include, 2,498 functions, 20 s, against about a minute for the whole tree). It
  names any changed `config/` table, tool module `check.py` runs or kernel patch source, which it cannot follow, and leaves
  `data/` untouched; the gates are still the four make targets.

## Flags

Each unit's flags are measured ([build profiles](build-profiles.md#what-each-library-was-built-with)): `-O4,s` for the
Alchemy engine and `-O4,p` for the game. `-O4,p` is `-opt level=4,speed` and `-O4,s` level 4 without speed. Level 3's extra loop
unrolling only fires with `speed`, so `-O3` and `-O4,s` agree on loops where `-O4,p` does not. A trivial leaf cannot pin a
level: `return -1;` compiles alike everywhere, and only a function with a real loop separates them.

MWCC defaults to C89 for a `.c` file, so `for (int i = 0; ...)` is a syntax error there.

## Relocation-aware verification

**An unlinked object stores relocations, not addresses** (`lbu v1,-32112(gp)` becomes offset 0 and an
`R_MIPS_GPREL16`), so `tools/verify.py` compiles the file under its unit's profile, reads the object's relocations, resolves
each symbol, applies them, and compares per instruction:

```sh
make verify VA=0xVA SRC=src/<module>/<file>.cpp
```

| Reloc | Symbol resolution | Verified on |
| --- | --- | --- |
| `R_MIPS_HI16` / `LO16` | functions from `config/SLUS-20836/symbols.txt`; data from an **address-bearing name** (`D_0056df30`, `DAT_004d22e8`), the bootstrap convention | `0x246780`: `if (p) *p = D_0056df30[2]; return D_0056df30[0];` |
| `R_MIPS_GPREL16` | same, plus `gp` | `0x130000`: the one-shot guard byte at `.sbss` `0x554b00` |
| `R_MIPS_26` | callee from the layout | `0x109ac8`: tail call passing `"[MPEG ERROR]%s\n"` (0x4d22e8) |

**`gp` comes from the ELF's `.reginfo`** (24 bytes: `gprmask`, `cprmask[4]`, `gp_value` at
`+20`). It has to, because `__start` is `move gp, a0` (`0x001001c0`), i.e. the loader passes
it in. `gp = 0x0055c870`, and `gp - 32112 == 0x00554b00`, exactly the first byte of `.sbss`.

`make check` uses the same path for every unit under `src/`. Data names come from `config/<GAMEID>/data-names.tsv`, the unit's
own rows, and names that hold their address (`DAT_004d22e8`).

Never read instruction words out of `objdump -d`: it prints runs of zero words as `...`, so every `nop` pair vanishes and a
byte-exact function looks broken. The tools take the symbol's offset and size from `readelf -s` and slice the raw
`.text`.

### Multiple switch tables and ELF section ownership

MWCC can emit several distinct sections all named `.rodata` in one function
object. GAMERAM has two 88-byte tables at `0x519310` and `0x519370`, with eight
padding bytes between them. Extracting by name overlays their bytes, and
combining both relocation lists applies case-address relocations twice.

The verifier maps each nonempty table section by its ELF index to one recorded
retail table, requiring matching section counts and sizes in compiler/table
address order. Local table symbols resolve through their defining section;
relocations are selected by their relocation section's `sh_info` owner. Both
tables and the complete function code must compare exactly. Padding is separate
raw layout data, rather than part of either compiled table.

For linking, only generated object section names change: duplicate table names
become `.rodata.dw4_<address>`, preserving payloads, symbol section indices and
relocation ownership. The linker pins each named input section independently.
`python3 tools/test_multiple_jump_tables.py` compares a real two-switch object
with an independent GNU link, checks preserved metadata and layout gaps, and
rejects corruption, missing/wrong-sized tables and unresolved relocations.

## Source idioms

Retail shapes that only one spelling reproduces. Why each compiles as it does, the unit where it was found and the
instruments that showed it are in [understanding a resisting shape](understanding-shapes.md).

* **A `nop` before a label or `jr ra` is often a deleted branch's delay slot.** A branch to the next
  instruction is removed late, so its delay slot stays, and so does the load that fed it.
  `if (p->f) return;` as a whole function compiles to `lw v1,f(a0); nop; jr ra; nop`, where a plain
  read of `p->f` is dropped. `if (a == b) return 1; return 0;` after an earlier `return 0` leaves
  `xor; sltiu; nop` at the epilogue. Other reachable shapes give the same `nop`: an inlined compare, a
  struct view that keeps two loads apart, or the right profile for the unit. Look for those before
  writing `asm { nop }`.
* **A GCC wrapper that keeps its frame around one call** is not a tail call: `ee-gcc -O2` emits `j` for
  `void f(void) { g(); }`. On the 2.9-ee releases `int r = g(); return r;` keeps `jal` and the frame. On
  2.96 that still gives `j`; what keeps `jal` there is a loop statement, and the usual source of one is a
  statement macro: the call wrapped in it, `#define LOCK() do { g(); } while (0)`, or an empty macro
  after it, `g(); EMPTY();`, where `EMPTY()` is `do { } while (0)`. Neither `((void)0)` nor an empty
  block has that effect. A result that changes type with no conversion, such as
  `short g(); int f(void) { return g(); }`, also keeps the frame on both.
* **An MWCC test that looks redundant, `x != 1 && x == 2`** (`beq x,1` past the arm, then `bne x,2`),
  is an `if (x == 1) { } else if (x == 2) { ... }` chain whose first arm is empty in this build: MWCC
  keeps the empty arm's compare, which plain `if (x == 2)` drops.
* **An empty GCC delay loop survives on its test.** `for (i = 0x1FFF; i > -1; i -= 32) { }` is kept with
  r5900 short-loop pad nops; the same loop tested with `i >= 0` is deleted.
* **A copy that hoists into an earlier delay slot** stays behind the read before it when it is written
  as an explicit cast, even to the same type: `object = (T *)input;`, where `object = input;` hoists.
  MWCC's `dmove` pseudo-op is not needed.
* **Local declaration order under b52.** The first-declared local takes the higher saved register and the
  higher stack slot, the opposite of the older compilers, so a source that matched under 3.0 or combat usually
  needs its locals reversed. That alone moved most of Alchemy Core's blocking functions. Past six locals, a greedy
  climb over line order beats a random sweep. A variable that no order moves belongs to an inlined helper:
  inline-scope locals are coloured after the function's own.
* **Compare spelling picks the register.** `a > b` gives `slt at,b,a`; `b < a` gives `slt reg,b,a`. `n > 1`
  differs from `n >= 2`, and `0 <= x` gives `slt at,v,zero`.
* **`igResult` compares.** `addiu v1,sp,N; lw v1,0(v1)` comes from a one-word class with a user copy constructor
  and `operator==(const R &)`, compared directly on the call's temporary. A named local folds the address away.
* **`daddiu reg,zero,N`** is a constant assigned to an `unsigned char`, `unsigned short` or `bool` variable that
  stays a variable (`x = 7; if (c) x = 5;`), or a constant inserted into a bit-field (signed or unsigned). A
  `signed char`, plain `char` (signed under MWCC), `short`, `int` or `unsigned` destination, and a constant
  returned, passed or stored directly, give `addiu` (b52, [understanding shapes](understanding-shapes.md#types-and-values)).
* **An inline destructor always emits its out-of-line copy.** Its body must be spelled as retail's copy is, and the
  function needs a `duplicates` row in `unit-objects.json`, which the verifier checks against retail's bytes.
* **A field reloaded where the compiler would reuse an earlier load (`b52`).** Common-subexpression elimination
  merges two loads only when their types agree, and a `const` difference counts. Inline `const` accessors are the
  source shape this comes from:

  ```cpp
  L *list() const { return f8; }
  int count() const { return f8; }

  n = a->list()->count();
  e = a->list()->get(i);   // lw v0,8(a0) again on each pass of the loop
  ```

  What to try, in order:

  * A `const` parameter, when the function never writes through the pointer. No read needs changing.
  * A `const` accessor at the read that has to stay separate: a member on a struct the file declares, or
    `static inline int countOf(const List *l) { return l->_count; }` for a shared class. If the accessor on the first
    read gives other bytes, read plainly there and put it on the later read: `n = l->count; ... l->count = countOf(l) + 1`.
  * A `const T *view = p;` declared at function level, where an accessor changes the bytes.

  The same difference moves a load the scheduler would otherwise place later: a field declared `unsigned` and read
  plainly, or an accessor returning `unsigned`, loads in source order, where a `const` read does not. Rewriting the
  increment itself as `l->n++`, `+= 1` or `1 + l->n`, or changing `p[0]` to `*p`, does not separate the loads.

  The rule cuts both ways. A getter that takes `const List *` and a setter that takes `List *` read `_data` as two
  types, so a walk that reads through one and stores through the other loads `_data` twice. Where retail stores
  through the address the read already loaded, both take the same pointer type. Pointer-typed loads are the
  exception: `T *` and `T *const` merge, and so do two different pointer types.

  In a loop, three things decide whether the condition and the body share a field load:

  * A `for` condition and the first statement of its body share one load when they read the field alike, on the
    first pass too. A hand-written guard before a `do`/`while` is not needed to keep them apart.
  * A `const` pointer accessor inside the loop has the field's address moved out of it (`addiu s0,s4,52` before the
    loop, `lw v0,0(s0)` inside). When retail reloads with no such register, that accessor is not the separate read.
  * A read through a reference to the field (a `const int &` parameter, or a member of the field's own class) stays
    separate from a plain member read and moves nothing out of the loop.

  A cast that only retypes the read, such as `*(const int *)&x` or `((const T *)p)->f`, forces the same bytes but is
  unlikely to be source.
* **A list loop that loads its count on every pass and steps a byte offset beside the index (`b52`).** A loop with
  no call or store in it that reads the list once, `lw v0,8(list)` again at the bottom of every pass, `lw data,16(list)`
  once before the loop and `addu v0,data,offset` at the top is an indexed `for` loop written with the list's inline
  `const` accessors, on a list that an inline returned: the `operator->` of a smart-pointer field, or a `list()`
  accessor.

  ```cpp
  struct RowList : igObjectList {
      int getCount() const { return _count; }
      Row *get(int index) const { return ((Row **)_data)[index]; }
  };
  typedef igSmartPointer<RowList> RowListRef;

  for (int i = 0; i < ((RowListRef &)owner->_rows)->getCount(); i++) {
      Row *row = ((RowListRef &)owner->_rows)->get(i);
  ```

  Each accessor call keeps the pointer it was called on in a temporary assigned at the call, so inside the loop. That
  stops strength reduction from turning `_data + i * 4` into a walking pointer, which leaves the offset, and the
  `const int` count in the loop test is not merged with the copy of the test in front of the loop, which leaves the
  load. The code generator hoists a load only out of the first block of a loop, so it takes the `_data` read at the
  top, and takes the count too when the whole loop is one block. The index, the row, the offset and the list take
  registers in that order whatever the declarations say. An accessor that is not `const` reuses the count; a field
  read directly, or a list held in a local pointer, also walks a pointer. A list re-read at the bottom of the loop
  (`list = owner->_rows;`), a byte offset written out and a declaration order found by search force the same bytes
  and are not the source. An object reference field is read as its smart pointer by a cast of the field itself; a
  helper that returns that reference compiles alike, but is one inline more than the class had.
* **A list search stores its key (`b52`).** `sw a1,60(sp)` with the key loaded back before a search loop is
  `igTDataList<T>::find` in `include/dw4/core/igTDataList.h`, which takes the key by value. The address of that parameter is
  what keeps the key in memory: a reference, or a read of the value itself, folds it into a register. Why the source
  took that address is not known. The executable holds the template's name, as `Gap::Core::igTDataList<...>`.
  Where the key's store comes before the read of the list, assign the list in the call: `(list = owner->_list)->find(key)`.
  `T` has to be a pointer: with `int` the store goes away. An append that stores its value to the stack before reading
  the count, and loads it back for the store, takes it the same way: `void append(T v) { /* grow */ const T *p = &v; _data[n] = *p; }`.
* **A local that lives in memory because it is an object (`b52`).** A reference held in a stack slot, reloaded before
  a store and released at the end of the function, is a smart-pointer object with a real inline destructor. Passing it
  by `const &` to an inline helper takes its address, which is what keeps it in memory:

  ```cpp
  #include "dw4/core/igSmartPointer.h"

  igSmartPointer<igProbe> held(create());
  setField(owner, held);   // static inline, takes const igSmartPointer<igProbe> &
  ```

  The name is the game's own: the executable holds the string `::~igSmartPointer<`. One definition serves every
  holder. Whether an inlined release reloads depends on the holder: an unnamed temporary does, a named holder built
  directly does not ([emitted functions](emitted-functions.md#one-reference-holder)).

  It is the non-empty destructor that keeps the local in memory: without one the compiler holds it in a register, and
  no `const &` is needed for the reload. Related shapes:

  * A hidden result pointer with `move v0,zero` is a class returned by value, and copy-constructing `*out` is the retain.
  * A release with no store before it is a retaining constructor followed by dropping the factory's reference.
  * Frame slots go holders first, then expression temporaries, then the locals of inlined helpers. A returned object
    used only inside an expression has to be a temporary, not a named local.
  * Reading `ref.p` inside a helper that takes `const Ref &` settles register ties; going through `get()` there can
    change them.

  * A `sb zero,N(sp)` just before a factory call, on a byte nothing reads, is an empty class passed by value, with one
    temporary for each call: `Ref a(create(0), Tag());`.

  The destructor's out-of-line copy often exists in retail: when the verifier reports one, name it as a `duplicates`
  row in `unit-objects.json`, with `__dl__FPv` in `externals`. Hundreds of retail copies are word-identical, so the
  address shows that the bytes exist, not which class a copy belongs to. A helper that only takes an address, a store through
  `*(void **)&slot`, or a union read at another type forces the same bytes but has no reason to exist, so none of
  them makes a match.
* **A value spilled and reloaded before every use.** A local declared `volatile` reproduces this, as
  `RT * volatile sp6C`, where a plain local adds a saved register. Read it once into
  a plain local for the final release so the object stays in `a0`. It is not a finished spelling: the
  function stays `unapproved` until the owner approves that use
  ([source approvals](source-approvals.md)), so look for what really keeps the value on the stack first.
* **The object graph's reference release** compiles only from
  `if (&obj->field) { release(obj->field); }` on a real struct with the field at its recovered
  offset. Retail emits a redundant `addiu vX,base,OFF; beqz vX` on the field's address before
  the value test. A value test, a `(char *)obj + N` expression and arithmetic on a `void **` do
  not reproduce it. The struct can be a shape: `void *fNNN` at the exact offset is enough, plus
  any byte field the code really reads. Its companions:
  * The 64-bit refcount mask `dsll32 vX,vX,9; dsrl32 vX,vX,9` is
    `((unsigned long long)((long long)v << 0x29) >> 0x29)`.
  * A refcount release reads +4; a handle release reads -4 with the pointer at -8.
  * Two vtable stamps are the base constructor then the derived one.
  * A destructor tail is `if (arg1 > 0) <thunk>(arg0); return arg0;` with `arg1` a 16-bit
    signed value.
* **A call wrapper whose retail body ends in a memory barrier** is the call followed by an
  inline `sync` statement: the barrier sits after the call's delay slot and before the frame
  restore. A variant adds a trailing `ei` and a zero return. Inline `sync` and `ei`
  compile to the exact retail words.
* **A function address stored repeatedly** goes through a function-pointer member, such as
  `void (*getEnum)(void)`, assigned the plain function. An `int` member with an `(int)fn` cast lets
  b52 keep the address in a saved register. Data names aliasing the function are rejected as
  `name-defect`, and this form needs none.
* **A loop invariant retail leaves inside the body** means b52 has hoisted the written form. Use
  labels: `i = 0; goto test; top: ...; i++; test: if (cond) goto top;`.
* **A guarded table store** reads the count twice:
  `if (t->count != 0 && i >= 0 && i < t->count) t->data[i] = v;` in a `static inline`. A local
  count changes the registers. A `const int &v` parameter keeps the value's load after the test.
* **Swapped operands of a commutative operation:** load into the variable, then use a compound
  operator: `v = p[0]; v |= p[1] << 8;`.
* **`movz` from a ternary** comes from any ternary whose arms are parameters or constants, `c ? a : b`,
  `c ? 5 : 7`, enum constants `b ? kOff : kOn`, on all three MWCC builds. Plain `int` `0`/`1` arms fold to `sltu`
  and `xori` under b38 and b52 and stay `movz` under 3.0 (011126).
* **A field added into or subtracted from memory** takes retail's register order through an
  unsigned temporary or a cast on the compound assignment: `{ unsigned q = r->f; r->f = q - n; }`,
  `*p += (int)x;`. The plain form swaps `v1` and `a0`.
* **A multiply-high, a shift and an added sign bit** (`mult`, `mfhi`, `sra`, then `+ ((unsigned)x >> 31)`) is a signed division by a
  constant, `x / N`. Without the sign term it would be wrong for a negative `x`, so the source has the plain division.
* **Arguments five to eight arrive in `t0`-`t3`**, floats in `f12`-`f19`. Most differences of one or two instructions in a call are an
  argument the source leaves out, and everything after it moves one register down. A leading parameter the body never reads still counts:
  `void f(int unused, int a, int b) { T(a, b); }` is what `move a0,a1; j T; move a1,a2` comes from.
* **A `switch` over a range that starts above zero** subtracts the first case with `addi`; retail's `addiu` there is
  `switch ((unsigned)(x - 32))`.
* **A varargs function that prints through a local buffer** takes its frame from that buffer: `__builtin_next_arg(d)` with
  `char d[48]` gives a 128-byte frame and does not store the first argument, and passing the argument itself does.
* **MWCC has no 128-bit scalar.** `lq`/`sq` come from copying a 16-byte struct, and `ldl`/`ldr` with `sdl`/`sdr` from copying a struct
  aligned below 8 bytes.
* **A one-byte guard flag** is a scalar `extern char X;`. As `char X[4]` it loses gp addressing
  under `-sdatathreshold 2`.
* **The old compiler's workarounds go under b52:** `volatile`, inline `nop`s and function-address
  aliases usually give way to `&&` chains assigned to an int, `?:` for a minimum, `bool` with `^`,
  and an assignment inside the condition.
* **Frame slots under b52 `-O4,p`:** named locals take the top slots in declaration order, then
  expression temporaries in the order they are created, then the locals of inlined functions. A
  class local assigned from a returned temporary (`r = f()`) takes the temporary's place.
* **Exception tables follow holders.** Retail's several ranges come from holder classes with real
  releasing destructors, scoped per block and closed where the release happened. An empty
  destructor with hand releases gives one range. Each retail destructor address is one holder
  class; holders that share an address are one class with several constructors.
* **A loaded value kept as the second operand of a multiply** is a `const` local or the `const`
  parameter of an inlined helper (`static inline long long FramesToTime(const float frames)`): b52
  binds it before the expression, where a plain local or parameter is folded back into it. The
  older spelling, a local copied to itself (`x = p->v; x = x;`), gives the same code.
* **A macro that declares a class** leaves the trailing `;` to its call, `REF(Name);`. A call
  without one runs into the next declaration, and the source scanner then reads the macro as a
  function definition and drops the classes.
* **A 24-bit mask under b52** is `unsigned int` with `& 0xFFFFFF`; `dsll32` and `dsrl32` are how
  it masks a 32-bit value. A `ULL` constant adds extensions.
* **Smaller shapes that change registers or delay slots.**
  * A real `switch` instead of an `if` chain changes where the delay-slot `nop`s fall. Under `,p` the scheduler stops hoisting
    successor instructions into delay slots for the whole function once the late jump optimiser deletes a jump to the next block:
    `default: return;` first in an outer `switch` triggers it, `default: break;` does not, and a family of handlers with `nop` in every
    delay slot is its symptom. `case 1: default:` as one arm is a different dispatch from two arms.
  * A separate local per loop and per list element, or per-branch block locals, changes which values share a saved register.
  * The declaration order and the `&x->a; &x->b;` order of locals that hold addresses decide their registers.
  * When both arms of an `if`/`else` assign the same local, the front end makes it a temporary numbered after every declared variable,
    which can flip `v0` and `v1`; a statement between the join and the test that reads it keeps the declared variable.
  * `while (a > i)` gives the fused `slt at` form. Where retail keeps the `slt` in a register, the loop's flag is a local of its own:
    `r = a > i; } while (r);`.
  * Two inductions of an indexed loop (`list[i]`, `flags[page * 6 + i]`) take saved registers in the order of their first use in the body.
    Written out as byte offsets they are source variables and are numbered earlier.
  * An `extern "C" { }` block is transparent to `tools/units.py`, so the functions inside it are ordinary definitions.

decomp-permuter's assembler rejects EE MMI opcodes (`opcode not supported on this processor:
mips3`), so a function containing `lq`/`sq` cannot become a permuter project.

## The relink: byte-identical (`make link`)

```sh
make link     # layout -> one object per unit -> ld -> compare against game.elf
```

```
linked .text: vma=0x100000 size=4541184   retail: 4541184
linkcheck: BYTE-IDENTICAL — the relinked section matches retail exactly
```

Every byte of the merged `main` section (`0x100000..0x554b00`) reconstructs from one
object per layout unit (the count grows with the layout; `make link` prints it, and the
from-source accounting is in `PROGRESS.md`): the compiled functions, the data the source defines, the
remaining data as retail bytes, and the **`jtbl` units** (a `switch`'s jump table, which the
compiler emits into `.rodata`). Those are the one
thing that is not `obj(.text)`: `tools/layout.py` carves each function's table span out
of the enclosing data unit, and `tools/linkgen.py` places `obj(.rodata)` of the owning
function's object there, checking the size against the layout. Duplicate-named
table sections use the individual names described above. Without that the table
would be orphaned and the retail bytes emitted twice. This proves that the compiler reproduces the
code of every function, that the tiling is exact, and that **every cross-reference resolves**:
calls, absolute data globals, gp-relative small data, and a switch's own case labels.

Pipeline: `tools/layout.py` (disjoint tiling) → `tools/linkgen.py` (units → objects +
linker script) → `mipsel-linux-gnu-ld -G0 --no-warn-mismatch` → `tools/linkcheck.py`.

## The build runs on every core (`--jobs`)

Most of a cold `make check` or `make link` is Python (reading objects, applying relocations, comparing), not the compiler, so
threads would take turns on the interpreter. `check.py` and `linkgen.py` run their sweeps in forked worker processes
(`tools/forkpool.py`): only an item's index goes to a worker and only its result comes back, in input order, so the report is
the serial one. What a worker adds to the caller's state (the cache's entries, `linkgen`'s compiled units, `verify`'s per-unit
results) travels back with each result, and the members of one file go to one worker, so a file is read and planned once.
`--jobs` defaults to the core count; `--jobs 1` runs in one process. What keeps it safe and fast:

* **Scratch paths carry the process and thread.** Scratch files live in the process's private folder (`cc.scratch_dir()`, removed
  at exit) under names from `verify.TMP_TAG()`.
* **Objects first, then the script.** A jump-table unit reads its owner's `.rodata` size, so `linkgen` builds every object
  before it walks the layout and writes `link.ld`. The first failure in layout order is the one reported.
* **The compiler never writes into a large folder.** MWCC writes its output through a new temporary name in the destination
  folder, and creating a name among the ~34,000 objects of `build/link/` costs about 160 ms against 5 ms in an empty folder. The
  tools compile into scratch and copy the finished object.

`ld` itself takes about 42 s of `make link` and does not run in parallel (MIPS has neither `gold` nor `lld`).

### Six things that have to be right, each of which fails silently or misleadingly

1. **Exact-size objects.** GNU `as` rounds *every* section up to 16 bytes: an 8-byte
   unit becomes 16 and shifts the whole layout. Retail units are therefore made with
   `objcopy -I binary` (exact size, alignment 1). MWCC's `.text` is already exact-size
   (8, 8, 12 for small functions); only its 16-byte alignment needs overriding, which
   the script's `SUBALIGN(1)` does.
2. **`--rename-section …,contents`.** Without the `contents` flag the renamed section
   keeps its size but is treated as having **no data**, so every unit links as zeros,
   which looks exactly like a placement bug.
3. **A disjoint tiling.** The Ghidra dump has **33 overlapping function pairs**;
   `tools/layout.py` truncates the earlier unit so each byte is emitted once. Nine function
   starts are 4-byte but not 8-byte aligned, so units use `.align 2` (a per-unit `.align 3`
   would insert padding).
4. **`_gp` and `-G0`.** `__start` is `move gp, a0`, so `gp` is not in the instruction
   stream; it comes from `.reginfo` (`0x0055c870`). Without defining it the C objects'
   `R_MIPS_GPREL16` relocs fail with *"small-data section too large"*.
5. **Never `. = <va>;` inside an output section.** `ld` treats it as an offset from the
   section start and silently prefixes **1 MB of zeros** (the section comes out exactly
   0x100000 bytes too big, which is a very confusing symptom).
6. **Compare at the file offset.** `objcopy -O binary` pads to the VMA, so the naive
   extraction is 1 MB too long with a leading hole. `tools/linkcheck.py` reads the
   section header instead.

Cosmetic residue: MWCC objects carry `e_flags 0x20924001` (noreorder, 5900, eabi64)
while `objcopy -I binary` units carry `0x0`, so `ld` warns *"linking 32-bit code with
64-bit code"*; `--no-warn-mismatch` is required and the warning does not affect the
code bytes.

## What the relink does not cover

`make link` proves the 4,541,184-byte main section. It does not rebuild the ELF container around it (headers, program headers and
`.reginfo`; entry `0x100008`, the one merged section at `0x100000`), which `tools/make_iso.py` takes from your executable.

A Makefile here never names a variable `AS`, `CC` or `LD`: make defines them itself, so `AS ?= mipsel-linux-gnu-as` silently keeps the
host's assembler, which then fails on MIPS input or truncates words. The variable is `CROSS_AS`.
