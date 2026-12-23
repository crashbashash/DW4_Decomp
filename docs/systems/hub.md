# The lobby: its places and services

The places between the missions, and where the things one can do there are described.

| Place | Stage | Entry of `NDMW.AFS` | Windows opened from its scripts |
| --- | --- | --- | --- |
| Terminal | `stagML11` | 820 | |
| Central Area | `stagML12` | 824 | bank, CNOS, Digilab, X-Data |
| Shop Area | `stagML13` | 828 | weapons, armour, chips, disks, junk, bank |
| Commander Room | `stagML02` | 816 | |

Everything is run by the [scripts](../../lua/01-lobby-hub/) of these entries. The windows are all opened by [`SUBWND`](../engine/service-menus.md); it is told which one by name. `CARD`, the card shop, is also opened by the character selection (entry 808).

| Part | Page |
| --- | --- |
| shops, bank, card shop, Digilab, X-Data | [shop windows](../engine/shop-windows.md), [items](items.md) |
| windows, cursors | [windows](../engine/windows.md), [cursors and the pad](../engine/selectctrl.md) |
| the missions one gets from the commander | [critical path](critical-path.md) |
| saving | [load and save screens](../engine/load-screens.md) |

**Saving leaves the lobby.** The Save Keeper's script ends the talk, takes the controls away and asks for the stage `stagIS12`, 90 frames later. The save screen runs there, and the lobby is loaded anew afterwards. `stagIS11` (cards) and `stagIS13` (loading) work the same way.

**Leaving the Digilab** goes to `stagML14` (entry 832) when somebody has changed his form: it shows the change and leads back to the Central Area. If nobody has, the Central Area is loaded at once ([script](../../lua/01-lobby-hub/03-lobby-quest-board_e824/061-flag-364-set.lua)).

**With two to four players** the shops still go by the first player's level, and the weapon shop has a stock of [all kinds](items.md#shops). Everyone pays with his own bits. Rewards of quests go to the first player, the others get bits. The exits work when all who are alive stand on them.

Entries 534, 536 and 538 in the same folder of the scripts are the Trader Hall, the quest of exchanging things ([quests](digivolution-and-sidequests.md#quests)).
