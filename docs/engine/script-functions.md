# What the scripts' functions and names mean

For whoever reads or changes a script in `lua/`: every function of `be:` in a line, then the messages, sequences, hits and names that come up again and again. How to read a script at all: [the game's scripts](../../lua/README.md). How a script reaches the program: [the scripts' engine](script-engine-lua.md).

Players are numbered 0 to 3, times are frames (60 a second), and a question is answered with 1 (yes) or 0 (no) unless something else is said.

## Functions

The number in the last column is how often the scripts call it; "-" is never.

### Messages and scenes

| Function | Does | Calls |
| --- | --- | --- |
| `sd(group, name, number, message, value, delay)` | sends a [message](messenger.md) now, or `delay` frames later. The value may be left out, and the delay may stand in its place. A name of `nil` is any, a number of -1 all, -2 a copy that is not in use. **A whole number in the place of the value is the delay**: `"GENERATE", 12` is `GENERATE` after 12 frames | 24187 |
| `DMsetSD(…)` | the same message, but as the next step of a [scene](demo-manager.md) | 26248 |
| `DMchkSD(…, "!=0")` | a step that waits **as long as** the answer is so: `"!=0"` and `"==1"` while it is yes, `"==0"` and `"!=1"` while it is no | 8319 |
| `DMsetLua(script)` | a step that runs a script | 650 |
| `DMswtSD(…)`, `DMcase(n)`, `DMswtEnd()` | the steps after `DMcase(n)` are played when the message is answered with `n` | 331, 916, 331 |
| `DMrun()` | ends the list and starts the scene. The script goes on at once | 2821 |
| `DMgetCount()` | how many scenes are playing or waiting; 0 is none; -1 is none, but a shop or status window is open | 489 |
| `MsgBox(text)`, `DMmsgBox` | the developers' own warnings; nothing is shown in the finished game | 663, - |

### Areas on the ground

They answer for [the area](material-contact.md) the script belongs to.

| Function | Does | Calls |
| --- | --- | --- |
| `MATisPlayer()` | is anybody in it | 989 |
| `MATisAllPlayer()` | is everybody who plays in it | 343 |
| `MATgetPlayerMatStat(p)` | player `p`: 0 outside, 1 just leaving, 2 just entering, 3 staying | 862 |
| `MATisRidePlayer(p)`, `MATisRideOffPlayer(p)` | has `p` just entered; just left | 132, 77 |
| `MATgetPlayerNo()` | the first player who has just entered; 0 also when nobody has | 117 |
| `MATsetRun(0)` | the area is dead from now on: its script does not run again in this stay, until something calls it with 1 | 196 |

### Flags and counters

| Function | Does | Calls |
| --- | --- | --- |
| `FLGisOn(n)`, `FLGset(n, 0 or 1)` | asks for, sets a [flag](../systems/flags/flag-meanings.md), 0 to 1023. They are saved. 100 to 299 mean something else in each dungeon | 5666, 5205 |
| `FLGflip(n)` | turns it round | - |
| `COUNTERget(n)`, `COUNTERset(n, value)` | one of 16 numbers, saved too. 0 and 3 to 6 hold a quest's clock and points, 1 the sum in the junk shop, 2 the dungeon that flags 100 to 299 belong to, 7 the rounds of the practice stage, 8 to 11 the form each player had before the lab | 656, 341 |

### The players and the party

