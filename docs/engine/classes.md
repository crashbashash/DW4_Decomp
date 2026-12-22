# The classes: how the engine's and the game's are written

The game is C++ on Alchemy, Intrinsic's engine. Every reflected class has one declaration, in its library's namespace
(`Gap::Core::igObject`, `Gap::Sg::igNode`, `Gap::Bec::beSound`). This page says where a class is declared and how to change it, which conventions
the classes share, where this version of Alchemy differs from the public one, and which spellings the compiler needs.

The public reference is the *kit*: the headers of a later Alchemy release (alchemy-kit_202309). DW4 was built with Alchemy 3.2, which is
older, so the kit gives names, types and access, and retail decides what exists, in which order and with which size.

## Where a class is declared

Every class has a header of its own, `include/dw4/<library>/<Class>.h`; the game's are in `game/`, the menus' in `game/ndmw/`. The header is the source: what it says is the class.

```cpp
/* A node that holds other nodes. 32 bytes. */
class igGroup : public igNode {
public:
    igSmartPointer<igNodeList> _childList;         /* +28 */
    IG_OBJECT_DEFINE(igGroup)
protected:
    static igMetaField *k_childList;
public:
    virtual void userRelease();
    inline int getChildCount() const { if (_childList != 0) { return _childList->getCount(); } return 0; }
    ...
```

- **The comments with numbers are checked.** `32 bytes` is the size the game registers, `+28` the field's place. What the class is for stands in front of its
  size, in one sentence, unless its name and its base already say it.
- **A class declares its own fields only**; its base has the ones before them. A gap is a `char _pad122[2];`, named after its place.
- **Order:** the fields, the object macro, the handles of the fields (`k_<field>`), then the functions in the order of the kit's header. The order of the *virtual* functions decides their place in the vtable, so it is the original's.
- **Access:** fields are public, since free functions read them. Functions follow the kit; igObject's constructors and `_Meta` are protected.
- **Includes:** a header includes its base and whatever it needs complete. A source file includes the classes it uses.
- **Bare names:** `igNode` means `Gap::Sg::igNode` everywhere. `include/dw4/support/gap_classes.h` declares every class in its namespace and has the `using` lines for its bare name. It is enough where only a pointer or a reference to a class is needed.

Three things about the libraries are not obvious:

- The DataPump library is `Gap::Utils` and the Base library `Gap::Opt`, as in the kit. `igIterateGraph` is in `Gap::Opt`: retail registers it
  there, though the kit has it in the scene graph.
- `igBitMask` is a Core class that retail compiled into the scene graph's file.
- The value classes (`igVec3f`, `igVec4f`, `igQuaternionf`, `igMatrix44f`, `igMatrix44d`) are outside `Gap`.

`igCompiledGraph`, `igJoint` and `igSelfShadowShader` are declared in `include/dw4/scenegraph/` too, but the game does not register them. Nor does it register `igIntersect`,
the ray and triangle test.

## Adding or changing a member

Edit the class in its header. Then:

