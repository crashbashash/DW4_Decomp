# Where the console calculates differently

The PS2's numbers are not those of other machines: they are cut off instead of rounded, know no infinity and no NaN, and a division by zero goes on with a very large number. In most places that shows in the last digit only. In
a few it decides something. The second half of this page is about those. Chance has [a page of its own](../systems/rng.md).

## The rules

| | `float` (the FPU) | `float` on VU0 | `double` |
| --- | --- | --- | --- |
| done by | the processor | the processor, in inline assembly | software: Sony's version of GCC's [fp-bit.c](../../src/libgcc/fp-bit.c) |
| `+ - *` | cut off toward zero | cut off | cut off |
| `/`, square root | to nearest | cut off | cut off |
| smaller than the smallest normal number | 0 | 0 | 0 |
| too large | the largest number | the largest number | infinity |
| `x / 0` and `0 / 0` | the largest number, with the sign of the two | the same | infinity, NaN |
| root of a negative number | the root without the sign | the same | NaN |

- **A sum has a limit of its own.** Of the smaller operand the FPU keeps one bit below the last place of the larger one; VU0 counts them all. So the two can differ in the last bit of the same sum.
- **`a * b + c` is two steps,** each cut off. There is no fused operation, though the instruction is called `madd`.
- **To a whole number** a value is cut off. Out of range, an `int` gets the nearest `int`; a `long long` [goes by the size](model-actions.md#floating-point-is-not-host-floating-point).
- **From a whole number** (`cvt.s.w`) it is cut off too: 16,777,219 becomes 16,777,218.
- **Whole numbers divided by 0** do not stop the program: none of the 149 divisions in the game's own code has a test. The quotient is -1, or 1 for a negative number, and the remainder is the number itself.
- **Sine, arc tangent and their relatives** are newlib's `float` functions, in the source. The VU's estimates for them are used only by the [drawing programs of VU1](vu1-programs.md).
- **`double`** is what Lua calculates in. Its scripts keep fractions: half of 25 HP is 12.5 when it is compared, and 12 when it is taken off.

### Constants

The compiler of the game and the engine rounds a constant to the nearest number. The one for newlib, libgcc and the libraries of Sony and CRI cuts it off. A constant copied from their source into another language comes out
one bit higher wherever nearest means up: 52 constants in newlib's `float` functions, among them

| In | Written | On the disc | To nearest |
| --- | --- | --- | --- |
| `kf_sin.c`, `S1` | `-1.6666667163e-01` | `0xbe2aaaaa` | `0xbe2aaaab` |
| `kf_cos.c`, `C1` | `4.1666667908e-02` | `0x3d2aaaaa` | `0x3d2aaaab` |
| `ef_atan2.c`, `pi_o_2` | `1.5707963705e+00` | `0x3fc90fda` | `0x3fc90fdb` |

`IGPIf`, the engine's own pi, is `0x40490fdb`.

### Reading the source

- `!(a <= b)` is simply `a > b`. The two differ only for a NaN, which a `float` cannot be here. The source is written so because the compiler makes other instructions of it.
- `igIsNegativef` looks at the sign bit, so -0 counts as negative.
- The order of a sum counts, as every step is cut off.

## Where it decides something

| Where | What happens on the console | With ordinary arithmetic |
| --- | --- | --- |
| **A movement in no time**: `beModelCtrlMoveObject::start` divides by the square of the frames. 131 movements of the disc have 0 frames | The change of speed is the largest number, so the model has its full speed, or stands, at the next step | The change is infinite. A model that goes on after a freeze may make a step of 0 frames, and 0 * infinity is a NaN. The source's `!(speed <= limit)` happens to catch it; `speed > limit` lets it through, and it stays in the speed and the place for good |
| **A vector of length 0** made one long: `igVec3f::normalize`, as in `beModelCtrlInfoRideOn3::move` (quicksand) for a rider exactly in the middle | 0 times the largest number is 0: no pull | NaN in the place |
| **Turning half round**: `beModelCtrl::updateDirection` compares both ways | `atan2f(0, -1)` is `0x40490fda`, a little less than half of `FULL_CIRCLE`. So from 0 to the back the angle goes up, and from there down again, the same way back | An `atan2f` that gives `0x40490fdb` makes both ways equal, and the figure turns the other way. The player turns at once, so this shows with figures led by an AI |
| **Which model is drawn**: `igLod` goes by the square of the distance. Some cameras stand exactly 100 from the player, and his models change at 10,000 | 9,999.996, so the detailed one | 10,000.006, so the simple one |
| **How long a wait is**: [`FramesToTime`](../../include/dw4/game/beTime.h) | 30 frames are 499,999,968 ns | 500,000,032 ns. A timer moves in steps of 262,144 ns, so only some lengths end one step later: 17 of the first 3,600 whole numbers, the first at 479 frames. For about one start in 64 that is a frame more |
| **The clock after 73 minutes**: a `float` no longer holds every tick | The tick is cut off, never past the present | Some ticks are rounded up, into the future |
| **Is a box in the picture**: `igFrustCullTraversal::testBoxAgainstMatrix`, for an empty box (from the largest number to its negative) | It counts as crossing the edge, and is drawn | Infinities and then NaN. Of 40,000 cases 1,906 gave another answer, mostly "inside" |
| **Between two rotations**: `igQuaternionf::slerp` changes its method at a cosine of 0.92 and its direction at 0 | cut off, on VU0 | The other method within 1e-7 of 0.92, up to 0.02 away; the other way round within 1e-7 of 0. Neither came up in 360,000 ordinary cases |
| **Walls and floors at their edges**: `igIntersect::intersectRay` asks for the sign of three numbers, `nearestHit` takes the first of two equal distances | The last bit decides whether a ray along the common edge of two triangles meets one, both or neither | Another one may answer. Read in the source; no place in a stage is known where it shows |

**How a model moves.** The step of a frame is never exactly 1. The timer counts whole ticks, 63 or 64 a frame, so `getTimerFrameDelta` gives 0.990904 or 1.006633, and a model's speed is multiplied by that. Whoever calculates
with 1 instead ends elsewhere.

## Where it does not matter

| Where | Why |
| --- | --- |
| Hits, damage, states, drops, prices, experience | [Whole numbers](../systems/combat-damage.md) from beginning to end. Only `BLTgetDamageRank`, how hard an enemy is hit, divides `float`s, and compares with a half and a quarter, which rounding cannot cross for numbers so small |
| Division by 0 in the damage formulas | only [crates and barrels](../systems/enemy-data.md) have 0 defence and speed, and their scripts do not ask for the damage. Power Down leaves an enemy at least a fifth of his defence |
| Fades in no time (180 on the disc) | the first step passes the limit, with the largest number as with infinity |
| Hiding (`HIDE`, 262 times without a time) | nothing is divided |
| Random waits | all limits are whole numbers of frames, so the range is exact |
| Matrices of bones | with numbers of ordinary size a chain of 16 bones is off by 0.00005 at most |
| [Enbaya](../systems/enbaya.md) animation | every key adds to the one before, so the error grows: after 1,000 keys 0.000007 in the rotation and 0.0009 in the place |
| Where the camera is | a distance of 100 comes out 0.00005 off |

## How sure this is

- A fight in `dng101b1`, played in PCSX2 and recorded for 1,023 frames, was calculated again from this source with these rules, the same input and the same length of every frame. The player's place, HP and sequence, the enemy's, and
  the position of the random numbers were the same in every frame, to the last bit. So were the 646 camera matrices of two walks.
- The VU0 functions were compared one by one with C that does the same steps in the same order: up to 1,280,000 cases each, equal to the last bit.
- `double`, the constants and the counts of the disc's data are read from the program and the archives.

Open:

- All measurements were made in PCSX2, not on a console. Whether the console's own divider rounds to nearest, and what its adder keeps of the smaller number, was not tested.
- PCSX2 takes `0x7f7fffff` for the largest number of the FPU. Sony's hardware goes up to `0x7fffffff`, about twice as much. No place is known where that makes a difference.