| Function | Does | Calls |
| --- | --- | --- |
| `SYSisJoinPlayer(p)`, `SYSgetPlayerNinzu()` | does `p` play; how many do | 1783, 262 |
| `SYSgetPlayerName(p)` | the name of the model, such as `p_agumon` (not the name the player typed) | 2125 |
| `SYSgetPlayerDigimon(p)`, `SYSgetPlayerLevel(p)` | the number of the form, 0 to 15; the level | 3, 20 |
| `SYSgetWeaponName(p, 0 to 2)` | the model of a weapon in one of the three places, or `nil` | 99 |
| `SYSctlPlayer("HP", "GETHP", p, 0)` | also `"GETMHP"` (the most there can be), `"MP"` with `"GETMP"`, `"GETMMP"`, and `"EXP"` with `"SET"`, `"ADD"` | 797 |
| `SYSctlShinka(what, p, form)` | digivolution: `"SETSHINKA"` gives a form and answers 1 when it is new, `"GETEXP"` and `"GETLEVEL"` answer -1 when the player does not have it | 88 |
| `SYSisGetShinkaDigimon(p, form)` | does `p` have this form | 300 |
| `SYSctlBit("GET", p, 0)` | money; also `"ADD"`, `"SET"` | 347 |
| `SYSctlDeviceFolder(what, p, table, line, revision, sockets)` | equipment and items: `"SET"` gives, `"CLR"` takes, `"IS"` does he have it, `"ISMAX"` is the folder full, `"ISEQUIP"` does he wear it. `line` is the row of that table of the [database](igbinary-format.md) | 1114 |
| `SYSctlDiskFolder(what, p, disk, count)` | the same for disks | 95 |
| `SYSctlFlagFolder(what, n)` | the party's 12 key items: 0 to 10 the IDs and the Boat Key, 11 the offering | 267 |
| `SYSctlCardFolder(what, …)` | cards; `"KAZU"` how many player 1 has | 12 |
| `PLAYERgetPos()` | through which entrance the party came: 0 the usual one, 3 back by the return gate, other numbers per stage | 198 |
| `PLAYERgetDataStr(entrance, p, turn)` | the place and direction where a player starts there, as the text `V<…>/V<…>` | 6 |
| `PLAYERgetPosStr(p, x, y, z)` | where the player is, moved by that much, as `V<…>` | 23 |

### The game and its settings

| Function | Does | Calls |
| --- | --- | --- |
| `SYSgetDifficulty()`, `SYSsetDifficulty(n)` | 0 normal, 1 hard, 2 very hard | 461, - |
| `LISsetDifficultMax(n)` | the hardest one that is offered | 3 |
| `SYSgetRandom(n)` | a number from 0 to n - 1 | 112 |
| `SYSgetCameraMode()`, `SYSgetLightMode()` | two settings of the options | 98, 187 |
| `SYSgetArea()`, `SYSgetCountry()` | the version's region and language; always 1 (American) in this one | 103, 98 |
| `SYSgetTarget()`, `SYSgetIsPackOnly()` | the console, 1 is the PlayStation 2; always 1 | 2, 392 |
| `SYSsetGateStage(stage, entrance)` | where the Terminal's return gate leads. `"GateOff"` and -1: it is closed | 204 |
| `SYSgetGateStageName()`, `SYSgetGateStageNo()` | the two values | 3, 1 |
| `CFLclear()`, `CFLsetName(file)`, `CFLgetFolderName()` | begins the list of files the stage loads; adds one; the stage's name | 98, 10468, 690 |
| `TXTgetCallNo()` | in the scripts `txt_…`: the number of the text a window has just asked for. The window's program decides the number | 9112 |
| `ShutDown()` | ends the program | - |

### The model the script was called for