| You | Also |
| --- | --- |
| rename a parameter | nothing. No name the compiler makes changes |
| rename a member function | `python3 tools/apply_names.py --member igNode::oldName newName` does it everywhere: declaration, definition, calls, comments and the file's row. It only shows what it would do until `--apply` |
| change a parameter's type, or add or remove a function | measure the rows of the files that define or expand it: `python3 tools/whole_file_rows.py --unit-va <va> --cxx --write`, then `python3 tools/compiler_names.py --write`. The types of the parameters are part of the compiler's name |
| add or remove a virtual function | the same. It moves all later ones, in this class and in every class below it |
| change a field's type | `python3 scripts/check_reflected_layout.py --write`. The type is in a table for other programs |
| add a class | give it a header, a comment in front of it with what it is for and, last, its size (`/* A node that holds others. 32 bytes. */`), and three lines in `include/dw4/support/gap_classes.h` (`class igFoo;` in its library's namespace, `using Sg::igFoo;` and `using Gap::Sg::igFoo;` in the two lists behind); include the header where the class is used; then the same `--write` |

The name of a field that the game registers is the original's and stays; the check insists on it.

The definition goes into the class's file, inside its namespace, as the kit's sources do. At the end:

```sh
python3 tools/check.py --function 0xVA --cand src/<folder>/<file>    # each file that uses what you changed
make reflected-check                                                 # offsets and sizes
make readable-check
```

**When an offset is wrong**, `make reflected-check` names the line, the class, the field and both offsets:

```
include/dw4/scenegraph/igNode.h:21: igNode::_flags is at 24; retail's reflection data has it at 20
```

The mistake is in this field or in one before it: a wrong type, a missing field, padding too much. A wrong field moves all behind it and every class derived from its own; the check names the first and counts the others.

## How a layout is known

The game describes its own classes: `data/reflection.json` has each registered class with its fields, their names, places and kinds, and `data/class-hierarchy.tsv` its base. The declarations follow from that by these rules, and
`make reflected-check` holds them to it. It compiles all class headers with the host's `clang++` and compares every place and size with the game's.

- **A class's fields come after its base's**, in the order of their places. What is left between them is padding.
- **The kind of a field gives its size.** A scalar has its own size, not the distance to the next field: `_refCounted` of `igObjectRefMetaField` is a `bool` at +60 though the next field is at +64, and the code
  stores one byte. An array's length follows from its span. A structure that is not described itself (`igStructMetaField`) takes the distance.
- **The kind does not give the type.** An `igObjectRefMetaField` is a reference to some object; which class, the code has to show.
- **The registered size closes the class.** It gives the length of an array at the end (the 624 words of `igMersenneTwisterRandomNumber`) and the padding there.
- **A few fields are not described.** They are in `config/SLUS-20836/authoritative-fields.tsv`, each with its evidence. A field you find in a gap belongs there as well.

Programs read the classes from two tables, `data/classes.tsv` and `data/class-fields.tsv`. The check writes them (`--write`) and fails when they are out of date; nothing in the source is made from them.

## Finding an object's class

A type goes into the source only with evidence for the object's class, and the bytes must stay as they are.

- **The function gives the receiver.** The first argument of `<Class>_<Method>` is that class. A temporary usually holds another object.
- **A class handle holds a metaobject**, and `& 4` at +36 is its `_validity`.
- **Neighbours give the class.** A file's functions lie together in the image, so a function between two members of one class belongs to it. That gives the
  class, not the function's role.
- **A vtable without RTTI** gets its class from the function that probes it (`data/vtables-getvtable.json`). All of those are engine classes.
- **A typed caller or callee** settles an argument, and the class declarations give the class of each reference field.
- **A live instance** confirms a layout: its first word is its class's vtable, so a scan of the RAM finds objects by class.
- **In a class's field set-up** (`arkRegisterInitialize`) the object fetched with "field count of the base plus `k`" is the class's own field `k`, in
  registration order. That is not always the order of the offsets (igCollisionGrid lists its cells before its sizes).

An offset alone is weak evidence: thousands of classes have a field at +8, +16 or +20. Nothing checks this for you. A member of the wrong class at the right
offset compiles to the same bytes and passes every gate.

`make struct-report` lists local structs that disagree with each other or with the reflected class, and members named by an offset they do not have. It is
a report, not a gate.

## The root

`Gap::Core::igObject` starts every vtable with 21 slots, from `__bootstrapDestruct` to `getMeta`. The object macros override `getMeta` in every
class. The root declares no destructor, and no Alchemy class has a virtual one: destructors are the compiler's, and an object is
destroyed through its reference count.

The word at +4 is the kit's union of the whole word and its parts: `_refCount` in the low 23 bits, one script flag, and the memory pool's index in
the high 8. `ref()` adds one to the whole word. `release()` subtracts one and calls `internalRelease()` when the count is zero; the compiler tests it
with `dsll32 9`/`dsrl32 9`. The static `ref(p)` and `release(p)` test for null first.

## Registration

The code that igen, Alchemy's generator, wrote for each class stands in the source in the same form, in the library's `odl/` folder or at the head
of the class's file ([reflection registration](reflection-registration.md#generated-boilerplate)): the class's metaobject, its fields' descriptors, the vtable probe
(`retrieveVTablePointer`) and `_instantiateFromPool`.

- The probe constructs a temporary of the class and reads the vtable out of it. Its constructors and destructors show which fields are smart
  pointers, strings or matrices.
- A *bootstrap* class (`IG_BOOTSTRAP_OBJECT_DEFINE`: the metaobject, most metafields, the memory pools, the two internal lists) exists before the object system
  does. It has three constructors, its own `__bootstrapDestruct` and copy slot, and is made with `new (0, pool) T(true)`.
- An abstract class registers no probe and has no vtable in retail (igAttr, igVisualAttribute, igPrimLengthArray). Its registration names the class to
  make instead, the *abstract proxy*: igSemaphore makes an igPsx2Semaphore.
- Two classes may share a name in two namespaces: `igModelViewMatrixBoneSelectList` exists in the scene graph and in the game.

## Differences from the kit

**Whose name.** An engine member's name is the kit's, or one the executable spells (a registered field, an enum, a message). Where neither
has the member, the name is ours: its declaration says `/* our name */`. An accessor named
after its registered field is not marked, and an override is marked in the class that introduces it. In the classes the kit does not
have (the PS2 ones among them), in the p2 library and in the game, member names are ours throughout, except where the executable spells
them, and nothing is marked.

**Slot names.** igObject's virtual functions have the kit's names and order. DW4 has two more, slots 9 and 10 (`initDefaults`, `releaseDefaults`, our
names): a class's defaults, which the kit moved into `userInstantiate` and `userRelease`.

**What DW4 does not have, or has otherwise:**

- **Field handles:** `k_<field>` is an `igMetaField *` here, where the kit gives it the metafield's own class (`igStringMetaField *`).
- **Metafields:** no `computeTypeCount`, no virtual `readFromMemory`/`writeToMemory`.
- **igDirEntry:** an older set of read and write slots. The names of slots 21 to 40 come from which subclass overrides which.
- **igSemaphore:** two functions more, for use inside an interrupt (`releaseResourceFromInterrupt`, `obtainResourceFromInterrupt`).
- **igRegistry:** no section list. The values are one list, the extra sections a list of names.
- **igContext:** no `synchronizeContextExt` and no `userRelease`.
- **igGeometryAttr:** another slot order. The four-argument `intersectRay` is slot 33, the seven-argument one 34.
- **igVertexArray2Helper:** its functions are virtual, where the kit's are static.
- **igImageConvert:** ten slots the kit has lost, one swap of the colour order for each texture format. Their names are DW4's own, and so are those of the
  PS2 row converters, spelled `<source>_To_<target>` after the format pair each is returned for. The bodies for `la_44_To_pal_8`,
  `luminance_8_To_pal_8` and `alpha_8_To_pal_8` only copy.
- **igImageLoader:** takes the file name as a string object.
- **igAnimationSystem, igAnimationBinding, igAnimationCombiner:** say *hierarchy* where the kit says *skeleton*.
- **igAnimationCombinerBoneInfo:** `_useAnimationTranslation` for `_animationDrivenChannels`, and no constant scale.
- **igViewerStatisticsManager:** takes its selectors as `int`, where the kit has enums.
- **igTransform:** carries a field `_mvm`, which is not saved.

**PS2 classes** (`igPsx2...`) have no kit header. They take their names from the kit's slots they override and from what they do. The attributes and the
movie code call the PS2 graphics context's functions directly, not through the vtable, so those calls name the class (the attributes
do it through the macro `APPLY_TO_VC`). The context's record pools (lights, render destinations, colour
tables, render lists, textures) are one template, `include/dw4/gfx/igPsx2HandlePool.h`.

