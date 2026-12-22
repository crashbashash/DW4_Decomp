# The lobby hub

The Terminal Area, the Central Areas, the Shop Area and the Commander Room: their scripts, the native code those reach, and
where each part is described. All of the native code has its source; what this page keeps open is behaviour nobody has
traced yet.

## Scripts

The hub's script packs are NDMW entries 816, 820, 824 and 828, **393 chunks** ([Lua tree](../engine/lua-tree-layout.md)). Retail warps
identify stagML11 as Terminal, ML12 and ML14 as Central, ML13 as Shop and ML02 as Commander Room; entry 824 holds both Central
variants. The city and item-change entries 534, 536 and 538 sit in the same folder of the Lua tree, and whether the hub uses them is
not established.

The [generated inventory](hub-inventory.md) records the scripts' calls, queued chunks, literal SD messages and the native functions they
reach directly. It is a lower bound: SD receivers, callbacks held in data, model programs and named chunks do not show in direct calls.

```sh
python3 scripts/lua_engine_dependencies.py --write
python3 scripts/hub_recovery_inventory.py --write
python3 scripts/hub_recovery_inventory.py --check
```

The scripts are read as decompiled Lua; the bytecode is the authority ([numeric audit](../engine/lua-numeric-audit.md),
[decompiler limits](../engine/lua-decompilation.md)).

## Save Keeper named-script edge

The Central Area's `entry0824/chunk0073` queues **saveshop.lua** from its choice
branch. An offline read of the private pack's validated object/remap/pool graph
resolves that name through **beLuaInfo3100 → beLuaDataList9257, position112 →
beLuaData9523 → beLuaDataObject9524 → memory9546**. The 655-byte payload begins at
pack offset 2,482,480 and is decompiled as
[`entry0824/chunk0108`](../../lua/01-lobby-hub/06-lobby-quest-board_e824/108-dm-run-to-stagis12.lua).

Its original bytecode contains the exact call
`DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagIS12", 90)` followed by DMrun.
The final 90 is the DM scheduling delay, not a service-mode identifier. The
script closes the dialogue/portrait, clears the talk font, returns the NPC to
WAIT, disables player control and starts the change fade before queueing the
destination. The save dialogue itself is the [save interface](../engine/save-interface.md).

This pack-local info has **123 distinct script names referring to 114 data
objects**. Named bindings and decompiled chunk counts are not interchangeable.
The ownership result does not establish runtime collection order, lookup winners
across other infos, or filesystem fallback closure. In particular, the separate
SUBWND CARD caller in the character-select pack must not stand in for this save
route or for Booster Pack/album behavior.

Reproduce without modifying the archive:

```sh
python3 testing/test_savekeeper_script_retail.py
```

The test checks the actual reference graph, aligned pool extent, unique names /
shared payloads, consumed Lua size, chunk position and exact instruction/constant
sequence for the delayed stage request. It skips explicitly if the private archive
is unavailable.

## Where each part is described

| Part | Document |
| --- | --- |
| SUBWND, which opens every service window | [modes, opening and closing](../engine/subwindow-lifecycle.md), [stock](../engine/subwindow-preparation.md), [commands and previews](../engine/subwindow-command.md) |
| The shop's root window and its children | [window tree and shop root](../engine/window-tree-and-shop-root.md), [class metadata](../engine/shop-root-metadata.md), [cleanup](../engine/window-object-lifetime.md) |
| XDATA, BANK, CNOS, DISK, device shops, JUNK, card shop, Digilab | [shop windows](../engine/shop-windows.md) |
| The X-Data service's quote and debit | [X-Data controller](../engine/xdata-controller.md) |
| Chip upgrades, and the lists' paging | [chip controller](../engine/chip-controller.md), [list controller](../engine/list-controller-chip-view.md) |
| Choosing an entry | [shop selectors](../engine/shop-selectors.md), [selection manager and pad record](../engine/selectctrl.md) |
| Texts, models and titles of a window | [window presentation](../engine/window-presentation.md) |
| Items, prices and database rows | [items and database lookup](../engine/item-database.md) |
| Saving | [save interface](../engine/save-interface.md), [save card API](../engine/save-card-api.md), [save format](save-format.md) |
| Scripts, objects and memory beneath all of it | [Lua dependencies](../engine/lua-dependencies.md) |

SUBWND has eleven modes. CARD is also opened by the character-select pack (entry 808), so its name alone does not say which
service a caller means.

## Open questions

- Which stage and pack each Central variant prepares, and how it is chosen.
- What every branch of the hub's scripts does with progress flags, difficulty and return visits.
- How stock and ownership behave with two to four players.
- A trace of the retail game after a save (`stagIS12` is the save scene; `stagIS11` (CARD) and `stagIS13` (LOADCTRL2) hold the interface).
