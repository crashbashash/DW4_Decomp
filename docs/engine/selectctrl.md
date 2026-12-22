# Cursors and the pad

## The selection manager

`beSelectCtrl` ([beSelectCtrl.cpp](../../src/game/beSelectCtrl.cpp)) runs every menu cursor in the game. A cursor is a model of the scene, such as `i_stcursor02`; a window or a script drives it by
[messages](messenger.md) to `SELECTCTRL` with the model's name and the player's number.

| Command | Does |
| --- | --- |
| `GENERATE` | shows the cursor. Takes the number of lines, the first line, a position, `NOCANCEL`, and one truth value a line for the lines that can be chosen |
| `GETSELECT` | the marked line, -1 after cancelling |
| `ISEND` | whether the cursor is gone |
| `ISSELECTNOW` | whether the player can still choose |
| `FO2TOP` | back to the first line, with a new list of lines that can be chosen. Refused while the cursor moves |
| `ISFO2TOP` | whether `FO2TOP` would be **refused**; the name reads the other way round |
| `REMOVE` | cancels. It answers 0 like an unknown message, though it works |

- The truth values count only when there are as many as lines.
- The marked line changes before the movement is played, so a window sees it at once.
- The cursor stops at both ends. When both directions are pressed, the backward one wins.
- The circle button cancels and is tested before the cross button, which confirms. A refused press plays `CURSOR_NG` and holds the cursor for 16 frames.
- After a choice the cursor plays its closing sequence, and only then is `ISEND` true.

Four players can each have a cursor at a time, since everything is kept per player number.

## The pad

`bePadManager` ([bePadManager.cpp](../../src/game/bePadManager.cpp)) reads the pads once a frame, but not in a frame the game skips to catch up. It has five records: four players, and a fifth
that nobody feeds. `getPadForPlayer` gives the fifth for a player above 3 and for everybody while input is switched off, so a caller always gets a record.

A record (`bePadData`, [bePadData.cpp](../../src/game/bePadData.cpp)) has three words for the buttons and three for each stick: held, newly pressed, and repeated. A held button repeats after 10
frames and then every 6. A change of any button starts the wait again.

A stick counts as pressed from 0.4 on. Each direction covers 90 degrees and is widened by 22.5 on both sides, so a diagonal presses two. Stick and direction buttons have different bits:

| | up | right | down | left |
| --- | --- | --- | --- | --- |
| stick | `0x1` | `0x2` | `0x4` | `0x8` |
| buttons | `0x10` | `0x20` | `0x40` | `0x80` |
