# RTTI, vtables and class names

How class and method names were read out of a program without symbols: from the type records, the vtables and the class descriptions the compiler and the engine left in
it. Every class and function has its name in the source now. The page is kept for the layouts, for the way to do it with another version of the game, and for the traps.

Tooling: `scripts/dump_vtables.py`, `scripts/apply_vtable_names.py`,
`scripts/dump_reflection.py` + `scripts/apply_reflection_names.py` (class/MetaField
metadata; see [`reflection-metadata.md`](reflection-metadata.md)).
Output: `ghidra-projects/dw4/vtables.json`, `ghidra-projects/dw4/reflection.json`.

---

## 1. Why this exists

`game.elf` is stripped: `.symtab` is zero-length, there is no debug info, and
auto-analysis produced **15,167 functions of which 112 were named**, all PS2 SDK
syscall stubs. A stripped C++ binary *is* its vtable graph, and MWCCPS2 also
emits RTTI alongside every vtable, with the **class name as a rodata string**.
Recovering that graph is what turns `igMersenneTwisterRandomNumber::userResetFields` into something readable.

Digimon World 4 was built with **Metrowerks CodeWarrior for PS2 2.4.1.01**
(see [`toolchain.md`](toolchain.md)), which is why the layout below is
Metrowerks-flavoured rather than Itanium C++ ABI.

---

## 2. The layout

Two adjacent rodata structures per class, plus the class's base list.

### `__RTTI__ClassName`: 8 bytes

```
+0x00  .4byte <ptr to class-name string>   e.g. 0x00508b30 -> "Gap::Bec::beGeneraterInfoWork"
+0x04  .4byte <ptr to base list>          0 for a class without bases
```

The base list is `{__RTTI__ of a base, offset of that base}` pairs ending in a zero word, every
ancestor listed, the root first: `beNDMWMdlEnemy`'s reads `igObject`, `igNamedObject`,
`igInfoManager`, `beBaseInfoManager`, `beModelCtrl`, `beNDMWMdlPEBase`. For `beGeneraterInfoWork`
at `0x00508b60`, `+4` is `0x00508b50`, and `*(0x00508b50) == 0x004ffe48` (the `igObject` RTTI
record). The class-name strings are full C++ identifiers (`Gap::Core::igObject`,
`Gap::Bec::beModelCtrl`, `Gap::Core::igTObjectList<Gap::Attrs::igTextureBindAttr>`
), so the **namespace and template arguments come for free**. MWCC emits the record, the list and the
string as separate objects, so a compiled vtable of a game class brings all three.

### `__vt__ClassName`: header plus vfunc array

```
+0x00  .4byte <ptr to __RTTI__ record>
+0x04  .4byte 0
+0x08  .4byte <vfunc 0>
+0x0c  .4byte <vfunc 1>
...
```

The array runs until the next `__vt__` header (`{rtti_ptr, 0}`), which is how the
slot count is recovered. A null word inside the array is a pure virtual (`= 0`) slot and
stays in the record as `null` (`beModelCtrl` has 48 slots, 35 and 36 pure); the null words
after the last slot are the table's 16-byte alignment, and a run of nulls also stops where
code builds the address of the next table (the `{0, 0}` header of a class without RTTI).
A class's trailing pure slots show in its subclasses' tables. `scripts/dump_vtables.py`
reads either the Ghidra program or, with `--elf`, the executable's loaded segments.
Verified against the docs' live-RAM result:
`beGeneraterInfoWork`'s vtable is `0x00536050`, exactly the address recorded from
the running game.

