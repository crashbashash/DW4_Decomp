# `scripts/`

Tools that read the original program, its data and a running game. What compiles and compares is in [`tools/`](../tools/README.md). Run everything from the repository's root; each script describes its arguments with `--help` or at its top.

## The game's files

| Script | |
| --- | --- |
| `igb.py` | reads any [.igb file](../docs/engine/igbinary-format.md): objects, fields, pictures, a stage's lights, and with `--names` the names of the [archives'](../docs/engine/afs-archives.md) entries, from the disc or the developers'. `--check` reads a whole archive |
| `igb_values.py` | what the files set in the game's own objects, beside what the code would set: `data/file-values.tsv` ([values from the files](../docs/engine/values-from-files.md)) |
| `igb_models.py` | [models](../docs/engine/model-format.md) as points and triangles |
| `igb_database.py` | the 12 databases: [items](../docs/systems/items.md), enemies, techniques; a stage's [enemies](../docs/systems/enemy-spawn-system.md) and [drops](../docs/systems/drop-tables.md) |
| `modelctrl_dump.py` | a model's sequences |
| `ps2mc_extract.py`, `diff_story.py` | memory cards and [saves](../docs/systems/save-format.md) |

## The scripts of the game

| Script | |
| --- | --- |
| `lua_decompile.py`, `build_lua_tree.py`, `lua_names.py`, `lua_tree.py` | make `lua/` ([how](../docs/engine/lua-decompilation.md)) |
| `lua_roundtrip.py` | compiles `lua/` again and compares it with the game's (`make lua-roundtrip`) |
| `lua_dump.py` | the instructions, all texts |
| `flag_meanings.py` | who sets and asks each [flag](../docs/systems/flags/README.md) |

## The program

| Script | |
| --- | --- |
| `dump_reflection.py`, `dump_getvtable_vtables.py` | [vtables and classes](../docs/engine/rtti-and-vtables.md) |
| `check_reflected_layout.py` | the class headers against retail; `data/classes.tsv` and `data/class-fields.tsv` ([the classes](../docs/engine/classes.md)) |
| `seed_data_names.py` | [names](../docs/engine/naming.md) of data |
| `data_owners.py`, `data_layout.py`, `inventory_scan.py`, `module_map.py` | whose [data](../docs/engine/data-regions.md), which [functions](../docs/engine/function-inventory.md), which [libraries](../docs/engine/module-map.md) |
| `mdebug_procs.py` | what an SDK library's symbols say about its functions |
| `vu1_microcode.py` | the [VU1 programs](../docs/engine/vu1-microcode.md) |

## A running game

[Notes](../testing/tools.md) on reading one.

| Script | |
| --- | --- |
| `p2s_ram.py` | the memory out of a saved state |
| `gsdump.py` | [records of what was drawn](../docs/engine/gs-dumps.md) |

## Checks of this repository

`check_doc_function_names.py` and `check_host_details.py` run in `make hygiene`, `check_struct_conflicts.py` in `make struct-report`. `install_git_hooks.sh` installs the hooks.
