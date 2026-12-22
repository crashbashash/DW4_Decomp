# FIGHTCALC direct callees

The [generated inventory](combat-inventory.md) lists 68 distinct bodies called directly from the FIGHTCALC region. The table covers
the size-1,228-and-up messenger bodies and the 6,872-byte stat recomputation, with the compiler-emitted destructors they own.
The 26-body BLT/BLP helper run is in [Combat Lua API](combat-lua-api.md).

Where a form looks odd (`volatile` reads, comma-ordered reads, a separate local for a reference slot) it is a matching construct,
not a claim about the original source.

| Address | Bytes | Function | Source |
| --- | ---: | --- | --- |
| `0x002d6790` | 120 | `igDataList_ResizeAndSetCount` (grow capacity: min 4, double below 1024, then +1024) | `src/engine/core/igDataList_tail.inc` |
| `0x002eaf60` | 172 | `StringPool_Intern` | `src/engine/core/StringPool.inc` |
| `0x002fba30` | 260 | `igMetaEnum_GetEnumValue` | `src/engine/core/igMetaEnum_tail.inc` |
| `0x0038d860` | 2036 | `beMessenger_SelectReceivers` (calls the work-record holder destructor `0x0038c410`, 128, emitted after `beMessenger_InitializeMemory`) | `src/game/beMessenger.cpp` |
| `0x0038e6b0` | 576 | `beMessenger_PrepareDelayedSelection` | `src/game/beMessenger.cpp` |
| `0x0038ed70` | 476 | `beMessenger_PushArgContext` | `src/game/beMessenger.cpp` |
| `0x0038ef50` | 400 | `beMessenger_PopArgContext` | `src/game/beMessenger.cpp` |
| `0x0038f150`..`0x0038f8f0` | 908 | `beMessenger_AppendBool/Int/Float/Vec3/Matrix/String`, `GetString` (7 bodies) | `src/game/beMessenger.cpp` |
| `0x0038e060` | 1228 | `beMessenger_DispatchSelected` (+ emitted holder destructor `0x0038e530`, 128) | `src/game/beMessenger.cpp` |
| `0x0038e8f0` | 932 | `beMessenger_EnqueueSelected` (its cleanups are the destructors `0x0038c390`, emitted after `beMessenger_InitializeMemory`, and `0x00357a90`, 128 each) | `src/game/beMessenger.cpp` |
| `0x003fab90` | 6872 | player stat recompute (derived stats, WAZALIST rebuild, rates); owns the `0x003fc670` destructor and the `0x003fc780` query | `src/game/beNDMWGameRam.cpp` |
| `0x003f8760` | 548 | current-to-BASE save preparation (mirror of `beNDMWGameRam_SelectSpecies`) | `src/game/beNDMWGameRam.cpp` |
| `0x003f9c80` | 408 | HP gauge update (delta or absolute, clamp to [0, MHP], `hpmt`/`hpnm`) | `src/game/beNDMWGameRam.cpp` |
| `0x003f9e20` | 344 | MP gauge update (`mpmt`/`mpnm`) | `src/game/beNDMWGameRam.cpp` |
| `0x00447b00` | 56 | list slot nonzero test | `src/game/beNDMWMdlPEBase.cpp` |
| `0x00447b40` | 88 | list slot store from `DAT_004cfe80` | `src/game/beNDMWMdlPEBase.cpp` |

## What the three hardest shapes needed

- **`DispatchSelected`**: each of the four list appends needs fresh locals, as separately inlined AppendBool/AppendInt bodies
  would create; the first loop reads the element once into `have` and once inline; the lists are typed (`int *data`,
  `MsgRecvObj **data`). Its holder destructor `0x0038e530` is registered in `config/SLUS-20836/unit-objects.json`.
- **`EnqueueSelected`**: the insertion loop gets retail's separate index and byte-offset inductions when the list base goes through an
  inline static helper that takes it as a parameter; the row pointer is typed `unsigned`; the two stack-resident references are two
  classes (`RowRef`, `SavedRef`), emitted as two copies of the same destructor body.
- **`beNDMWGameRam_RecomputeStats`**: the register rotation was graph-colouring order, not declaration order. An offline replica of the compiler's
  optimistic colouring showed that `player` needs the late virtual-register index that small inline accessors
  (`GetPlayer`, `GetProp`) give it. The body is 6,872 bytes: the return sequence lies past the raw symbol extent and needs a reviewed
  row in `data/function-extents.json`. A retail destructor address can belong to one ownership group only, so the nearby query
  is written in this unit and both bodies are verified together.
  Helpers are struct static members because `tools/units.py` blanks free top-level helpers.

## The two that are not plain C

- **`strcmp` (324 bytes)** is newlib's R5900 `strcmp.S`, built from `src/newlib/strcmp.S` ([assembly sources](../engine/assembly-sources.md)).
- **`igMatrix44f_CopyMatrix` (188 bytes)** is C except for the quadword loads and stores of its aligned path, which are an owner-approved `asm` statement.
  Retail loads `a2, a3, t0, t1` with lower registers free, which no colouring gives, so they were picked by hand
  ([source approvals](../engine/source-approvals.md)).
The dispatcher itself is in [its own document](combat-dispatcher.md).
