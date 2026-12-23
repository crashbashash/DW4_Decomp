# The windows of the status screen

[beNDMWListCtrl.cpp](../../src/game/beNDMWListCtrl.cpp) holds the windows of the status screen. How windows open, wait for their children and close is in
[windows](windows.md).

## Windows

| Window | Role |
| --- | --- |
| `beNDMWStatusCtrl00` | Status root: hides the field layers (LAYERCTL `BG01`..`GM03`), opens the titles, runs the status menu and opens equipment, folder or skill. |
| `beNDMWStatusCtrlEquip` | Equipment menu; `_entCode` 0 is the status screen, 1 a shop. Opens a power socket, main slot or sub slot panel. |
| `beNDMWStatusCtrlBaseEquip` | Shared panel update: loads the player's slot lists and drives the panel slots below. |
| `beNDMWStatusCtrlD0` | Device folder list, twelve rows a page. It shows every device; those of a kind that is not in `_kindList` are grey and cannot be chosen. |
| `beNDMWStatusCtrlBit` / `beNDMWStatusCtrlSendBit` | Sending bits (money) to another player, edited digit by digit. |
| `beNDMWStatusCtrlSkill` | Evolution list, skill points and technique list. |
| `beNDMWStatusSubMenu` | Device sub-menu: discard, sort (`beNDMWStatusSubMenu::sortByRevision`, `beNDMWStatusSubMenu::sortByRecordNo`), give to another player. |

What the other lists are for stands above each class in [include/dw4/game/ndmw](../../include/dw4/game/ndmw).

## Equipment panel slots

`beNDMWStatusPowerSocket`, `beNDMWStatusMainSlot` and `beNDMWStatusSubSlot` derive from
`beNDMWStatusCtrlBaseEquip`. The base class runs the menu; the three fill in what a slot and its pockets show, may hold and do (`refreshPocket` to
`previewPocketDevice`). The sub slot has no pocket: its `refreshPocket` only hides the cells of the five pockets, and the other functions for pockets are empty.

`beNDMWStatusCtrlBaseEquip::assignEquipment` equips a device-folder entry into a slot list (toggling it off when it is
already there, and clearing other entries of the same family); `beNDMWStatusCtrlBaseEquip::previewEquipment` makes the
same change temporarily to publish the ONPREVIEW stats and restores it. The power socket holds the weapons. The first one's `_pocket`
(`beNDMWItemRevisionPocketBase`) gives the number of pocket lines.
`beNDMWStatusCtrlBaseEquip::previewSocketSwap` previews swapping two sockets,
`beNDMWStatusCtrlBaseEquip::showKindCursor` moves the `i_stcursor04` cursor and
`beNDMWStatusCtrlBaseEquip::queuePanelText` queues the panel's text cells.

The text-refresh helpers `beNDMWStatusCtrlD0::refreshText`, `beNDMWStatusCtrlFlag::refreshText`,
`beNDMWStatusCtrlDisk::refreshText` and `beNDMWStatusCtrlSkill::refreshText` take two flags: rewrite the
rows, and rewrite the description of the selected row. `beNDMWStatusCtrlD0::updatePageCount` sets
`_maxPage`, fills `_decideList` for the current page and returns its row count;
`beNDMWStatusCtrlD0::getSelectedIndex` is the absolute index of the selection (-1 for none).

## Open questions

- `onSlotMenuDecided` calls `equipSelected` with two leftover argument registers; whether the function had
  parameters is unknown.
