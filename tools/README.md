# `tools/`: the matching build and its helpers

Run everything from the repository root. The Makefile calls the build tools; the rest help to change matched source without losing the match. Analysis, capture and evidence scripts live in [`scripts/`](../scripts/README.md), and regression tests of these tools sit beside them as `test_*.py`.

## Build and verification

| Tool | Purpose |
| --- | --- |
| [`download_tools.py`](download_tools.py) | fetch wibo, the pinned MWCC and EE GCC builds into `local/` and verify their SHA-256; build a host `luac` from the verified Lua 4.0.1 tarball for `scripts/lua_roundtrip.py` |
| [`check.py`](check.py) | coverage and correctness for the matching-decompilation build; `--changed-since REV` checks only the units a change since REV reaches (the edit-verify loop of a slice, not a gate) |
| [`verify.py`](verify.py) | verify a candidate C function against the retail binary, WITH relocations |
| [`compare.py`](compare.py) | what `make verify SRC=<file>` runs: verify.py on one file, told for the person changing it: how many functions match, and the differing instructions beside retail's with their source lines |
| [`lint.py`](lint.py) | what `make lint` runs: clang over the source, for the mistakes that leave the bytes right and for what a native compiler would refuse; [`config/lint-reasons.tsv`](../config/lint-reasons.tsv) says why a finding stays |
| [`linkgen.py`](linkgen.py) | build the relink inputs from config/SLUS-20836/layout.txt |
| [`linkcheck.py`](linkcheck.py) | compare a relinked section against the retail binary |
| [`modbuild.py`](modbuild.py) | `make mod`: compile what changed, link the game without addresses and say what differs from the original ([changing the game](../docs/changing-the-game.md)); `--exceptions` measures `config/SLUS-20836/link-exceptions.tsv` again |
| [`gamelink.py`](gamelink.py) | that link: which copy of a function stays, what is left out, the order, the pool of float constants; GNU ld places the rest by `config/SLUS-20836/game.ld` |
| [`order.py`](order.py) | what a file has in another order than the original, each piece between its neighbours there ([why it matters](../docs/engine/emitted-functions.md#what-stands-elsewhere-in-the-original)) |
| [`originalplaces.py`](originalplaces.py) | where the original has each piece of a linked program, for the report and the order's exceptions |
| [`mod_iso.py`](mod_iso.py) | `make mod-iso`: a copy of your disc with the changed game, scripts, tables, pictures and music on it; what gets longer takes room from the disc's filler file |
| [`mod_scripts.py`](mod_scripts.py) | the scripts of `lua/` that differ from the disc's: compiled and put into their stage's file |
| [`mod_tables.py`](mod_tables.py) | `make mod-tables`: the game's tables and texts from your disc into `tables/`, and what was changed there back into the language packs |
| [`mod_pictures.py`](mod_pictures.py) | `make mod-pictures`: the game's pictures from your disc as PNG files into `pictures/`, and the ones painted over back into every file that has them |
| [`mod_sounds.py`](mod_sounds.py), [`adx.c`](adx.c) | `make mod-sounds`: the music and ambience from your disc as WAV files into `sounds/`, and the replaced ones back as ADX; `adx.c` is its decoder and encoder, built with the host's `cc` |
| [`mod_archive.py`](mod_archive.py) | writes archives and `.igb` files with changed contents |
| [`gate_stamp.py`](gate_stamp.py) | record the tree id each of `make check`, `make link`, `make readable-check` and `make hygiene` passed on; `.githooks/pre-push` refuses a commit whose tree lacks one (`status [REV]` lists a tree's stamps) |
| [`make_iso.py`](make_iso.py) | `make iso`: write the built executable into a copy of your disc image, in `build/` |
| [`layout.py`](layout.py) | turn the symbol map into a DISJOINT, ordered tiling of the section |
| [`whole_file_rows.py`](whole_file_rows.py) | measure a stock library's whole-file rows from retail: members (a file's static initialiser included, found in the static-initializer table), duplicates (reached by call, vtable or exception table; profile twins included), stripped functions, named data, the addresses of anonymous data (`anon`), externals and the owner's `symbol`; a data-only row for a file the linker kept the data of and no function; `--unit-va <va> --cxx` writes the row of a units.tsv unit with C++ members, leaving the references the compiler-name map binds to it |
| [`compiler_names.py`](compiler_names.py) | the compiler-name map `config/SLUS-20836/compiler-names.tsv` (C++ compiler name, retail address, retail name) from the `unit-objects.json` rows: `--write`, and `--check` in `make hygiene` |
| [`demangle.py`](demangle.py) | MWCC 3.0b52 compiler names: `demangle()` reads one (namespaces, class, member, parameter types, const, constructor/destructor/vtable/operator), `mangle()` writes one from a qualified C++ name and its parameter types |
| [`split.py`](split.py) | lay out the retail code and emit one assembly unit per function |
| [`buildcache.py`](buildcache.py) | a content-addressed result cache for tools/check.py and tools/linkgen.py |
| [`forkpool.py`](forkpool.py) | run a sweep of tools/check.py or tools/linkgen.py in forked worker processes, so its Python work uses every core |
| [`buildlock.py`](buildlock.py) | the build lock a sweep shares with the machine's other runs (`--lock FILE`, default `$DW4_BUILD_LOCK` outside make): `check.py` and `whole_file_rows.py` hold it shared around each unit's compile and release it between units, letting a waiting heavy run in first, so `make check` under `flock FILE` waits only for the units in flight |
| [`changedunits.py`](changedunits.py) | the files changed since a git revision (committed, staged or not, new) and the translation units whose source or transitive `#include`s they touch, for `check.py --changed-since` |
| [`units.py`](units.py) | resolve a symbol to its definition in a multi-function source file |
| [`srctext.py`](srctext.py) | read a source as the compiler sees it, with a unity-built unit's `#include "src/..."` fragments expanded |
| [`asmsources.py`](asmsources.py) | the owner-approved hand-written `.S` sources in `src/` (`config/assembly-sources.tsv`); refuses any other; `--check-vu` keeps VU assembly to the VU1 programs' folder; and an EE GCC unit's assembly functions, file-scope `__asm__` blocks of one function each (approved by `asm-function` rows) |
| [`jumptables.py`](jumptables.py) | find the switches' jump tables and record them in a config file |
| [`cc.py`](cc.py) | the one place a compile command is built: MWCC under wibo, the Sony EE GCC for a unit pinned to it, or `vuasm.py` for the VU1 programs; verify, check and linkgen all go through it |
| [`project.py`](project.py) | per-version build helpers behind the Makefile: the executable check and disc extraction, the image hash check, and `objdiff.json` with the rules for the objdiff objects |
| [`inline_asm.py`](inline_asm.py) | counts the `asm` statements inside C for the debt ratchet, leaving out those the owner approved, and `--test` shows which ones a function verifies without |
| [`target_asm.py`](target_asm.py) | objdiff target assembly: the retail words of a function with their relocations restored (`.reloc` + masked `.word`) |
| [`eegcc_compile.py`](eegcc_compile.py) | compile one C file with the Sony EE GCC 2.96 (`-S` then the sibling `ee-as`, with the symbol table repaired for GNU ld); used for the Sony-built library units |
| [`vuasm.py`](vuasm.py) | the assembler of the VU1 programs: builds `src/engine/gfx/vu1/programs.tsv` into the object that defines `p2VuMicrocode`, compares it with the executable and names the program and line of a difference |
| [`kpatch.py`](kpatch.py) | build libkernl's kernel patches from `src/sony/libkernl/kpatch/` (`config/SLUS-20836/kernel-patches.tsv`): owner profile, linked at the run address, written to `build/<GAMEID>/kpatch/<name>.inc` for the owner file's array; `cc.py` runs it for a source that includes one |
| [`exceptions.py`](exceptions.py) | find the retail C++ exception index records → `config/SLUS-20836/exceptions.txt` |
| [`sourceapprovals.py`](sourceapprovals.py) | the owner's approvals of inline `asm` and `volatile` (`config/source-approvals.tsv`); `--list` shows the uses without one |
| [`extract_iso.py`](extract_iso.py) | extract the files of your disc image for the analysis scripts |
| [`unitobjects.py`](unitobjects.py) | Explicit ownership of additional functions emitted by a compiler unit |
| [`regions.py`](regions.py) | read config/SLUS-20836/regions.tsv, the record of what each part of the image is |
| [`check_regions.py`](check_regions.py) | test that table against the retail image |
| [`unitprofiles.py`](unitprofiles.py) | resolve a function's translation-unit build profile (config/SLUS-20836/units.tsv) |
| [`progress.py`](progress.py) | the repo's progress numbers, computed from committed files only |
| [`datamap.py`](datamap.py) | how much of the binary's *data* the repo has identified; `--check-tails` finds data the source cuts short |
| [`readable.py`](readable.py) | The readability gate, `make readable-check`: no more matched functions may fail the readability test than recorded |

## Naming and tree maintenance

| Tool | Purpose |
| --- | --- |
| [`apply_names.py`](apply_names.py) | apply `config/SLUS-20836/names/` to the tree as one verified batch |
| [`apply_data_names.py`](apply_data_names.py) | apply `config/SLUS-20836/data-names.tsv` to the matched C sources |
| [`declarations.py`](declarations.py) | where the C symbols are declared, and whether each declaration states the real type ([rules](../docs/engine/debt-ratchet.md#declarations)) |

## Keeping a function matched while its source changes

For a function that differs after its source was changed, or that another compiler profile no longer reproduces.
The method is in [what the compilers react to](../docs/engine/understanding-shapes.md); the register-allocation
tools are in [`dispatcher/`](dispatcher/README.md).

| Tool | Purpose |
| --- | --- |
| [`notes_for.py`](notes_for.py) | print everything already written about one function or datum, by symbol or address: its check category, profile row, unit-objects role and other config rows, the comments and pragmas at its definition, and every document line naming it (an understanding-shapes line labelled with its lever); run before attacking a function |
| [`levers.py`](levers.py) | the "Causes found" of `docs/engine/understanding-shapes.md` as `data/levers.jsonl` (generated: `--write` after editing the document, `--check` in `make hygiene`); `--symptom "<diff in machine terms>"` ranks the entries sharing it, `--section`, `--id`, and `--format prompt` for a block to hand to an agent |
| [`pack.py`](pack.py) | a function's context pack: the unit as the compiler sees it with every other body elided (`{ /* body elided: N B, STATUS */ }`), plus the header declarations the kept code uses, written to `build/packs/<function>/`; optional `--notes-dir`; pack.md also carries the function's retail assembly (from `asm/`), the callees no visible declaration names, and with a repeatable `--ref-dir DIR` the paths and line numbers of files mentioning the function |
| [`frameslots.py`](frameslots.py) | compare one function's stack frame with retail's: frame size, saved registers, every slot's offset, width, address-taken flag and first use, paired through the aligned instructions; candidate slots named from b52's `-g` records |
| [`residual_census.py`](residual_census.py) | mask a candidate's residual hunks (or a retail window, or the call sequence) into a signature and list the matched functions whose retail code has it, with their `file:line` and, under `--lines`, the source lines behind the window |
| [`listing.py`](listing.py) | the instruction listings and MWCC `-g` (DWARF 1) records the two tools above share |

## Targets and platform images

| Tool | Purpose |
| --- | --- |
| [`retailasm.py`](retailasm.py) | print a retail function as symbolic assembly, with names for its calls and addresses (imported by `target_asm.py` and `jumptables.py`) |
| [`mips_literals.py`](mips_literals.py) | Resolve the addresses MIPS code forms, from the `lui` that starts them |
| [`sdk_bindings.py`](sdk_bindings.py) | Decode the SDK's library descriptors in game.elf's rodata |

## Tests

The `test_*.py` files beside the tools: `python3 -m unittest discover -s tools -p 'test_*.py'`.

## Subfolders

- `dispatcher/`: tools that trace and replay MWCC's register allocation ([README](dispatcher/README.md)).
- `mwcc_irdump/`: the b52 compiler's optimizer IR dump (`make_dump_compiler.py` writes a copy with the dump switched
  on, outside the repository; `dump.py` compiles a file with it; `ph.py` reads the log) and gdb scripts that read IR
  node flags and the comparisons common-subexpression elimination rejects
  ([method](../docs/engine/understanding-shapes.md#the-optimisers-report)).