## Where the compiler puts a class

- **A vtable goes into the file that defines the key function**, the first virtual a class declares that is neither inline nor pure. The inline
  virtuals only the vtable names, such as `getMeta`, go beside it.
- **Without a key function every file that needs the vtable emits one**, and the linker keeps the first. So the copies of a Core class's inlines can lie
  in the attributes', the scene graph's or the window input's file; every other file's copy is a `duplicates` row
  ([emitted functions](emitted-functions.md)).
- **An out-of-line constructor or destructor stamps every base's vtable in turn.** igDirectory's stamps igDataList's, the list template's, igObjectList's and
  its own, which proves the template between them.
- **The game's files have RTTI and the engine's have not.** The game's code that needs an igNamedObject vtable makes a copy with RTTI, and retail kept
  the attributes' copy without ([profile twins](emitted-functions.md#duplicates-switch-tables-and-exception-data)).

## Spellings the compiler needs

Each of these is the source shape that gives retail's code. More causes are in [what the compilers react to](understanding-shapes.md).

**References and fields**

- A smart pointer made from a plain pointer takes a reference of its own, as the kit's does, so `return object;` and `x = object;` say what they do.
  A new object already holds its first reference and goes in through `X::_instantiateRef()` or `X::_instantiateRefFromPool(pool)`.
  `igSmartPointer<X> x(X::_instantiateFromPool(pool))` compiles and counts twice; only the byte check shows it.
