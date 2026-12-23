# Enemies: their values and models

The enemies' values are the table `enemy` in the game's [databases](items.md#the-databases): 649 lines, 580 of them used. A [generator](enemy-spawn-system.md) gives an enemy by its line, so the same creature exists in many strengths.

```sh
python3 scripts/igb_database.py AREA.AFS:9 enemy
```

| Column | |
| --- | --- |
| `MODEL` | the model, and with it the [scripts and actions](../engine/model-controller.md) |
| `HPMAX`, `EXP` | |
| `TSUYOSA`, `MAMORI`, `KASHIKOSA`, `SEISHIN`, `SUBAYASA` | strength, defence, wisdom, spirit, speed |
| `RES_FIRE`, `RES_ICE`, `RES_THUNDER`, `RES_DARK`, `RES_POISON` | resistance in thousandths; the highest is 950, for poison 999 |
| `RES_STUN` | lowers the chance and the time of a stun; from 200 on there is none |
| `CHIMEIRITSU`, `MAHIRITSU` | chance of a critical hit, of a stun, for blows, not for magic |
| `RARITY` | the crown, 0 for none |

The values of an attack (its strength, whether it can miss, what state it causes) are in `eneatk`; the enemy's scripts name its line. What all of them do in a fight is in [combat](combat-damage.md).

## Who is where in the table

An enemy's lines come first for normal, one for each place it appears in, then as many for hard, then for very hard: Goburimon 0 to 3, 4 to 7, 8 to 11.

| Model | Digimon | Lines |
| --- | --- | --- |
| `e_goburi` | Goburimon | 0–11, 379–393, 638–639 |
| `e_nume` | Numemon | 12–23, 448–453, 636–637, 642–643 |
| `e_scum` | Sukamon | 24–32, 454–459 |
| `e_ogre` | Ogremon | 33–41, 460–462, 640–641 |
| `e_mecha1`, `e_mecha2`, `e_mecha3` | the MR series | 42–56, 463–468 · 126–149, 490–492, 610–624 · 252–274, 630–632, 646–648 |
| `e_mecha4`, `e_mecha4bs` | MRδ04, and the boss | 57–73, 469–477 · 68, 71, 74 |
| `e_mecha5` | MRε05 | 339–347 |
| `e_blosso` | Blossomon | 76–88 |
| `e_cockatri` | Kokatorimon | 91–95, 644–645 |
| `e_mammos` | Mammothmon | 97–104 |
| `e_mummy` | Mummymon | 114–125, 394–408, 478–489 |
| `e_tyrano` | Tyrannomon | 150–158 |
| `e_minotaru` | Minotarumon | 159–167, 493–498 |
| `e_pharaoh` | Pharaohmon | 168–176, 499–510 |
| `e_arachne` | Arukenimon | 178–182 |
| `e_skulgrey` | SkullGreymon | 183–193, 511–522 |
| `e_anomalo` | Scorpiomon | 196–203 |
| `e_otama` | Otamamon | 213–224, 409–426, 523–534 |
| `e_geko` | Gekomon | 225–233, 427–432, 535–546 |
| `e_torta` | Tortomon | 234–242 |
| `e_maridevi` | MarineDevimon | 243–251, 547–558 |
| `e_tonogeko` | ShogunGekomon | 276–287, 559–570 |
| `e_diabolo` | Diaboromon | 289–295 |
| `e_infermo` | Infermon | 306–314, 439–444, 571–582, 627–629 |
| `e_megadra` | Megadramon | 315–323, 445–447, 583–594 |
| `e_rare` | Raremon | 324–332, 595–606 |
| `e_impdra` | Imperialdramon | 333–338 |
| `e_ldknight` | LordKnightmon | 348–356, 607–609 |
| `f_apocaly` | Apocalymon | 106–112 |
| `f_belvam` | MaloMyotismon | 205–211 |
| `f_luce`, `f_luce2` | Lucemon | 298–304 · 633–635 |
| `f_devl1`, `f_devl1b`, `f_devl22`, `f_devl3` | the last fight's forms | 360–362 · 357–359 · 363–365 · 366–368 |
| `g_box`, `g_boxfield`, `g_bbarrelsz…`, `g_chakraz03`, `g_woodencasez…` | things that break, 100 HP each | 370–378 |

A few lines inside these ranges are empty. Models beginning with `m_`, `p_`, `q_` and `s_` are the [playable Digimon](digivolution-and-sidequests.md#the-forms), `n_` people to talk to.

**The practice stage** has lines of its own, 638 to 645, with 20 to 35 HP: two each of Goburimon, Ogremon, Numemon and Kokatorimon. The last pair needs three or more players.

## Crowns

An enemy with a crown is a stronger line of the same model: 60 of them, for `e_goburi` (379–393), `e_mummy` (394–408), `e_otama` (409–423) and `e_mecha2` (610–624). In each block come the three difficulties of the first crown, then of the second, up to the fifth.

| `RARITY` | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- |
| Crown | green | blue | pink | white | yellow |

The first crown has about five times the HP and strength of the plain enemy, on normal. From one crown to the next HP grows by 100 (normal), 100 to 200 (hard) or 400 (very hard), strength and wisdom by a quarter, two fifths or a hundredth, experience by a tenth, resistances by 25 or 50.

Whether an enemy gets a crown is decided by the stage's scripts: they draw a number when the stage starts and start the generator with the plain or a crowned line ([generators](enemy-spawn-system.md#crowns)). At most four crowns are shown at a time.

## In the running game

The table is used where it lies, in the memory of the language pack. An enemy keeps its line and its HP:

| | |
| --- | --- |
| `beNDMWMdlPEBaseInfoWork` | `_recNo` the line, `_hp` and `_mHp` its present and full HP |
| the MDL block at `0x58a1e4` | the same of the enemy whose script is running, written by `beModelCtrl::callLua` before each script |

For scripts, an enemy's name, line and HP are what [`MDLget…`](../engine/script-engine-lua.md) returns from there.

A savestate has the table in it, so a changed disc shows its values only after the stage is loaded anew.
