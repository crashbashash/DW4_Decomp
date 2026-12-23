# The scripts' engine

Much of the game is written in Lua: scenes, shops, enemies' reactions, the damage on a hit. This page tells how a script reaches the program. Which script does what is in [the script tree](lua-tree-layout.md), how a stage's scripts are loaded in [Lua loading](lua-loading-ownership.md).

## The language

It is plain Lua 4.0.1, not Lua 5. `lua/` holds the scripts as text; the game has them compiled ([decompiling](lua-decompilation.md)). Differences that surprise people who know Lua 5:

* a function does not see the local variables around it. `%name` reads one, as it was when the function was made;
* there is no `local function`, no `true` and `false`; `nil` is false and everything else, 0 too, is true;
* all numbers are `double`.

One function was exchanged: `lua_dofile` reads through the engine's `igFile` instead of the C library.

## `be`

Scripts talk to the game through one object, `be`: `be:SYSgetPlayerLevel(0)`. It has 116 functions with 109 names, since some exist in forms with different arguments; Lua picks the form by the arguments ([which one](calls-that-mislead.md#one-name-several-functions)). They are in [be.cpp](../../src/game/be.cpp), and [`data/script_api.json`](../../data/script_api.json) lists them. What each one does: [functions and names](script-functions.md).

| Begins with | Is about |
| --- | --- |
| `SYS` | players, their digimon and folders (items, cards, flags, money), difficulty, options, the last gate |
| `sd` | [messages](messenger.md) to any manager: now, or after some frames |
| `DM` | scenes: messages that wait for each other and are played by the [demo manager](demo-manager.md) |
| `MAT` | who stands on an [area](material-contact.md) |
| `FLG`, `COUNTER` | the [story's flags](../systems/flags/flag-meanings.md) and counters |
| `MDL` | the model the script was called for: place, HP, sequence, the numbers that rise from it |
| `BLT`, `BLP` | a hit by a player, a hit by an enemy ([combat](../systems/combat-damage.md#from-the-script-to-the-rules)) |
| `CFL` | the list of files a stage loads |
| `PLAYER`, `TXT`, `LIS`, `MsgBox`, `ShutDown` | a player's place, the text shown, the highest difficulty offered |

What to know:

* **`MDL`, `BLT` and `BLP` work on what the engine set before it called the script**: one model and one hit, in globals (`g_mdlEntity`, `g_mdlHp`, `g_hitterRecNo`). Called at another time they answer for the last one.
* **The `BLT` functions depend on their order.** `BLTgetDamageValue` leaves the element and the roll for those behind it.
* **`SYSgetRandom` is the only source of [random numbers](../systems/rng.md) for scripts.**
* **A folder is asked with a word**: `SYSctlDeviceFolder("IS", …)`, `"SET"`, `"CLR"`, `"ISMAX"`, `"ISEQUIP"`. Most answers are texts or numbers; a text for a place is written `V<x,y,z>` and can be handed to a message as it is.
* `SYSgetArea` and `SYSgetCountry` are always 1 in the American version.

## How a class gets into Lua

The engine's binding (`src/engine/lua/`) can show any C++ class to scripts, with its fields taken from the [reflection](reflection-metadata.md). The game uses it for two: `be`, and `Bec`.

`beLuaWrapper::registerMethods` gives it four tables: names, the arguments of each function packed in bits, their number, and one C++ function that calls the right one by its number.

* A class names its base, which may be made later; it is joined to it then. A second class of the same name is ignored. The class with an empty name holds the global functions.
* `new(table)` makes an object, `cast(class, object)` turns it into another class. `cast` works only towards the derived class: the test the other way round was written twice the same.
* The six tables for names double when they are full and halve when they are half empty, but not while somebody is reading them.
* Values such as the present Lua state are kept for each thread.

| File | Holds |
| --- | --- |
| `LuaRegistration.cpp`, `odl/` | the classes `igLuaState` and `igLuaGlue` |
| `igLuaGlue.cpp` | values, functions, fields, classes |
| `igLuaState.cpp` | a state, its errors, values of a thread |
| `LuaDoFile.cpp` | `lua_dofile` |

## A compiled script

For whoever reads one without the tools (`scripts/lua_dump.py`). It begins with 21 bytes:

```
1B "Lua" 40        version 4.0
01                 small end first
04 04 04           size of int, size_t, instruction
20 06 09           bits of an instruction, of its operation, of B
08 + 8 bytes       size of a number, and one to test with
```

Then the main function, and in it, the same way, every inner one:

```
name of the source     length and text ("=(none)" everywhere)
first line, number of arguments, takes more?, size of the stack
local variables        name, from, to
lines
constants              texts; numbers; inner functions
instructions
```

An instruction has the operation in its lowest 6 bits. Above it is one number of 26 bits, or B with 9 bits and A with 17. **A signed number is stored with 33,554,431 added**, and a jump goes to the next instruction plus that number. Subtracting one more or less makes every whole number in the script wrong by one, and jumps seem to need a
correction.
