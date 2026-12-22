# Reflection metadata: MetaObjects, MetaFields and the `be*` structures

Every class of the engine and the game describes itself: a `MetaObject` for the class and a `MetaField` for each field, with **name, offset and type**. The `.igb` files are written and read by these descriptions, and they are the only
place where a program without symbols still spells out its data structures. [Objects and metadata](objects-and-metadata.md) tells what the engine does with them; this page is about reading them out of the binary.

`scripts/dump_reflection.py` writes them to `data/reflection.json`: 1,075 classes, 659 of them with fields of their own, 3,680 fields. `scripts/gen_type_headers.py` makes `include/dw4/support/reflected.h` from it.

## 1. Where they are

Each class calls `igArkRegister` (`0x002fe9c0`) once ([its arguments](reflection-registration.md#what-a-class-passes)). Two arguments are enough to find everything: `a1`, the address of the class's handle in the empty data, and `t1`, the class's name. The
name stands nowhere else; the data beside a class's tables does not name it.

## 2. The per-class field tables

The function that adds the fields, `arkRegisterInitialize`, creates them with `instantiateAndAppendFields` and names them with `setMetaFieldBasicPropertiesAndValidateAll`.

`ctor_table`, `names`, `descs` and `offsets` are **four parallel rodata arrays of `n` words**,
packed back to back and each padded with zeros to an 8-byte boundary:

```
[field-ctor fn ptrs …][names …][descs …][offsets …]
```

| array | contents |
|---|---|
| ctor | one `ig*MetaField` constructor per field; the constructor picks the field's **type** |
| names | `_`-prefixed field-name string pointers (`_visualContext`, `_x`, `_matrixList`, …) |
| descs | BSS slots that hold the runtime `MetaField*` |
| offsets | byte offset of the field inside the object |

Example (`igViewportAttr`: ctors at `0x00485940`, names/descs/offsets from `0x00485960`):

```
0x485940  0x002c2cf0 0x002c2cf0 0x002c2cf0 0x002c2cf0
          0x002bce90 0x002c45f0 0x002c45f0            (7 ctors)
0x485960  _x _y _w _h _scissorExt _nearZ _farZ       (7 names)
0x485980  0x0055ebe0 … 0x0055ec10                     (7 BSS MetaField* slots)
0x4859a0  0x0c 0x10 0x14 0x18 0x1c 0x20 0x24          (7 offsets)
```

There is **no per-array zero terminator**: the length is `n` and the zeros are alignment
padding, so an odd `n` leaves exactly one zero word after each array.

## 3. Field types

The ctor function is a per-type factory. It loads that MetaField class's `MetaObject` handle from a
`0x58xxxx` global and calls `igMetaObject::createInstance(type, ctx)`; the same handle names the class at its own
registration site, so the type is recoverable exactly. All 32 types observed in `game.elf`:

| ctor | type | fields |
|---|---|---|
| `0x2bce90` | `igObjectRefMetaField` | 1278 |
| `0x2c2cf0` | `igIntMetaField` | 762 |
| `0x2ccab0` | `igBoolMetaField` | 487 |
| `0x2c45f0` | `igFloatMetaField` | 227 |
| `0x2b9750` | `igStringMetaField` | 144 |
| `0x2c5fb0` | `igEnumMetaField` | 129 |
| `0x2c19f0` | `igLongMetaField` | 109 |
| `0x2b6d20` | `igUnsignedIntMetaField` | 105 |
| `0x187890` | `igVec3fMetaField` | 81 |
| `0x2bba00` | `igRawRefMetaField` | 76 |
| `0x2bf2e0` | `igMemoryRefMetaField` | 69 |
| `0x188660` | `igMatrix44fMetaField` | 43 |
| `0x1872a0` | `igVec4fMetaField` | 22 |
| `0x2b9f90` | `igShortMetaField` | 18 |
| `0x2b66a0` | `igUnsignedLongMetaField` | 18 |
| `0x187b50` | `igVec2fMetaField` | 16 |
| `0x2c30d0` | `igIntArrayMetaField` | 15 |
| `0x2b5fe0` | `igUnsignedShortMetaField` | 13 |
| `0x2b8990` | `igStructMetaField` | 12 |
| `0x2c48b0` | `igFloatArrayMetaField` | 10 |
| `0x2cbf70` | `igCharMetaField` | 10 |
| `0x2b73e0` | `igUnsignedCharMetaField` | 6 |
| `0x2b76a0` | `igUnsignedCharArrayMetaField` | 5 |
| `0x2cc300` | `igCharArrayMetaField` | 5 |
| `0x2c63c0` | `igEnumArrayMetaField` | 4 |
| `0x2ba320` | `igShortArrayMetaField` | 4 |
| `0x2cce40` | `igBoolArrayMetaField` | 3 |
| `0x2b70b0` | `igUnsignedIntArrayMetaField` | 3 |
| `0x2bd320` | `igObjectRefArrayMetaField` | 2 |
| `0x2c6ba0` | `igDoubleMetaField` | 2 |
| `0x2b6370` | `igUnsignedShortArrayMetaField` | 1 |
| `0x187560` | `igVec4fArrayMetaField` | 1 |

## 4. The `ig*MetaField` type-name catalogue

From the ELF rodata (also embedded verbatim in every igBinary type directory):

```
igMetaField            igIntMetaField          igUnsignedIntMetaField
igShortMetaField       igUnsignedShortMetaField  igLongMetaField
igUnsignedLongMetaField igCharMetaField        igUnsignedCharMetaField
igBoolMetaField        igFloatMetaField        igDoubleMetaField
igStringMetaField      igRawRefMetaField       igRefMetaField
igEnumMetaField        igStructMetaField       igMemoryRefMetaField
igDependencyMetaField  igCompoundMetaField     igTrackedElementMetaField
igVirtualCFuncMetaField igMemoryDescriptorMetaField  igMetaFieldInfo  igMetaFieldList
igVec2fMetaField       igVec3fMetaField        igVec4fMetaField
igVec3ucMetaField      igVec4ucMetaField       igMatrix44fMetaField
igIntArrayMetaField    igCharArrayMetaField    igFloatArrayMetaField
igShortArrayMetaField  igBoolArrayMetaField    igEnumArrayMetaField
igDoubleArrayMetaField igVec4fArrayMetaField   igRawRefArrayMetaField
igUnsignedIntArrayMetaField  igUnsignedCharArrayMetaField
igUnsignedShortArrayMetaField  igUnsignedLongArrayMetaField
igStringArrayMetaField igObjectRefMetaField    igObjectRefArrayMetaField
igMemoryRefArrayMetaField
```

(Other `ig*MetaField`-looking strings such as `igCharMetricsMetaField` are unrelated classes whose
names merely match.)

### `igMetaEnum`: the named value table

`igEnumMetaField` is the *field type*; the value it points at is an **`igMetaEnum`**, the
engine's generic name ↔ value table. Its three declared fields are `+0x08 _name` (the
enum's own name, an `igStringMetaField`), `+0x0c _names` (an `igStringRefList`) and
`+0x10 _values` (an `igIntList`); the two lists are indexed in lockstep, so a value
maps to its name and back. Every enum is a lazily-built singleton (the per-enum
accessor is `if (!*global) *global = igMetaEnum::createMetaEnum(name, names[], values[], count);`,
e.g. `ApplyType` = `{NOT_SET=0, CUBE_MAP=1, SPHERE_MAP=2}` at `0x131f80`), and the class
has no virtual overrides. The methods are in `config/SLUS-20836/names/ObjectModel.tsv`.

## 5. Running it

```sh
ghidra-post orig/SLUS-20836/SLUS_208.36 \
    --project-path ghidra-projects/dw4 --project-name dw4 --no-analysis \
    -postScript scripts/dump_reflection.py \
    --out ghidra-projects/dw4/reflection.json

# then refresh the committed snapshot
scripts/sync_data.sh
```

### Applying it to Ghidra

```sh
# dry run (default): report only
ghidra-post orig/SLUS-20836/SLUS_208.36 \
    --project-path ghidra-projects/dw4 --project-name dw4 --no-analysis \
    -postScript scripts/apply_reflection_names.py \
    --reflection ghidra-projects/dw4/reflection.json --report build/reflect.json

# commit: one StructureDataType per class under /DW4/reflection (+ table labels)
ghidra-post ... -postScript apply_reflection_names.py \
    --reflection .../reflection.json --label-tables --apply
```

`apply_reflection_names.py` makes a structure of each class with fields, under `/DW4/reflection`, and labels its tables. Running it twice changes nothing more. Make a copy of the project first.

### `reflection.json` shape

```jsonc
{
  "counts": { "metaobjects": 1075, "with_fields": 659, "fields": 3680, "field_types": 32, … },
  "field_types": { "0x2bce90": { "type": "igObjectRefMetaField", "type_global": "0x585b20", "fields": 1278 }, … },
  "classes": {
    "0x56ebc0": {
      "class": "igVisualContextAttrDefaultManager",
      "handle": "0x56ebc0", "name_ptr": "0x4d49c0",
      "register_site": "0x130230", "post_init": "0x130270",
      "field_table": "0x485920", "field_count": 1,
      "fields": [ { "name": "_visualContext", "offset": 8, "type": "igObjectRefMetaField", … } ]
    }, …
  }
}
```

## 6. What the descriptions do not say

- They name no function. The tables beside the fields are factories of field objects, not methods.
- The strings `__ct`, `__dt`, `__as` and `__eq` at `0x004fde68` are the compiler's table for writing names, not methods of a class.
- Some classes have no fields of their own. `beNDMWStatusInfo` is one: the enemies' values are not in it but in a [table of the archive](../systems/enemy-data.md).

## 7. Engine object types (`ig*`) and game data types (`be*`, `Gap::Bec::`)

Class names are enumerable from `data/reflection.json` rather than hand-listed. A partial view
of the game types for orientation:

| Group | Types |
| --- | --- |
| Character stats | `beBaseInfo`, `beBaseInfoData`, `beBaseInfoDataList`, `beBaseInfoRam`, `beBaseInfoRamList` |
| Status | `beNDMWStatusInfo`, `beNDMWStatusInfoRam`, `beNDMWPanelWazaInfo`, `beNDMWPanelWazaInfoRam`, `beNDMWStageCtlInfo` |
| Model control | `beModelCtrlData`, `beModelCtrlInfo`, `beModelCtrlInfoRamData`, `beModelCtrlAIData`, `beModelCtrlAIMap`, `beModelCtrlHITBOX`, `beModelCtrlACTION`, `beModelCtrlCTRL`, `beModelCtrlJUMP`, `beModelCtrlMOVE`, `beModelCtrlLABEL`, `beModelCtrlMUTEKI`, `beModelCtrlWCHECK`, `beModelCtrlLUACALL` |
| Action | `beAction2Data`, `beAction2InfoRam`, `beAction2MOTIONSET`, `beAction2FADESET`, `beAction2FLASHSET`, `beAction2JOINTSET`, `beAction2WAITCHECK`, `beActionStarterData`, `beActionStarterInfo` |
| Combat | `beAsTargetModelData`, `beHitLandModelInfo`, `beHitLandDelivInfo`, `beChangePosTransformInfo`, `beCopyTransform` |
| Camera/light | `beCameraCtrlInfo`, `beCameraBoxData`, `beCameraDemoData`, `beLightCtrlInfo` |
| Groups/layers | `beLayerGroup`, `beLayerInfo`, `beLayerGroupList` |
| Misc info | `beBkColorInfo`, `beMatCtrlData`, `beMeterCtrlInfo`, `beNumberCtrlInfo`, `beParticleCtrl2Info`, `bePoint01Info`, `beSelectCtrlInfo`, `beShadow01Info`, `beSwitchCtrlInfo`, `beTextureCtrlAttr`, `beNumVerData` |
| Lua | `beLuaData`, `beLuaDataList`, `beLuaDataObject`, `beLuaDataObjectist`, `beLuaInfo`, `beLuaState` |
| Save | `beSaveDataDeliver`, `beSaveMemoryObj`, `beSaveApi`, `beSaveUtil`, `beSaveUtilInfo`, `beSaveUtilInfoRam`, `beSvPs2McImage128k`, `beNDMWMcSlotPS2/GC/Xbox`, `beNDMWMcUtilCtrl` |
| Platform | `beUnicode`, `beUnicodeObj`, `beUnicodeObjList` |

## 8. Stat field names (from the `beBaseInfo` / `beNDMWStatusInfo` data)

```
hp  mhp  mp  mmp  level  lv  def  power  hit  waza  no  kazu
stun  sleep  poison  guard  powerdown  attackdown
```

(`waza` = technique/skill, `kazu` = count, `no` = number.)

No field of a class has these names. They are column names of the databases and names of records in the [game RAM](game-ram.md).

## 9. Live objects: an object's class is its `+0` vtable pointer

Sections 1–4 say what a class *looks like*. This says how to find an **instance** of one in a running
game, which is the object identity a [type in the source](classes.md#finding-an-objects-class) needs.

Every engine object begins with its class's **vtable pointer**, and the 478 vtables are already
decoded in `data/vtables.json` (from the RTTI records). So scanning RAM for words equal to one of them
enumerates live objects and returns each one's class name; `data/reflection.json` then supplies the
fields, so a raw address becomes a named, typed field access with no guessing:

```
0x016875a0  class Gap::Bec::beGeneraterData
   +12   _pos                  f32=-117        (three floats at +12/+16/+20)
   +24   _genePosIsGlobal      u32=1
   +36   _geneEnemyId          u32=36
   +44   _startModeStr         "direct"
   +48   _startData            f32=150
   +52   _fillModeStr          "wipeout"
```

That read is field-perfect against the reflection offsets, which is the check that the pairing is
right. Measured on `pre-leomon` (`stag0102`): **18,810 live instances over 171 classes**,
plus 3,271 records over 463 classes below `0x1000000`.

**The word at `+4` tells an object from a mere pointer to a vtable.** It holds the reference count in its low 23 bits and the number of the object's pool in its top byte
([the header](objects-and-metadata.md#the-two-header-words)). The objects of a stage are in one pool and have `0x10` there. The 3,271 hits below `0x1000000`, one for 463 of the 478 classes, do not have an object's layout. They fit the
member `_vTablePointer` of the classes' own metaobjects, which was not checked in the running game.

**This needs the emulator**, so it is a recorded measurement rather than a
regenerable artifact under `data/`, the same rule the other live measurements follow. The scanner
itself is kept with the emulator tooling, outside this repository.

**A search for vtables finds too few.** It cannot see classes whose vtable has no type record, and those are all the lists. Searching for the word at `+4` finds them too: 60,041 objects in the same state where the vtables gave 18,810. About eight
false hits are to be expected, and the result is the same after loading the state again.

**End a RAM scan at about `0x1f00000`.** Live engine objects extend above `0x1800000`: a scan of
`0x1000000..0x1800000` for the `beGeneraterInfoWork` vtable `0x536050` finds 4 objects while 14 generators
are live, their works sitting at `0x1801b78` and up. The active generators can be read without scanning for
that vtable, by resolving each `beGeneraterInfoRam._work` (`+0x2c`).

## 10. The generated code

The accessors, registrars and field set-up functions of each class are generated code, which stands in the source in the
original generator's form ([generated boilerplate](reflection-registration.md#generated-boilerplate)). What decides whether such a
function matches:

* **It is C++.** A unit compiled with exceptions on keeps a 12-byte exception index record for every one of these bodies, since they
  all call, and only the C++ front end emits it.
* **The registrar returns the registrar's state** (`return igArkRegister(...)`), which `igArkRegister`
  consumes.
* **The metaobject slot is not small data.** Declared as a plain pointer in a unit that has no data threshold it is addressed through
  `gp`, where retail has `lui`/`addiu`.
* **A function stored in a field that reflection types as a word is stored as a function pointer.** As a word MWCC keeps the
  address in a saved register for a second store, where retail loads it again.
* **Declaration order gives the saved registers**, and the builds disagree: MWCC 3.0-011126 assigns `s0`, `s1`, `s2` in declaration
  order, 3.0b38 and 3.0b52 in reverse.
* **A `double` default is passed as a 128-bit value** (`dsll32 v0; ... pcpyld a1,zero,v0`) by 3.0b38 and 3.0b52, and as
  `dsll32 a1,v0,0` by 3.0-011126.

The validity test is in [the guard family](guard-family.md) and the vtable accessor in [`*_GetVTable`](getvtable-fold.md).
