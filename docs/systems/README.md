# `systems/`: game data and mechanics

Content, save format, and the data-driven systems. Index: [`../README.md`](../README.md).

| File | Topic |
|---|---|
| `game-content.md` | Content inventory: Digimon, enemies, bosses, missions, stages, scripts |
| [The lobby hub](hub-recovery.md) · [generated inventory](hub-inventory.md) | The Terminal, Central, Shop and Commander areas: scripts, services and where each is described |
| `save-format.md` | Save byte map, checksum, level formula, save-editor recipe |
| `open-questions.md` | Unresolved items and how to close them |
| `items.md` | Item/device database, name table, weapon/armor/core/mod IDs |
| `techniques.md` | Technique/skill/X-Data storage |
| [Combat calculations](combat-damage.md) · [generated inventory](combat-inventory.md) | The FIGHTCALC rules: critical hits, damage, spread |
| [The combat commands](combat-dispatcher.md) | How a hit in a script reaches the rules: the BLT and BLP functions, the commands of `GAMERAM` |
| `enemy-data.md` | Enemy roster, model namespaces, the 649-row stat DB |
| `digivolution-and-sidequests.md` | Digivolution unlocks and side-quest gating |
| `dev-stage-debug-menu.md` | Dev stage `stag0000` + the engine's stage-select warp recipe |
| `enemy-spawn-system.md` | `GENERATER`/`GENE-xx` spawn system (field map, triggers, model swap) |
| `drop-tables.md` | Item drop tables and the weighted roll |
| [Enbaya animations](enbaya.md) | The compressed skeleton-animation stream: header and blocks, number codes, decoding and seeking |
| [beFont text nodes](font.md) | The beFont message handler, layout-entry search, Shift-JIS conversion and text geometry |
| `rng.md` + `rng-sites.tsv` + `rng-verification.md` | The one RNG: MT19937, seed **5150**, every draw site (Lua + native), the new-game draw timeline, and how to predict/shift it |
| `critical-path.md` | Flag-by-flag path to the ending (speedrun reference) |
| `flags/` | Flag data; see its own [`README.md`](flags/README.md) (map, meanings, `flag-xref.tsv`) |

Related: engine internals are in [`../engine/`](../engine); what is still unknown is indexed in
[`open-questions.md`](open-questions.md).
