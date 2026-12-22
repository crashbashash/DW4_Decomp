# Digimon World 4: documentation

How *Digimon World 4* (USA, `SLUS-20836`) works under the hood: the engine, the data formats and the
game systems, as recovered from the binary and from the game's own Lua.

The repository is a matching decompilation: every function of the game has its source in `../src/`, and it
rebuilds the retail executable byte for byte. What still comes from the retail executable is part of the
[data](engine/data-regions.md). The [build system](build-system.md) covers the layout (`config/<GAMEID>/`,
`orig/<GAMEID>/`) and objdiff.

Everything here is a recovery. The retail game shipped without symbols, so each page says what is
known and how sure it is. Anything unproven is marked as an open question, and approaches that failed
are kept so nobody repeats them.

New to the project? [`engine/architecture.md`](engine/architecture.md) is the overall picture;
[`engine/binary.md`](engine/binary.md) and [`engine/toolchain.md`](engine/toolchain.md) cover the ELF
and how it was built. [`../PROGRESS.md`](../PROGRESS.md) is the state of the work, and
[`systems/open-questions.md`](systems/open-questions.md) is what nobody has worked out yet.

## The game at a glance

| | |
|---|---|
| Game | *Digimon World 4* (USA), `SLUS_208.36` / `BASLUS-20836`, v1.01 |
| Binary | ELF32, MIPS R5900 (Emotion Engine), little-endian, entry `0x00100008`, one 4.5 MB section at `0x00100000` |
| Toolchain | Metrowerks CodeWarrior for PS2 (MWCCPS2 3.0b52) under wibo for the game, its engine, Lua and the C++ runtime; MWCCPS2 3.0b38 for zlib and libpng; Sony EE GCC 2.96 for CRI's middleware, newlib and libgcc; Sony EE GCC 2.9 for the Sony SDK libraries ([build profiles](engine/build-profiles.md), [the `sd` prologue](engine/sd-prologue.md)) |
| Scripting | Lua 4.0.1, with 116 C++ functions exposed to scripts; see [`engine/script-engine-lua.md`](engine/script-engine-lua.md) |
| Data archives | `NDMW.AFS` (972 entries) and `AREA.AFS` (1,382 entries); see [`engine/afs-archives.md`](engine/afs-archives.md) |
| Save file | 80 KB, two mirrored 40 KB blocks, per-block SUM checksum, level formula `n³ + 137n² − 77n − 61`; see [`systems/save-format.md`](systems/save-format.md) |
| Enemy stats | 649 rows in `AREA.AFS` (665 byte-identical copies): an i32 HP max, twelve i16 stats, then three u8 (critical, magic-critical, rarity); see [`systems/enemy-data.md`](systems/enemy-data.md) |
| Classes recovered | 579 RTTI records, 478 vtables, 11,714 vfunc slots → `Class::vfunc_NN` names for the slot functions (47 shared bodies left unnamed). Named functions: see the "Recovered metadata" table in [`../PROGRESS.md`](../PROGRESS.md), which separates *any* recovered name (role names such as `*_Register` and `::vfunc_NN` included) from *semantic* names |
| Reflection metadata | 1,075 MetaObjects, 659 with fields → 3,680 fields with name, byte offset and type; see [`engine/reflection-metadata.md`](engine/reflection-metadata.md) |

## Contents

| Folder | |
|---|---|
| [`engine/`](engine) | How the binary and engine work: the ELF and toolchain, the architecture, RTTI/vtables, the Lua engine, live game-state globals, the property/method system, the archives, reflection and igBinary, and the matching-decompilation build |
| [`systems/`](systems) | Game data and mechanics: items, techniques, enemy data, spawns, drops, digivolution, flags, the critical path, the save format, and the debug stage-select |
| [Reference](reference/README.md) | Retail reference write-ups |

Each folder also has its own `README.md` listing what is in it.

## Finding things

