# Combat: hits, damage, states, rewards

All the rules of a fight: whether a hit lands, whether it is critical, what damage it does, what states it causes, what it earns. They are the message `FIGHTCALC` of [`beNDMWGameRam::onMessage`](../../src/game/beNDMWGameRam.cpp); the
names in brackets are its rules, and searching for one leads to the code.

* A player's values (`TSUYOSA` strength, `MAMORI` defence, `KASHIKOSA` wisdom, `SEISHIN` spirit, `SUBAYASA` speed) and the [skills](techniques.md#skills) are in [a Digimon's values](techniques.md).
* `enemy.` is a column of the [enemies' table](enemy-data.md), `attack.` one of `eneatk`, `tech.` one of `pcTech` ([databases](items.md#the-databases)).
* `S` is the skill used: that of the weapon in hand, or the one the technique names.
* All divisions are of whole numbers and round toward zero. `rand % n` is a draw from 0 to n - 1 ([random numbers](rng.md)). Damage always stays within 0 and 99,999.

Several of these rules do not do what was meant. They are described here as they are; [the original's bugs](original-bugs.md#fighting) says what is wrong.

## A player hits an enemy

**Does it land?** (`P2EISHITCHECK`) A technique always does. A weapon's blow does when

    rand % 10000 < MEICHURITSU * (30 * SUBAYASA + 20 * S + 6000) / enemy.SUBAYASA

`MEICHURITSU` is the weapon's. Under Freeze the enemy's speed counts 5 to 25 percent less here.

**Is it critical?** (`P2EISCRITICAL`)

| Hit | Critical when |
|---|---|
| weapon | `rand % 200 < CHIMEIRITSU`, that of the weapon and its chips |
| technique without an element | `rand % 100 < tech.CHIMEIRITSU` |
| technique with one | `rand % 1000 < (tech.CHIMEIRITSU + 100) * (10000 / (enemy.RES_x * 12 / 10 + 50)) / 100` |

**The damage** (`P2EDAMAGE`), step by step:

1. Weapon: `(6 * TSUYOSA + 4 * S) / enemy.MAMORI`. Technique: `(20 * -tech.HP + 10 * KASHIKOSA + 5 * S) / enemy.SEISHIN`. Power Down lowers the enemy's `MAMORI`.
2. The element. A technique's damage is multiplied by `(1000 - enemy.RES_x) / 1000`. A weapon with a [medal](items.md#what-the-items-do) adds that share to its damage instead, and only when `rand % 1000 > enemy.RES_x`.
3. A critical hit adds a percentage that grows with the skill:

   | `S` | Percent |
   |---|---|
   | up to 1000 | `S / 20 + 30` (30 to 80) |
   | 1001 to 2000 | `(S - 1000) / 50 + 80` (80 to 100) |
   | above | `(S - 2000) / 100 + 100` (100 to 178, at the highest skill a level allows) |

4. The spread, from 95 to 105 percent: one of the four steps of 2.5 percent is drawn, then a place within it. The highest step is reported to the script, which may show a stronger reaction for it.
5. A weapon gives its user `HPDRAIN` and `MPDRAIN` percent of the damage as HP and MP.

Measured against a Goblin with 649 HP, with strength 2,000 and the skill set in memory:

| `S` | Normal | Critical | Ratio | By the rule |
|---|---|---|---|---|
| 0 | about 96 | 117 to 124 | 1.2 to 1.3 | 1.30 |
| 1,500 | about 146 | 270 to 276 | 1.85 to 1.9 | 1.90 |
| 5,000 | 247 to 260 | 559 to 568 | 2.25 | 2.30 |

The other rules come from the code alone.

**How the enemy takes it** (`BLTgetDamageRank`): 2 when the damage is more than half of its full HP, 1 above a quarter, else 0, and 3 when no HP are left. A 0 or 1 goes up by one, once, for a critical hit and for attacks of the kinds 2 and 3; a 0 also for the highest step of the spread.

## An enemy hits a player

The kind of an attack is `attack.TYPE`: 0 a blow, 1 magic, 2 a share of the player's full HP.

**Does it land?** (`E2PISHITCHECK`) Magic and shares always do. A blow is first stopped by the core's guard, when `rand % 100 < BOUGYORITSU`. Otherwise it lands when

    rand % 100 < attack.MEICHURITSU * enemy.SUBAYASA / (SUBAYASA * (100 + KAIHIRITSU) / 100)

`KAIHIRITSU`, evasion, comes from Defence ROMs and the Speed techniques.

**The damage** (`E2PDAMAGE`), where `R` is the player's resistance to the attack's element and `p` is `(1000 - R) / 20 + 50` up to 1000 and `(5000 - R) / 80` above:

| | Blow | Magic | Share |
|---|---|---|---|
| damage | `enemy.TSUYOSA * attack.TSUYOSA / MAMORI` | `enemy.KASHIKOSA * attack.TSUYOSA / SEISHIN` | `full HP * attack.TSUYOSA / 100` |
| element | adds `p` percent, but not when `rand % 1000 < R / 5`; nothing from `R` 5001 on | leaves `p` percent of it; 10 percent from `R` 4201 on | adds `p` percent; nothing from `R` 5001 on |
| critical | `enemy.CHIMEIRITSU` and `attack.CHIMEIRITSU` are two chances in a hundred, one is enough. Adds `attack.CHIMEIRITSU / 2 + 90` percent | [adds about one percent](original-bugs.md#fighting) | never |

So a resistance of 1000 halves magic, 4200 leaves a tenth, and no value makes it nothing. Then follows the same spread as above.

**How the player takes it** (`E2PDAMAGERANK`): 3 without HP. Else `attack.SEQUENCE` decides: 1 no reaction, 2 a light one, 4 a middle one, 3 a heavy one, and 0 goes by the damage: below 10 percent of the full HP light, below 40 middle, else heavy.

## States

Times are in frames, 60 a second. Poison takes its damage every 120 frames; an enemy is left with 1 HP by it, a player can die.

**From players to enemies.** `c` is `S / 4` up to 1000, `(S - 1000) / 5 + 250` up to 2000 and `(S - 2000) / 10 + 450` above.

| State | Rule | Chance | Time | Effect |
|---|---|---|---|---|
| stun, by a hit the enemy takes as 1 or 2 | `P2ESTUNTIME` | `(MAHIRITSU + 50 * damage / full HP + 100 - enemy.RES_STUN) / 2` in 100 | `(200 - enemy.RES_STUN) * (30 * damage / full HP + 3 * MAHIRITSU) / 400` | |
| Venom | `P2EPOISONTIME` | `(c + 750) * (1000 - enemy.RES_POISON) / 1000` in 1000 | `tech.TIME + KASHIKOSA / 2` | `-tech.HP / 5` each time |
| Sleep, Bind | `P2ESLEEPTIME`, `P2EBINDTIME` | `(c + 550) * 100 / enemy.SEISHIN` in 1000 | the same | |
| Freeze | `P2EATKDWNTIME` | the same | the same | takes `CHIMEIRITSU`, `MHIRITSU` and `KAIHIRITSU` of the technique, 3 to 25, off the enemy's; [not its speed](original-bugs.md#fighting) |
| Power Down | `P2EPOWDWNTIME` | the same | the same | strength and defence less by the technique's number + `S / 20`, at most by 80 percent |

The stage's script asks for poison after a hit with damage, for a stun only when that hit [counts as 1 or 2](#a-player-hits-an-enemy): more than a quarter of the enemy's full HP, a critical hit, an attack of kind 2 or 3, or the highest step of the spread. For the other states it asks after a hit without damage. A player can be stunned by
every hit that leaves him HP.

**From enemies to players.** An attack names its state in `attack.KOUKA`, and its strength `k` in `KOUKARANK`. `q` is `3 * enemy.KASHIKOSA / SEISHIN + 100 - SEISHIN / 40`, so spirit shields from everything but stun and poison.

| State | Rule | Chance | Time | Effect |
|---|---|---|---|---|
| stun | `E2PSTUNTIME` | `(MAHITEIKOU + 50 * damage / full HP + 100 + m) / 2` in 100 | `(MAHITEIKOU + 50 * damage / full HP + 30 + m) / 4` | `m` is `enemy.MAHIRITSU` for a blow, `attack.MAHIRITSU` for magic, else 0. Magic stuns only with a number above 0, the others only when the script's last argument is 1 or 2 |
| `doku`, poison | `E2PPOISONTIME` | `DOKUTEIKOU + 15 * k + 30` in 100 | `DOKUTEIKOU / 2 + KOUKATIME` | `k` percent of the full HP each time |
| `sleep`; `ashidome`, bind | `E2PSLEEPTIME`, `E2PBINDTIME` | `5 * k * q` in 10,000 | `KOUKATIME * q / 100` | bind from a share attack always takes, for the whole `KOUKATIME` |
| `freeze`, `powerdown` | `E2PATKDWNTIME`, `E2PPOWDWNTIME` | `k * 160 / 100 * q` in 10,000 | the same | takes `k + 150 * enemy.KASHIKOSA / SEISHIN / 100 - SEISHIN / 80` percent, 20 to 80, of speed and [critical rate](original-bugs.md#fighting), or of strength and defence |

`MAHITEIKOU` and `DOKUTEIKOU` come from the core.

## Techniques for the party

`P2PKOUKAMAGIC` ([the table of techniques](techniques.md#techniques) has the numbers). Those for all reach everybody nearer than 30.

| Technique | |
|---|---|
| Heal, Aura | `tech.HP + S + KASHIKOSA` HP for oneself, or for all |
| Cure | takes poison away with (strength 1 to 5) + 5 - `GEDOKU` chances in ten; the [Cure Disk](items.md#what-the-items-do) with 9 - `GEDOKU`. `GEDOKU`, a number of the poisoning attack, is -3 to 3 |
| Raise | brings back those whose backup chip lies near, with 100, 400, 1,600, 3,200 or 6,400 HP |
| Speed | for `TIME + KASHIKOSA`: speed + `tech.SUBAYASA + S / 5`; critical rate and evasion + 3 to 25 |
| Power Up | for `TIME + KASHIKOSA`: strength, defence and full HP + 80 to 1,920 + `S / 5` |
| Resist | for `TIME`: each of the four resistances + 200 to 1,800 |

## What a kill and a death bring

**Experience** (`P2EEXPUP`). Everyone who plays and has HP gets a share of `enemy.EXP`, whoever killed. Each one's EXP Board counts for himself.

| Players | who killed | each other |
|---|---:|---:|
| 1 | 100 % | |
| 2 | 93 % | 47 % |
| 3 | 80 % | 40 % |
| 4 | 80 % | 40 % |

A new level fills HP and MP.

**A fallen player** (`BKCHIPBITEXP`) leaves a backup chip with all his bits and a part of his experience: a fifth of what the level before the present one took, but never so much that the level is lost. Whoever is raised gets the bits back, and of the experience 59, 68, 77, 86 or 95 percent by the strength of Raise
(the Raise Disk: 59), if he has not changed his form.

**Skills** (`P2ESKILLUP`) are [on their own page](techniques.md#how-a-skill-grows).

## From the script to the rules

A stage's script asks when an attack hits: the `BLT` functions for a player's on an enemy, the `BLP` functions for an enemy's on a player ([be.cpp](../../src/game/be.cpp)). Each sends `FIGHTCALC` to [`GAMERAM`](../engine/game-ram.md#messages) with the name of the rule and the values of
the hit, which the engine has put into globals before it calls the script. [One such script](../../lua/02-valley-overworld/01-stag0101-valley-entrance_e614/038-bullet-hit.lua) shows the order: does it land, is it critical, the damage, then the reaction and the states.

* An attack is a number: its kind times 10,000 and, in the rest, which one. Kind 4 is a technique, its rest the technique's first line in `pcTech`; 8 is a technique for the party. For an enemy's attack the rest is the line in `eneatk`.
* `BLTisPlayerBullet` calls below 1,000, 10,000 to 59,999 and 80,000 to 89,999 a player's.
* The five functions for states ask only when the technique is the one for that state (20 poison, 90 sleep, 95 bind, 70 Freeze, 85 Power Down) and give 0 otherwise. The rules themselves answer -1 when the state does not take.
* `BLTgetDamageValue` leaves damage, element and the step of the spread behind for the functions called after it, so the order in the script matters.
* `BLTgetAttributeStr` gives the element's name, and "common" for none and for poison.