- An empty smart pointer is written `x;`: `x(0)` adds a null test.
- Assigning to a smart pointer releases the object it held (`_work = 0;`), so no release is written before it.
- A reference read for a cast goes through `.p` (`(igObjectList *)record->_data.p`): the conversion operator takes a register of its own.
  `operator->` numbers the load later than `.p` does, which can swap saved registers.
- A string passed to a function with variable arguments is passed as its text (`getName()`), since the string itself would go there as an object.
- `igSmartPointer` calls ref and release through the class it holds, `T::release(p)`. With a cast in between MWCC copies the argument, and the reload that
  retail shows is lost.
- An address made from an index and a list's data keeps the order of its sum through a word: `*(char *)(index + (int)list->_data)`.
- An object made for a field is `field = C::_instantiateRefFromPool(pool)`; one held by a pointer of its own is handed on as `field = x.p`.
- Where retail loads the left side after the call on the right, write `x.p->_field = f()`. Where it reads a reference field again, read it through
  a `const` getter.

**Booleans.** The kit's `igBool` is `bool`. A caller tests the result directly (`if (f())`, `if (!f())`); `f() != 0` and `f() == false` add an `andi 0xff`. An
`int` or `unsigned char` handed to a `bool` parameter is normalised with `sltu`. A few functions return `int` as in the kit, and a `bool` there changes
their callers (`igView::isCompatible`, `igTextureCubeAttr::doesSphereMapExist`, `igObject::isOfType`).

**Lists.** The typed lists are the kit's templates: `igTDataList<T>`, `igTObjectList<T>`, `igTNonRefCountedObjectList<T>`, `igTObjectPool<T>`. The item size is unsigned
(`setCapacity` divides with `divu`), and `removeAllByValue` returns an `int`, whose sign a caller tests.

**Inlining depth.** The files built without `-inline level=8` (the game's `main`, igAdx, the movie code) stop inlining one call earlier. This is why `release()`
holds its body itself, where the kit calls `decrementRefCount()`.

**Matrices.** A `float[16]` that is set to the identity is an `igMatrix44f`, declared where the call stands. One its user fills takes
`igMatrix44f(int)`, which writes nothing. `setMatrix` is out of line in the transforms: the kit's inline copies word by word where retail calls the matrix copy.

**Traversals.** A node function stays a free function `<Traversal>_Traverse<Class>`, since a table holds it. Each traversal class has its own table, filled at
registration and indexed by the node's handle.

**Strings.** Two copies of one text in a file's data mean two source files, or a text inside an inline function, whose copy lies with the first file
that has it.

## Open questions

- Which of the two copying converters that return 8-bit pixels, if either, is the kit's `copy_8_to_8`.
- Whether igFileImagePng's `copy` tests anything after its virtual `getMeta` call: retail shows only the call, and the Xbox version does not override it.
