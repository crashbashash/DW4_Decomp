# Immediate GAMERAM combat helpers

Three functions of [beNDMWGameRam.cpp](../../src/game/beNDMWGameRam.cpp) the combat commands call first: the 132-byte technique-row lookup
(`0x003fc6f0`), the 652-byte query for nearby targets (`0x003fc780`) and a 128-byte deleting destructor (`0x003fc670`).

## Technique row

The player folder's `WAZALIST` property contains an object-reference list.
Each `beNDMWItemWaza` has `_recNo` at +12 and `_baseNo` at +20, independently
named by the reflected fields. The helper walks the cached signed count and
four-byte buffer references. The first matching base number writes `_recNo` to
the output word and returns. Empty/negative counts or no match leave the output
unchanged. Duplicate keys therefore select the first item.

The actual incoming `a0` receiver is unused; player, base number and output
occupy `a1`, `a2` and `a3`. Incidental integer return-register contents are not
part of its void signature.

The matching body uses generated `igObjectList::_count`/`_data` and
`beNDMWItemWaza::_baseNo`/`_recNo`. A natural indexed loop produces the original
initial signed comparison and pointer induction. Declaration order preserves
the register allocation; comparing the key first preserves the original branch
operand order.

## Nearby group query

The helper allocates an int list, asks the supplied group for `GETMATRIX`, and
caches the returned integer count. For each index it obtains the corresponding
id and matrix, except the explicitly excluded id. Matrix translation is copied
to a three-float temporary, then the center is subtracted in x/y/z order.

Squared distance uses the original operation order: y² and x², their accumulator
sum, then z² plus that sum. Only a strict result below `900.0f` proceeds, so an
exact radius of 30 is excluded. For each admitted member it:

1. Pushes the messenger argument context.
2. Selects the supplied group and id.
3. Sets run-check to one and dispatches `GETHP`.
4. Appends the id when the integer result is nonzero.
5. Pops the argument context.

Negative HP results also pass the nonzero test. Order and duplicate ids are
preserved. Growth reloads the list buffer afterward, including relocation.
Messenger fields are reloaded between services; a replacement made by a service
is observed by subsequent calls.

Result storage receives the list reference, retains it, and releases local
ownership. Destruction tests the low 23 reference-count bits after the full word
decrement. The helper explicitly returns zero in `v0`. Its arguments occupy
output `a0`, receiver `a1`, group `a2`, excluded id `a3` and center `t0`.
The query returns the list by value, which gives the 256-byte frame; the natural indexed loop places
component-address lifetimes inside the admitted-member branch.

The same compiler unit emits the complete 128-byte deleting destructor at
`0x3fc670`. It releases the held object using the low-23-bit rule, invokes the
delete entry when its signed low-16-bit deletion flag is positive, and returns
the wrapper pointer. The delete symbol has an explicit binding to `0x100610`.

[Explicit emitted-function ownership](../engine/emitted-functions.md) verifies
both complete bodies before placing either one;
no extra code is ignored. The symbol reader correctly handles compiler binding
13. Exceptions are disabled for this compiler unit to suppress new unplaced
metadata; the original retail data remains in the layout.

## Limits

`0x3fc74c` is a reviewed zero alignment word after an unconditional jump; the
row/query pair has 195 executable words.

Property lookup, allocator/factory, list growth/destruction and messenger
services are separate dependencies. Appending after an allocation failure,
MMU fault behavior and arbitrary aliases into compiler scratch storage are
not established.
