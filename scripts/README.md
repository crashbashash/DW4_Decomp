# Recovery and retail-analysis scripts

Run commands from the repository root. `scripts/` owns binary/asset analysis,
retail capture and evidence collection. The matching build remains in `tools/`;
regression tests live in `testing/`.

| Purpose | Entry points |
| --- | --- |
| Topic-specific drop and enemy-stat analysis | [Analysis probes](analysis/README.md) |
| Static recovery and formats | Ghidra `dump_*.py`, `igb_*.py`, `lua_*.py`; see [the table below](#ghidra-formats-and-lua) |
| Engine code the Lua API reaches | [lua_engine_dependencies.py](lua_engine_dependencies.py) generates the [dependency list](../docs/engine/lua-dependencies.md) |
| The lobby hub's scripts and what they reach | [hub_recovery_inventory.py](hub_recovery_inventory.py) records the four script packs, their call sites and SUBWND modes ([the hub](../docs/systems/hub-recovery.md)) |
| Combat calculation | [combat_recovery_inventory.py](combat_recovery_inventory.py) reads the retail FIGHTCALC tables, checks their bounds and lists the combat Lua helpers and direct callees; [the rules](../docs/systems/combat-damage.md) |
| Combat unwind inventory | [combat_unwind_inventory.py](combat_unwind_inventory.py) decodes the bounded destroy-only retail table, checks return-PC endpoints and inventories cleanup chains; [format and limits](../docs/engine/exception-unwind.md) |
| Combat initialization checks | [verify_combat_initialization.py](verify_combat_initialization.py) checks incoming-s0 paths and the valid-level skill-band bound against original instructions; [proof scope](../docs/systems/combat-damage.md#incoming-register-and-return-checks) |
| Reviewed alias-pool functions | [RecoverAliasPoolFunctions.java](RecoverAliasPoolFunctions.java) checks vtable/entry evidence and classifies eight missing method bodies in the existing Ghidra project; [runtime contract](../docs/engine/memory-pools.md) |
| Same-file evidence for MWCC whole-file units | [same_file_calls.py](same_file_calls.py) lists retail calls whose caller keeps a caller-saved register across the call, which only a callee compiled earlier in the same file allows; [whole-file units](../docs/engine/emitted-functions.md#whole-file-units) |
| SDK object evidence | [mdebug_procs.py](mdebug_procs.py) prints the `.mdebug` procedure records of an SDK archive member: compiled functions have frame register `$29` and return register `$31`, assembled ones `$0`; [method](../docs/engine/understanding-shapes.md#sdk-and-library-archives) |
| Model and texture evidence | [livedump.py](livedump.py), [extract_live_models.py](extract_live_models.py), [name_live_models.py](name_live_models.py), [capture_scene.py](capture_scene.py) |
| GS and rendering analysis | [gsdump.py](gsdump.py), `gs_*.py`, [pack_inline_tex.py](pack_inline_tex.py), [pack_lights.py](pack_lights.py) |
| Save-format and item-ID probes | [ps2mc_extract.py](ps2mc_extract.py), [probe_items.py](probe_items.py), [probe_items2.py](probe_items2.py), [save_probe.py](save_probe.py), [diff_story.py](diff_story.py); [save format](../docs/systems/save-format.md) |

## Ghidra, formats and Lua

| Script | Purpose |
|---|---|
| `dump_function_extents.py` | Export reviewed contiguous function spans when a Ghidra body count would truncate the build; consumed by `tools/split.py` |
| `clock_dispatch_probe.py` | Check the logo scheduler chain in a savestate; [contracts](../docs/engine/system-clock.md) |
| `dump_functions.py`, `dump_strings.py`, `dump_xrefs.py`, `dump_symbols.py` | Ghidra dumps → `data/` |
| `dump_vtables.py`, `apply_vtable_names.py` | Recover `__RTTI__`/`__vt__` records, and write `Class::vfunc_NN` names back into the analysed program |
| `decompile_funcs.py` | Ghidra's decompiler, by address |
| `find_table_refs.py` | Find the instructions that reference an address range (locating data tables) |
| `igb_parse.py`, `igb_dir.py`, `igb_inst.py` | igBinary (`be*`) headers; the type-directory / `{type_id, ordinal, size}` descriptor chain; and the **instance records** (`{classIndex, recordSize, nameLen}{name}{fields}`, size-verified), which read a stage's generator and drop rows offline |
| `lua_extract.py`, `lua_dump.py`, `lua_decompile.py`, `lua_names.py`, `build_lua_tree.py`, `lua_tree.py` | Lua 4.0.1 chunk extraction, bytecode parsing, decompilation, local naming from use, and the `lua/` tree |
| `lua_roundtrip.py` | Recompile every `lua/` chunk with stock Lua 4.0.1 `luac` and compare it with the game's bytecode; fails below `config/lua-roundtrip-baseline.json` (`make lua-roundtrip`) |
| `flag_xref.py`, `flag_meanings.py` | Every flag operation in the decompiled Lua → `docs/systems/flags/` |
| `dw4_rng.py`, `p2s_ram.py` | MT19937 identification and draw sites; reading a savestate's RAM without the emulator |
| `same_file_calls.py` | Retail calls that keep a caller-saved register across the call: the callee was compiled earlier in the caller's file, so both belong in one [whole-file unit](../docs/engine/emitted-functions.md#whole-file-units) |
| `sync_data.sh` | Refresh the committed `data/` snapshot |

Ghidra work needs the analysed project (`ghidra-projects/dw4/`) and one Ghidra process at a time: a second one on the same project
fails with a project lock error.

## Checks

Offline regression checks, without a running emulator:

```sh
python3 testing/test_name_live_models.py
python3 testing/test_story_state.py
```

A contributor's own game data stays in `../local/`.

Story comparison accepts extracted 81920-byte USA savedata with no extra package.
Memory-card images use the existing optional `ps2mc` reader; no standalone save
editor is required. The command inspects the first mirrored block without
writing to its inputs.
