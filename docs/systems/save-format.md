# The save file, byte by byte

A save on the PS2 memory card is a folder `BASLUS-20836savedata` with three files: `icon.sys` (964 bytes), `icon1.ico` (34,156 bytes) and the save itself, `BASLUS-20836savedata`, 81,920 bytes. How the game talks to the card is in [the card's API](../engine/save-card-api.md).

The save has two copies of the same 40,960 bytes. Each begins with the sum and the version. Then come four areas of 8,192 bytes, one for each save box on the screen, with a character each (`beNDMWLoadSlotPlayer::writeToBuffer`), and zeros to the end. The table
shows the first area. The others are the same, `0x2000`, `0x4000` and `0x6000` further on:

| Offset | Size | |
| --- | --- | --- |
| `0x000` | u32 | sum of all following 32-bit words of the copy, so of all four areas (`beSaveApi::checksum`) |
| `0x004` | u32 | version, 4 |
| `0x008` | u8 | `ISUSE`: 1 for a save in use |
| `0x00c` | u32 | `UNIQUE`: the save's number |
| `0x010` | 32 bytes | `DIGIMONNAME`: the form's file, `p_dorumon` |
| `0x030` | 32 bytes | `PLAYERNAME`: UTF-16, the wide forms of the letters |
| `0x050` | 5 u32 | level, HP, full HP, MP, full MP, only for the load menu |
| `0x064` | u32 | X-Data |
| `0x068` | u32 | bits |
| `0x06c` | 36 u32 | `DEVICEFOLDER`: the [items](items.md#an-item-as-a-number) carried |
| `0x0fc` | 12 u32 | `DISKFOLDER`: a number for each kind of disk, with the count in bits 16–19 |
| `0x12c` | 52 bytes | `CARDLIST`: the cards collected |
| `0x160` | 96 u32 | `BANKDEVICE`: the items in the bank |
| `0x2e0` | u32 | bits in the bank |
| `0x2e4` | 3 u32 | the three weapons. This and the next five rows are places in the device folder, -1 for none |
| `0x2f0` | 5 u32 | the weapons' sockets |
| `0x304` | u32 | the core |
| `0x308` | 5 u32 | the core's sockets |
| `0x31c` | u32 | the board |
| `0x320` | 1,024 bytes | `BASE_FLAG`: the [flags](flags/flag-map.md), 1 for set |
| `0x720` | 12 bytes | `BASE_FLAGFOLDER`: the [key items](critical-path.md#key-items) |
| `0x72c` | 16 u32 | `BASE_COUNTER`: counters; 1 is what the junk shop was given |
| `0x76c` | 16 bytes | `BASE_ISUSE`: the [forms](digivolution-and-sidequests.md#the-forms) the player has |
| `0x77c` | 16 u32 | `BASE_LEVEL`, for each form |
| `0x7bc` | 16 u32 | `BASE_EXP` |
| `0x7fc` | 16 x 9 u32 | `BASE_SKILL`: the [skills](techniques.md#skills) |
| `0xa3c` | 16 x 11 u32 | `BASE_UPCNT`: the [power-ups](techniques.md#the-values) |
| `0xcfc` | | zeros to the end of the area, at `0x2008` |

`beNDMWDegiData` turns it into the [game's values](../engine/game-ram.md) and back.

Not in the file: the place where one saved, the difficulty, the playing time, and the values of the character. Strength and the like are computed from form, level and equipment.

## Changing a save

Write the same into both copies and compute both sums. The game takes the first copy whose sum is right, and puts its own version number in before it adds up, so another version counts as damaged. The game believes level, experience, items and bits as they are; bits above 9,999,999 show as that number. A new level counts from the next experience on for its experience, so set both ([level](techniques.md#level)). Flags have a copy for the difficulty, without which a
change is lost on loading ([flags](flags/flag-map.md#what-a-load-does)). An item's number is not checked, and a [wrong one](items.md#an-item-as-a-number) crashes the game.

## Making a memory card

A card image that is right by the book can still be refused, though the console's own browser shows it. What the game looks at:

* the times in the folder's entries, creation (`0x08`) and change (`0x18`). They must be valid as written by a console: `0, second, minute, hour, day, month, year (16 bits)`. Invented dates were refused, those of a real card work;
* the word at `0x14` of the folder's `.` entry, which must be the folder's own first cluster. With 0 the game finds no save.

A layout that works, in clusters behind the start of the data: root 0–1; the folder 2, 3 and 118; `icon1.ico` 4–37; the save 38–117; `icon.sys` 119. The table marks free with `0x7fffffff`, the end with `0xffffffff` and a link with `0x80000000 | next`. The folder's own `.` entry has length 0.

Not looked at: the contents of page 1, the backup block, table entries behind the last cluster that can be used, and the error codes of erased pages.
