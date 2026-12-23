# The story's flags, and every place that uses one

The authoritative mapping of every flag operation in the game's Lua. The big per-flag xref is
kept as **TSV**, not markdown, so it stays machine-readable and greppable.

| File | What | Kind |
|---|---|---|
| [`flag-map.md`](flag-map.md) | The flags of the story: chapters, bosses, what a load keeps. **Goes before the guessed labels** below where they disagree. | hand-written |
| [`flag-meanings.md`](flag-meanings.md) | Curated story flags + heuristic labels, grouped by category (human-readable). | hand-written / curated |
| [`flag-meanings.tsv`](flag-meanings.tsv) | The same per-flag meaning + confidence + evidence, machine-readable. | generated |
| [`flag-xref.tsv`](flag-xref.tsv) | Every flag operation in the decompiled Lua, one row per operation. The canonical cross-reference. | generated |

The three generated files are written by:

```sh
python3 scripts/flag_meanings.py lua docs/systems/flags
```

## `flag-xref.tsv` schema

Tab-separated, one row per operation, with a header row:

| column | meaning |
|---|---|
| `op` | `set` / `chk` (runtime `FLGset` / `FLGisOn`), `folder:IS/SET/CLR` (persistent folders), `ctr:set` / `ctr:get` (counters) |
| `flag` | the flag id (integer), or `COUNTER <n>` for counters |
| `kind` | `runtime` / `folder` / `counter` |
| `value` | the value written (writes) or empty (reads) |
| `entry` | AFS entry (Lua pack) |
| `stage` | stage name for that entry |
| `chunk` | the Lua file within the entry |
| `line` | line number |
| `text` | the source line (truncated) |

Query it with any tool, e.g. all writes to flag 375:

```sh
awk -F'\t' '$2==375 && $1=="set"' docs/systems/flags/flag-xref.tsv
```

## Reading the flags

`set` writes 1 or 0, and `FLGisOn` answers 1 or 0. The key items (`folder:`) have numbers of their own, 0 to 11. Many flags serve one stage only: 100 to 319 are cleared on entering or loading.
