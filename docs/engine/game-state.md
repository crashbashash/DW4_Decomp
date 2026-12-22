# Finding values in the running game

Where the most wanted values are while the game runs (American version). How to read memory, and what goes wrong, is in [testing](../../testing/tools.md).

Two kinds of address: a **global** has the same one always. An **object** is made anew with each stage or saved state, so follow the pointers each time and never write its address down.

| Wanted | Where |
| --- | --- |
| player's model `m` | `*(*(0x56df40) + 0x84)`; not there in the Terminal's gate menu |
| its node in the scene `n` | `*(m + 0xe0)` |
| **player's position** | `n + 0x50`: x, y, z as `float` |
| player's work `w` | `*(m + 0xe4)` |
| direction | `w + 0x84`, in radians; 0 looks along +z, more turns toward +x |
| table of story flags | `*(*(*(0x5875e0) + 0xdc) + 0x10)`, one byte for each flag, 1,024 |
| the managers | `0x58a1b8` `g_beSystem`, `0x58a1c0` `g_beMessenger`, `0x58a1c8` `g_matCtrl`, `0x58a1d0` `g_beDemoManager`, `0x58a1d8` `g_be` |
| the messenger's last answer | `*(*(0x58a1c0) + 0x10)`: the list of whole numbers at `+0x14`, that of objects at `+0x28`; a list's entries are at `*(list + 0x10)` |

## HP, MP and the other values of a player

They are records with names in the [game RAM](game-ram.md): `HP`, `MHP`, `MP`, `MMP`, `EXP`, `TSUYOSA` (strength), `MAMORI` (defence)… Of 24 bytes each, the value is at `+8` and the pointer to its description at `+4`; the description contains the name. Search for the pointer to find the record: for `MP` it is `0x69a4e4`, and the value is the
next word.

Writing a value there works. But values are copied, for example by recalculating after an item, and the display has copies of its own. **Changing the copy for the display changes only the number on the screen**, until the next time it is refreshed.

## The model of a script

`0x58a1e0` to `0x58a220` are what the script functions `MDL…`, `BLT…` and `BLP…` read ([scripts](script-engine-lua.md)):

| Address | |
| --- | --- |
| `0x58a1e0`, `0x58a1e4`, `0x58a1f4` | the model, its number, the number of its row in the database |
| `0x58a1e8` | its matrix; position at `+48` |
| `0x58a1ec`, `0x58a1f0` | highest and present HP |
| `0x58a1fc`, `0x58a204`, `0x58a20c` | the bullet's kind; who shot it |

They are set for each call of a script and belong to whichever model was last: often an enemy. In a quiet moment they changed between two models from frame to frame. **They are not the player's values.**

## Moving the player

Write the position at `n + 0x50`. The game copies it everywhere from there, and the player can walk on. The other copies do nothing or are written over: those in the enemies' data, in messages, and the matrix of `0x58a1e8`, which only says where the model was last *placed*. Writing that one can leave the player unable to walk until the state is
loaded again.

To turn the player, write the angle at `w + 0x84`. It is taken over because it differs from the one at `w + 0x9c`; writing both the same does nothing.

**Stay within the part of the stage that is loaded.** A jump of 300 units into another part made the game load for ever. Walk over the border and jump again.

Where the game puts the player itself: a stage's points (`PLAYERPOINT`) are a list of positions, 12 bytes each.

## Finding an unknown value

Pause, read the memory, let the value change by a little, pause, read again, and keep what changed as it should. For a position: walk one step *in the open*; against a wall nothing moves. Keep only four words with 1.0 as the last, or matrices of turning models drown the result. Leave out `0x100000` to `0x554b00`, the program itself.
