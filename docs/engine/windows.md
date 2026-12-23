# Windows: how menus are built

How the menus, the shops and the status screen are put together: `beNDMWWindow` ([beNDMWWindow.cpp](../../src/game/beNDMWWindow.cpp)) and what derives from it. What each shop does is in
[shop windows](shop-windows.md), the status screen in [status windows](status-list-windows.md), and who opens the first window in [service menus](service-menus.md).

## The tree

A window owns its children (`_subWindow`) and holds a reference to its parent (`_mother`). `bindContext` gives a new one its parent, player, messenger, pad manager and entry code, a number that tells one
class which of its uses is meant.

`updateTree` runs the whole tree once a frame:

1. the window's own `update`;
2. when it is closing or no longer runs, its children are told to close;
3. every child's `updateTree`; a child that no longer runs is removed.

A child made in `update` is updated in the same frame.

## The states

| `_st0` | Meaning |
| --- | --- |
| 0 | open: show models and texts |
| 1 | run |
| 2 | close: play the closing sequences, clear the texts, close the children |
| 3 | wait until all of it is gone, then `_isRun` becomes 0 |

`_st1` to `_st3` are steps inside a state; a step that goes on clears the ones below.

**A parent does not ask whether a child is done.** It notes the number of its children in `_nowProcKazu` and waits until the number changes, in either direction. The child's answer is written to the parent's `_retCode`.

## Texts and models

Everything a window shows is noted so that it can be taken away again:

- `queueText` sets a text and notes it. A text has an address of two names, the font group and the cell: `STWINFONT14`, `font000`. `clearQueuedText` empties all noted ones.
- `presentModel` shows a model with an opening sequence, or sends the sequence when the model already runs, and notes a closing sequence. `playQueuedModelClose` plays those, and
  `pollCloseComplete` answers yes when no noted model runs and no child is left. Only then are the notes erased.

Most texts come from scripts. `runMessageScript` puts a number where the script reads it with `TXTgetCallNo` and runs `txt_shop.lua` or `txt_status.lua`, which writes the text for that number.

The five status titles ([beNDMWWindowTitle.cpp](../../src/game/beNDMWWindowTitle.cpp)) are windows that only show something: the background, the player's face, the message plate, the button guide, the title. In the
American texts the button guide reads "Select", "Confirm" and "Cancel" with the pad's symbols before them.

## Choosing

A window that offers a choice opens a child of the class `beNDMWWindowSelect` ([beNDMWWindowSelect.cpp](../../src/game/beNDMWWindowSelect.cpp), the shops' in
[beNDMWShopSelect00.cpp](../../src/game/beNDMWShopSelect00.cpp)). It has no input of its own. It asks the [selection manager](selectctrl.md) for a cursor, copies the
cursor's position to the parent every frame, and closes when the manager reports the end. The parent therefore knows the highlighted line before the player confirms, and can show its description.

- The answer is the line's number, or -1 for cancelled.
- A list of truth values, one a line, marks lines that cannot be chosen.
- State 4 puts the cursor back to the first line, for a new page of a list. Whether that worked or not, the window returns to state 1.

## Lists with pages

`beNDMWListCtrl` ([beNDMWListCtrl.cpp](../../src/game/beNDMWListCtrl.cpp)) adds pages of twelve lines and the two arrows. Left and right turn the page, unless up or down is pressed as well. The first and the
last page do not wrap round. An empty list still has one line on its page, so a window tests for an empty list by itself.

A list writes its page numbers as single characters, so a tenth page would show `:`.

## Open questions

- What the original wrote where `_subWindow` is read a second time through its address (`SUBWINDOW_AT` in the shop controllers). It was probably an inline function of the field's own type.