| Looking for | Read |
|---|---|
| How much of the data is written, and how readable the source is | [`../PROGRESS.md`](../PROGRESS.md) |
| The lobby hub: its scripts, services and the native code they reach | [Hub](systems/hub-recovery.md), [generated inventory](systems/hub-inventory.md) |
| Original hub menu selection and pad handling | [SELECTCTRL manager](engine/selectctrl.md), [shared shop selector widgets](engine/shop-selectors.md) |
| Shared shop page controls and chip-list text | [ListCtrl/chip-list helper recovery](engine/list-controller-chip-view.md) |
| Original allocation and cleanup behind hub controllers | [Object creation/destruction](engine/object-creation.md), [window object cleanup](engine/window-object-lifetime.md) |
| What the progress numbers mean | [`engine/progress-metrics.md`](engine/progress-metrics.md) |
| Why a function stopped matching after a change | [`engine/understanding-shapes.md`](engine/understanding-shapes.md), [`engine/matching-decomp.md`](engine/matching-decomp.md) |
| Drafting functions that have no source, as in another version of the game | [`engine/m2c-bulk.md`](engine/m2c-bulk.md) |
| The debt ratchet: the counters that may only go down, and how to re-record them | [`engine/debt-ratchet.md`](engine/debt-ratchet.md) (`tools/progress.py --debt-check`, `config/debt-baseline.json`) |
| What all the non-code bytes are | [`engine/data-regions.md`](engine/data-regions.md) |
| Which code is the Sony SDK | [`engine/platform-boundary.md`](engine/platform-boundary.md) |
| How much of the C is typed rather than casts | [`engine/typed-coverage.md`](engine/typed-coverage.md) |
| Moving classes from flat structs to `Gap::` polymorphic classes: the root, boundary rules, order | [`engine/member-conversion.md`](engine/member-conversion.md) |
| What is still unknown, with status | [`systems/open-questions.md`](systems/open-questions.md) |
| Original loading-card selection and node timing | [Stage loading recovery](engine/stage-loading.md) |
| Hard/Soft lighting and shadows | [Retail recovery](engine/light-modes.md) |
| Workspace drop-table and enemy-stat analysis tools | [Analysis tools](../scripts/analysis/README.md) |
| Host dynamic-testing instructions and tools | [Testing](../testing/README.md) |
| The overall engine, and its two state systems | [`engine/architecture.md`](engine/architecture.md) |
| How the game boots to the title menu | [`engine/front-end-boot.md`](engine/front-end-boot.md), [`engine/engine-boot.md`](engine/engine-boot.md) |
| The title, menu and options controller | [`engine/title-menu-controller.md`](engine/title-menu-controller.md), [`engine/common-model-controller.md`](engine/common-model-controller.md) |
| The Game Start slot/character/name/difficulty/card controller family | [`engine/load-intf2.md`](engine/load-intf2.md) |
| When a model-controller ACTION completes: WAIT/WAITCHECK, the named timer, JOINTSET completion, the node clock and the EE float arithmetic under them | [`engine/system-clock.md`](engine/system-clock.md), [`engine/action2-timing.md`](engine/action2-timing.md), [`engine/action2-jointset.md`](engine/action2-jointset.md), [`engine/model-sequence-waits.md`](engine/model-sequence-waits.md) |
| How the binary was built, or how to import it into Ghidra | [`engine/binary.md`](engine/binary.md), [`engine/toolchain.md`](engine/toolchain.md) |
| A kernel syscall, its number, or a `libkernel` stub | [`engine/binary.md`](engine/binary.md) §Kernel syscall stubs, `../config/SLUS-20836/syscalls.txt` |
| Number literals in the decompiled Lua, and the flag evidence they affect | [Lua numeric audit](engine/lua-numeric-audit.md) |
| The Lua native API and its calling convention | [`engine/script-engine-lua.md`](engine/script-engine-lua.md) |
| Engine code the Lua API reaches | [Dependency inventory](engine/lua-dependencies.md), [material-contact recovery](engine/material-contact.md) |
| Messenger byte/int/float/long/vector/matrix/object/string channels | [Result-channel recovery](engine/messenger-results.md) |
| The matrix class: layout, order of products, aliasing, inverses | [The matrix class](engine/matrix-primitives.md) |
| List capacity/growth, mutation/search and string/object ownership | [List service recovery](engine/list-services.md) |
| Pooled token interning, ordered lookup and final release | [String pool/table recovery](engine/string-pool.md) |
| Packed string-chunk storage, growth and coalescing | [String chunk recovery](engine/string-chunks.md) |
| A function name, a class's vtable or its base class | [`engine/rtti-and-vtables.md`](engine/rtti-and-vtables.md) |
| How to name a function, or where the names live | [`engine/naming.md`](engine/naming.md) |
| Live game state: player position, globals, pointer chains | [`engine/game-state.md`](engine/game-state.md) |
| Reading or setting a player stat by name | [`engine/property-system.md`](engine/property-system.md) |
| Something inside `NDMW.AFS` / `AREA.AFS` | [`engine/afs-archives.md`](engine/afs-archives.md) |
| A stage's sound effects, or the `.sfp` / `ps2_` bank format | [`engine/sound-format.md`](engine/sound-format.md) |
| How a model's geometry is laid out (vertices, strips, why there are no indices) | [`engine/model-format.md`](engine/model-format.md) |
| How a model's vertex streams are addressed by `(componentType, componentIndex)` | [`engine/igvertexarray2helper.md`](engine/igvertexarray2helper.md) |
| How the skeleton animations are compressed and decoded | [`systems/enbaya.md`](systems/enbaya.md) |
| How a model is lit: the per-vertex colour the VU1 produces | [`engine/vertex-shading.md`](engine/vertex-shading.md) |
| How the destructible props are textured: the inline `igAttrSet` atlas and its orientation | [`engine/inline-textures.md`](engine/inline-textures.md) |
| An `.igb` file, or a reflection (`be*`) structure | [`engine/igbinary-format.md`](engine/igbinary-format.md), [`engine/reflection-metadata.md`](engine/reflection-metadata.md) |
| The decompiled game scripts | [`engine/lua-decompilation.md`](engine/lua-decompilation.md), [`engine/lua-tree-layout.md`](engine/lua-tree-layout.md) |
| The save file's byte layout, checksum or level formula | [`systems/save-format.md`](systems/save-format.md) |
| Items, their inventory word and database record lookup | [Items and database lookup](engine/item-database.md) |
| An item, weapon, core or mod ID | [`systems/items.md`](systems/items.md) |
| A technique, skill or X-Data slot | [`systems/techniques.md`](systems/techniques.md) |
| Combat calculation rules | [Damage and critical hits](systems/combat-damage.md), [generated combat inventory](systems/combat-inventory.md) |
| Technique-row lookup and nearby target collection | [Combat helpers](systems/combat-helpers.md) |
| Enemy models, the stat table, bosses | [`systems/enemy-data.md`](systems/enemy-data.md) |
| How enemies spawn (`GENERATER` / `GENE-xx`) | [`systems/enemy-spawn-system.md`](systems/enemy-spawn-system.md) |
| What enemies and boxes drop, and how the roll works | [`systems/drop-tables.md`](systems/drop-tables.md) |
| The RNG: its seed, every draw site, how to predict it | [`systems/rng.md`](systems/rng.md), [`systems/rng-sites.tsv`](systems/rng-sites.tsv) |
| How to reach any stage (the engine's own stage select) | [`systems/dev-stage-debug-menu.md`](systems/dev-stage-debug-menu.md) §6 |
| Which flags gate the ending, and the critical path | [`systems/critical-path.md`](systems/critical-path.md), [`systems/flags/`](systems/flags) |
| Digivolution unlocks and side-quest gating | [`systems/digivolution-and-sidequests.md`](systems/digivolution-and-sidequests.md) |
| A script to run | [Scripts](#scripts) |
| What you may reuse, and under what terms | [`../LICENSE`](../LICENSE), [`../NOTICE`](../NOTICE) |

- [Lua loading and ownership](engine/lua-loading-ownership.md): retail scene startup, duplicate names, global cleanup and coordinated SD/Lua/DM teardown.

## Scripts

Two trees, split by what they operate on. `scripts/` is analysis: reading the binary, its data, retail captures and
its intermediate files. The [analysis-script guide](../scripts/README.md) indexes
emulator probes, model/texture capture and stage/save evidence utilities. `tools/` is the matching build, proving that `src/` compiles back to
retail. Both take `--help`.

`scripts/`:

| Script | Purpose |
|---|---|
| `dump_function_extents.py` | Export reviewed contiguous function spans when a Ghidra body count would truncate the build; consumed by `tools/split.py` |
| `clock_dispatch_probe.py` | Check the logo scheduler chain in a savestate; [contracts](engine/system-clock.md) |
| `dump_functions.py`, `dump_strings.py`, `dump_xrefs.py`, `dump_symbols.py` | Ghidra dumps → `../data/` |
| `dump_vtables.py`, `apply_vtable_names.py` | Recover `__RTTI__`/`__vt__` records, and write `Class::vfunc_NN` names back into the analysed program |
| `decompile_funcs.py` | Ghidra's decompiler, by address |
| `find_table_refs.py` | Find the instructions that reference an address range (locating data tables) |
| `igb_parse.py`, `igb_dir.py`, `igb_inst.py` | igBinary (`be*`) headers; the type-directory / `{type_id, ordinal, size}` descriptor chain; and the **instance records** (`{classIndex, recordSize, nameLen}{name}{fields}`, size-verified), which read a stage's generator and drop rows offline |
| `lua_extract.py`, `lua_dump.py`, `lua_decompile.py`, `lua_names.py`, `build_lua_tree.py`, `lua_tree.py` | Lua 4.0.1 chunk extraction, bytecode parsing, decompilation, local naming from use, and the `lua/` tree |
| `lua_roundtrip.py` | Recompile every `../lua/` chunk with stock Lua 4.0.1 `luac` and compare it with the game's bytecode; fails below `../config/lua-roundtrip-baseline.json` (`make lua-roundtrip`) |
| `flag_xref.py`, `flag_meanings.py` | Every flag operation in the decompiled Lua → `systems/flags/` |
| `dw4_rng.py`, `p2s_ram.py` | MT19937 identification and draw sites; reading a savestate's RAM without the emulator |
| `same_file_calls.py` | Retail calls that keep a caller-saved register across the call: the callee was compiled earlier in the caller's file, so both belong in one [whole-file unit](engine/emitted-functions.md#whole-file-units) |
| `sync_data.sh` | Refresh the committed `../data/` snapshot |

The tools are listed in [`../tools/README.md`](../tools/README.md).

Ghidra work needs the analysed project (`../ghidra-projects/dw4/`) and **one Ghidra process at a
time**: a second one against the same project fails with a project lock error.

## Data and working directories

Committed files, and the gitignored working directories the analysis writes to. Anything marked
*(local)* exists only on the machine doing the work and never enters the repo.

| Path | What | Produced by |
|---|---|---|
| [`../lua/`](../lua) | Every game Lua chunk decompiled, filed by stage with descriptive names; a stage folder's `_e<N>` is the pack entry and a file's numeric prefix its chunk index (`scripts/lua_tree.py`). Index: [`engine/lua-tree-layout.md`](engine/lua-tree-layout.md) | `scripts/lua_decompile.py` (with `lua_names.py`), `build_lua_tree.py` |
| [`../data/`](../data) | A snapshot of the Ghidra dumps and derived tables (`functions.json`, `strings.json`, `vtables.json`, `script_api.json`, item and enemy tables) | `scripts/dump_*.py`, refreshed by `scripts/sync_data.sh` |
| `../config/<GAMEID>/*.txt` | The build's generated tables: `symbols.txt` (the split), `layout.txt`, `jumptables.txt` (the `switch` tables), `syscalls.txt` (the 80 kernel syscall stubs and their numbers) | `tools/{split,layout,jumptables,syscalls}.py` |
| `../local/` *(local)* | Your copies of what cannot be committed: `wibo`, `mwcps2/`, `m2c/`, `decomp-permuter/`, `permuter-venv/`, `lua-4.0.1/` (the host `luac`). The `DW4_*` variables default here | you |
| `../ghidra-projects/dw4/` *(local)* | The analysed Ghidra project and the live dump outputs | the `dump_*` scripts |
| `../orig/<GAMEID>/` *(local)* | Your own copy of the game: the disc image and the extracted executable | `make` |
| `../../local/extracted/` *(local)* | Extracted archives | the analysis scripts |

## Conventions

- **Knowledge lives in the topic's document.** Write what is known as plain fact. Mark anything unproven
  under an "Open questions" section, and keep approaches that failed under "What didn't work", so nobody
  repeats them. A live-memory claim counts when a running game or an off-line savestate read confirms it.
- **A document states the current state.** No dated sections, update notes or accounts of how a result was
  reached (Git keeps the history); when something changes, rewrite the passage that describes it. Keep each
  document with its topic and index it from the owning folder's README.
- **No match tallies in prose.** Every function matches, so no document says of one that it does, nor counts
  matched functions or bytes: `../data/check-categories.tsv` and `../PROGRESS.md` own that. Describe
  behaviour, layout and why a shape compiles as it does. Output generated from those tables is fine.
- **Method documents name no function.** A document on how to match or check code, rather than what a part
  of the game does, gives the source shape and its instructions, with `FUN_XXXXXXXX` and `0xVA` as
  placeholders, since an example goes stale when its function is renamed. A document naming functions is a
  subject document listed in `../config/doc-subjects.txt`, and every name it uses exists in the symbol
  table, so a rename updates it. `../scripts/check_doc_function_names.py` enforces both in `make hygiene`
  and the pre-commit hook.
- **Progress is fully matched source.** The headline is `functions.fully_matched` and
  `code_bytes.fully_matched` in `progress.json`: units `make check` classifies as `match`, plus
  owner-approved assembly sources. `fully_verified` is the `match` count alone, which the regression rule
  compares. The code-bytes-identical figure adds the verification debt and is reported second, never as
  the headline. Nothing else earns credit: no partial score for a near miss (objdiff's fuzzy percentage
  included), and no figure summed with asm bodies.
- **A savestate carries the loaded world in RAM**, so it cannot test a disc change. To test one, boot
  the disc and then load the stage.
- **Never write the pristine disc.** Work from a copy.
- **Regenerate, don't hand-edit:** `systems/flags/flag-xref.tsv`,
  `systems/flags/flag-meanings.{md,tsv}`, `../data/`,
  `../lua/`, `../config/{symbols,layout,jumptables,syscalls}.txt`,
  `../PROGRESS.md`, `progress.json`, the `<!-- progress:start -->` block in `../README.md`, and
  `../data/check-categories.tsv` (the per-unit verification category, written by a complete
  `make check` and read by `tools/progress.py` for the fully-verified / debt split).
  `make check` writes the progress files at its end (`make progress` alone does the same from the committed
  categories), and CI re-runs it on every push. `../PROGRESS.md` is the
  single source of counts: other pages point at it rather than restating numbers that go stale.
- **CI counts; the author's gates prove.** The hosted GitHub workflows can only run what needs no
  game and no compiler: the hygiene scan, the typed-coverage gate and `tools/progress.py`. The byte
  oracle (`make check`, `make link`) needs the retail ELF and the proprietary toolchains: the author
  of a change runs it on the final tree and quotes its lines, and the self-hosted
  [oracle runner](engine/oracle-runner.md) repeats it from a clean checkout when started by hand. The
  **pre-push hook** (`.githooks/pre-push`, enabled by `scripts/install_git_hooks.sh`) does not run it
  again: it checks the pushed lines and commit messages for host details, refuses a commit whose tree has
  no stamp from the author's passing `make check`, `make link`, `make typed-check` and `make hygiene`
  ([the local stamp](engine/oracle-runner.md#the-local-stamp)), and applies the oracle-change rule when a
  push touches the oracle's own files.
- **Game data stays out of the repo.** `.gitignore` enforces it; a disc image dropped into a working
  directory is easy to do and easy to miss, and `git add -f` is never the answer.
- **No host details, ever; this is enforced.** Nothing that identifies a developer's machine or account (absolute home
  or container paths, hardware models, controller brands, driver/kernel versions, device ids, e-mail, credentials) goes into
  code, docs, test fixtures or a commit message. The hard rules, the pre-commit/commit-msg hooks
  (`scripts/install_git_hooks.sh`), the CI job and `make hygiene` are in [host details policy](host-details-policy.md).
- **The repo is self-contained.** Everything it points at is either committed here or a gitignored
  working directory of this tree (`orig/`, `build/`, `states/`, `local/` for your toolchain copies), apart
  from the extracted disc in the sibling `../local/extracted/`.
  Reference paths relative to the project root, never a home directory or a machine-specific
  location, and keep machine-specific environment and setup notes out of the docs; a reader clones this
  onto their own machine. Saying a thing is *not* redistributed here (the compiler, the game) is
  useful; describing where one particular machine keeps it is not.
- **Addresses** are the ELF's virtual addresses, written `0x00……` so they paste into Ghidra.
- **Notation.** In the notes recovered from live sessions, `pine <read|write|find|snap>` means a
  read, write or search over PCSX2's PINE memory socket; `input <press|stick>` is pad input;
  `state <save|load>` is savestate save/load; `emu <pause|step>` is pausing and single-stepping the
  VM. These describe what was done, not programs shipped here.
