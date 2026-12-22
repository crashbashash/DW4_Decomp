# The debt ratchet: debt counters may only go down

`make check` proves bytes; it does not stop the tree from accumulating *debt*: units whose
code bytes match while something else is unproven, decompiler
idioms left in the source, local struct views that disagree with each other, and the
`FUN_`/`DAT_` names that still stand where a real name belongs. The ratchet turns each of
these into a number that is **read from committed files alone** (no game, no compiler), and
refuses to let any of them rise above the recorded floor.

```sh
python3 tools/progress.py --debt-check                  # exit 1 naming each counter that rose (old → new)
python3 tools/progress.py --debt-baseline               # re-record config/debt-baseline.json; refuses an increase
python3 tools/progress.py --debt-baseline --allow-increase "<reason>"   # record the increase, reason kept next to it
```

`--debt-check` prints at most a few lines and ends with `debt: OK` or `debt: N counter(s)
rose`; the oracle runner runs it next to the byte oracle. `docs/progress.json` has the baseline
and the current value of every counter under `debt`; [PROGRESS](../../PROGRESS.md#what-is-left) shows the ones that
are not 0 and that no ruling has settled. A `data/check-categories.tsv` from another tree state is one line
naming the table and how it differs, telling to run `tools/check.py` (`make check`) to refresh
it; the counters it gives are then not checked (the check fails), the others are.

## The counters

All of them come out of `tools/progress.py` (`DEBT_COUNTERS`, `debt_summary`). A counter
whose source is missing is reported as *unavailable* and fails the check; it is never read
as zero.

| counter | source | what it measures |
| --- | --- | --- |
| `code_only.functions` / `.bytes` | `data/check-categories.tsv` (written by a complete `make check`) | decompiled units whose code bytes match retail but whose exception metadata is not reproduced (compile mode or cleanup scope) |
| `code_only.missing.*` | the unit's diagnostic line | retail keeps an exception record the unit does not produce |
| `code_only.extra.*` | the unit's diagnostic line | the unit emits exception metadata retail lacks (compiled with exceptions off, or as C) |
| `code_only.differ.*` | the unit's diagnostic line | both sides have exception metadata and it differs |
| `code_only.other.*` | the unit's diagnostic line | the first diagnostic line does not name the exception reason (a deferred duplicate, or a table/index line comes first) |
| `name_defect.*` | `data/check-categories.tsv` | code bytes match; a symbol name is wrong for its address |
| `inventory_gap.*` | `data/check-categories.tsv` | code bytes match; a reference lands in a symbol-map gap or inside another function's extent |
| `mismatch.*`, `compile.*` | `data/check-categories.tsv` | units whose bytes differ, or that do not compile (both 0 on a tree that passed `make check`) |
| `asm_body.functions` / `.bytes` | content of `src/` (an `asm` definition under `#pragma optimization_level 0`) | functions kept as an `asm` body: retail instructions kept as source, not recovered C, and in no matched figure |
| `inline_asm.other` | `tools/inline_asm.py`, over `src/` and `include/dw4/` | `asm` statements inside C without an approval. `sync` and `ei` are not counted: C cannot spell them and the owner has approved them all. A statement passes the byte check whether or not C could produce the same bytes, so `tools/inline_asm.py --test <source>` has to show its function fails without it. A statement stops counting once every function it reaches has a current row in `config/source-approvals.tsv`, an oracle file only the owner approves; a statement reaching one function without a row still counts |
| `unmatched.functions` / `.bytes` | `config/SLUS-20836/symbols.txt` minus the definitions in `src/` | functions with no definition in `src/`: none |
| `struct.a`, `struct.b`, `struct.c` | `scripts/check_struct_conflicts.py` (imported, not re-implemented) | report groups: (a) the same view name with clashing layouts across units, (b) a receiver view disagreeing with the reflected class (a member function's receiver is its class; a view named for a reflected class that declares members in its header is that class, compared with it in (b) wherever it is and never in (a)), (c) an offset-named member (`fNN`) whose number is not its offset; a member whose name a source gives (`config/sourced-member-names.tsv`, e.g. the CRI SDK's `d0`/`d1`) is not offset-named |
| `m2c_idiom.units` | the matched units' source, comments and strings blanked, asm bodies and stock `src/third_party/` excluded | files still carrying decompiler spellings: `temp_*`, `var_*`, or an `argN` identifier |
| `fun_dat_refs` | the matched units' source, comments and strings blanked, asm bodies excluded | occurrences of `FUN_<va>` / `DAT_<va>` identifiers (prototypes and calls), minus every occurrence of the name of each `FUN_` function the file defines (its definition and, in a C++ unit, its `extern "C"` prototype) |
| `orphan.bytes` | `data/check-categories.tsv` | exception-metadata orphan bytes: the `extra` + `differ` code-only bytes |
| `link.retail_data.bytes` | `data/check-data.tsv`, `config/SLUS-20836/layout.txt` | data bytes no unit defines or emits and no placement rule explains; `make link` refuses to copy them from retail. `tools/linkgen.py` prints the same number as `data from retail` |
| `link.undefined_zeroed.bytes` | `data/check-data.tsv` | bytes of the `.bss` behind the linked section that neither a unit's zeroed data nor the alignment between two such data covers |
| `profile_split.units` / `.bytes` | `config/SLUS-20836/units.tsv` by `config/SLUS-20836/regions.tsv` | units whose compiler, optimisation level, `-sdatathreshold` or `-inline` setting differs from the most common profile of their library. A library was one build, so each such unit is one whose members still match only elsewhere. The static initialisers are exempt: they are collected from every library; so is a unit of owner-approved assembly sources, which is assembled, not compiled, and one that holds data only |
| `opt_pragma.statements` | `src/` | `#pragma` lines that change the code or data b52 emits: the optimiser (`optimization_level`, `optimize_for_size`, `peephole`, `global_optimizer`, every `opt_*` switch b52 accepts), inlining (`auto_inline`, `dont_inline`, `always_inline`, `inline_depth`, `inline_bottom_up`, `defer_codegen`, `inline_intrinsics`), the MIPS back end (`schedule`, `conditional_move`, `tailcall`, `far_call`, `interrupt`, …) and data placement and types (`pool_strings`, `dont_reuse_strings`, `explicit_zero_data`, `reverse_bitfields`, `unsigned_char`, `enumsalwaysint`, …); the list is `OPT_PRAGMAS` in `tools/progress.py`, the effects are in [MWCC pragmas](mwcc-pragmas.md). Not counted: `push`, `pop`, `cplusplus`, the runtime's `exception_*`, names b52 ignores (`scheduling`, `opt_peephole`), and `readonly_strings` between `push` and `pop`, which the rule allows ([what the compilers react to](understanding-shapes.md#masks-extensions-and-constants-b52)); outside a closed `push`/`pop` it counts. They change the compiler for one function, which is a flag change written in the source; owner rule 2026-11-08: a rise needs the owner, as for `inline_asm` |
| `decl.local_externs` | `src/`, `include/` (`tools/declarations.py`) | declarations, in a unit's own text, of a symbol another unit defines ([declarations](#declarations)) |
| `decl.varargs` | `src/`, `include/` | prototypes that leave out the parameters a symbol has: `(...)` or a C `()` |
| `decl.type_conflicts` | `src/`, `include/` | declarations whose type differs from the symbol's C definition |
| `decl.header_conflicts` | `src/`, `include/` | symbols declared in two or more headers that disagree on the type |
| `decl.named_placeholders` | `src/`, `include/`, `config/SLUS-20836/symbols.txt`, `data-names.tsv` | `FUN_<va>`/`DAT_<va>` identifiers for an address that already has a recovered name |
| `decl.member_conflicts` | `src/`, `include/` | members defined out of their class (`T Class::name(...) {`, `T Class::datum;`) that no declaration in a body of the class states the same way ([declarations](#declarations)) |
| `free_methods.functions` / `.bytes` | `config/SLUS-20836/symbols.txt`, `src/`, the class headers, `config/SLUS-20836/unit-objects.json` | functions of C++ units written as `<Class>_<Method>` free functions with C linkage, for a class reflection names, where the original most likely had member functions; a function whose whole-file row gives it a compiler name that demangles to a member (`tools/demangle.py`) is defined as that member and does not count |
| `vfunc_slots.functions` | `config/SLUS-20836/symbols.txt`, `src/` | virtual methods known only by their slot (`Gap__<Lib>__<Class>__vfunc_N`) |
| `virtual_views.types` / `.slots` | `src/`, `include/dw4/` | stand-in classes for virtual dispatch (`…DispatchView`, `DW4VC_*`) and their placeholder slots (`virtual void d21();`, `vX(...)`), where the original declared the real classes |
| `boilerplate.functions` | `src/`, `include/dw4/` | reflection plumbing written out as function definitions (`<Class>_GetMetaObject`, `_Register`, `_EnsureRegistered`, `_InitFields`, `_GetVTable`, `_GetMeta`, …), which the kit generates with its declare/define macros |
| `reflected.untyped_refs` | the class headers | object-reference fields typed `int` instead of a typed reference |
| `layout.tail_fragments` | `src/` | `.inc` fragments named `_tail` after how the work was split, not after the original's files ([fragments](emitted-functions.md#the-fragments-of-a-library)) |
| `matching_constructs` | `src/` | `matching construct` comments: shapes chosen from the compiler's output, not from evidence of the original |
| `views.local`, `members.offset_named`, `strings.externs` | `src/`, `include/dw4/` | local `…View` structs, `fNN` members, and strings declared as `text_…` externs instead of literals |

`m2c_idiom.units` and `fun_dat_refs` measure readability, which is a separate
job from matching ([matched and readable](../../CLAUDE.md#matched-and-readable)). They stay in the report
and may rise without a recorded reason, so a byte-matching change is never refused for them. So may the
free-method and source-accuracy counters, which measure how far the matched code is from the original's form
(member functions, class declarations, the kit's macros, typed references, per-class files): the current
conventions add to them until the owner rules on new ones. Stock `src/third_party/` and the generated class declarations
(except for `reflected.untyped_refs`) are not counted.

## The readability gate

`make readable-check` (`tools/readable.py`) refuses a tree in which more matched functions fail the readability test than
`config/readable-baseline.tsv` records. It stops source that still makes the right bytes but has gone back to reaching fields by number, or to
names and types that say nothing. The tests are `READABLE_CHECKS` in `tools/progress.py`; `--list` names the functions failing each:

| Test | A function passes when |
| --- | --- |
| `name` | it has a name, not `FUN_<address>` or the number of a virtual slot |
| `addresses` | no name in it holds an address |
| `types` | its types have real names, not `S`, `Obj` or `Info176` |
| `placed` | it stands in its class's or module's file |
| `references` | what it calls and reads is named |
| `idioms` | nothing is left of a decompiler: `temp_*`, `var_*`, `argN`, `sp5C` |
| `fields` | fields are reached by name, not by `f24`, a cast with an offset or `((int *)x)[6]` |
| `virtuals` | virtual functions are called by name |
| `declarations` | what it uses is declared once, in a header, with its real type |

```sh
make readable-check                                        # the gate; its line is the last one
python3 tools/readable.py --list                           # every function that fails, its file and its tests
make readable-baseline                                     # record the list; refuses a rise
python3 tools/readable.py --baseline --allow-increase "<reason>"   # record a rise, with the reason kept in the file
```

```
readable: new: <function> (<file>): <tests>
readable: N of M matched functions fail the readability test, baseline B  OK
```

The last line ends in `OK`, in `OK, record it with make readable-baseline` when the list has changed without growing, or in `REFUSED`. Every failing function
the baseline does not hold is named, also when the number has not risen: one function mended does not hide another one spoiled.

Two parts of the `fields` test go by declarations:

- **A number behind a cast**, `((int *)x)[6]`, fails unless `x` is itself declared as numbers (`unsigned int *p`, `float v[4]`, `&width` of an `int`, or a
  typedef of these). Then the cast reads the same words as another kind of number, as the code that writes packets does. `void *` states nothing and
  does not count.
- **A struct made of padding**: a struct defined in `src/` with padding for at least half its members, in every function that names it.

What the test cannot see: a member of the wrong class at the right offset, padding under an ordinary name, and a padded struct reached only through another
type. A function counts only when `data/check-categories.tsv` calls it matched.

## Declarations

The convention: a symbol is declared once, in a header (`include/dw4/<library>/<Module>.h`, in the folder of the library whose unit defines the subject, or the module's own
header), with the type its definition has, and the file that defines it includes that header. A
library header that copies other libraries' symbols (`src/engine/core/CoreLibrary.h` and the other
`*Library.h`) is not their home. `tools/declarations.py` reads every declaration in `src/` and
`include/` (comments, strings, preprocessor lines and `#if 0` arms blanked; class and function bodies
skipped, `extern` inside a function body read) against the definitions in `src/`;
`python3 tools/declarations.py --list local|varargs|conflicts|headers|members [PATH]` lists what it counts.
`--list unused` lists declarations of symbols nothing defines or uses, what a rename or a function that became a member leaves behind; no counter holds them.
Stock source under `src/third_party/` is its authors' text: its declarations are not counted, its
definitions are the reference for the code that calls into it.

- **`decl.local_externs`**: a declaration of a symbol *another unit defines*, in a unit's own text: its
  `.c`/`.cpp` file, the `.inc` fragments it includes, and any header no other unit includes (a library's
  unity header). A function prototype, file-scope `extern` data and `extern` inside a function body all
  count. A declaration of the unit's own symbol (a C++ unit's `extern "C"` line for its own function, a
  library header's own prototypes, a forward declaration) is linkage, not debt. Not counted either: an
  unnamed placeholder (`FUN_<va>`, `DAT_<va>`), and a symbol with no C definition that only one unit
  declares; until it is named or decompiled, the unit that uses it is its home. A symbol with no C
  definition that two or more units declare counts in each.
  A copy the owner approved (a `local-decl` row in `config/source-approvals.tsv`, anchored to its measured reason in
  [source approvals](source-approvals.md#kept-local-declarations)) is not counted while the tree holds exactly the row's count of
  copies of the symbol, and its `(...)`, `()` or differing type is no `decl.varargs` or `decl.type_conflicts` debt either; `--list local`
  still prints it, marked `[approved #anchor]`.
- **`decl.varargs`**: a prototype whose whole parameter list is `(...)`, unless a C definition of the
  symbol is itself variadic. A symbol with no C definition counts: `(...)` states no type, and no
  definition says the list is variable. A C `()` list (no parameters stated) counts when the C definition
  takes parameters. A list with named parameters before `...` is a real signature and is judged by
  `decl.type_conflicts`.
- **`decl.type_conflicts`**: a declaration whose type differs from the symbol's C definition: data type,
  array against scalar or array length, data declared for a function (`char X[]`) or the reverse, return
  type, parameter count and types. Both sides are normalised first: whitespace, parameter names,
  `struct`/`class`/`union`/`enum` keywords, integer spellings (`unsigned int` is `unsigned`), typedefs
  with one meaning across the tree, macros every definition of which only decorates (a calling convention,
  a memory model, an attribute or nothing: libpng's `PNGAPI`, zlib's `FAR`), array parameters as pointers,
  top-level `const` on parameters and return types. Functions are compared when both sides have C linkage
  (a C++ declaration with other parameters names another overload); data is always compared. A `(...)` or
  C `()` list compares the return type only. A symbol with no C definition, or whose C definitions disagree
  with each other, has nothing to compare against and is not counted here. A difference found that way is
  checked again as the compiler reads both sides, in each unit that defines the symbol (the declaration in
  those of them that include it, else in the units that do): the object-like macros defined before each
  line expanded (a parameter macro), and a typedef the tree gives two meanings read as that unit defines it. It counts only when
  the two still differ. A function-like macro, one that is `#undef`-ed, and one defined under a condition
  the tool cannot decide (anything but an include guard, `#if 0`/`#if 1` or `__cplusplus`) are not
  expanded. The C `()` check of `decl.varargs` reads the definition the same way.
- **`decl.header_conflicts`**: a symbol (data, or a function with C linkage) declared in two or more
  headers whose declarations disagree with each other. It needs no definition, so a symbol still in
  assembly counts.
- **`decl.named_placeholders`**: a `FUN_<va>` or `DAT_<va>` identifier in the code of `src/` or `include/`
  (comments and strings aside, macro bodies included) whose address the symbol map or `data-names.tsv`
  names. The build binds a call to it by address (the unit's `externals` in `unit-objects.json`), so it
  links and matches under either name, and `tools/apply_names.py` renames only the spelling of the old name,
  so such a copy outlives every rename of its symbol. Spell it by its name and include the name's home.
  `--list placeholders` prints each with the name it stands for.
- **`decl.member_conflicts`**: a member function or static data member defined out of its class (`int
  Widget::getCount() {`, `igMetaField *igRenderer::k_visualContext;`) that no declaration in the class states
  the same way: no member of that name, parameters and constness, another return or data type, or a second
  body of the class (another unit's view of it) declaring the name only otherwise. Each file is read as C++
  reads it (`#ifndef __cplusplus` arms blanked), class bodies with their object macros expanded
  (`IG_ABSTRACT_OBJECT_DEFINE(igRenderer)` declares `_Meta`, `arkRegister`, ...), nested classes and namespaces
  qualifying their names, and types normalised as for the C symbols, namespace qualifiers aside. A definition
  whose class has no body in the tree is not judged. The compiler refuses a definition its own unit declares
  otherwise, so what this finds is a class declared differently in two places; a member's home is its class
  body (its header).

The [readability gate](#the-readability-gate) applies the same rules per function (its `declarations` test): a function
fails when a symbol its body uses (a call or a read, not a member after `.`, `->` or `::`) is declared,
in the text the compiler sees for its unit (the unit's files and every header they include), by a
counted local extern (an approved copy is not one), a counted `(...)`/`()` prototype, or with a conflicting type.

## Re-recording the baseline

Debt goes down when a wave recovers functions as C, settles exception metadata, names
functions or merges struct views. After such a commit, run `--debt-baseline`: it prints
every counter as `old -> new` and writes `config/debt-baseline.json`; commit the file with
the change so the lowered floor is reviewed with the work that earned it.

A counter can legitimately rise: a newly matched unit may be `code-only` until its
exception metadata is reproduced, a rename
may expose a struct clash the report had not seen. The ratchet does not forbid that; it
forbids it *happening silently*. `--debt-baseline` refuses to record a higher value unless
`--allow-increase "<reason>"` is given, and then the reason is stored next to the value
(`{"value": N, "reason": "..."}`) and in `docs/progress.json`, so the increase
is a reviewed decision with its justification in the diff, not a drift.

Why read-only inputs: the gate has to run in a hook and in CI, neither of which has the
compiler or the game. Everything the counters need is committed (the categories table
from the last complete `make check`, the symbol map, the source tree, the reflection
headers), so a stale `data/check-categories.tsv` (its row count differs from the number of
decompiled units, or a decompiled unit has no row) leaves the category counters unknown rather
than wrong: `--debt-check` says to refresh the table instead of listing them, and fails.
