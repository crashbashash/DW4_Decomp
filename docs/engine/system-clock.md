# The clock

The world clock is `igInsightCore::_worldTime`, a 64-bit number of nanoseconds. Everything that moves reads it.

```
timer 1 of the EE -> p2ReadNanoseconds -> igPsx2LongTimer -> igInsightCore::handleEvents -> _worldTime
```

## How it runs

`handleEvents` samples it once a frame, before any manager is updated. The difference to the last sample is multiplied by `_currentToWorldTimeFactor` and shifted right by 18, so 262,144 means real time. Drawing never
moves the clock.

The smallest step is 100 ns: the timer counts at 9.216 MHz, and the function turns its count into units of 100 ns.

`beSystem::update` stores the length of the frame for the game: `_frameTimeL` in nanoseconds and `_frameTimeF` in frames of 1/60 second.

**A frame is not 16,666,667 ns.** Measured in the running game over six seconds (361 frames):

| | ns |
| --- | ---: |
| shortest | 16,125,200 |
| longest | 17,119,500 |
| mean | 16,683,466 |
| standard deviation | 171,657 |

The mean is close to 1/59.94 second. No limit is set on a long frame: when loading holds up the loop, the clock jumps. The managers that must not follow have limits of their own, such as the
[loading card](stage-loading.md#the-cards-clock).

## Stopping and starting

`igLongTimer` can stop, go on and start anew. While stopped it returns the time it had; going on continues from there. Stopping twice or going on twice changes nothing.

Starting the insight a second time (`igInsightCore::begin`) forgets the last sample but not the timer's sum. The next frame then adds the whole time again. It is called once in the game, so this does not show.

The game does not stop the clock to pause. It freezes the parts one by one (`ONFREEZE`): models, enemy generators, sound, and the [messenger](messenger.md#delayed-messages).

## Checking it in a savestate

```sh
python3 scripts/system_clock_probe.py verify STATE.p2s        # the clock and a running WAIT timer
python3 scripts/clock_dispatch_probe.py STATE.p2s             # the managers' order
```

In two states taken while the logo closes, the clock object lies at `0x006e98d8` and its scheduler holds 35 managers, `beAction2` as the 18th. The logo's timer `WAIT` has:

| | |
| --- | --- |
| duration | 499,999,968 ns, as the [EE's arithmetic](model-actions.md#floating-point-is-not-host-floating-point) gives for 30 frames |
| start | 211,354,781,300 ns, tick 806,254 |
| base | -211,354,648,576, that is -(806,254 << 18) |

The timer is still there at 211,788,455,800 ns and gone at 212,172,185,800. The predicted end, 211,854,819,328, lies between.

## Open questions

- Why the length of a frame varies by half a millisecond.
