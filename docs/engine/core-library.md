# Alchemy's core library

Alchemy's core library (`Gap::Core`) is the bottom layer of the engine: the object model and reflection, typed
lists, memory pools, interned strings, files and media, the PS2 platform classes and the diagnostics. In the
original it was compiled as one file (`0x2b5d50..0x331f30`). This page is the map: which file holds what. How things work is in the pages it links to.

## Source layout

- **One unit.** `src/engine/core/CoreLibrary.cpp` only includes: `CoreLibrary.h`, then the files' fragments in the order of the original. It is compiled as one file with exceptions off ([build profiles](build-profiles.md)), and one row in `units.tsv` and `unit-objects.json` stands for all of it
  ([whole-file units](emitted-functions.md#whole-file-units)).
- **Headers.** Each class has a generated header, `include/dw4/core/<Class>.h` ([the classes](classes.md)). `CoreLibrary.h` includes the classes the library uses and declares the few things several fragments share; what one file uses is in that file. `igArenaChunk.h` and `igMemoryPoolMacros.h` are for the pools only.
- **`include/dw4/core/igMemoryPool.h`** is also used outside: by the movie codec and, through `lua_game_state.h`, by two files of Lua. Those are compiled with `-Dlong=int`, so functions with a 64-bit argument have a second form there without it.
- **One fragment for each file of the original**, in retail order ([the fragments of a
  library](emitted-functions.md#the-fragments-of-a-library)):

  | Range | Fragments | Holds |
  |---|---|---|
  | `0x2b5d50..0x2d0550` | `odl/CoreLibrary.inc`, `odl/<Class>.inc` | igen's `ODLSource.cpp`: the library's start-up function, then each class's metadata and registration. The classes run backwards through the alphabet, with the list classes after `igDataList` and, at the end, the pools, the program files and the `igPsx2*` classes |
  | `0x2d0550..0x30f040` | `igAliasMemoryPool.inc` to `igVirtualCFuncMetaField.inc` | the common files, by name |
  | `0x30f040..0x32aed0` | `igArenaMemoryPool.inc` to `igSystemMemory.inc` | a second row of names: the pools over raw memory, the program files, the queue and the system memory |
  | `0x32aed0..0x330800` | `igPsx2CallStackTracer.inc` to `igPsx2ThreadManager.inc`, `p2Memory.inc` | the PS2's files. `p2Memory.inc` is what the p2 renderer allocates with |
  | `0x330800..0x331eb0` | no fragment | the headers' inline functions, which the compiler writes at the end, in an order that follows the headers' |

  `removed.inc` and `removed_igSoftwareAlarm.inc` hold two classes the original had and the game does not contain. The version text in `CoreLibrary.cpp` stands between the first two ranges; the name of its file is not known.

  Most files hold the class they are named after. The others:

  | Fragment | Holds |
  |---|---|
  | `igArkCore.inc` | the object system, `igRefAlchemy` and `igReleaseAlchemy`, and the list of registration functions (`__internalFunctionList`) |
  | `igInternalObjectList.inc` | `__internalObjectList` and `__internalNonRefCountedObjectList` |
  | `igEventTracker.inc` | the tracker and `igEventData` |
  | `igMemoryPoolList.inc` | `igInternalMemoryPoolList` |
  | `igMemoryPoolHandles.inc` | the 46 `kIGMemoryPoolHandle*` objects |
  | `igResult.inc` | `g_resultSuccess` and `g_resultFailure` |
  | `igRegistry.inc` | the registry and `igAutoLoadRegistry` |
  | `igReportHandler.inc` | the handler and the functions `igReportNotice` to `igReportWarning` |
  | `igStringObj.inc` | `igStringObj`, `igStringObjList` and `igStrcasecmp` |
  | `igSystemMemory.inc` | the system memory, its arenas' page states and `igMemoryMapItem` |
  | `igPsx2Iop.inc` | loading IOP modules, the IOP reset and the output files |

  `igPsx2Iop` and `p2Memory` are names for their content, not from the kit. `igResult.inc` and
  `igMemoryPoolHandles.inc` have no functions: their data stand between those of their neighbours in the alphabet.

A change anywhere is checked for the whole unit: `python3 tools/check.py --no-cache --function 0x2b5d50 --cand src/engine/core/CoreLibrary.cpp`. A change to `igMemoryPool.h` also needs its other users checked.

## Class families

### Object model

- **`igObject`** is the root class; its reference word (`_refAndMemPool`) packs the count (low 23 bits), a flag and the owning pool's index (top byte); a count reaching zero calls `igObject_Destroy`. Bodies: `igObject.inc`.
- **`igMetaObject`** is a class's runtime description, **`igMetaField`** a field's; what a
  field does is in [objects and metadata](objects-and-metadata.md#what-a-field-does). The per-type field
  classes (`ig<Type>MetaField`, `ig<Type>ArrayMetaField`, `igRefMetaField`, `igMemoryRefMetaField`, …) and
  `igMetaEnum` are the bulk of the registration pass. What the metadata means: [reflection
  metadata](reflection-metadata.md).
- **Registration.** Every class has the same functions, in the form Alchemy's generator wrote them: `arkRegister` hands `arkRegisterInternal` to
  the object system, which passes the parent's functions, the class name, the instance size, the vtable probe and `arkRegisterInitialize`
  to `igArkRegister`. `arkRegisterInitialize` creates the class's fields and names them. A class can name there another to make instead: the abstract `igTimer` names `igLongTimer` and `igMedia` `igPsx2Media`, and `igFolder`, which is not abstract, `igPsx2Folder`. The arguments and states are in
  [class registration](reflection-registration.md); the object's side in
  [objects and metadata](objects-and-metadata.md).
- **Object system.** `igArkCore.inc` holds the kit's `igArkCore` (`include/dw4/core/igArkCore.h`): start-up,
  the registry of classes and enumerations, the registration callbacks, the alchemy.ini and path settings, exit;
  `ArkCore` is its one instance. The boot path into it is in [engine boot](engine-boot.md), the memory pools it starts in
  [memory pools](memory-pools.md).

### Lists

`igDataList` is the list without a type: `_count`, `_capacity` and `_data` after the object header; its functions are told the size of an element. `igTDataList<T>` is the template over it, from which the typed
lists derive (`igIntList`, `igObjectList`, the `*NoClean` and `*ListList` variants, …). Lists of one class of objects derive from `igTObjectList<T>`, which is `igObjectList` with the class's type. How they grow, count references and search is in [lists and strings](lists-and-strings.md), as are
`__internalObjectList` and `__internalNonRefCountedObjectList`.

### Memory

- **Contexts.** `igMemoryPoolContext` holds the 46 pools (a `MemoryPoolDescriptor` per handle: pool, name, info,
  flags, scope). It is the kit's class, but not registered: the object system makes it with its own `operator new`
  before it runs. `igMemoryPoolContextInfo` and `igMemoryPoolInfo` are its reflected configuration. The game's pools, how a pool is
  built and how the owner of a block is found: [memory pools](memory-pools.md). `igMemory`'s static
  functions (`igMemory.inc`) allocate from the current pool or a given one and free to the pool that holds the block.
- **Pools.** `igMemoryPool` is the base; each pool class appends its own slots from 97:
  `igAliasMemoryPool` ([memory pools](memory-pools.md#the-alias-pool)), `igArenaMemoryPool` (dlmalloc 2.7 with a tag in the chunk header and
  gang allocations, `GangRecord`:
  [arena allocator](arena-allocator.md)), `igMallocMemoryPool` (tagged blocks with tail sentinels),
  `igPageMemoryPool` and the stack pool (`StackBlockRecord`). Page and stack pools sit in the secondary
  allocator list, the others in the primary one.
- **System memory.** The kit's `igSystemMemory` (`igSystemMemory.inc`) is what the pools take their memory from: it
  keeps two bits per 4 KB page in 64 `igSystemMemoryArenaState` tables, reports `igSystemMemoryStatistics` and prints
  the memory map (`igMemoryMapItem` rows). `igPsx2SystemMemory` is the PS2's, over `sbrk`; `igSystemMemoryManager`
  points at it.

### Strings

The kit's `igInternalStringPool` keeps the interned strings: their text in `igStringPoolContainer`s, an
`igStringPoolItem` with container and count in front of each, and the items in the order of their text in an
`igStringPoolAlgorithm`. `igStringRef` interns in its constructor and releases in its destructor;
`igInternalStringPool::getDefault()` creates the shared pool on first use. See
[interned strings](lists-and-strings.md#interned-strings). The reflected string classes are separate:
`igStringObj` (an owned, formatted string), `igStringTable` (hashed) and
`igStringRefList`; a string as a field is in [objects and metadata](objects-and-metadata.md#what-a-field-does).

### Files and media

- **Files.** `igFile` is the base; `igMediaFile` opens through a media
  device, `igPsx2File` through the IOP file system, `igMemoryFile` from a buffer,
  `igAdxFile` along a list of search paths, and `igProgramFile`/`igElfFile` read an ELF image.
  `igFolder`/`igPsx2Folder` list directories.
- **Media.** `igMedia`/`igPsx2Media` forward requests to the IOP file module over RPC,
  with a handle table (`MediaHandlePool`) and request records (`MediaIoRequest`).
- **IGB.** `igIGBFile` (a directory) reads and writes `.igb` files: header, meta-object and
  meta-field tables, objects and memory blocks ([igBinary format](igbinary-format.md)). Its `igDirectory` base
  holds `igDirEntry` subclasses: `igObjectDirEntry`, `igMemoryDirEntry` and the
  `igExternal*Entry` references. `igInfo` objects travel in directories, and `igResource`
  tracks the directories loaded.
- **Configuration.** `igRegistry` holds the ini sections; `igDriverDatabase` parses the driver database into
  trees and holds what they are tested against, one value per `DRIVER_PROPERTY_TYPE` and lists of
  named sub-types for the capability and user properties; `igPluginHelper`, `igLibrary` and `igLibraryLoader`
  load plug-in libraries.

### Platform

`igThread`/`igPsx2Thread` (managed by `igPsx2ThreadManager`), `igSemaphore`/`igPsx2Semaphore`
(`igScopeLock` holds one for a scope), `igTimer`/`igLongTimer`/`igPsx2LongTimer`,
`igQueue`/`igStandardQueue` (service threads) and `igPsx2IopRpcConnection` (a bound SIF RPC
client). All PS2 classes and what they stand for are in
[platform boundary](platform-boundary.md).

### Diagnostics

`igEventTracker` records memory, marker and notification events;
`igCallStackTable` and `igCallStackTracer`/`igPsx2CallStackTracer` record call stacks; `igLocationTable`
(`LocationRecord`) and `igSymbolTable` (`SymbolRecord`) map addresses to names; `igReportHandler` sorts
notices, warnings and errors and prints them through `igOutput` (to a file when one is set); `igErrorHandler` is the error singleton.

## What is open

- **The thread entry's argument.** `igPsx2Thread::threadEntry` (`0x32f7f0`), which `igPsx2Thread::activate` gives the kernel,
  runs the thread's function and retires the thread. Retail widens the incoming argument from 32 to 64 bits
  (`dsll32`/`dsrl32`) and uses it as the thread object without narrowing it. The only form found that does so passes
  the 64-bit value through a call without a prototype; the original's is not known.
