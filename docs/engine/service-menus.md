# Who opens the status screen and the shops

`beNDMWStatus` ([beNDMWStatus.cpp](../../src/game/beNDMWStatus.cpp)) opens the status screen and every shop. The scripts reach it by [messages](messenger.md) to `SUBWND`. It holds one window at a time, the root of
a [window tree](windows.md).

## The modes

| Mode | Name | Root window |
| ---: | --- | --- |
| 0 | `STATUS` | `beNDMWStatusCtrl00` |
| 1 | `XDATA` | `beNDMWShopCtrl00` |
| 2 | `LABO` | `beNDMWShopCtrlDigilabo` |
| 3 to 9 | `BANK`, `CNOS`, `DISK`, `WPU`, `APU`, `CHIP`, `JUNK` | `beNDMWShopCtrl00` |
| 10 | `CARD` | `beNDMWShopCtrlA0` |

A mode is not tested. An unknown one leaves no window and goes wrong.

## Commands

| Command | Does |
| --- | --- |
| `GENERATE` mode, player | opens, when nothing is open; freezes the models, the enemy generators, the sound and the messenger |
| `REMOVE` | tells the root to close. When there is none yet, it sends itself the command again later |
| `UPDATE` player | writes the player's values to the status texts and remembers them |
| `ONPREVIEW` player | shows the present values, blue where they are higher than the remembered ones and red where lower |
| `OFPREVIEW` player | shows the remembered values again and puts HP and MP back |
| `GETSHOPDATA` mode | gives the stock of `WPU`, `APU`, `CHIP` or `JUNK`; for `JUNK` also the sum donated |
| `ISRUN` | whether a menu is open |

A preview works by really changing the equipment: the shop puts the item on, sends `RECALCPLAYER` and `ONPREVIEW`, and takes it off again. Only HP and MP are put back by `OFPREVIEW`; the shop restores the
rest.

## Opening and closing

On opening, the money of all players in the game is cut to 9,999,999 bits and 9,999 X-Data. Every mode but `STATUS` stops the music and plays `RM_NSHOP`. `STATUS` hides the two layers `WN00` and `WN01`.

On closing, everything is unfrozen and HP and MP of all players are written anew. Then:

- `CARD` goes to the stage `stagML12`, unless the game is about to restart;
- the shops run `shopexit.lua`.

`CARD` is also opened from the character selection, by [`entry0808/chunk0004`](../../lua/00-title-menus/05-character-select-1_e808/004-layer-setup-camera.lua), as the way back to the central area.

## The stock

The stock is made when a menu opens and its list is empty, so it stays until the memory of the menu goes. **It follows the first player**, not the one who opened the shop. A list has 36 places, the columns `00` to
`35` of one row of the database:

| Mode | Table | Row | Empty place |
| --- | --- | --- | --- |
| `WPU` | `shopWeapon` | the Digimon's block of 25 rows, plus the level step, at most 24 | stays empty |
| `APU` | `shopArmor` | the level step, at most 29 | the first twelve become blue armour of number -1, a slip of retail; the others stay empty |
| `CHIP` | `shopChip` | the level step, at most 29 | stays empty |
| `JUNK` | `shopJunk` | the step of the donated sum | is left out |

- The level steps begin at 10, 17, 22, 27, 32, 37, 42, 47, 52, 61, 68, 73, 78, 83, 88, 93, 98, 103, 108, 113, 118, 128, 138, 148, 158, 168, 178, 188 and 198.
- The donation steps begin at 1,000, 6,000, 26,000, 86,000, 206,000, 456,000, 956,000, 1,956,000 and 3,956,000 bits. Below the first there is no stock.
- With two or more players, `WPU` takes the block at row 150 whatever the Digimon is. Alone, the block depends on the form (`DIGIMONNO`): 25 for 1, 4 and 12; 50 for 2, 7 and 14; 75 for 3 and 9; 100 for 6 and 10;
  125 for 8, 11 and 13; 0 for the rest.
- Weapons and armour get a random revision and pockets by the first player's level ([items](../systems/items.md)).

## Open questions

- Whether anything but the shops sends `ONPREVIEW`.