Word +0 ties a vtable to its class: `beGeneraterData`'s vtable `0x00535eb0` reads
`0x005089c8`, the `rtti` value in `data/vtables.json`. A vtable whose +0 is zero belongs to a class with no
RTTI record: Alchemy, `p2` and `enbaya` are built with `-RTTI off`
([build profiles](build-profiles.md)). The MetaField classes are such classes, which
is why none is in the 478-entry dump ([RTTI-less vtables](#rtti-less-vtables-resolved-from-getvtable)).
Such a vtable still compiles from source when its class is declared with its virtual functions: the
Lua binding builds its classes' vtables and igLuaGlue's and igLuaState's that way, with igObject's
slots declared as a `Gap::Core::igObject` class beside the reflected struct. Its slot functions are
`externals` rows of the unit, and the vtable a `data` row
([script engine](script-engine-lua.md#the-bound-class-type)).

### Inheritance, and the important catch

The list's **first** entry is the root, so reading only that word, as the census below did, gives
**578 records pointing at `Gap::Core::igObject` and one root** (`igObject` itself) and no
immediate base. The rest of the list holds the whole chain.

The vtables alone do not give the hierarchy: intermediate
bases such as `Gap::Core::igObjectList` and the
`Gap::Core::igTObjectList<Gap::Attrs::...>` instantiations **have RTTI records but
no emitted vtable**. Vtable prefix sharing only ever exposes the ~20-slot
`igObject` prefix, so `beNDMWMdlEnemy` and `beNDMWMdlObject` are indistinguishable
from siblings by their slots.

Practical consequence for the census, which used the first entry only: a shared vfunc body resolves
to `igObject` and no deeper. That names the global defaults correctly and cannot name group-specific
ones.

**The hierarchy is recovered elsewhere.** The reflection registrar's
`a3` ("fn2") returns the *base* class's MetaObject and is passed straight to
`igMetaObject::initParentInfo`, so parsing the getter's returned handle and mapping
it back through `data/reflection.json` yields the real parent of **1,074 of 1,075**
classes (`data/class-hierarchy.tsv`, regenerated by `scripts/gen_class_hierarchy.py`).
It does **not** resolve the ambiguous vfuncs below, though; see [§3](#shared-bodies).

---

## 3. Census (game.elf)

| | |
|---|---|
| RTTI records | **579** |
| Classes with an emitted vtable | **478** |
| Total vfunc slots | **11,714** |
| Distinct functions reachable from vtables | **1,333** |
| of which, class overrides | 1,239 |
| of which, shared base defaults | 94 |
| **Uniquely named** (the 94 minus collisions; see below) | **1,286** |
| Ambiguous after the vtable pass | 47 |
| Functions newly created (auto-analysis missed them) | 807 |
| Functions renamed | 526 |
| `__RTTI__` / `__vt__` labels | 1,045 |

All 478 RTTI-headed vtables sit in a tight region `0x00533738`–`0x00540b48`,
packed back to back. The vtable pass takes named functions overall from **112 of 15,167** to
**1,364 of 15,974**, and adds **807 functions** that auto-analysis
had merged or missed.

### Why 11,714 slots give only 1,333 names

MWCC emits **one shared default stub per slot** and points every non-overriding
class at it. `0x002ff0a0` is slot 0 of all 478 vtables; the defaults
`0x002ff0a0`–`0x002ff1c0` are 16-byte `jr ra` bodies. So the ~21-slot base prefix
of every vtable is a single set of ~21 functions. Any vtable slot holding an address
in `0x002ff0a0..0x002ff1c0` is therefore an inherited `igObject` default, not an
override.

Naming rule:

- referenced by **one** class → `<Class>::vfunc_NN` (`override`);
- referenced by **many** → the declaring class is the **most-derived common
  ancestor** of every referencing class, which, because of the [inheritance
  catch](#inheritance-and-the-important-catch), is always `igObject`, so the
  shared defaults become `Gap::Core::igObject::vfunc_NN` (`inherited`).

Such a name only says where the function stands. The functions got their real names later, from the kit's headers and from what they do ([naming](naming.md)).

### Shared bodies

Several different bodies can stand in the same slot of a parent that has no vtable of its own. Of 47 such bodies, 19 were placed by this rule: a body belongs to class `C` when the classes that hold it are exactly the descendants of `C`. The lowest
common ancestor is the wrong question, as it is always `igObject`. The other 28 belong to templates (`igTObjectList<...>`, `beNode`), which have no description, and got their names when the templates were written.

### Residual duplicate names are thunks

Two logical functions each appear under one name twice because 4 of their entry
points are Ghidra **thunks** (`0x001b6ca0`, `0x001ce700`, `0x001d3390` → the
slot-8 stub; `0x002f0030` → the slot-0 stub). Ghidra keeps a thunk's name synced
to its target and **ignores renames of the thunk**, so this is expected, not a
bug in the tooling.

---

## 4. Running it

```sh
# 1. structure  ->  vtables.json  (read-only)
pyghidra-run orig/SLUS-20836/SLUS_208.36 \
    --project-path ghidra-projects/dw4 --project-name dw4 --no-analysis \
    -postScript scripts/dump_vtables.py \
    --out ghidra-projects/dw4/vtables.json

# 2. dry run (default): reports what would change, mutates nothing
pyghidra-run ... -postScript scripts/apply_vtable_names.py \
    --vtables ghidra-projects/dw4/vtables.json --report /tmp/vt.json

# 3. commit
pyghidra-run ... -postScript scripts/apply_vtable_names.py \
    --vtables ghidra-projects/dw4/vtables.json --apply --report /tmp/vt.json
```

`apply_vtable_names.py` is **idempotent** and only overwrites auto-analysis
placeholder names (`FUN_`, `thunk_FUN_`, `LAB_`, `SUB_`, `undefined*`, `DAT_`,
`PTR_`). A function carrying any other name is left alone and reported under
`kept_existing`, so hand analysis always outranks a derived name.

Back up the project before the first `--apply`: the DB is
`ghidra-projects/dw4/dw4/` (`dw4.prebak-20260922-2310` is the pre-naming
copy).

---

## 5. PyGhidra traps hit while building this

All of these fail *silently* or misleadingly; they are worth knowing before the
next script.

| Trap | Symptom | Fix |
|---|---|---|
| `for b in memory.getBlocks()` | loop body never runs | index it: `bl[i] for i in range(len(bl))` |
| `memory.getBytes(addr, bytearray(n))` | buffer stays **all zeros** | use `jpype.JArray(JByte)(n)` and mask with `& 0xFF` |
| Overlay blocks | image bounds become `0x0`–`hi` | keep only blocks whose address space is the **default** (`.comment`, `.reginfo`, `_elfHeader` are 0-based overlays) |
| Script exception | process exits **0** with no traceback | wrap `main()` and `traceback.print_exc()` explicitly |
| `FlatProgramAPI.createLabel` | `InvalidInputException: Symbol name contains invalid characters` | labels reject `<`, `>`, `*`, `,`; sanitise; `Function.setName` accepts them, so function and label names need different escaping |
| Renaming a thunk | `setName` silently does nothing | Ghidra syncs thunk names to their target; name the **target** and accept that thunks follow. Process non-thunks before thunks |

Note also that the merged ELF has **no sections to consult**: `.text` and
`.rodata` are one `WAX` block `0x00100000`–`0x00554aff`, so the code/rodata
boundary must be found empirically. `dump_vtables.py` takes the first 512-byte
window that is ≥95 % printable ASCII-or-NUL, which lands on `0x00483574` (the
last `jr ra` is at `0x00482958`).

---

## 6. What the census also found

Two things fell out of the scan that are **not** vtables but matter.

### The class reflection records

Scanning for code-pointer runs in rodata finds 1,532 runs / 35,211 slots; 478 carry
the `{rtti, 0}` header (the vtables). The rest are mostly the **per-class field
tables** of the engine's reflection system: four parallel arrays of `[ctor][names]
[descs][offsets]`, one entry per field, driven by `igMetaObject::instantiateAndAppendFields` +
`igMetaObject::setMetaFieldBasicPropertiesAndValidateAll` from each class's registration init.

The full format, the registrar `igArkRegister`, the field-type catalogue and the
extraction tool are documented in
[`reflection-metadata.md`](reflection-metadata.md); `scripts/dump_reflection.py`
recovers **1,075 MetaObjects, 659 with fields, 3,680 fields with name + offset +
type** (`data/reflection.json`).

Two further points: the class name is an argument at
the registrar call site (not adjacent in the data), and the `__ct`/`__dt`/`__as`/
`__eq` strings are a single MWCC name-mangling/operator lookup table at
`0x004fde68`, **not** per-class method names.

### RTTI-less vtables, resolved from `GetVTable`

58 runs of ≥5 code pointers (1,537 slots) in the vtable region
`0x00533000`–`0x00542000` carry a `{0, 0}` header. The **RNG class** is one: the
docs record its vtable as `0x0052B8E0`, its vfunc array starts at `0x0052B8E8`
with `{0, 0}`, and it contains `Reset` (`0x001E6B80`, slot 11) and `sgenrand`
(`0x001E6B20`, slot 21), so that class simply has no RTTI to name it from.

Layout alone cannot separate these from reflection records; a real test is
whether the table address is stored into an object's vptr (`object+0`) by a
constructor, or read by a virtual call site.

**The class of an RTTI-less vtable is nonetheless recovered.** Every class has a
`<Class>_GetVTable` function, and it stamps the class's vtable on a stack temporary: the
last rodata-range value stored to the slot the first one goes to, before the read back (an
inlined base constructor stamps the base's table first, as the `igViewMode` subclasses do;
when the constructor is called out of line the read comes first, and the destructor's first
stamp is the class's own). For the MetaField subclasses the first stamp alone is enough. Applying the rule to **every** `_GetVTable` symbol
resolves **958 distinct vtables / 980 classes**, of which **499 are not RTTI
records**. The two sources are consistent (the class agrees on 453 of the 454
vtables they share; the one miss is a duplicate-handle class whose symbol carries
a `_587aa0` suffix), and for the shared vtables the generated
`Class::vfunc_N` equals the RTTI name **1197/1197**.

Reading a vtable out of `<Class>_GetVTable` has three traps, each of which silently
mis-attributes:

- **The first `lui`/`addiu` pair in the vtable range is not the answer.** The pair is
  often split, and every body also materialises its base class's vtable for an identity
  test, which gives 26 classes `igMetaField`'s table. Take the first rodata-range value
  actually stored to a stack slot, with registers tracked. 3 of 983 classes materialise
  it from a global and do not resolve.
- **Counting matching slots does not test descent.** The embedded `igObject` block
  (+0x08..+0x58) matches in every subclass. Count only the 18 named MetaField slots:
  25 classes score 16-18 and all others at most 4.
- **A body used by more than one class's vtable cannot be attributed.** Ten classes
  (`igIntMetaField`, `igBoolMetaField`, ...) share `igMetaField`'s vtable whole.

The generated `GetSize` overrides corroborate the rule by returning their element
sizes: Vec2f 8, Vec3f 12, Vec4f 16, Matrix44f 64.

So the RTTI-less vtables are not a blind spot: their unique slot
bodies are named `<Namespace>::<Class>::vfunc_N` by
`scripts/seed_names_getvtable_slots.py` in
`config/SLUS-20836/names/GetVTableSlots.tsv`, all `ig*` engine classes (no `be*`; the game's
classes all carry RTTI). The namespace is what retail strings give for the class, else what they
prove for its library in `config/SLUS-20836/regions.tsv`, else `Gap` alone (no retail string names
the namespace of the maths, Base, DataPump, WindowInput, Collision, Audio or SceneSearch classes). A
table ends where code loads the next table's address. A slot body used by more than one class's
vtable is a shared inherited default and is skipped, as is any body found in a resolved ancestor's
vtable. Where a body linked in another library than its class, it is an inline method kept from the
first file that used it, which always comes earlier in link order.

A `_GetVTable` builds a temporary object: its first table store is the class's own table, and any
later store is the destructor resetting the object to an ancestor's table. A body in such a table is
inherited, so its owner is the highest class holding it at that slot, provided every pointer to the
body in the image comes from that class's subtree. Those names are reviewed, not generated, and live
in `config/SLUS-20836/names/VtableOwners.tsv`.

A table ends at the next known table, at a non-zero word that is not code, or at its last slot before
the zeros that pad it; the longest has 272 slots (`igPsx2VisualContext`). Inheritance is single, so
sibling classes sharing a body prove their lowest common ancestor holds it, unless that ancestor's own
table has a different body at the slot. A body stays unnamed when a pointer to it lies outside every
resolved table, or when the ancestor's table contradicts the siblings. The same generator emits the whole map:
`data/vtables-getvtable.json`, `{vtable: {class, vfuncs}}` for the 507
non-RTTI vtables, each list whole and led by its two header words, regenerated by `scripts/sync_data.sh`.

## 7. Virtual calls

Source that calls a virtual function calls the class's member, and the class is declared in `reflected.h`
([the classes](classes.md)). MWCC lays the vtable out as in [§2](#2-the-layout): `{rtti, 0}` and then the slots. The object's first word
points at that header, so the k-th declared virtual, counted from 0 through the whole chain of bases, is the word at `+0x08 + 4*k`.
The order of a class's virtual functions is therefore part of what the build checks; their names are not.

A few classes of the core library are still called through a stand-in declaration in `src/engine/core/CoreLibrary.h`, which holds the places of the
slots it does not call with functions named `dN`. `scripts/check_vtable_slots.py` (`make vtable-slots-check`) checks that a function named by
its number (`vfunc_NN`) in a class without a base stands at that place.

A virtual function takes the name of its slot family ([naming](naming.md#what-counts-as-a-name)): one name in the class that introduces it
and in every class that overrides it.

A virtual that returns a class by value takes the hidden return buffer in `a0`, so `this` is in `a1`.
