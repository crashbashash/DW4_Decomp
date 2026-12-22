# `tools/`: the matching build and its helpers

Run everything from the repository root. The Makefile calls the build tools; the rest help to change matched source without losing the match. Analysis, capture and evidence scripts live in [`scripts/`](../scripts/README.md), and regression tests of these tools sit beside them as `test_*.py`.

## Build and verification

| Tool | Purpose |
| --- | --- |
| [`download_tools.py`](download_tools.py) | fetch wibo, the pinned MWCC and EE GCC builds into `local/` and verify their SHA-256; build a host `luac` from the verified Lua 4.0.1 tarball for `scripts/lua_roundtrip.py` |
| [`check.py`](check.py) | coverage and correctness for the matching-decompilation build; `--changed-since REV` checks only the units a change since REV reaches (the edit-verify loop of a slice, not a gate) |
| [`verify.py`](verify.py) | verify a candidate C function against the retail binary, WITH relocations |
| [`linkgen.py`](linkgen.py) | build the relink inputs from config/SLUS-20836/layout.txt |
| [`linkcheck.py`](linkcheck.py) | compare a relinked section against the retail binary |
| [`gate_stamp.py`](gate_stamp.py) | record the tree id each of `make check`, `make link`, `make typed-check` and `make hygiene` passed on; `.githooks/pre-push` refuses a commit whose tree lacks one (`status [REV]` lists a tree's stamps) |
| [`make_iso.py`](make_iso.py) | `make iso`: write the built executable into a copy of your disc image, in `build/` |
| [`layout.py`](layout.py) | turn the symbol map into a DISJOINT, ordered tiling of the section |
| [`whole_file_rows.py`](whole_file_rows.py) | measure a stock library's whole-file rows from retail: members (a file's static initialiser included, found in the static-initializer table), duplicates (reached by call, vtable or exception table; profile twins included), stripped functions, named data, the addresses of anonymous data (`anon`), externals and the owner's `symbol`; a data-only row for a file the linker kept the data of and no function; `--unit-va <va> --cxx` writes the row of a units.tsv unit with C++ members, leaving the references the compiler-name map binds to it |
| [`compiler_names.py`](compiler_names.py) | the compiler-name map `config/SLUS-20836/compiler-names.tsv` (C++ compiler name, retail address, retail name) from the `unit-objects.json` rows: `--write`, and `--check` in `make hygiene` |
| [`demangle.py`](demangle.py) | MWCC 3.0b52 compiler names: `demangle()` reads one (namespaces, class, member, parameter types, const, constructor/destructor/vtable/operator), `mangle()` writes one from a qualified C++ name and its parameter types |
| [`split.py`](split.py) | lay out the retail code and emit one assembly unit per function |
| [`gen_odl_source.py`](gen_odl_source.py) | write a library's reflection boilerplate as igen wrote it (member functions), and compare it with retail |
| [`buildcache.py`](buildcache.py) | a content-addressed result cache for tools/check.py and tools/linkgen.py |
| [`forkpool.py`](forkpool.py) | run a sweep of tools/check.py or tools/linkgen.py in forked worker processes, so its Python work uses every core |
| [`buildlock.py`](buildlock.py) | the build lock a sweep shares with the machine's other runs (`--lock FILE`, default `$DW4_BUILD_LOCK` outside make): `check.py`, `whole_file_rows.py` and `memberize.py --rekey` hold it shared around each unit's compile and release it between units, letting a waiting heavy run in first, so `make check` under `flock FILE` waits only for the units in flight |
| [`changedunits.py`](changedunits.py) | the files changed since a git revision (committed, staged or not, new) and the translation units whose source or transitive `#include`s they touch, for `check.py --changed-since` |
| [`units.py`](units.py) | resolve a symbol to its definition in a multi-function source file |
| [`srctext.py`](srctext.py) | read a source as the compiler sees it, with a unity-built unit's `#include "src/..."` fragments expanded |
| [`asmsources.py`](asmsources.py) | the owner-approved hand-written `.S` sources in `src/` (`config/assembly-sources.tsv`); refuses any other; and an EE GCC unit's assembly functions, file-scope `__asm__` blocks of one function each (approved by `asm-function` rows) |
| [`srctree.py`](srctree.py) | resolve a filename to its path when `src/` is not flat |
| [`jumptables.py`](jumptables.py) | find the switches' jump tables and record them in a config file |
| [`syscalls.py`](syscalls.py) | recover the EE kernel syscall stubs → `config/SLUS-20836/syscalls.txt` |
| [`unitflags.py`](unitflags.py) | per-unit compiler-flag overrides (config/SLUS-20836/unit-flags.tsv) |
| [`unitcompilers.py`](unitcompilers.py) | Content-pinned compiler selection for proven matching units |
| [`cc.py`](cc.py) | the one place a compile command is built: MWCC under wibo, or the Sony EE GCC for a unit pinned to it; verify, check and linkgen all go through it |
| [`project.py`](project.py) | per-version build helpers behind the Makefile: the executable check and disc extraction, the image hash check, and `objdiff.json` with the rules for the objdiff objects |
| [`inline_asm.py`](inline_asm.py) | counts the `asm` statements inside C for the debt ratchet, leaving out those the owner approved, and `--test` shows which ones a function verifies without |
| [`target_asm.py`](target_asm.py) | objdiff target assembly: the retail words of a function with their relocations restored (`.reloc` + masked `.word`) |
| [`eegcc_compile.py`](eegcc_compile.py) | compile one C file with the Sony EE GCC 2.96 (`-S` then the sibling `ee-as`, with the symbol table repaired for GNU ld); used for the Sony-built library units |
| [`kpatch.py`](kpatch.py) | build libkernl's kernel patches from `src/sony/libkernl/kpatch/` (`config/SLUS-20836/kernel-patches.tsv`): owner profile, linked at the run address, written to `build/<GAMEID>/kpatch/<name>.inc` for the owner file's array; `cc.py` runs it for a source that includes one |
| [`exceptions.py`](exceptions.py) | find the retail C++ exception index records → `config/SLUS-20836/exceptions.txt` |
| [`sourceapprovals.py`](sourceapprovals.py) | the owner's approvals of inline `asm` and `volatile` (`config/source-approvals.tsv`); `--list` shows the uses without one |
| [`extract_iso.py`](extract_iso.py) | extract the files of your disc image for the analysis scripts |
| [`unitobjects.py`](unitobjects.py) | Explicit ownership of additional functions emitted by a compiler unit |
| [`regions.py`](regions.py) | read config/SLUS-20836/regions.tsv, the record of what each part of the image is |
| [`check_regions.py`](check_regions.py) | test that table against the retail image |
| [`unitprofiles.py`](unitprofiles.py) | resolve a function's translation-unit build profile (config/SLUS-20836/units.tsv) and tell a provisional per-function override from it |
| [`roll_profile.py`](roll_profile.py) | move whole units onto a profile when every member still verifies there |
| [`gen_unit_profiles.py`](gen_unit_profiles.py) | draft units.tsv from the pins, the sweeps and the retail exception evidence; rewrites the per-function tables so only dissenting members keep a row |
| [`progress.py`](progress.py) | the repo's progress numbers, computed from committed files only |
| [`datamap.py`](datamap.py) | how much of the binary's *data* the repo has identified; `--check-tails` finds data the source cuts short |
| [`typed_coverage.py`](typed_coverage.py) | Measure typed coverage: how much of the decompiled C speaks in structs |
| [`typed_scope.py`](typed_scope.py) | Typed coverage of the game layer |

