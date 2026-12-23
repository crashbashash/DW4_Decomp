# Rules for the documents, and what lies where

For whoever writes a page here or adds a file. How to change the source is in [CONTRIBUTING](../CONTRIBUTING.md); where to begin reading, on the [start page](README.md).

## Rules

- **Knowledge lives in the topic's document.** Write what is known as plain fact. Mark anything unproven
  under an "Open questions" section, and keep approaches that failed under "What didn't work", so nobody
  repeats them. A live-memory claim counts when a running game or an off-line savestate read confirms it.
- **A document states the current state.** No dated sections, update notes or accounts of how a result was
  reached (Git keeps the history); when something changes, rewrite the passage that describes it. Keep each
  document with its topic and give it one row in its folder's README. The [start page](README.md) has only the ways in; a page goes there
  when somebody new needs it on that way.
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

## Data and working folders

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
