# The load and save screens

What the player sees between the title and the lobby, and when saving in the game: joining, new or old character, the Digimon, the name, the memory card, the save area and the difficulty. Up to four players do this at the same time,
each with their own set of screens.

| Class | Does |
| --- | --- |
| `beNDMWLoadCtrl2` ([source](../../src/game/beNDMWLoadCtrl2.cpp)) | the frame: starts the card utility, lets the players choose, hands the result to the game data, changes the stage |
| `beNDMWLoadCtrl2CommonIntf` (same file) | what all players share: who may use the card, the save data read so far, the steps of a card job |
| `beNDMWLoadIntf2` ([source](../../src/game/beNDMWLoadIntf2.cpp)) | the load screens of one player |
| `beNDMWSaveIntf` ([source](../../src/game/beNDMWSaveIntf.cpp)) | the save dialogue of one player, with the same screens |

The card itself is in the [save card API](save-card-api.md), what is stored in the [save format](../systems/save-format.md).

## One player's screens

`GENERATE` builds the screens once, as records with names in the player's list; each finds the others by name (`CTRL`, `SELSLOT`, `NAMESEL`, `DATASELINTF`, `DIFFSELECT`, `MESWIN`, `DEGISTATECTRL`, `COMMDLCTRL`,
`TEXTORDER`, `COMMONINTF`). None runs by itself. The player's `updateRam` calls them every frame and reads their results.

It runs two things side by side:

- **the screen** (`_st0`): join; create or call; the Digimon; the name; the card's slot; the save area; the difficulty and the last question;
- **the card job** (`_sysStat0`): ask, check, create a file, read, format, with its own messages over the screen.

*Call Digimon* goes slot, save area, difficulty. *Create* goes Digimon, name, difficulty, and enters the character with `GAMEDATAINIT` and `GAMESTART`.

Cross confirms and circle goes back everywhere. A message is `(player << 16) | text`; where the console matters, `0x1000`, `0x2000` or `0x3000` is added for PlayStation 2, GameCube and Xbox. All three are in the code of this
version, and `_kindHard` chooses.

### The slot

Two slots, or a multitap with four entries in the first. The screen notices when a card or a multitap comes or goes and draws itself again. A slot without a card cannot be chosen.

### The save area

Four areas in two rows, the marked one with its Digimon above. The save dialogue uses the same class. When loading, an area another player has already taken is refused.

### The name

The letters are a grid of 30 rows: 0 to 3 wide Latin letters, digits and signs, 4 to 23 kana, 24 to 27 Latin again, 28 and 29 letters with accents. Rows are called *tate* and columns *yoko*.

| `_langID` | Rows | Longest name |
| ---: | --- | ---: |
| 0, Japanese | 0 to 23 | 6 |
| 1, English | 0 to 3 | 8 |
| 2, probably European | 24 to 29 | 8 |

`init` always sets 1. The cursor's place is remembered for every letter of the name, so erasing one puts the cursor back where it was. Erasing the first letter gives up. After each letter the next place is set to zero, and
with the eighth that write lands behind the name, in bytes nobody reads.

### The difficulty

`hostLoad.lua` looks at two story flags of the character, 77 and 711, and sends the number of rows: none, two or three. With none the screen is left out.

## Taking turns

Only one player can use the card at a time. `startUtilFor` puts that player into a job and lets the others wait; they look again after a countdown. A job is a chain of steps. Each `step...` function is called every frame until it returns 1 for done or 2 for
failed, and keeps its place in one of the four numbers `_sysStat0` to `_sysStat3`, so steps can call steps.

When a card is pulled out, `updateCutConnect` marks every player whose data came from it.

## Saving in the game

`beNDMWSaveIntf` asks whether to save, then where, then writes, and asks whether to go on. When all players are ready, the first player's START ends it; circle takes a player's readiness back. If the first player has no data yet, it gets a
standard player with the name `でばっくん` ("debug-kun").

## Data

- `DegiSaveRecord` is one character as it is stored. `beNDMWDegiData` turns it into the [game data](game-ram.md) and back. Items are stored as numbers and made anew on loading ([items](../systems/items.md)).
- `playerName[0]` is `0xFFFF` once the name has been turned into Unicode.
- `g_playerModelRow` has, for each of the 16 forms, the name of the player's model and the two sequences of its face window. The models on the select screen are in `g_starterSelectModelNames`.
- `g_loadMessageTable` has the lines of each message and the number for the script (`txt_mem.lua` or `txt_Tar.lua`) that writes the text.

## Reproducing the code

- `beNDMWLoadIntf2::updateRam` is defined near the top of the file, before the functions it calls. With bottom-up inlining they would otherwise go into it, and retail calls them. The compiler still writes it at its own place.
- `updateCutConnect` reaches the card utility through a `const` function. The compiler does not join a read through a `const` object before a loop with the one inside it, which is why retail reads the list twice.


## Open questions

- `refreshSlotMarks` compares its argument with the entry on the screen, but the save dialogue gives it the number of the slot. The two agree only without a multitap. Whether retail shows a wrong mark has not been tested.
- What `_closeKind` 1 of the status window means to the player.
