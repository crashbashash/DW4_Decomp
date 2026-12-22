# Player → enemy hit, critical chance and damage (`FIGHTCALC`)

How the retail game decides whether a player's hit is a **critical** and how much damage it does,
including the critical bonus. Recovered from the retail ELF and checked live against a running game
(see [Verification](#verification)). Related: the weapon/skill storage in
[`techniques.md`](techniques.md), the enemy columns in [`enemy-data.md`](enemy-data.md), and the
property system in [`../engine/property-system.md`](../engine/property-system.md).

## Where the rules sit

FIGHTCALC is a nested command family of `beNDMWGameRam::onMessage` ([the dispatcher](combat-dispatcher.md)), not a function of its own. Its
cases occupy `0x003fde30..0x00406ad0` (36,000 bytes) of the 41,864-byte dispatcher and share its frame and return, so the case addresses below
are labels inside it. The name table is `FightCom`, with 22 commands for hits, damage and statuses in both directions, experience, skill growth,
player-to-player magic and the attack's element. Around it:

- the [three helpers](combat-helpers.md) it calls first: the technique-row lookup, the nearby query and a destructor;
- the [26 BLT and BLP Lua helpers](combat-lua-api.md), which send the commands;
- the [reference-ownership helpers](combat-reference-helpers.md) and the [other direct callees](combat-callees.md);
- the [generated inventory](combat-inventory.md) of switch targets and direct calls.

## Incoming register and return checks

`python3 scripts/verify_combat_initialization.py` checks the reviewed retail
callback with a conservative constant domain. Loads and call results are
unknown, caller-save constants are dropped after call delay slots, and the two
switches retain all their targets. On paths before the first `s0` assignment,
the only incoming-register snapshot is the verified prologue save; no gameplay
read remains. The apparent critical-bonus read cannot be reached from the
zero-base-damage path because damage stays zero and the later guards skip it.
Changing just that path's zero assignment to one exposes six reads, making the
counterfactual check sensitive to the guard.

The `P2ESKILLUP` row search has a separate domain condition. Its original level
arithmetic admits a current skill only below these thresholds:

| Level | Admission threshold |
| --- | --- |
| 1–36 | `30 × level` |
| 37–107 | `20 × level + 360` |
| 108–227 | `10 × level + 1430` |
| 228–999 | `8 × level + 1884` |

The largest threshold is 9876; the final search boundary is 10000. Every skill
admitted at levels 1–999 therefore finds a row and assigns `s3`. This is
a pre-increment gate, not the maximum stored skill. Out-of-range edited levels
are outside the proof and can exhaust the search without assigning the index;
do not add a zero initialization to conceal that path. Six regression checks
cover original instructions, the nonzero-damage counterfactual, all 999 level
caps, a lowered final search boundary, unsupported opcodes and changed switches.

The enclosing `CTRLITEM` case returns one through `0x3fde08`/`0x3fde10` on every path, also for an unhandled
subgroup or action.

## Where the code is

Lua asks the native `FIGHTCALC` object for a result by key name. `BLTisCritical`
(`0x003749a0`, [`src/game/be.cpp`](../../src/game/be.cpp)) sends the key `P2EISCRITICAL` plus three ints
(the MDL cache fields `0x58a208`, `0x58a1f4`, `0x58a1fc`) and reads a bool back; it contains no
game logic. The handlers sit in one dispatcher switch:

| Piece | Address |
|---|---|
| Key-name table (22 pointers, `E2PISHITCHECK` first) | `0x004cc350` |
| Name → id dictionary builder | [`FightCom_GetMetaEnum`](../../src/game/ndmw/beNDMWGameRam.inc), `0x003c9be0` (second table at `0x004cc3b0` is just ids 0–21); 84 bytes |
| Dispatcher jump table (22 entries) | `0x00519310` |
| Case 2, `P2EISCRITICAL` | `0x003fe130` |
| Case 5, `P2EDAMAGE` | `0x003fe550`–`0x003ff030` |

## Does the hit crit? (`P2EISCRITICAL`)

Arguments: `arg0` attacker index, `arg1` target row, `arg2` attack code. `arg2 / 10000 == 4` marks a
technique; otherwise it is a weapon hit. `rand` is the game RNG, see [`rng.md`](rng.md).

| Hit | Crit when |
|---|---|
| Weapon | `rand % 200 < CHIMEIRITSU` of the attacker's property folder (chance `CHIMEIRITSU / 200`) |
| Technique, no element | `rand % 100 < tech.CHIMEIRITSU` (`pcTech` database row) |
| Technique, with element | `rand % 1000 < (tech.CHIMEIRITSU + 100) × ⌊10000 / (⌊1.2 × enemy.RES_<element>⌋ + 50)⌋ / 100` |

The element comes from the technique's `ZOKUSEI` (`fire`, `ice`, `thunder`, `dark`, `poison`);
`RES_*` is read from the `enemy` database row of the target. All divisions are integer.

## Damage (`P2EDAMAGE`)

Arguments: `arg0` attacker index, `arg1` target row, `arg2` attack code, `arg3` **critical flag**,
plus a pointer argument. Let `S = SKILL[WEAPONSKILLNO]` for a weapon hit, or the same array indexed by
the technique's `SKILL` column for a technique.

1. **Base damage**
   - Weapon: `(6·TSUYOSA + 4·S) / D`, where `D` is `MAMORI − down[5]`. `down[5]` is the target work's
     `_downDataList` entry 5, the power-down defence, zero without a status (`D` is about 125 for a row-5
     Goblin in the test state).
   - Technique: `(20·(−tech.HP) + 10·KASHIKOSA + 5·S) / enemy.SEISHIN`.
2. **Element**
   - Technique with an element: `dmg × (1000 − enemy.RES_<element>) / 1000`.
   - Weapon with an element: `dmg += dmg × (1000 − enemy.RES_<element>) / 1000`, only when
     `enemy.RES_<element> < rand % 1000`. For a weapon hit this is a chance of a bonus, not a multiplier.
3. Clamp to `0..99999`.
4. **Critical bonus** (when `arg3 != 0`): `dmg += dmg × bonus / 100`, with

   | `S` | `bonus` (percent) |
   |---|---|
   | ≤ 1000 | `S / 20 + 30` (30–80) |
   | 1001–2000 | `(S − 1000) / 50 + 80` (80–100) |
   | > 2000 | `(S − 2000) / 100 + 100` (100 and up) |

   `SKILL` values run to 9999, so the largest bonus is 179 percent (2.79× the normal hit).
5. **Random spread**: `r = rand % (25 × dmg)`, then by `rand & 3`: `(950·dmg + r) / 1000`,
   `(975·dmg + r) / 1000`, `(1000·dmg + r) / 1000`, `(1025·dmg + r) / 1000`. The last roll also sets the
   high-roll flag returned to the script.
6. Clamp to `0..99999`.
7. Weapon hits then apply `HPDRAIN` and `MPDRAIN` (percent of the damage) to the attacker.

The handler returns damage, element index (−1 for none) and the high-roll flag.

## What `S` is

`WEAPONSKILLNO` is a slot number 0–8 copied from the equipped weapon's `SKILL` attribute when stats are
recalculated. `SKILL` is the player's 9-slot integer array
([`techniques.md`](techniques.md)); Bash is slot 3. `S` is the player's value in that slot, not the
weapon type itself.

## Verification

Static: the cases above were read from the disassembly. Live: in a savestate with an ordinary Goblin
(649 HP), the player's `TSUYOSA`, `CHIMEIRITSU`, `WEAPONSKILLNO` and `SKILL` values were written in RAM
and the Goblin's HP delta was read after each hit (strength 2000, HP reset between swings).

| Setup | Normal hit | Crit hit (`CHIMEIRITSU` 200) | Crit ÷ normal | Formula |
|---|---|---|---|---|
| `S` = 0 | ~96 | 117–124 | ~1.2–1.3 | 1.30 |
| `S` = 1500 | ~146 | 270–276 | ~1.85–1.9 | 1.90 |
| `S` = 5000 | 247–260 | 559–568 | ~2.25 | 2.30 |

Index test: with `SKILL[3] = 5000` and `SKILL[1] = 0`, `WEAPONSKILLNO = 3` gave 238–255 (crit 559) and
`WEAPONSKILLNO = 1` gave 90–97 (crit 114), so the routine reads `SKILL[WEAPONSKILLNO]`. Some swings hit
twice and the ±5 percent spread shows in the numbers.

## Open

- That `arg3` is exactly the `BLTisCritical` result at the Lua call site (it behaves as the critical flag).
- The technique and elemental crit-chance rows and the technique base formula are from the disassembly
  only; they were not exercised live.
- `WEAPONSKILLNO` was written directly; a live equip of a real Bash Katana was not watched.
