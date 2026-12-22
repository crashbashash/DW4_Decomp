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
| [Combat helpers](combat-helpers.md) | Technique-row lookup and the query for nearby targets |
| [Combat Lua API](combat-lua-api.md) | The 26 BLT and BLP functions the scripts call |
| [Combat reference helpers](combat-reference-helpers.md) | Who owns an object during a combat command: retain and release, and the cleanup table |
| [FIGHTCALC direct callees](combat-callees.md) | The functions the combat commands call, and what the hardest three needed |
| [GAMERAM combat dispatcher](combat-dispatcher.md) | The 41,864-byte command callback: its commands, tables, and how it is built |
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