## Naming and tree maintenance

| Tool | Purpose |
| --- | --- |
| [`apply_names.py`](apply_names.py) | apply `config/SLUS-20836/names/` to the tree as one verified batch |
| [`apply_data_names.py`](apply_data_names.py) | apply `config/SLUS-20836/data-names.tsv` to the matched C sources |
| [`place_named.py`](place_named.py) | move named units out of `src/` root into their module folder |
| [`merge_units.py`](merge_units.py) | fold per-function unit files into one translation unit |
| [`memberize.py`](memberize.py) | rewrite free `<Class>_<Method>` functions and class data as members of their class ([member conversion](../docs/build-system.md#member-conversion)) |
| [`classconv.py`](classconv.py) | convert one batch of flat classes to `Gap::<Library>::` classes from a spec file |
| [`cxxscope.py`](cxxscope.py) | the one spelling of a converted class's out-of-line definitions, for the two tools above |
| [`releaseconv.py`](releaseconv.py) | write open-coded reference counting as the kit's `igObject::ref()`/`release()` |
| [`declarations.py`](declarations.py) | where the C symbols are declared, and whether each declaration states the real type ([rules](../docs/engine/debt-ratchet.md#declarations)) |

## Keeping a function matched while its source changes

For a function that differs after its source was changed, or that another compiler profile no longer reproduces.
The method is in [understanding a resisting shape](../docs/engine/understanding-shapes.md); the register-allocation
tools are in [`dispatcher/`](dispatcher/README.md).

| Tool | Purpose |
| --- | --- |
| [`notes_for.py`](notes_for.py) | print everything already written about one function or datum, by symbol or address: its check category, profile row, unit-objects role and other config rows, the comments and pragmas at its definition, and every document line naming it (an understanding-shapes line labelled with its lever); run before attacking a function |
| [`levers.py`](levers.py) | the "Causes found" of `docs/engine/understanding-shapes.md` as `data/levers.jsonl` (generated: `--write` after editing the document, `--check` in `make hygiene`); `--symptom "<diff in machine terms>"` ranks the entries sharing it, `--section`, `--id`, and `--format prompt` for a block to hand to an agent |
| [`pack.py`](pack.py) | a function's context pack: the unit as the compiler sees it with every other body elided (`{ /* body elided: N B, STATUS */ }`), plus the header declarations the kept code uses, written to `build/packs/<function>/`; optional `--notes-dir` and `--near-misses`; pack.md also carries the function's retail assembly (from `asm/`), the callees no visible declaration names, and with a repeatable `--ref-dir DIR` the paths and line numbers of files mentioning the function |
| [`region_board.py`](region_board.py) | per-0x100-byte scoreboard of one function of a candidate unit against retail; `--record <label>` keeps the best draft per region in `build/regions/<function>/board.json` (`--board-dir`), `--show <function>` prints it |
| [`frameslots.py`](frameslots.py) | compare one function's stack frame with retail's: frame size, saved registers, every slot's offset, width, address-taken flag and first use, paired through the aligned instructions; candidate slots named from b52's `-g` records |
| [`residual_census.py`](residual_census.py) | mask a candidate's residual hunks (or a retail window, or the call sequence) into a signature and list the matched functions whose retail code has it, with their `file:line` and, under `--lines`, the source lines behind the window |
| [`listing.py`](listing.py) | the instruction listings and MWCC `-g` (DWARF 1) records the two tools above share |
| [`cxx_sweep.py`](cxx_sweep.py) | search honest respellings of one C or C++ function (declaration order, scopes, statement order, loop tests, temporaries, loop forms, inline helpers), scored by the oracle standalone or inside a whole-file unit; refuses dead code, new `&x`, `volatile`, `asm` and byte-forcing casts |
| [`permuter_one.py`](permuter_one.py) | turn one function into a decomp-permuter project and run it |
| [`perm_refine.py`](perm_refine.py) | search a permuter project in rounds that build on each other, merge the small changes of near-best outputs, and refuse candidates that lose the target's calls or stores |

## Drafting functions that have no source

Every function of this version has its source, so nothing in the build calls these. They draft and repair C for a
function that has none, as in another version of the game ([drafting with m2c](../docs/engine/m2c-bulk.md)).

| Tool | Purpose |
| --- | --- |
| [`m2c_batch.py`](m2c_batch.py) | bulk m2c → verify → bank, over the not-yet-matched functions |
| [`m2c_one.py`](m2c_one.py) | feed one retail function through m2c (mipsee-mwcc-c) |
| [`m2c_loop.py`](m2c_loop.py) | the per-function iteration harness for the m2c phase (M7) |
| [`m2c_run.py`](m2c_run.py) | Run the vendored `m2c` with the pipeline's compatibility guard applied |
| [`m2c_context.py`](m2c_context.py) | build an m2c `--context` file from the recovered metadata |
| [`m2c_compat.py`](m2c_compat.py) | Guard the vendored `m2c` against recovery errors this pipeline can trigger |
| [`m2c_errors.py`](m2c_errors.py) | bucket the worklist's compile failures by MWCC's own error message |
| [`m2c_typed_fields.py`](m2c_typed_fields.py) | m2c_typed_fields.py DRAFT.c [--only VAR,...] - retype raw offset accesses of an m2c draft as struct fields |
| [`automatch.py`](automatch.py) | bulk-decompile the idiomatic shapes, and let verification decide |
| [`autofix.py`](autofix.py) | iteratively repair m2c drafts MWCC rejects, using the compiler's |
| [`args_search.py`](args_search.py) | restore the call arguments m2c drops |
| [`perm_fixed.py`](perm_fixed.py) | permute the drafts that only became compilable after the compile-repair pass (`autofix.py`) |
| [`restore_dropped_args.py`](restore_dropped_args.py) | recover m2c's dropped or skipped call parameters |
| [`retype_struct_member.py`](retype_struct_member.py) | apply mechanical source shapes to drafts that nearly match |
| [`scan_near.py`](scan_near.py) | compile every unmatched build/m2c draft, record its instruction diff |
| [`queue_diag.py`](queue_diag.py) | cluster the drafts by *why* each one misses |
| [`asm_body_gen.py`](asm_body_gen.py) | emit a function as an MWCC `asm` body from the retail bytes, for local study (asm bodies are not committed) |
| [`guard_b_gen.py`](guard_b_gen.py) | emit the 76-byte 'guard variant B' accessor as C++ |
| [`register_gen.py`](register_gen.py) | emit the `<Class>_Register` registrars from the retail assembly |
| [`initfields_gen.py`](initfields_gen.py) | retarget a verified `<Class>_InitFields` translation unit to another class (declaration order follows the unit's compiler) |
| [`getvtable_members_gen.py`](getvtable_members_gen.py) | two-member (object-ref / string-chunk) stack-object *_GetVTable accessors as C++ (verify with the alternate compiler, -O3,p mostly) |
| [`getvtable_ptr_gen.py`](getvtable_ptr_gen.py) | getvtable_ptr_gen.py [--out DIR] [--search] NAME... - stack-object `*_GetVTable` accessors with pointer locals |
| [`getvtable_stack_gen.py`](getvtable_stack_gen.py) | emit the stack-object `*_GetVTable` accessors as C |
| [`getvtable_union_conv.py`](getvtable_union_conv.py) | getvtable_union_conv.py DRAFT NAME SIZE |
| [`flag_sweep.py`](flag_sweep.py) | compile the drafts of `build/m2c` under other MWCC optimisation flags |

## Targets and platform images

| Tool | Purpose |
| --- | --- |
| [`platform_map.py`](platform_map.py) | Map the platform boundary of the image: which functions touch EE hardware |
| [`mips_literals.py`](mips_literals.py) | Resolve the addresses MIPS code forms, from the `lui` that starts them |
| [`sdk_bindings.py`](sdk_bindings.py) | Decode the SDK's library descriptors in game.elf's rodata |

## Tests

The `test_*.py` files beside the tools: `python3 -m unittest discover -s tools -p 'test_*.py'`.

## Subfolders

- `permuter/`: the decomp-permuter harness and two example projects ([README](permuter/README.md)).
- `dispatcher/`: tools that trace and replay MWCC's register allocation ([README](dispatcher/README.md)).
- `mwcc_irdump/`: the b52 compiler's optimizer IR dump (`make_dump_compiler.py` writes a copy with the dump switched
  on, outside the repository; `dump.py` compiles a file with it; `ph.py` reads the log) and gdb scripts that read IR
  node flags and the comparisons common-subexpression elimination rejects
  ([method](../docs/engine/understanding-shapes.md#mwccs-optimizer-ir-dump)).
