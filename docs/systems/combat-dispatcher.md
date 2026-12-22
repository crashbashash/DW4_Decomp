# The combat commands

How a hit in a script becomes numbers. The rules themselves are in [damage and critical hits](combat-damage.md).

## From the script to the rules

A stage's script asks when a bullet hits: the `BLT` functions for a player's bullet on an enemy, the `BLP` functions for an enemy's on a player ([be.cpp](../../src/game/be.cpp)). Each sends `FIGHTCALC` to `GAMERAM` with the name of the
rule (`P2EDAMAGE`, `E2PSTUNTIME`) and the values of the hit, which the engine has put into globals before it calls the script. The answer comes back as whole numbers in the [messenger](../engine/messenger.md).

Some decisions are made before anything is sent:

- `BLTisPlayerBullet` goes by the attack's number: below 1,000, from 10,000 to 59,999 and from 80,000 to 89,999. Negative numbers count too.
- The five status times ask only for the techniques that can cause the status, and give 0 otherwise. The number divided by 10,000 must be 4, and the rest must be 20 for poison, 90 for sleep, 95 for bind, 70 for attack down, 85 for
  power down.
- `BLTgetDamageRank` compares the damage of the last hit with the model's highest HP: 2 above a half, 1 above a quarter, else 0, and 3 when the HP are gone. A 0 or 1 goes up by one, once, when the roll was high
  (0 only), when the script's flag asks for it, or for an attack of the kinds 2 and 3.
- `BLTgetAttributeStr` gives the element's name, but "common" for darkness: retail refuses the last index of its own table.
- `BLTgetDamageValue` leaves the damage, the element and the roll flag behind for the functions that are called after it, so the order in the script matters.

## The commands of `GAMERAM`

`beNDMWGameRam::onMessage` ([beNDMWGameRam.cpp](../../src/game/beNDMWGameRam.cpp)) answers 22 messages; it is the largest function of the game, 41,864 bytes, and 36,000 of them are `FIGHTCALC` with its 22 rules.

| command | name |
| --- | --- |
| 0 | GETCOMMON |
| 1-5 | GETPLAYER, GETPLAYER1, GETPLAYER2, GETPLAYER3, GETPLAYER4 |
| 6 | GAMEDATAINIT |
| 7 | GAMESTART |
| 8 | GAMEREMOVE |
| 9 | ADDHP |
| 10 | ADDMP |
| 11 | RECALCPLAYER |
| 12 | BASE2CURRENT |
| 13 | CURRENT2BASE |
| 14 | WEAPONEQUIPCHECK |
| 15 | WEAPONEQUIPSTRONG |
| 16 | DEADRESTART |
| 17 | CTRLITEM |
| 18 | FIGHTCALC |
| 19 | DISPFIGHTDATA |
| 20 | BKCHIPBITEXP |
| 21 | CTRLPLAYER |

Two helpers stand beside it:

- `findTechniqueRow` looks up a technique by its base number in the player's list. When there is none it leaves the caller's variable as it was, and the callers do not test for that.
- `collectNearbyNonzeroHp` gives the members of a group nearer than 30 to a point, whose HP are not 0. A distance of exactly 30 is too far; HP below 0 count as alive.

## What the source shows and does not explain

- Divisions round toward zero. The spread divides by 1,000, the experience by 3 and 5.
- The tables of the skills and of the technique values are read without a test of the index. A technique that is not found reads what lies beside them.
- The effects `sleep`, `ashidome`, `freeze` and `powerdown` of the field `KOUKA` choose what commands 9 to 12 do.
- In three rules the random number is drawn before the value it is compared with is worked out. The order counts for whoever follows the [random numbers](rng.md).

## Reproducing the function

- It is far past the limit at which the compiler stops inlining, so a call inside an inline function stays a call. Its reference locals are smart pointers, whose destructors give the exception table.
- What finally matched it were changes to the order in which the compiler colours registers. `this` is in `s4`; it goes to `s0` as soon as one of four places in `FIGHTCALC` keeps many values alive at once.
  `tools/dispatcher/regalloc_trace.py` shows the compiler's colouring and `regalloc_sim.py` replays it. [Register allocation](../engine/register-allocation.md) has the method.
- The last command tests the techniques in an `if` ladder: 40 and 45, 55 and 60, 50 and -50, then 65, 80, 75. A `switch` tests them in another order.
- `recomputeStats` needs the player in a register the compiler numbers late, which reading through small inline functions gives.
- `dispatchSelected` of the messenger needs fresh locals for each of its four appends, as if each were a function put in place.

## Checking it

`python3 scripts/verify_combat_initialization.py` shows that no variable is read before it is set, for levels 1 to 999. The [generated inventory](combat-inventory.md) lists the cases and the functions they call.
