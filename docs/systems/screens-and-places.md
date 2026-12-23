# What the player sees: controls, screens, places

The words and rules the game shows its players. Buttons and screens are from the American manual and a guide
(GameFAQs, version 1.1 of March 2006, for the Xbox version) and were tried in the game; places, enemies and wrong texts are read from its files. A linked page has the rule from the program, and goes before the manual.

## Controls

| Button | In the world | In a menu |
| --- | --- | --- |
| left stick | walk; there is one speed | move the choice |
| direction buttons | nothing | move the choice |
| cross | attack | confirm |
| circle | jump | cancel |
| square | guard | |
| triangle | emergency: uses the strongest healing item | |
| L1 | open and close the window of the items | |
| R1 | open and close the window of the techniques | |
| R2 | open and close the window of the states | |
| START | the status screen | |
| SELECT, L2 | nothing | |

What the program does with each is in [the player's model](../engine/mdl-player.md#pad), how it reads them in [cursors and the pad](../engine/selectctrl.md#the-pad). Up to four players play on a multitap.

* **Slam:** hold guard and push the stick twice the same way.
* **Spiral attack:** turn the stick once round and press cross.
* A technique or an item: open its window, choose with up and down, press cross.

The guide's buttons are the Xbox's: A is cross, B circle, X square, Y triangle, the right trigger R1, the left L1.

## Screens

| Screen | Shows | Page |
| --- | --- | --- |
| title | Game Start, Option (camera near or far, light soft or hard) | [the title menu](../engine/title-menu-controller.md) |
| four numbered cards | a place for each player: *Create Digimon.* (Agumon, Veemon, Guilmon or Dorumon, then a name) or *Call Digimon.* (from a memory card) | [the load and save screens](../engine/load-screens.md) |
| the game | life, the Digimon's picture, level, MP, the place, the player's number, the three small windows | |
| status | the values below; equipment, folders, techniques | [the status screen's windows](../engine/status-list-windows.md) |

The status screen's values, and what the manual says of them ([how they grow](techniques.md#the-values), [what they do in a fight](combat-damage.md)):

| Value | By the manual |
| --- | --- |
| Strength | more damage with weapons |
| Defense | less damage from weapons |
| Wisdom | stronger techniques |
| Spirit | less damage from techniques |
| Speed | hits more often, is hit less often |
| Resist, four of them | less damage from fire, ice, lightning, darkness |
| Data | X-Data, which buys improvements |
| BITS | money |
| Next Level | experience still needed |

## The Home Server

| Who or what | Does |
| --- | --- |
| Terminal Area | the Gate Circle leads to the stages, the Heal Circle heals; a Digimon can be called here |
| Commander Room | Ophanimon gives the missions |
| Digi Lab | changes the form, exchanges and equips weapons, edits sockets |
| Appraiser | says what a `??????` is |
| Bank | keeps bits and items; every bank has the same account |
| X Data Keeper | makes a Digimon or a chip stronger for X-Data |
| Save Keeper | saves |
| Card Keeper | opens Booster Packs, shows the album |
| shops for weapons, armour, chips, disks | better goods with more players |
| Junk Shop | MetalEtemon's: gifts of bits open special goods |

Stages and scripts of these places: [the lobby](hub.md). Their windows: [the shops, the bank and the Digilab](../engine/shop-windows.md).

A Gate Disk used at a Security Hole leads back to the Emergency Gate, and the way between the two is not saved.

## Out in the stages

* **Treasure boxes** break and leave items or bits ([drops](drop-tables.md)). **Shrubs and rocks** break under a charge.
* **ID keys** come from an area's boss and open doors. Some doors and bridges appear only when all enemies of the place are beaten.
* **Who falls** goes back to the Home Server and leaves a Back-Up Chip with his bits and some experience. A Raise Disk or the technique Raise near the chip brings both back. There is one chip at a time ([what a death costs](combat-damage.md#what-a-kill-and-a-death-bring)).

## Places

The names are those the game shows while it loads: the place above, the world below. A stage's own name is never shown. The enemies are those of the stage's [generators](enemy-spawn-system.md)
on normal, the strongest one in bold; what a script places by itself is not among them. *MR* is a machine of the [MR series](enemy-data.md#who-is-where-in-the-table) with its number.

| World | Stage | Place | Enemies there |
| --- | --- | --- | --- |
| Death Valley | `stag0101` | Goblin Pass | Goburimon, Numemon, Ogremon |
| | `stag0102` | Abyss of Grief | Goburimon, Ogremon, **Blossomon** |
| | `stag0103` | Numenume River | Numemon |
| | `stag0104` | Doom Dome | Goburimon, Kokatorimon |
| | `dng101` | Humid Cave | Numemon, Sukamon, **Blossomon** |
| | `dng102` | Cliff Dungeon | Numemon, Sukamon, Ogremon, MR 1, **Mammothmon** |
| | `dng103` | Dome Base | Sukamon, Ogremon, MR 1 |
| | `stagBS01` | Apokarimon Space | **Apocalymon** |
| | `stagGF01`, `02`, `04` | Guard Room, Rotating Hall, GobGob Room | Goburimon |
| | `stagGF03` | X Digimon Lab | **MR 4** |
| Dry Land | `stag0201` | Mummy Desert | Mummymon, MR 2, Tyrannomon |
| | `stag0202` | Grief Wasteland | Mummymon, MR 2, Tyrannomon, Arukenimon, **SkullGreymon** |
| | `stag0203` | Train Line | MR 1 and 2 |
| | `stag0204` | Station X | MR 2, Mummymon |
| | `stag0205` | Power Plant | none from a generator |
| | `dng204` | Sand Labyrinth | Mummymon, Minotarumon, **SkullGreymon** |
| | `dng205` | Ancient Ruins | Mummymon, Minotarumon, Pharaohmon, MR 1 and 2, **Scorpiomon** |
| | `dng206` | Virus Lab | Minotarumon, Pharaohmon, MR 1 and 2 |
| | `stagBS02` | Demon Shift | **MaloMyotismon** |
| Venom Jungle | `stag0301` | Gekogeko Land | Otamamon, Gekomon, Tortomon |
| | `stag0302` | Mangrove Forest | Otamamon, Gekomon, Tortomon, **ShogunGekomon** |
| | `stag0303` | Venom Swamp | MarineDevimon |
| | `stag0304` | Dread Note | MR 1 and 2 |
| | `dng307` | Geko Path | Otamamon, Gekomon, **ShogunGekomon** |
| | `dng308` | Vine Tunnel | Otamamon, Gekomon, MR 2 and 3, **MR 4** |
| | `dng309` | Vein | Otamamon, Gekomon, MarineDevimon, MR 3, **Diaboromon** |
| | `dng310` | Dread Bridge | Otamamon, Gekomon, MarineDevimon, MR 3 |
| | `stagBS03` | Hades Obelisk | **Lucemon** |
| Machine Pit | `stag0401` | Battle Arena | MR 3, Infermon, Megadramon |
| | `stag0403` | Mechanical Core | MR 3, Infermon, Megadramon |
| | `stag0404` | Core Area | MR 3, Infermon, Imperialdramon |
| | `dng411` | Mecha Nest | Megadramon, Infermon, Raremon, **MR 5** |
| | `dng412` | Electro Mine | Megadramon, Infermon, Raremon, MR 4 and 5, **LordKnightmon** |
| | `stagBS04` to `06` | Zone X | the last fight's three stages, with MR 4 in the first |

Without enemies:

| World | Stage | Place |
| --- | --- | --- |
| Home Server | `stagML02` | Commander Room |
| | `stagML11`, `stagIS13` | Terminal Area |
| | `stagML12` | Main Lobby: Central Area |
| | `stagML13` | Main Lobby: Shop Area |
| | `stagIS11`, `stagIS12` | Central Area |

The quest dungeons `dngq1` to `8` are Barbarian Cave, Undead Yard, Forbidden Shrine, Captive Dungeon, Trader Hall, Dungeon of Doom, Item Road and Cursed Dungeon ([the quests](digivolution-and-sidequests.md#quests)).
`stagIS07` to `IS10`, `stagIS20` (the ending) and `stagML14` show no name. `stagIS10` is the title. Which scripts belong to which stage: [the folders of `lua/`](../engine/lua-tree-layout.md).

The guide has other names for some places: Storm Train for the Train Line, Goblin Fortress for `stagGF01` to `04`, Black Core for the last areas of the Machine Pit.

## Texts that are wrong

Five blunt weapons say *Skill Bash* in their description, in all their grades: Dbl Axe, Rage Hammer, Hekatoncheir, Fang Smasher and Meteor Force. The column `SKILL` of the [database](items.md#the-databases) decides, and there they are 0, blunt.
