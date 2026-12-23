# Random numbers

The game has one generator, and it starts from the same number each time the console is switched on. So everything that seems to be chance follows from how many numbers have been drawn since then.

It is the Mersenne Twister MT19937 (`igMersenneTwisterRandomNumber`) in the authors' older program (`sgenrand`), which spreads the seed with the factor 69,069; the one of 2002 has another. The seed is **5150**. Nothing sets another one: not loading a game, not changing the stage. A savestate holds the generator, the game's own save does not.

In memory it is at `0x006ff180`: the place in the present block of 624 (`_mti`) at `+8`, the block at `+0xc`. A draw takes one word and moves `_mti` on by one. Writing the word at `_mti` decides the next number. `scripts/p2s_ram.py` takes the memory out of a savestate.

**Everybody draws from this one sequence**: fights, drops, enemies, buttons, shops, scripts. There is none for looks alone. So one draw more or fewer, by whomever, gives everything after it another number. A draw below `n` is
`getNumber() % n`, both without a sign.

## Who draws

**The scripts** with `SYSgetRandom(n)`, a number from 0 to n - 1. All 112 places are in [rng-sites.tsv](rng-sites.tsv).

| For | Stages | n |
| --- | --- | --- |
| [crowns](enemy-spawn-system.md#crowns), once for each group when the stage starts | `stag0102`, `0104`, `0201`, `0202`, `0301`, `0302`, `0304` | 420, 300, 240 or 180 |
| helpers of SkullGreymon and ShogunGekomon | `stag0202`, `stag0302` | 122 |
| which enemy is shown on the first visit | `stag0101`, `0201`, `0301`, `0403` | 100 |
| the platforms of the Electro Mine | `dng412b3`, `dng412b4` | 2, 3, 20 |
| which rooms are joined | a quest dungeon (entry 540) | 4 |
| how bosses take a hit, where they appear | the arenas | 2 to 6 |
| which way people in the lobby walk | the four parts of the lobby | 2 |

**The program:**

| For | Function | |
| --- | --- | --- |
| hits, critical hits, damage, states, the growth of skills | `beNDMWGameRam::onMessage` | 29 places; [a hit draws several](#in-a-hit) ([combat](combat-damage.md)) |
| [drops](drop-tables.md#the-roll) | `beGenerater::dropItemsForDead` | 10,000 |
| revision and sockets of a new [item](items.md#revision-and-sockets) | `beNDMWItemRevisionBase`, `beNDMWItemRevisionPocketBase` | 6,000, the level, 620 |
| bits and the Cure Disk | `beNDMWItemInstant::use`, `beNDMWItemDisk::use` | |
| [CNOS](items.md#shops), booster packs of cards | `beNDMWShopCtrl40`, `beNDMWShopCtrlA2` | 10,000, 1,000 |
| what a figure or a thing with an AI does next | `beModelCtrl::updateMapAI` | 16. [By far the most draws](#things-that-draw-all-the-time) |
| how long an action waits | `beAction2::startWaitCheck` | hundredths of a frame. Only the runs of Mammothmon and Scorpiomon, `g_numez01` in `stag0101`, and the button `g_atcksabtnz02` in `stag0202` and `stag0204` |
| how a particle is turned | `beParticleCtrl2::onMessage` | 6,144, when a script asks for more than a full turn |

The only other generator in the program is the C library's `rand`. Lua's `math.random` uses it, and no script calls that.

## Things that draw all the time

A model whose info has AI maps (`AIM`) draws one number each time its `AITIMER` runs out, when it is in control and has a target. That holds for enemies, but also for people, and for **buttons, gates, cannons and teleporters**, though nothing is
seen to happen. Most choose once a second. Counted in savestates of 98 stages, entered in a new game, 120 and 600 fields after the start with nobody pressing anything:

| Stage | Drawn in the 8 seconds between | With an AI |
| --- | ---: | --- |
| `stag0102` | 0 | nothing yet |
| `dng102b1` | 16 | 2 buttons `g_dbutton1` |
| `dng102b3` | 32 | 3 of them and the gate `g_dreturngate` |
| `stag0204` | 72 | 7 cannons, 4 buttons that choose every two seconds |
| `stag0304` | 257 | 28 cannons, 3 of `g_poison01z03` |

In 77 of the 98 stages the number of such models and their timers gives the draws to within two. In the others a scene held them still for part of the time, or their timers changed.

## In which order

### In a frame

The managers draw in the order in which they are [updated](../engine/engine-boot.md#order-of-the-managers). In 82 of the 89 stages with a player that is:

| | Draws for |
| --- | --- |
| `beMessenger` | messages that were sent with a delay and are due |
| `beFileListInfoManager` | the stage's first scripts, so the crowns |
| `beDemoManager` | scripts in a scene |
| `beAction2` | random waits |
| `beNDMWMdlEffect`, `beNDMWMdlEBullet`, `beNDMWMdlPBullet`, `beNDMWMdlEnemy`, `beNDMWMdlItem`, `beNDMWMdlPlayer2`, `beNDMWMdlObject` | their models, see below |
| `beMatCtrl` | scripts of the areas somebody enters or leaves |
| `beNDMWStatus` | shops, the use of items |
| `beGenerater` | drops, the scripts of a beaten group |
| `beNDMWMdlPlayer` | the players |

The seven others are `stag0103`, `stag0205`, `stagBS01` and `stagBS03` to `stagBS06`, where the managers of the models stand in another order.

Within a manager it goes by the stage's list of infos, and in each by the number of the model. **One model** first chooses by its AI, then runs the commands of its sequence, then tries its hit boxes (`beModelCtrl::updateRam`). A hit box
that touches somebody runs his script at once. So a hit draws in the turn of what hits, mostly a slash or a shot, not of the one who is hit.

### In a hit

A script asks step by step, and each question draws for itself. The usual script of an enemy, hit by a player:

| Question | Draws | When |
| --- | --- | --- |
| `BLTisHitCheck` | 10,000 | not for a technique |
| `BLTisCritical` | 200; a technique 1,000 with an element, 100 without | |
| `BLTgetDamageValue` | 1,000 for the element | a weapon with a medal, when there is damage |
| | 4, then 25 times the damage | when there is damage |
| `BLTcalcSkillUp` | 100,000 | while the skill can still grow |
| `BLTgetStunTime` | 100 | the enemy takes the hit as 1 or 2 |
| `BLTgetPoisonTime` | 1,000 | Venom, unless he is beaten |
| `BLTgetSleepTime`, `BLTgetBindTime`, `BLTgetAttackDownTime`, `BLTgetPowerDownTime` | 1,000 each | without damage, each for its own technique. They come before `BLTcalcSkillUp` |

A player, hit by an enemy: 100 for the guard and, if that fails, 100 for the hit (only blows); 1,000 for the element (only blows, with a resistance other than 0); 10,000 for the critical hit (not for a share of the HP); 4 and 25 times the damage; then 100 for the
stun, and one for the state the attack has.

**A drop** draws 10,000 when the beaten enemy has gone, in the turn of `beGenerater`. A weapon or a core that falls draws three more at once: 620 for the sockets, 6,000 and the first player's level for the revision. A board has
no sockets and draws two.

### What else moves the sequence

- The time: an AI's timer goes by the clock, so the length of the frames decides in which of them it runs out.
- What is in the picture: a motion that ends sets off the next action. `igAnimationCombiner::updateAnimStates` moves a figure's motions on when the game updates and again when the figure is drawn. When this source was compiled for another
  machine and drew a little more than the console, an enemy outside the picture ended its motion one frame earlier, and all numbers after it fell differently. Which line does it is not known.
- Rounding in the last digit, only where it [decides something](../engine/arithmetic.md#where-it-decides-something).

## How it goes in play

| Moment | Drawn so far |
| --- | ---: |
| title screen, creating a character, however long | 0 |
| first arrival in the lobby, after 1, 5 and 15 seconds | 7, 19, 51 |
| at the gate to the first world, in one run | 4,078 |
| after the practice stage, in the same run | 5,258 |

In the lobby that is 3 numbers a second while the first message stands, and 9 a little later, when more people walk about.

So a run cannot be foreseen from the start, as it depends on the time spent in the lobby. From a known place it can. Entering `stag0102` from the gate draws exactly three numbers, for its three groups of crowns, so what is met there is settled at the gate. It does not matter how long one takes to reach the enemies.

To get another result, spend numbers first: wait in the lobby, or enter another stage.
