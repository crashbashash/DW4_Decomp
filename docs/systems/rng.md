# Random numbers

The game has one generator, and it starts from the same number each time the console is switched on. So everything that seems to be chance follows from how many numbers have been drawn since then.

It is the Mersenne Twister MT19937 (`igMersenneTwisterRandomNumber`) in the authors' older program (`sgenrand`), which spreads the seed with the factor 69,069; the one of 2002 has another. The seed is **5150**. Nothing sets another one: not loading a game, not changing the stage. A savestate holds the generator, the game's own save does not.

In memory it is at `0x006ff180`: the place in the present block of 624 (`_mti`) at `+8`, the block at `+0xc`. A draw takes one word and moves `_mti` on by one. Writing the word at `_mti` decides the next number. `scripts/p2s_ram.py` takes the memory out of a savestate.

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
| hits, critical hits, damage, states, the growth of skills | `beNDMWGameRam::onMessage` | 28 places; a hit draws several ([combat](combat-damage.md)) |
| [drops](drop-tables.md#the-roll) | `beGenerater::dropItemsForDead` | 10,000 |
| revision and sockets of a new [item](items.md#revision-and-sockets) | `beNDMWItemRevisionBase`, `beNDMWItemRevisionPocketBase` | 6,000, the level, 620 |
| bits and the Cure Disk | `beNDMWItemInstant::use`, `beNDMWItemDisk::use` | |
| [CNOS](items.md#shops), booster packs of cards | `beNDMWShopCtrl40`, `beNDMWShopCtrlA2` | 10,000, 1,000 |
| where an enemy goes | `beModelCtrl::updateMapAI` | 16 |
| how long an action waits, how a particle is turned | `beAction2::startWaitCheck`, `beParticleCtrl2::onMessage` | |

Lua's own `math.random` uses another generator, the C library's, and no script calls it.

## How it goes in play

| Moment | Drawn so far |
| --- | ---: |
| title screen, creating a character, however long | 0 |
| first arrival in the lobby | 16 |
| at the gate to the first world, in one run | 4,078 |
| after the practice stage, in the same run | 5,258 |

In the lobby about 26 numbers go by each second, for the people walking about. In a stage nothing is drawn while one stands still and no enemy is near.

So a run cannot be foreseen from the start, as it depends on the time spent in the lobby. From a known place it can. Entering `stag0102` from the gate draws exactly three numbers, for its three groups of crowns, so what is met there is settled at the gate. It does not matter how long one takes to reach the enemies.

To get another result, spend numbers first: wait in the lobby, or enter another stage.

## Open questions

* What draws about six numbers a second in one state of Goblin Pass where nothing seems to happen. By the table above it can only be a script, an action's wait or a particle.
