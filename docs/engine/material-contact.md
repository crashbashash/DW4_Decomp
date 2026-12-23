# Areas of a stage that run a script

`beMatCtrl` ([beMatCtrl.cpp](../../src/game/beMatCtrl.cpp)) watches areas of a stage. Each area, called a material, has boxes and a Lua script, and the script runs when a player enters or leaves. Gates, switches and moving
platforms are made this way.

## Each frame

1. It asks all players for their places (`PLAYER`, `GETMATRIX`).
2. For every material it notes which players are inside one of its boxes, as four bits. The boxes form a tree.
3. For every material that is switched on, it compares the bits with those of the frame before. If a player's bit differs, the material's script runs, **once**, however many players changed.
4. The two notes change places.

- The first frame of a stage only prepares the notes and runs no script.
- A node outside whose range the player stands is skipped with everything below it. A node whose *box* the player misses still has its children searched.
- The edges belong to the box.
- A script can switch materials on and off. When it switches off one further down the list, that one is skipped in the same frame.

## What a script can ask

The questions refer to the material whose script runs.

| Function | Answer |
| --- | --- |
| `MATisPlayer` | is anybody inside |
| `MATisAllPlayer` | is every player inside; yes also when there is no player at all |
| `MATgetPlayerNo` | the first player who has just entered; 0 also means nobody |
| `MATisRidePlayer`, `MATisRideOffPlayer` | has this player just entered, just left |
| `MATgetPlayerMatStat` | 0 outside, 1 leaving, 2 entering, 3 staying |
| `MATsetRun` | switch the material on or off. It is a request: the controller reads it after the script |

None of them tests the player's number.

## Messages

`MATCTRL` takes `SHOWMAT` and `HIDEMAT` (draw the areas), `SHOW_LUACALL` and `HIDE_LUACALL` (print each call), `PAUSE` and `RESTART`.

## In the other versions

The Japanese and the European PlayStation 2 versions have the same loop in this update. The GameCube and Xbox versions load the values in another order.
