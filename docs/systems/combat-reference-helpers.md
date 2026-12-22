# Combat callback reference ownership helpers

The reference/list utilities comprise **fifteen complete ownership, string
and allocator bodies, 1,732 code bytes**. Retail unwind data
identifies eight additional cleanup bodies, 1,012 bytes.
The contiguous `0x3e9010..0x3e93b8` utility run holds nineteen functions: 816 code bytes in total,
excluding alignment gaps. Retain and allocator selection are direct GAMERAM
calls; the whole run provides the surrounding reference/list contract.

| Address | Bytes | Semantic role / source |
| --- | ---: | --- |
| `0x00130720` | 116 | [Deleting interned-string wrapper cleanup](../../src/engine/attrs/odl/igViewportAttr.inc) |
| `0x001363f0` | 128 | [Unwind reference cleanup](../../src/engine/attrs/odl/igLightStateAttr.inc) |
| `0x00150eb0` | 128 | [Unwind reference cleanup](../../include/dw4/core/igSmartPointer.h) |
| `0x0033e9c0` | 128 | [Temporary owning-reference cleanup](../../src/game/bec/beWeaponInfoRam.inc) |
| `0x003d9bd0` | 128 | [Unwind reference cleanup](../../src/game/beNDMWStatus.cpp) |
| `0x003d9c50` | 128 | [Unwind reference cleanup](../../src/game/beNDMWStatus.cpp) |
| `0x003d9cd0` | 128 | [Unwind reference cleanup](../../src/game/beNDMWStatus.cpp) |
| `0x003d9d50` | 128 | [Unwind reference cleanup](../../src/game/beNDMWStatus.cpp) |
| `0x003e9010` | 128 | [Deleting reference-wrapper destruction](../../src/game/beNDMWLoadIntf2.cpp) |
| `0x003e90d0` | 32 | [Retain one object reference](../../src/game/beNDMWLoadIntf2.cpp) |
| `0x003e9110` | 68 | [Release one object reference](../../src/game/beNDMWLoadIntf2.cpp) |
| `0x003e9160` | 188 | [Retained list-slot replacement](../../src/game/beNDMWLoadIntf2.cpp) |
| `0x003e92b0` | 124 | [Assign from reference storage](../../src/game/beNDMWLoadIntf2.cpp) |
| `0x003e9370` | 56 | [Allocator selection](../../src/game/beNDMWLoadIntf2.cpp) |
| `0x00406e60` | 124 | [Assign from an object pointer](../../src/game/beNDMWGameRam.cpp) |

The generated names describe decoded operations. Address suffixes distinguish
the recovered bodies while their original template and type spellings remain
unknown. The C projects only the reviewed object prefix: an unused first word
and the 32-bit reference word at +4. It does not assert a complete original class.

## Retail unwind identities

The flat retail image preserves GAMERAM's exception-index record at `0x553b80`:
`(0x3fca10, 0xa388, 0x544fd4)`. It identifies the complete callback and its
cleanup table. Six reviewed entries associate concrete frame homes with
physical destructor targets:

| Cleanup entry | Frame offset | Destructor |
| --- | --- | --- |
| `0x545084` | `+0x408` | `0x1363f0` |
| `0x54508b` | `+0x4ac` | `0x1363f0` |
| `0x545099` | `+0x4a8` | `0x3d9d50` |
| `0x5450a0` | `+0x4a4` | `0x3d9cd0` |
| `0x5450a7` | `+0x4a0` | `0x3d9c50` |
| `0x5450ae` | `+0x49c` | `0x3d9bd0` |

Another entry at `0x545117` associates `+0x434` with `0x150eb0`, the cleanup
used by a nearby-target list. The four factory-reference destructors form a
contiguous 512-byte run at `0x3d9bd0..0x3d9dd0`, equal to the destructor at `0x3e9010`.
The two engine copies are scheduled for size (`,s`) and the game's for speed (`,p`), so their branches differ
while the ownership rule is the same.

These are physical cleanup identities and verified object-prefix operations.
Distinct entry points do not establish distinct original template spellings.
The protected ranges are in [exception unwind](../engine/exception-unwind.md).

The string cleanup at `0x130720` releases its nonnull token by decrementing the
word at token−4. At zero it calls `StringChunk_ReleaseHeader` with both the owner
stored at token−8 and the header address token−8. It then optionally deletes the
wrapper for a positive signed-short flag, returns the wrapper and leaves its word
unchanged. The `0x33e9c0` cleanup is the packed object-reference operation below;
its unwind entry disproves a plain-vector interpretation of the temporary at
`+0x3e8`. These two complete bodies total 244 bytes.

## Ordering and destruction

Release does nothing for null. Otherwise it decrements the full word at +4,
reloads it and destroys the object when its low 23 bits are zero. The destructor
receives the object pointer in `a0`.

Both assignments capture their incoming pointer, retain a nonnull replacement,
then read the outgoing destination pointer. They release that object using the
same low-23-bit destruction test, publish the captured replacement and return
the address of destination storage. One entry reads the incoming pointer from
source storage; the other receives it directly. Retain precedes release, so
ordinary self-assignment balances ownership without a separate identity branch.

These helpers operate on the packed word, not just a separately stored count.
The readable mask widens the loaded signed word before masking with
`0x7fffffULL`, which gives the original's two doubleword shifts. This is the same destruction boundary seen
in the engine's [object-reference fields](../engine/object-fields.md).

Deleting destruction first checks the wrapper pointer. It releases the contained
object using the same packed-word rule, then frees wrapper storage only when
the deletion flag narrowed to a signed short is positive. The contained word is
not cleared. This is a second complete body with the same operation sequence as
the nearby-query compiler's [emitted destructor](combat-helpers.md).

Retained slot replacement increments a nonnull replacement before reading the
old slot. That read and release are unchecked; count and index tests guard only
the final store. Destruction can change list storage, so the final store reloads
the data address. No bounds check is moved ahead of the old-slot read.

Allocator selection uses the incoming fallback when the direct-mode byte at
`0x554c14` is nonzero. Otherwise it resolves the selector word through
`Memory_GetAllocatorBySelector`. The direct path never reads the selector.

The data getter at `0x3e9090` and the word getters at `0x3e90f0` and `0x3e9240` read an `igDataList`'s
`_data`; the index is not checked.

## Source shape

The list count is a four-byte load that is widened; an eight-byte load would read the neighbouring member. Allocator
selection is an explicit `if`/`else` or a conditional return; assigning the result first compiles differently.
