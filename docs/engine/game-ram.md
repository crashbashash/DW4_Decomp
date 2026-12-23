# The players' data in memory (`beNDMWGameRam`)

`Gap::Bec::beNDMWGameRam`, a `beBaseInfoManager` (messenger name `GAMERAM`) holds the run-time game state: one common data list
shared by all players and one player data list per player (four). The flags, key items and counters of the common list are the first player's own. Each list is a list of named
data objects (`beDataObjInt`, `beDataObjIntList`, …) built from a static layout. The save file stores the `BASE_*` arrays of these lists ([save format](../systems/save-format.md)).

## Members

[beNDMWGameRam.cpp](../../src/game/beNDMWGameRam.cpp):

| Member | Does |
|---|---|
| `beNDMWGameRam::buildDataList` | appends one named data object per layout row to a list |
| `beNDMWGameRam::resetPlayer` | rebuilds a player's data list (player 0 also rebuilds the common list): `BASE_LEVEL` 1, `BASE_SKILL` 1, twelve disks, in the USA version `BASE_FLAG[960]` ([what it does](../systems/dev-stage-debug-menu.md)) |
| `beNDMWGameRam::begin` | creates the two list holders and resets the four players |
| `beNDMWGameRam::end` | empties both lists |
| `beNDMWGameRam::prepare` | releases the eight cached database objects |
| `beNDMWGameRam::appendInfo` | creates the `gameram` info and its ram record and registers it as receiver of `GAMERAM` |
| `beNDMWGameRam::findSpecies` | species row whose `MODEL_NAME` in the `shinka` database is the given model, else 0 |
| `beNDMWGameRam::selectSpecies` | makes a species current: `DIGIMONNO`, `DIGIMONNAME`, and `LEVEL`, `EXP`, `SKILL`, `UPCNT` from the `BASE_*` arrays; player 0 also shares its flags and counters with the common list |
| `beNDMWGameRam::storeSpecies` | the reverse: current values back into the `BASE_*` arrays |
| `beNDMWGameRam::giveInitialWeapons` | replaces `DEVICEFOLDER` with the species' `INI_WEAPON1`–`3` |
| `beNDMWGameRam::equipWeapon` | refills `POWERSOCKET`/`POWERSOCKETNAME` from the weapons in `DEVICEFOLDER`; with `strongest` set it equips only the strongest weapon the species can use |
| `beNDMWGameRam::hasUsableWeapon` | whether a carried weapon fits the species (`SOUBI` mask) and its skill level (`SKILLPOINT`) |
| `beNDMWGameRam::joinPlayer` | enters a player with a model: species, weapons, stats, `ISUSE`, `BASE_ISUSE`, and the `NINZU` count |
| `beNDMWGameRam::joinPlayerWithName` | joins and sets `PLAYERNAME` from text converted by the font |
| `beNDMWGameRam::joinPlayerWithUnicodeName` | joins and sets `PLAYERNAME` from a unicode object |
| `beNDMWGameRam::leavePlayer` | clears `ISUSE` and recounts `NINZU` |
| `beNDMWGameRam::changeHp` | HP by delta or to an absolute value, clamped to `MHP`, and the `hpmt`/`hpnm` gauges |
| `beNDMWGameRam::changeMp` | MP by delta and the `mpmt`/`mpnm` gauges |
| `beNDMWGameRam::add…Bonus` | add an item field of the `POWERSOCKET`, `POWERPOCKET`, `MAINSLOT`, `MAINPOCKET` or `SUBSLOT` items to a total |
| `beNDMWGameRam::calcMaxPoints` | `MHP` or `MMP` of a species from its `*_INI`/`*_GROW` columns and the level band, at most 99,999 |
| `beNDMWGameRam::calcAttribute` | one of `STR`, `AC`, `INT`, `MND`, `DEX` the same way, at most 9,999 |
| `beNDMWGameRam::recomputeStats` | every derived stat of a player, optionally with equipment, chip and skill modifiers |
| `beNDMWGameRam::findTechniqueRow` | the row of a technique, by its base number in `WAZALIST`. A technique the player does not have leaves the caller's variable as it was, and no caller tests for that |
| `beNDMWGameRam::collectNearbyNonzeroHp` | the members of a group nearer than 30 to a point whose HP are not 0 |
| `beNDMWGameRam::onMessage` | answers the [messages](#messages) |

## Reading and writing a value

A value is found by its name, a text such as `LEVEL` or `POWERSOCKET`.

1. Ask the [messenger](messenger.md) for the list: a message to `GAMERAM` with `GETCOMMON` or `GETPLAYER1` to `GETPLAYER4`. `bePlayer_GetStruct` does this for the script functions; its argument is the player's
   number plus one, and 0 is the common list.
2. Call the list's `searchInt`, `searchIntList` or one of the six others with the name.
3. Read or set `_data` of the object that comes back.

All eight run the same search and only cast its result. A name that does not exist gives null, and a name of another type gives an object of the wrong type; the
callers test neither. The list is searched from its start each time, one text comparison after the other.

Setting a value changes nothing else. `recomputeStats` works the derived values out again.

## Messages

`beNDMWGameRam::onMessage` answers what is sent to `GAMERAM`:

| Message | Does |
| --- | --- |
| `GETCOMMON`, `GETPLAYER`, `GETPLAYER1` to `GETPLAYER4` | hands over a list |
| `GAMEDATAINIT` | an empty player |
| `GAMESTART`, `GAMEREMOVE` | a player joins, leaves |
| `BASE2CURRENT`, `CURRENT2BASE` | takes the values of a form, puts them back |
| `RECALCPLAYER` | works the derived values out |
| `ADDHP`, `ADDMP` | adds to HP or MP, with or without the healing effect |
| `CTRLPLAYER` | sets or adds experience, asks for HP and MP |
| `CTRLITEM` | gives, takes and asks for devices, disks, key items (`FLAG`) and bits |
| `WEAPONEQUIPCHECK`, `WEAPONEQUIPSTRONG` | whether a weapon can be used; takes the strongest in hand |
| `FIGHTCALC` | the 22 [rules of a fight](../systems/combat-damage.md) |
| `BKCHIPBITEXP` | puts the bits and experience of a fallen player into his [backup chip](../systems/combat-damage.md#what-a-kill-and-a-death-bring) |
| `DEADRESTART` | fills the HP and MP of all who play |
| `DISPFIGHTDATA` | a switch from development |

### If you change `onMessage`

It is the largest function of the game, 41,864 bytes, and most of it is `FIGHTCALC`. A change in one rule can move registers in all the others: `this` stays in `s4` only as long as no case keeps too many values alive at once. When the function no longer matches and the instructions of your rule are right, look there:
`tools/dispatcher/regalloc_trace.py` shows the compiler's choice and which case is to blame ([register allocation](register-allocation.md)). Because of its size the compiler does not put a function called by an inline function in place there.

## Data layouts

`g_commonDataLayout` and `g_playerDataLayout` are tables of `DataLayoutEntry` rows (type,
element count, name) ending in type `-1`. The type selects the data object: 0 int, 1 int list,
2 bool, 3 bool list, 4 string, 5 string list, 6 object list, 7 float list. Lists are sized to the
row's count and filled with 0, false or an empty string. `resetPlayer` then sets `BASE_LEVEL` and `BASE_SKILL` to 1 for all 16 species.

## Growth

`MHP`, `MMP` and the five attributes grow by level band. `g_growthBandMaxLevel` holds the band
upper levels and `g_growthBandStartLevel` their first levels; a stat is the `UPCNT` bonus plus
`ini + grow * (base[band] + rate[band] * (level - start[band])) / 100`, with
`g_pointGrowthBandBase`/`Rate` for HP and MP and `g_attributeGrowthBandBase`/`Rate` for the
attributes. The column names come from `g_attributeInitialFields` and `g_attributeGrowthFields`.

## Open questions

- `getInfoMeta` returns 0, although the class has an info class, `beNDMWGameRamInfo`.
