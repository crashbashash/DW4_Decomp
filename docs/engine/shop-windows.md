# Shop windows

[beNDMWShopCtrl00.cpp](../../src/game/beNDMWShopCtrl00.cpp) holds the windows of the shops, the bank, the card shop and the Digilab. How a window opens, waits for its children and closes is in [windows](windows.md); who opens the
first one is in [service menus](service-menus.md). Messages in a message window are numbers of `txt_shop.lua`.

## Classes

| Class | Entry | Service |
| --- | --- | --- |
| `beNDMWShopCtrl00` | modes 1, 3 to 9 | Root: titles, then the service window for the entry code |
| `beNDMWShopCtrl10` | 1, and any other | XDATA |
| `beNDMWShopCtrl30` | 3 | BANK |
| `beNDMWShopCtrl40` | 4 | CNOS |
| `beNDMWShopCtrl50` | 5 | DISK |
| `beNDMWShopDevice` | 6, 7, 8 | WPU, APU and CHIP shops |
| `beNDMWShopJunk` | 9 | JUNK |
| `beNDMWShopCtrlA0` | mode 10 | CARD |
| `beNDMWShopCtrlDigilabo` | mode 2 | LABO |
| `beNDMWShopCtrlA1` |  | CARD: one player's card menu |
| `beNDMWShopCtrlA2` |  | CARD: opening booster packs |
| `beNDMWShopCtrlEvolve` |  | LABO: Digivolution list |
| `beNDMWShopCtrlEditBit` |  | Bit amount entry (bank deposit/withdraw, junk donation) |
| `beNDMWShopCtrlSell` |  | Sell menu: devices or disks |
| `beNDMWShopCtrlDeviceSell` |  | Device buy-back list |
| `beNDMWShopCtrlDiskSell` |  | Disk buy-back list |
| `beNDMWShopCtrlSales` |  | Shop stock list (WPU/APU/CHIP/JUNK) |
| `beNDMWShopCtrlXdataChip` |  | XDATA ability-chip upgrades |

## Root and services

- **Root** (`beNDMWShopCtrl00::update`): state 0 opens `beNDMWShopTitle00`, `beNDMWStatusTitle01`..`03`
  and `beNDMWShopTitle01` (bound with the entry code). Once `i_messwn` has finished `SQ_STOPEN` it
  opens the service controller for `_entCode` and waits for it to close; the close state sends
  MODELCTRL `i_bgclear` OFFREEZE.
