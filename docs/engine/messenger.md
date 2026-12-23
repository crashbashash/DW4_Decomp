# Messages between managers and scripts

`beMessenger` ([beMessenger.cpp](../../src/game/beMessenger.cpp)) is how the game's managers and the scripts talk to each other. A message is a text, sent to a named group, and
answered through lists of typed values.

## Receivers

A manager registers each of its running infos (`beBaseInfoRam`) with a group name, the info's name and a number. Sending names the same three:

| Part | Matches |
| --- | --- |
| group | the text, exactly |
| info name | the text; a missing name on either side matches everything |
| number | the number; -1 on either side matches everything; **-2** means the first receiver that is not running, and only that one |

For each receiver its manager's `onMessage` is called, and `onMessageText` when that returns false. The run check (`setRunCheck`) leaves out receivers that are not running; it holds
for one send, since selecting receivers clears the arguments, and `-2` ignores it.

Two messages never reach a receiver:

- `SEARCH` answers with a truth value and the number of receivers that match.
- `FIND_SPACE` answers with the first receiver that is not running, whatever its number, or with nothing.

## Selections are remembered

The last 64 selections of group and info name are kept, the newest first. The number is not part of them. A selection that found receivers is not looked up again.

**A receiver that registers later is not added to a remembered selection.** Nothing in `registerReceiver` clears the old ones; only a selection that found nobody is looked up again.

## Arguments and answers

`beMessengerArgData` has one list each for truth values, whole numbers, floats, 64-bit numbers, vectors, matrices, objects and texts. The same object carries the arguments to the receiver and the answers
back. `sendNamed` and the others clear it before they send. A sender with arguments therefore calls `selectReceivers` first, appends, and then calls `dispatchSelected`.

The scripts' `sd` sends a message. Its arguments are one text, split at each `/` ([be.cpp](../../src/game/be.cpp), `Lua_sd_OptionalArg`):

| Part | Value |
| --- | --- |
| `I<-12>` | whole number |
| `L<12>` | 64-bit number, not negative |
| `F<1.5>` | float |
| `V<...>` | vector |
| anything whose second character is not `<` | text |

There is room for 12 parts and 1,024 characters. The parts are not counted, and a text that is too long is cut in the caller's own string.

A receiver that sends messages of its own saves the current arguments with `pushArgContext` and gets them back with `popArgContext`. There are four spare
argument objects. `_pushPopCount` counts the levels, but nothing looks at it: a fifth level takes the object with the arguments saved first, and they are lost.

`resolveEnumValue` remembers the last enum value it looked up. It copies the name into a buffer of 16 bytes without a check. A name that is not found gives -1 and is not remembered.

## Delayed messages

`sendDelayedNamed` and `sendDelayedGroup` put a message in a queue ordered by time. The delay is in frames, 16,666,666 nanoseconds each, on the insight's 64-bit clock
([system clock](system-clock.md)).

- Messages with the same time keep their order.
- The queue starts with 32 records and grows. A record exchanges its argument object with the messenger's, so the arguments are moved and not copied.
- `update` sends what is due. A message queued during that may still go out in the same update, but no more messages go than there were records at the start.
- While the messenger is frozen (`setFreezeTime`), nothing is sent and every time in the queue moves on with the clock.
- `update` clears the current arguments at its end, unless the messenger has no memory yet.

## Memory

The first message or info makes the memory: 64 selections, 32 delayed messages, four spare argument objects and the current one. `resetMemory` lets go of all of it, the registered receivers
too.
