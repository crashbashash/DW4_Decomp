# Model actions and when they end

An **action** moves a model's bones and lights: `beAction2` ([beAction2.cpp](../../src/game/beAction2.cpp)) plays it. The [model controller](model-controller.md) starts one with an `ACTION` command and waits
for its end with `WCHECK Action`.

## Parts of an action

An action is a list of parts (`beAction2Data._comList`). They start in order until one holds, and every started part goes on each frame.

| Part | Does | Holds |
| --- | --- | --- |
| `MOTIONSET` | plays an animation, blended with the one before; loop mode `L` repeats it | no |
| `JOINTSET` | runs the model's own time from one frame to another, once or in a loop (`L`) | no |
| `FADESET` | `I...` fades in, `H...` hides the model at once, everything else fades out | no |
| `FLASHSET` | draws the model in plain colour for four frames | no |
| `WAITCHECK` | waits, below | yes |

`updateRam` serves them in the order `MOTIONSET`, `JOINTSET`, `FADESET`, `WAITCHECK`, `FLASHSET`. A `JOINTSET` that ends in a frame therefore also ends a `WAITCHECK Joint` in that frame.

`ISCOMEND` answers yes when all parts have started and no `WAITCHECK` is pending. A fade that still runs does not count. A part of a class retail does not know
hangs the game, since the walk neither starts it nor steps over it.

The name of an action is a message to the group `ACTION`. A few names are no action: `NDSP` stops the model's animation and clears everything it added, `ONFREEZE` and `OFFREEZE` stop
and restart all its clocks, and `ISRUN`, `GETNAMELIST`, `GETAPPEARANCELIST` and `GETBONEMATRIX` ask. A newly started action is announced with `ACTION_BROADCAST`.

## WAITCHECK

The first letter of the type decides:

| Type | Goes on when |
| --- | --- |
| `Joint` | the `JOINTSET` reached its end; in a loop, when it went round |
| `Motion` | the animation reached its end, or has none |
| `Frame` | the timer `WAIT` of so many frames has run out |
| `R...` with `S` as its fourth letter | at once; it only stores the smallest random time |
| `R...` | like `Frame`, with a random time between the stored one and its own |
| anything else | never |

The state is cleared before the next part starts, so the next part may wait again.

## The clocks

The world clock counts nanoseconds in 64 bits ([system clock](system-clock.md)). Every timer and node reads it the same way, which costs exactness twice:

```
ticks = low 32 bits of (clock >> 18)          one tick is 262,144 ns
time  = ((int64)((float)ticks * scale) << 18) + bias
```

- Times move in steps of about a quarter of a millisecond.
- From 2^24 ticks on, after about 73 minutes, a float no longer holds every tick, and the steps grow.

**Named timers** belong to one running model (`beBaseInfoRam::startTimer` and its companions). A timer has run out when `duration < elapsed`, not when they are equal; a timer that does not exist has run
out too. `setTimerScale` changes the speed without a jump. `getTimerFrameDelta` gives the time since the last frame in frames of 1/60 second, never more than 3.

A `JOINTSET` compares in the same strict way: at exactly the end nothing happens yet. A loop whose start is not before its end hangs the game, as retail never leaves the loop that takes the
span away.

## Floating point is not host floating point

The EE rounds toward zero, makes tiny numbers zero, knows no infinity and no NaN, and gives the largest number for a division by zero. The data shows it. A number of frames becomes nanoseconds by
`(int64)(1e9f * frames / 60.0f)`, and for 30 frames that is:

```
host:  1e9f * 30 = 0x50df8476    500,000,000 ns
EE:    1e9f * 30 = 0x50df8475    499,999,968 ns
```

Savestates of the retail logo hold 499,999,968 as the duration of this wait. The conversion from float to a 64-bit number goes by the magnitude: from 2^64 on it gives 2^64 - 1, whose
negative is 1.

## When the logo ends

| Action | Parts |
| --- | --- |
| `OPEN` | `FADESET IN 10`, `JOINTSET 0-30 OS`, `WAITCHECK Joint` |
| `CLOSE` | `FADESET OUT 30`, `WAITCHECK Frame 30` |

Both end when 1,908 ticks have passed, 500,170,752 ns: 1,907 are not enough. At 16,666,667 ns a frame that is the 30th frame when the start lies at least 170,742 ns inside its tick, else the 31st. Over all
starts, that is about 35 to 65.

Beyond 2^24 ticks the two clock values have to be converted one by one and then subtracted. Starts at the ticks 2^25 + 1, 2^31 and 2^31 + 255 end at the frames 30, 33 and 29.
These numbers come from the clock arithmetic, not from a measurement on the console.

## Reproducing the code

- The conversion of `1e9f` tells whether a file was built for speed: with `,p` in the level the number is loaded by its bits, otherwise it is made from the whole number. [Build profiles](build-profiles.md) has the rest.
- The part list has to be read again for the test, the body and the end of the loop. The compiler joins these reads unless the list has its own type and the class test is a virtual call.
- In `updateFadeSet` the limit goes through a `const` getter. Every plain spelling swaps the two float registers, and turning the comparison round changes the instruction.

## Open questions

- What the random wait is for. Its arithmetic looks like a wait on a beat.
- Whether an `ACTION` command always finds its action by equal names was checked in one pack only (entry 620 of `AREA.AFS`).