- **XDATA** (`beNDMWShopCtrl10::update`): stat upgrades or chips, [below](#paying-with-x-data).
- **BANK** (`beNDMWShopCtrl30::update`): deposit or withdraw devices (a `beNDMWStatusCtrlD0` list moving
  items between DEVICEFOLDER, at most 36, and BANKDEVICE, at most 96) or bits (`beNDMWShopCtrlEditBit`,
  moving BIT and BANKBIT).
- **CNOS** (`beNDMWShopCtrl40::update`): re-rolls a device for 300 bits. The device's level picks a band
  (40/100/200/300/400/above), its kind the database (`coweapon`, `coarmor1`, `coarmor2`); `genrand() %
  10000` walks the band's RATE column and the row's ID becomes the device's `_recNo`.
- **DISK** (`beNDMWShopCtrl50::update`): buy consumable disks (ten `conItem` rows, a stack holds at most 9;
  `beNDMWShopCtrl50::showQuantity`/`hideQuantity` show quantity and total) or sell through
  `beNDMWShopCtrlSell`.
- **WPU/APU/CHIP** (`beNDMWShopDevice::update`): menu 1650/1750/1850; buy opens `beNDMWShopCtrlSales`
  with the entry code, sell opens `beNDMWShopCtrlSell`.
- **JUNK** (`beNDMWShopJunk::update`): SUBWND GETSHOPDATA 9 supplies the stock and the lifetime donation
  total. Donating (EditBit mode 2) adds to GAMERAM COUNTER[1]; crossing one of the thresholds 1,000 ..
  3,956,000 runs `junkexit.lua` / `stagML13.lua` and ends the visit. Buying opens `beNDMWShopCtrlSales`.

## Lists, selling and chips

The buy-back and stock lists show twelve rows per page. `updatePageCount` sets `_maxPage`,
refills the decide list (one bool per row: false greys a row out) and returns the rows on the page;
`refreshText(rows, description)` writes the rows (name, price, page digits) and the
highlighted item's TXT. Page turns go through the list window's paging virtuals (shared with `beNDMWListCtrl`) and put the `beNDMWWindowSelect` into its reload state. The row pointer model
`i_stcursor04` plays `SQ_OPENnn` for the row (`beNDMWShopCtrl50::moveRowCursor`,
`beNDMWShopCtrlSell::moveRowCursor`, `beNDMWShopCtrlSales::moveRowCursor`).

- **Sell** (`beNDMWShopCtrlSell::update`): greys out devices or disks when the player has none to sell,
  then opens `beNDMWShopCtrlDeviceSell` or `beNDMWShopCtrlDiskSell`. Selling adds the KAITORI price to
  BIT (capped at 9,999,999) and removes the device, or reduces the disk stack.
- **Sales** helpers: `beNDMWShopCtrlSales::canPlayerUse` (chips always; weapons when the Digimon's bit is
  in SOUBI and its SKILL level reaches SKILLPOINT; armour when LEVEL reaches LVPOINT) and
  `beNDMWShopCtrlSales::previewSelected`, which stashes the equipped items
  (`beNDMWShopCtrlSales::stashEquipment`), equips the item, sends RECALCPLAYER and SUBWND ONPREVIEW, then
  restores them (`beNDMWShopCtrlSales::restoreEquipment`).

## Paying with X-Data

**Stat upgrades.** The seven values TSUYOSA, MAMORI, KASHIKOSA, SEISHIN, SUBAYASA, MHP and MMP can be raised by one step. The counters in `UPCNT` are 2 to 6 for the first five, then 0 and 1. A step
costs one X-Data for every started 5 points above 45, at most 400. The arithmetic goes wrong below 45: a value from 36 to 39, or exactly 45, costs nothing, any other low value costs 1. The
price is refused at 9,999 points (99,999 for MHP and MMP).

The price is worked out again when the player confirms, from the values of that moment, but nothing is tested a second time. The same holds for chips. Paying refills HP and MP.

**Chips.** Raising a chip means giving it the next record number; the levels of one chip follow each other in the database. The price is `NEXTX` of the present record, and -1 there means the last level. The
preview raises the number for a moment and puts it back.

The numbers of the texts are the same in both hub packs (entries 824 and 828 of `NDMW.AFS`): the two `txt_shop.lua` differ only in the numbers of the fonts. `testing/test_xdata_script_retail.py` checks
the script's bytecode.

## Card shop and Digilab

- **CARD** (`beNDMWShopCtrlA0::update`): opens the account window and player titles, then a player picker;
  each player gets a `beNDMWShopCtrlA1`. A1 offers booster packs (`beNDMWShopCtrlA2`, entry code = packs
  held, disk record 10) and the album: 50 cards on 9 pages of 6 (`beNDMWShopCtrlA1::showFirstAlbumPage`,
  `showAlbumPage`, `closeAlbumPage`); owned cards show their CARDINFO model, others the blank
  `j_shcard00`. A2 deals three cards, each by a 0..999 roll against the running KAKURITSU sum, sets
  CARDLIST and colours the name by RARE.
- **LABO** (`beNDMWShopCtrlDigilabo::update`): snapshots the party (`snapshotParty`), then offers
  Digivolution (`beNDMWShopCtrlEvolve`), equipment (`beNDMWStatusCtrlEquip`) and a player switch. On
  leaving, a changed party (`hasPartyChanged`) disables soft reset and runs `demo_digilab.lua`.
  Evolve lists the shinka entries eight to a page (`beNDMWShopCtrlEvolve::refreshText`) and
  `beNDMWShopCtrlEvolve::applyEvolution` keeps the current stats as the base, switches the model,
  re-equips the strongest weapons and empties the four item slot lists.
- **EditBit** (`beNDMWShopCtrlEditBit::update`): a seven-digit entry; the limit is the carried or banked
  amount, bounded so neither side exceeds 9,999,999 (999,999,999 for junk donations).

## Reproducing the code

- The search for a child window (`FIND_CHILD`) is a macro, because its index has to be the function's own local, and it reads `_subWindow` in two different ways. The compiler keeps one load where both reads look alike;
  retail has two.
- A literal truth value appended to a list goes through a `const bool &`, so each one is a byte of its own in the data.
- A disk's number is read through a `const` function. As a second read of the field it would change the order of the operands.
- `hasPartyChanged` passes the smart pointers themselves to its helpers, which keeps the count read again on every pass.

## Open questions

- What each message says is concluded from where it is used.
