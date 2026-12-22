# Digimon World 4: documentation

How *Digimon World 4* (USA, `SLUS-20836`) works: the engine, the data formats and the game's rules, as recovered from the
executable, its data and the game's own scripts. The source is in [`../src/`](../src/README.md); how to build it is in the
[README](../README.md).

The game shipped without symbols. A page states what is known; what is not proven stands under its "Open questions", and what was tried
without success under "What didn't work".

## Start here

| You want to | Begin with | Then |
|---|---|---|
| know how the game is put together | [the engine as a whole](engine/architecture.md) | [from power-on to the frame loop](engine/engine-boot.md) |
| look up a rule: damage, drops, enemies, growth | [the game's rules and data](systems/README.md) | most pages name the source file that holds the rule |
| change a rule and play the result | [changing the game](changing-the-game.md) | [the game's rules and data](systems/README.md) |
| change what happens in a stage | [the scripts' functions](engine/script-engine-lua.md) | [how `lua/` is laid out](engine/lua-tree-layout.md) |
| know how a picture is drawn | [from the scene to the commands](engine/drawing.md) | [the PS2 renderer](engine/p2-renderer.md), [the VU1 programs](engine/vu1-programs.md), [lighting](engine/p2-lighting.md) |
| read the game's files | [the `.igb` format](engine/igbinary-format.md) | [the two archives](engine/afs-archives.md), [models](engine/model-format.md), [textures](engine/textures.md) |
| bring the game to another machine | [what touches the hardware](engine/platform-boundary.md) | [how a picture is drawn](engine/drawing.md), [sound](engine/cri-sound.md) |
| work on this source | [CONTRIBUTING](../CONTRIBUTING.md) | [the classes](engine/classes.md), [what the compilers react to](engine/understanding-shapes.md) |

**A changed rule becomes a game that runs with `make mod`** ([changing the game](changing-the-game.md)). `make check` and `make link` only reproduce the original: they fail when a function differs.

Everything, by subject: [`engine/`](engine/README.md) for the code, [`systems/`](systems/README.md) for the game's data and rules,
[`reference/`](reference/README.md) for the manual's side. What nobody has worked out yet: [open questions](systems/open-questions.md).

## Words used everywhere

| Word | Means |
|---|---|
| retail, the original | the game as it was sold, and its program on your disc |
| to match | to compile to the same bytes as the original |
| unit | one source file with everything it includes, compiled in one go ([build profiles](engine/build-profiles.md)) |
| MWCC, b52, b38 | Metrowerks' compiler for the PS2, and its builds 3.0b52 and 3.0b38 |
| Alchemy, Intrinsic | the engine the game is built on, and the company that made it; its classes begin with `ig` |
| Bec, NDMW | the developers' own framework, classes with `be`, and this game on top of it, `beNDMW` ([architecture](engine/architecture.md)) |
| the kit | the headers and libraries a company gave to developers: Intrinsic's, Sony's or CRI's |
| manager, info, ram | what does the work, what a stage's file says, and one running copy of it ([architecture](engine/architecture.md#everything-is-a-managed-object)) |

## The game at a glance

| | |
|---|---|
| Game | *Digimon World 4* (USA), `SLUS_208.36` / `BASLUS-20836`, v1.01 |
| Binary | ELF32, MIPS R5900 (Emotion Engine), little-endian, entry `0x00100008`, one 4.5 MB section at `0x00100000` |
| Toolchain | Metrowerks CodeWarrior for PS2 (MWCCPS2 3.0b52) under wibo for the game, its engine, Lua and the C++ runtime; MWCCPS2 3.0b38 for zlib and libpng; Sony EE GCC 2.96 for CRI's middleware, newlib and libgcc; Sony EE GCC 2.9 for the Sony SDK libraries ([build profiles](engine/build-profiles.md), [the `sd` prologue](engine/sd-prologue.md)) |
| Scripting | Lua 4.0.1, with 116 C++ functions exposed to scripts; see [`engine/script-engine-lua.md`](engine/script-engine-lua.md) |
| Data archives | `NDMW.AFS` (972 entries) and `AREA.AFS` (1,382 entries); see [`engine/afs-archives.md`](engine/afs-archives.md) |
| Save file | 80 KB, two mirrored 40 KB blocks, per-block SUM checksum, one character; see [`systems/save-format.md`](systems/save-format.md) |
| Game values | Twelve databases in every language pack: items, 649 lines of enemies, techniques, the 16 playable Digimon; see [`systems/items.md`](systems/items.md#the-databases) |
| Classes | 1,075, of which 659 describe fields of their own, 3,680 in all, with name, offset and type; see [`engine/reflection-metadata.md`](engine/reflection-metadata.md) |

## Finding things

**Playing and data**

| Looking for | Read |
|---|---|
| The save file: layout, checksum, level formula | [save format](systems/save-format.md) |
| Items, weapons, cores, mods and their IDs | [items](systems/items.md) |
| Techniques, skills, X-Data | [techniques](systems/techniques.md) |
| Damage, critical hits | [combat](systems/combat-damage.md) |
| Enemies, their stats and where they appear | [enemy data](systems/enemy-data.md), [spawning](systems/enemy-spawn-system.md) |
| What enemies and boxes drop, and the random numbers behind it | [drops](systems/drop-tables.md), [the RNG](systems/rng.md) |
| Digivolution and side quests; which flags lead to the ending | [digivolution](systems/digivolution-and-sidequests.md), [critical path](systems/critical-path.md), [flags](systems/flags/README.md) |
| The lobby: shops, terminal, commander | [the hub](systems/hub.md) |
| The original's own mistakes | [bugs of the original](systems/original-bugs.md) |
| How to reach any stage | [stage select](systems/dev-stage-debug-menu.md) |

**Files and formats**

| Looking for | Read |
|---|---|
| What is inside `NDMW.AFS` and `AREA.AFS` | [archives](engine/afs-archives.md) |
| An `.igb` file | [the format](engine/igbinary-format.md) |
| Models, textures, lighting | [models](engine/model-format.md), [textures](engine/textures.md), [lighting](engine/p2-lighting.md) |
| Skeleton animations | [Enbaya](systems/enbaya.md) |
| Sound effects | [sound format](engine/sound-format.md) |
| The scripts | [how to read one](../lua/README.md), [how they were decompiled](engine/lua-decompilation.md), [how `lua/` is laid out](engine/lua-tree-layout.md) |

**The running game**

| Looking for | Read |
|---|---|
| Player position, globals, pointer chains | [game state](engine/game-state.md) |
| Reading or setting a stat by name | [game RAM](engine/game-ram.md#reading-and-writing-a-value) |
| Trying something in an emulator | [testing](../testing/README.md) |

**The source and the build**

| Looking for | Read |
|---|---|
| How the build works | [build system](build-system.md), [build profiles](engine/build-profiles.md) |
| Building the European or the Japanese version | [the other versions](build-system.md#the-other-versions) |
| Why a function stopped matching after a change | [what the compilers react to](engine/understanding-shapes.md), [the matching build](engine/matching-decomp.md) |
| Where a name comes from, and how to change one | [naming](engine/naming.md) |
| A class's functions, base class or vtable | [the classes](engine/classes.md), [RTTI and vtables](engine/rtti-and-vtables.md) |
| How far the work is, and what the numbers mean | [PROGRESS](../PROGRESS.md), [progress metrics](engine/progress-metrics.md) |
| The counters that may only go down | [debt ratchet](engine/debt-ratchet.md) |
| What the bytes are that are not code | [data regions](engine/data-regions.md) |
| Which code is Sony's | [platform boundary](engine/platform-boundary.md) |
| The compilers, the ELF, importing it into Ghidra | [toolchain](engine/toolchain.md), [binary](engine/binary.md) |
| A tool or a script | [tools](../tools/README.md), [scripts](../scripts/README.md) |
| What you may reuse | [`../LICENSE`](../LICENSE), [`../NOTICE`](../NOTICE) |

## Data and working directories

Committed files, and the gitignored working directories the analysis writes to. Anything marked
*(local)* exists only on the machine doing the work and never enters the repo.

| Path | What | Produced by |
|---|---|---|
| [`../lua/`](../lua) | Every game Lua chunk decompiled, filed by stage with descriptive names; a stage folder's `_e<N>` is the pack entry and a file's numeric prefix its chunk index (`scripts/lua_tree.py`). Index: [`engine/lua-tree-layout.md`](engine/lua-tree-layout.md) | `scripts/lua_decompile.py` (with `lua_names.py`), `build_lua_tree.py` |
| [`../data/`](../data) | What was read out of the program, and tables derived from it (`functions.json`, `strings.json`, `vtables.json`, `script_api.json`, item and enemy tables) | Ghidra, once, and `scripts/dump_reflection.py` |
| `../config/<GAMEID>/*.txt` | The build's generated tables: `symbols.txt` (the split), `layout.txt`, `jumptables.txt` (the `switch` tables), `syscalls.txt` (the 80 kernel syscall stubs and their numbers) | `tools/{split,layout,jumptables}.py`; the system calls are final |
| `../local/` *(local)* | Your copies of what cannot be committed: `wibo`, `mwcps2/`, `lua-4.0.1/` (the host `luac`). The `DW4_*` variables default here | you |
| `../ghidra-projects/dw4/` *(local)* | An analysed Ghidra project, if you want one | you |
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
- **A function counts when its bytes are equal**, and not before: there is no part credit for a near miss, such as objdiff's percentage.
  [How progress is counted](engine/progress-metrics.md) defines the numbers.
- **A savestate carries the loaded world in RAM**, so it cannot test a disc change. To test one, boot
  the disc and then load the stage.
- **Never write the pristine disc.** Work from a copy.
- **Regenerate, don't hand-edit:** `systems/flags/flag-xref.tsv`,
  `systems/flags/flag-meanings.{md,tsv}`, `../data/`,
  `../lua/`, `../config/{symbols,layout,jumptables,syscalls}.txt`,
  `../PROGRESS.md`, `progress.json`, the `<!-- progress:start -->` block in `../README.md`, and
  `../data/check-categories.tsv` (what a complete `make check` found for each function).
  `make check` writes the progress files at its end (`make progress` alone does the same from the committed
  categories), and CI re-runs it on every push. `../PROGRESS.md` is the
  single source of counts: other pages point at it rather than restating numbers that go stale.
- **Only `make check` and `make link` prove a match.** They need the game and the compilers, so GitHub's workflows run what needs neither:
  the scan for private details, the readability check and the progress numbers. Whoever makes a change runs the four checks of
  [CONTRIBUTING](../CONTRIBUTING.md#checking-your-work) on the final tree. The pre-push hook refuses a commit without their record
  ([the local stamp](engine/oracle-runner.md#the-local-stamp)); the [oracle runner](engine/oracle-runner.md) repeats them from a clean checkout when started by hand.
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