| Function | Does | Calls |
| --- | --- | --- |
| `MDLgetRamNo()`, `MDLgetInfoName()` | which copy of the model it is, from 0 (for a player: his number); its name | 2591, 293 |
| `MDLgetRecNo()` | its row in the table of enemies | 16 |
| `MDLsetSeq(sequence)` | it plays this [sequence](model-controller.md) | 3629 |
| `MDLsetSD(message, value)` | a message to itself, such as `SETSTUN`, `SETPOISON`, `SETLABEL` | 3706 |
| `MDLgetHp()`, `MDLgetMHp()`, `MDLaddHp(n)` | hit points, the most there can be, add (or with a minus take); never below 0 | 1152, 434, 634 |
| `MDLgetPosStr(x, y, z)` | its place, moved by that much in its own directions, as `V<…>` | 116 |
| `MDLgetRotStr(x, y, z)` | its direction in degrees, as `V<…>`; only `y` is added | 122 |
| `MDLisLive(name, number)` | is that model there; any model, not only this one | 782 |
| `MDLisStatus(name, number, status)` | does that model have a status, such as `"BIND"` | 249 |
| `MDLisSeqName(sequence)` | does it play this sequence | 92 |
| `MDLisCallName(word)` | with which word the sequence called the script. One script can so do several things ([below](#scripts-called-by-a-sequence)) | 284 |
| `MDLgetKyoriSquare(x, y, z)` | the square of the distance to a point | 10 |
| `MDLsetWorldPosTarget(x, y, z)` | only in scripts `aim_…`: the point it is to walk to | 32 |
| `MDLgetBulletKind()`, `MDLgetBulletName()` | [the kind of the hit](#kinds-of-hits), as a number and as a name | 381, 269 |
| `MDLgetBulletBoxNo()` | which of its hit boxes was touched, from 0; so a weak spot is told apart | 53 |
| `MDLsetDMGTurn(0)` | it does **not** turn towards the one who hit it. Without the call it does, at each hit | 1141 |
| `MDLdspDamage(…)`, `MDLdspDamageP(…)`, `MDLdspExp(…)` | the number that rises from an enemy, from a player; the experience | 210, 83, 203 |

### A player hits an enemy

In the order of the script; each uses what the one before left. The [formulas](../systems/combat-damage.md) are the program's.

| Function | Does | Calls |
| --- | --- | --- |
| `BLTisPlayerBullet()` | did a player do it | 15 |
| `BLTgetShootRamNo()` | which one, 0 to 3 | 268 |
| `BLTisHitCheck()`, `BLTisCritical()` | does it land; is it critical | 211, 211 |
| `BLTgetDamageValue(critical)` | the damage | 210 |
| `BLTgetDamageRank(HP left, critical)` | how it reacts: 0 small, 1 middle, 2 large, 3 dead | 209 |
| `BLTgetAttributeStr()` | the element as the name of a label: `common`, `fire`, `ice`, `thunder`, `dark` | 1792 |
| `BLTgetStunTime(damage, critical)`, `BLTgetSleepTime()`, `BLTgetBindTime()` | how long it cannot act. 0: the hit does not do this; less than 0: it did not take | 208, 209, 209 |
| `BLTgetPoisonTime(what)` | `"TIME"` how long, `"DAMAGE"` how much each time | 418 |
| `BLTgetAttackDownTime(what)` | the technique Freeze: `"TIME"`, and how much it takes from `"SUBAYASA"`, `"KAIHIRITSU"`, `"MAHIRITSU"`, `"CHIMEIRITSU"` ([the words](#japanese-words)) | 1045 |
| `BLTgetPowerDownTime(what)` | the technique Power Down: `"TIME"`, `"TSUYOSA"`, `"MAMORI"` | 627 |
| `BLTcalcSkillUp(landed, critical)` | the player's skill with the weapon or technique grows. The program does not use the first value | 935 |
| `BLTcalcEXPUp()` | gives experience for the kill; answers the share of the one who did it | 212 |

### An enemy hits a player

| Function | Does | Calls |
| --- | --- | --- |
| `BLPisHitCheck()`, `BLPgetDamageValue()`, `BLPgetAttackZokusei()` | does it land; the damage; the element | 85, 86, 17 |
| `BLPgetDamageRank(HP left, damage)` | -1 no reaction, 0 small, 1 middle, 2 large, 3 dead | 83 |
| `BLPgetStunTime(damage, rank)`, `BLPgetSleepTime()`, `BLPgetBindTime()`, `BLPgetPoisonTime(what)`, `BLPgetAttackDownTime(what)`, `BLPgetPowerDownTime(what)` | as above. Poison has `"GEDOKU"` too: how hard it is to cure | 166, 83, 166, 229, 249, 249 |
| `BLPcalcKoukaMagic()` | for a hit of kind 8, a technique for the party: carries it out, and answers 1, only when the player hit is the one who used it; it then reaches friends within 30 | 83 |

## Kinds of hits

The number a hit box carries, `kind`. **The first digit is the group, the rest says which one.** `MDLgetBulletName` gives the name.

| Kind | Name | Is |
| --- | --- | --- |
| 10000 | `PCWA` | a blow with the weapon (`SQ_ATCK1`) |
| 20000 | `PCCA` | the charged blow (`SQ_ATCKTM`); `funcTameWazaHitCheck` asks for it |
| 30000 | `PCSA` | the attack `SQ_ATCK2` |
| 40000 + row | `PCMA` | a technique, by its row in the table `pcTech`: 0 fire, 5 ice, 10 thunder, 15 dark, 20 poison, 70 Freeze, 85 Power Down, 90 sleep, 95 bind. `funcTechWazaHitCheck` asks only for 40040 to 40099 (Freeze, Power Down, sleep, bind and the like); fire, ice, thunder, dark and poison do not count |
| 50000 | `PCBA` | the push (`SQ_ATCK3`): the enemy is moved back, `SQ_PUSHED` |
| 60000 | `PCTK` | talking: goes out together with the blow and reaches persons only |
| 70000 + row | `ENAT` | an enemy's or a trap's attack, by its row in the table `eneatk`: strength, element, and what it leaves |
| 80000 + row | `PCMK` | a technique for the party (healing, strengthening), by its row in `pcTech` |
| 90000 | `ENSP` | no hit box in the game has it |

* **70002 and 70046** are magic that does no damage and only stuns.
* **70126 to 70133 strike back.** Whoever hits a shielded `e_rare` is poisoned, whoever hits a shielded `e_mecha5` is stunned. The wound itself does it: the sequences `SQ_SDMGP0` to `SQ_SDMGP3` have a hit box as large as the room, one number for each player, and the players' `hit_` scripts let only the right one through. 70126 and 70127 are for player 1, 70128 and 70129 for player 2, and so on; the even ones are poison.
* Kinds below 1000 have no name; 0 is found beside the blows of players and a few enemies. [Which program tests what](model-controller.md).

## Scripts called by a sequence

A script `<word>_<model>` is called from the model's sequence at a certain frame, often with a word that `MDLisCallName` asks for.

| Name | Is |
| --- | --- |
| `ded_`, `brk_` | it dies; it breaks |
| `end_g_000bcaps` | game over: a backup chip lies there and no player is left standing. The program calls it, not a sequence, and in each frame until `PLAYER2` `OFCTRL` stops the chips |
| `bht_` with `BHit`, `WHit`, `FHit` | a bullet or blow has touched somebody, a wall, the floor |
| `wht_`, `wh1_`, `wh2_` with `WHit` | the model itself has run into a wall. The number tells its attacks apart; the script chooses what comes next (`e_mecha4`: `wh1_` leads to `SQ_ATCK5`, `wh2_` to `SQ_SWOF`) |
| `aim_` with `WPos` | an enemy asks where to walk to |
| `bck_` | back to which sequence, by how things are. For bosses mostly: `SQ_BEND`, unless it is bound |
| `mag_e_mummy` with `request`, `reset` | sees to it that one mummy at a time casts; `g_magic` and `g_sw…` hold whose turn it is |
| `mch_e_geko` | counts the castings (`g_magicCount`); after four it only stands, until a hit sets the count back |
| `ahp_e_minotaru` with `setaid`, `switch`, `aid` | it heals half its HP. `g_lifeaid…` is 0 not yet, 1 begun, 2 done |
| `hck_e_rare` with `live`, `set`, `chack` | shield on (`g_shield…`, and its HP then in `g_HP…`), shield off, may it fire: at most three of its shots at a time |
| `cal_e_infermo` | makes another copy of itself with the same HP |
| `rot_e_torta`, `shp_e_mecha5` with `swon`, `swof` | shell or shield on and off |
| `rl1_f_luce`, `gr1_f_luce` with `bom1` to `bom6` | which of three rows or three columns of the arena: the first puts the model `f_luce1` there, the second sets off five explosions along it |
| `tr1_`, `tr2_` with `sta`, `stp` | a rail starts and stops the Trailmon |
| `pon_`, `off_` | switched on, off |
| `fir_g_numez01` | the device has fired: its group of enemies begins anew |

## Messages

What the README's table does not have. The full list of a model's messages is at [the model controller](model-controller.md), that of `GAMERAM` at [the game's memory](game-ram.md).

| Message | Does |
| --- | --- |
| `GENERATE "SQ_NENTR/I<116>/I<149>/V<…>/V<…>"` | of an enemy: first sequence, row in the table of enemies, HP, place, direction |
| `SETLABEL "SQ_SDMG/fire"` | from now on the sequence `SQ_SDMG` begins at its label `fire`. So the same wound looks different for each element |
| `MOVETRANS place/direction` | puts the model there at once |
| `ONFREEZE`, `OFFREEZE` | stops something in the middle of its movement; lets it go on |
| `GENERATER START`, `RESTART`, `RESET` | begins a group, or lets a halted one go on, but does nothing with a finished one; begins it anew; makes as if it had never run |
| `GAMERAM ADDHP player/amount/show/exact` | adds HP. The third value shows the healing effect. The fourth **sets** the HP: `I<0>/I<0>/I<0>/I<1>` leaves player 1 with 1 |
| `PLAYER SETMETAL`, `CLEARMETAL` | the player's attacks get slower and slower, by four frames at a time; ends it |
| `SETCONVEYOR`, `SETQUICKSAND`, `SETSLIPPEDFLOOR` | the floor carries him along, pulls him in, is slippery; 0 ends it |
| `CLEARSTATUS`, `ALLCLEARSTATUS` | ends sleep, stun and bind; the second also poison and everything that raises or lowers values, the helpful ones too |
| `SWITCHCTRL ALLON` | shows every part of a model's switches; it takes no value. `ALLOF` hides them all; no script sends it |
| `NDMWPANEL NOGATEDISK`, `NOHEALING`, `NOPARAUP`, `NOCURELING` | with 1 the players cannot use the Gate Disk, healing, strengthening, curing here |
| `STAGECTL PADINPUT 0 or 1` | the pads do nothing; work again |
| `METERCTRL SETMODELHP`, `SETPERCENT` | the bar follows a model's HP; shows a part of 100 |

## Sequences

| Sequence | Is |
| --- | --- |
| `SQ_DDMG` | the end: the last wound, or breaking up; then the model vanishes |
| `SQ_STUN`, `SQ_SLEP`, `SQ_BIND` | stunned, asleep, bound |
| `SQ_BEND` | nothing one sees: a boss takes up its usual way of moving again (`AIMAP`) and stands. Its `bck_` script plays it when it is not bound, or no longer. `SQ_ATMAP` of `e_skulgrey` is the same with its way of attacking |
| `SQ_SWHIT` | of a floor button: a hit box of 150 by 150 around it (kind 70112). The button is a trap |
| `SQ_PUSHED`, `SQ_GUARDR` | pushed back; the blow is parried |
| `SQ_ATCK1`, `SQ_ATCK2` … | an enemy's attacks. The numbers are each model's own order |
| `SQ_SMAGC`, `SQ_LMAGC` | `e_mummy` casts right after a wound that took it below a certain part of its HP: a small one, a large one |
| `SQ_CLEAR`, `SQ_BUTTON`, `SQ_BOSS` | of a dungeon door, before it is open: the sign on it. Beat the enemies; find the button; the boss is behind it |
| `SQ_STCHANGE01`, `SQ_STCHANGELP` | of the model `i_fadewn01`, which covers the picture when the stage is left: it closes; it is closed. Scripts wait for the second before they change the stage |
| `SQ_CUTLEFT`, `SQ_CUTRIGHT`, `SQ_CUTBOTH` | of a wall that can be broken: which of its ends are left out |
| `SQ_BLOUT30`, `SQ_BLIN30`, `SQ_BHLFOUT30` | dark, light, half dark. The number is how many frames it takes |

## Groups, models, variables

* `GENE-<nn>` is a group of enemies, `GBOX-<nn>` nearly always one box with something in it (a few have 2 or 4), `GBRL-<nn>` of barrels, `GWCS-<nn>` of wooden crates, `GCKZ-<nn>` of the object `g_chakraz03`. A stage's groups are its own; what is in them is in the stage's `generatorn`, `generatorh`, `generatorv` files, one for each difficulty ([the groups](../systems/enemy-spawn-system.md)). A flag set in `gbox04.lua` keeps the opened box from standing there again.
* `g_dcap` is a flat lid of 40 by 40 over one square of the floor plan. Several hide a room behind a wall that can be broken; `SQ_DDMG` takes them away with the wall.
* `g_000bcaps` is the backup chip a fallen player leaves; `PLAYER2` is the group of these chips, not of players. `x_getitem` is an item taken.
* The files `q_…` are the playable Digimon `p_…` with a third to a half of the points and a smaller picture, loaded for three and four players.
* `mswk61097` and `mswk61090` in the game over script say that the quest has failed; the start script of the quest's stage sets them.
* `g_IFLG01`, `g_IFLG02` … are switches a stage's scripts keep for this visit, mostly "this group has been started"; the number means something else in each stage.
* `g_fall…`, `g_fallPos` hold who fell into a pit, `g_posTbl…` the places one is put back to. `g_StChangeKind` is how the party leaves: `"run"`, `"stay"`, `"trans"`.

## Japanese words

`TSUYOSA` strength, `MAMORI` defence, `KASHIKOSA` wisdom, `SEISHIN` spirit, `SUBAYASA` speed, `MEICHURITSU` chance to land, `CHIMEIRITSU` chance of a critical hit, `MAHIRITSU` chance to stun, `KAIHIRITSU` chance to evade, `GEDOKU` how hard a poison is to cure, `ZOKUSEI` element, `KOUKA` effect, `WAZA` technique, `TAME` charging, `NINZU` number of people, `KAZU` number, `KYORI` distance, `SHINKA` digivolution, `FURIMUKI` turning round.
