# A Digimon's values, skills and techniques

How strength, skills and techniques grow. The computing is in [`beNDMWGameRam::recomputeStats`](../../src/game/beNDMWGameRam.cpp); the starting values and rates of the 16 Digimon are the table `shinka` in the [databases](items.md#the-databases).

## Level

Experience needed for level *n* + 1, in all: `n³ + 140 n² + 200 n`. That is 341 for level 2, 13,869 for level 10, 463,589 for level 50. The highest level is 999. The level is looked up again whenever experience is gained by a kill, and only ever rises; a level written into a save stays until then. Rising fills HP and MP.

## The values

    value = first + growth * factor(level) / 100 + power-ups

| | First and growth in `shinka` | Power-up |
| --- | --- | ---: |
| HP | `MHP_INI`, `MHP_GROW` | 0 |
| MP | `MMP_INI`, `MMP_GROW` | 1 |
| strength `TSUYOSA` | `STR_` | 2 |
| defence `MAMORI` | `AC_` | 3 |
| wisdom `KASHIKOSA` | `INT_` | 4 |
| spirit `SEISHIN` | `MND_` | 5 |
| speed `SUBAYASA` | `DEX_` | 6 |
| resistance to fire, ice, thunder, dark | `RES_`, which do not grow | 7–10 |

The factor rises in straight pieces:

| Up to level | HP and MP: at the start, per level | The others |
| ---: | --- | --- |
| 5 | 0, 10 | 0, 10 |
| 10 | 40, 20 | 40, 9 |
| 20 | 140, 50 | 85, 8 |
| 30 | 640, 80 | 165, 7 |
| 50 | 1,440, 120 | 235, 6 |
| 70 | 3,840, 180 | 355, 5 |
| 110 | 7,440, 260 | 455, 4 |
| 150 | 17,840, 180 | 615, 3 |
| 230 | 25,040, 120 | 735, 2 |
| 999 | 34,640, 80 | 895, 1 |

Then [equipment](items.md#what-the-items-do) and [passing effects](combat-damage.md#states) are added. HP and MP end at 99,999, the others at 9,999 and never fall below 1. If HP are 0 when the values are worked out, HP and MP are filled.

The **power-ups** are bought with X-Data at the lobby's X-Data shop or come from plugs. They belong to the form, like level, experience and skills: `BASE_LEVEL`, `BASE_EXP`, `BASE_SKILL` and `BASE_UPCNT` in the [save](save-format.md) have a set for each of the 16, and changing the form takes another set.

## Skills

Nine numbers that grow with use: blunt (0), slash (1), stab (2), bash (3), shot (4), crush (5) for the weapons, and blast (6), heal (7), force (8) for the techniques. A weapon or technique names its one in the column `SKILL`.

They do three things:

* **damage**: a blow counts 4 times the skill beside 6 times the strength, a technique 5 times beside 10 times the wisdom, and a high skill makes blows land and raises the bonus of a critical hit ([combat](combat-damage.md));
* **better weapons**: a weapon wants a skill in `SKILLPOINT`, up to 2,980;
* **techniques**: below.

A skill grows only up to a limit by the level: 30 times the level up to 36, `20 * level + 360` to 107, `10 * level + 1430` to 227, `8 * level + 1884` above. That is 9,876 at level 999. The highest a technique asks for is 2,541, a weapon 2,980.

### How a skill grows

Each hit can raise the skill used by one (`P2ESKILLUP` in [`beNDMWGameRam::onMessage`](../../src/game/beNDMWGameRam.cpp)), and a blocked one [as well as any other](original-bugs.md#fighting). The chance in percent for a technique, by the level and the skill so far (`g_skillGainTable` has it in 21 steps):

| Level | 1 | 10 | 100 | 1,000 | 2,000 | 3,000 | 4,000 | 6,000 | above |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 to 36 | 1 | 11 | 21 | 40 | 51 | | | | |
| 37 to 107 | 0.5 | 5 | 10 | 20 | 25 | 32 | | | |
| 108 to 227 | 0.2 | 3 | 5 | 10 | 13 | 16 | 21 | | |
| from 228 | 0.1 | 1 | 3 | 5 | 6 | 8 | 10 | 13 | 16 |

A critical hit makes it a quarter more. For a weapon it is half of this, times the Digimon's `BLUNT_GROW` and so on in percent: 130 for the kind it is best with, 100 for the others.

## Techniques

A Digimon has up to six (`TECH1` to `TECH6` in `shinka`), each from a level on (`TECH1_LEVEL`). A technique has five strengths beside each other in the table `pcTech`, `Petty Fire` to `∞ Fire`, and the strongest the skill allows is taken. How much skill each strength asks for depends on the Digimon and the technique (`TECH1_SKILL1` to `5`): 1, 301, 751, 1,251 and
1,751 for the one it begins with, and up to 1,211, 1,411, 1,711, 2,111 and 2,541 for the latest.

What the 20 techniques cost and do, from the weakest to the strongest. The formulas are in [combat](combat-damage.md); times are in frames, 60 a second.

| Technique | Line | Skill | MP | |
| --- | ---: | --- | --- | --- |
| Fire, Ice, Bolt, Dark | 0, 5, 10, 15 | blast | 16, 64, 144, 256, 400 | power 160, 320, 480, 640, 800; critical 2 to 12 |
| Venom | 20 | blast | the same | half the power; poison for 600 to 1,800 |
| Impact, Cutter, Bomb | 25, 30, 35 | blast | 24, 96, 216, 384, 600 | power 240, 480, 720, 960, 1,200; only Bomb has an element, fire |
| Heal Lt, Aura | 40, 45 | heal | 20, 80, 320, 640, 960 | 300, 1,200, 4,800, 9,600, 19,200 HP, for oneself or for all near |
| Raise | 50 | heal | 12, 36, 108, 162, 243 | 100, 400, 1,600, 3,200, 6,400 HP |
| Cure Lt, Cure | 55, 60 | heal | 8, 24, 72, 108, 162 | for oneself, for all near |
| Speed | 65 | force | 12, 60, 120, 240, 480 | speed 100, 300, 600, 1,200, 2,400; for 1,800 to 3,240 |
| Resist | 75 | force | the same | 200, 600, 1,000, 1,400, 1,800; the same time |
| Pwr Up | 80 | force | the same | 80, 240, 480, 960, 1,920; the same time |
| Freeze | 70 | force | 20, 100, 200, 400, 800 | for 1,200 to 2,640 |
| Pwr Dwn | 85 | force | the same | strength 80, 160, 480, 1,920, 9,600, defence 30, 60, 120, 240, 480; the same time |
| Sleep, Bind | 90, 95 | force | the same | the same time |
