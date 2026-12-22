# Memory pools

Where the engine's memory comes from. A **pool** (`igMemoryPool`) hands out blocks. A **context** (`igMemoryPoolContext`) gives each purpose a pool. The files are
[igMemoryPool.inc](../../src/engine/core/igMemoryPool.inc), [igMemoryPoolContext.inc](../../src/engine/core/igMemoryPoolContext.inc) and
[igAliasMemoryPool.inc](../../src/engine/core/igAliasMemoryPool.inc). The pool the game's memory really comes from is
[the arena allocator](arena-allocator.md).

## The context

A context has 46 numbered places, the handles of [igMemoryPoolHandles.h](../../include/dw4/core/igMemoryPoolHandles.h): Bootstrap, Default, Current, NonTracked, MetaData,
String, Vertex, Texture and so on, and sixteen for the user. A place holds the pool, a name of at most 127 characters and the settings the pool is built from.

The program has one context, made before the object system runs. Contexts can be stacked, and `getMemoryPool(handle)` returns the pool, builds it when its settings say "on
demand", and otherwise asks the context below. The game never stacks a second one. If it did, the fourth would break retail: `pushMemoryPoolContext` takes four, but
`getCurrentMemoryPoolContext` returns null as soon as there are four.

## The game's pools

The settings are a text in [GameMain.cpp](../../src/game/GameMain.cpp), in the form of an `.ini` file. Six pools have memory of their own:

| Pool | Bytes | Also used as |
| --- | ---: | --- |
| User1 | 10,485,760 | Texture, Image |
| Default | 5,951,424 | Temporary, Level, Attribute, User0, List, Vertex, Application, World, Actor, Frame, Physics, AI, Clut, Audio, Video, ImageObject, Node |
| RenderList | 4,718,592 | |
| DMA | 1,585,152 | |
| Handles | 262,144 | |
| DriverData | 32,768 | |

Together that is 23,035,840 bytes. Every pool is dynamic, so the size is what it reserves at the start, not a limit. The other settings below are
the engine's; the game uses none of them. In particular no pool has a scope and nothing announces the beginning of a level or a frame, so Level and Frame
are only names for the default pool.

## Building a pool

`initializePool` reads the settings (`igMemoryPoolInfo`):

| Setting | Effect |
| --- | --- |
| `_scope` | `LongTerm`, `Level` or `Frame`: whose beginning and end the pool follows. `Create` builds and destroys it there, `Reset` empties it, `OnDemand` waits for the first use. `LongTerm` beats `Level`, `Level` beats `Frame` |
| `_aliasedTo` | the place shares another place's pool, which is built first when it is missing |
| `_class` | the class of the pool; an unknown name gives the arena pool |
| `_size`, `_arenaType` | `Dynamic` or none: the pool grows, and the size is only reserved at the start. `Fixed`: the pool gets one block of that size |
| `_source` | where the block of a fixed pool comes from, below |
| `_releaseOptions` | `UseEventTracker` or `InhibitEventTracker` |

| `_source` | Block |
| --- | --- |
| `SystemMemory`, `Low`, `High`, `Virtual` | from the system, the size rounded up to whole pages |
| `HighSpeed` | the scratchpad at `0x70000000`, or `_address` |
| `Raw`, `Custom` | none; somebody else sets it |
| a pool's name | from that pool, the size not rounded |
| empty | from the default pool |

- An alias is either the other pool itself or, when the context's flag asks for it, an `igAliasMemoryPool` that counts for itself and passes every request on.
- While the MetaData place gets its alias pool, it points at the bootstrap pool, because making the alias pool already needs metadata.
- The place Current gets the default pool first. When it has settings, the pool they describe then takes its place.
- Retail ignores nearly every result on this way. Only a failed alias stops the building.

`destroyPool` gives the block back only when nobody else holds the pool. Its last test compares with `_nextUserHandle + 1`, so the next free handle does not go
down where one would expect it to.

## Which pool an allocation belongs to

There are two lists of pools: ordinary pools, and pools of raw memory. An index is the place in the list times two, plus one for the raw list. An object keeps
that index in 8 bits of its header, so `igObject::getMemoryPool` finds the pool without searching.

- An index is not checked. A pool that is in neither list gives -1, which becomes `0xfe` or `0xff` in the header.
- The bootstrap pool is entered by hand and gets index 0. While the object system is down every index is 0.
- `getContainingMemoryPool` finds the owner of any address. It asks the raw pools first, then the ordinary ones, each list from the
  back, and skips pools that are not active.
- The lists do not count references to the pools.

`igMemory::igFree` looks the owner up and does nothing for null or for memory nobody owns. `igMemory::release` is the same without those two tests.

## The alias pool

`igAliasMemoryPool::memoryOperation` does everything: it allocates, resizes, and frees for the size -1. It holds the pool's lock during all of it.

- Over the pool's limit it calls `allocationFailure` and tries again for as long as that answers yes.
- Resizing gives the block back to the inner pool first, and takes it again afterwards. When the inner pool fails, the bytes stay subtracted and the block stays the inner
  pool's, though it still exists.
- The totals in bytes are 64 bits wide; the numbers of allocations and frees, and the size of one block, are 32.
- `dump` only prints that it is not supported.
- Setting the same inner pool again does all the work again. It is safe, because the new reference is taken before the old one is dropped.
