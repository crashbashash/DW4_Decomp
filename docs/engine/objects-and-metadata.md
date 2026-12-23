# Creating, describing and freeing an object

How an Alchemy object comes to life, what its class description does for it, and how it dies. The code is in `src/engine/core/`:
[igObject.inc](../../src/engine/core/igObject.inc), [igMetaObject.inc](../../src/engine/core/igMetaObject.inc),
[igMetaField.inc](../../src/engine/core/igMetaField.inc) and one file per field class. How a class registers is in
[reflection registration](reflection-registration.md), the slots of the field classes in [metafield vtables](objects-and-metadata.md), and how a class is
written in [the classes](classes.md).

## The two header words

Every object starts with its vtable pointer and one word that three things share: 23 bits of reference count, one script flag, and the 8-bit
index of the pool it came from ([memory pools](memory-pools.md#which-pool-an-allocation-belongs-to)).

- `ref` and `release` add and subtract 1 on the whole word. Only the 23 bits decide whether the object dies.
- `igObject` describes two fields of its own, `_refCount` and `_memPoolIndex`. Both have offset 4, because the field system knows no bits.
  Neither is saved, and a reset leaves both alone.
- All passes over an object's fields start behind those two. A class's own fields therefore start at index 2, and a program that reads the
  reflection table (which lists no fields for `igObject`) has to add them.
- The memory in front of an object can hold fields too. A field marked as run-time gets a negative offset, and `_runTimeSize` of the class says how
  much room they take. `getClassStorage` goes back over it to the start of the allocation.

## Creating

`X::_instantiateFromPool(pool)` has two ways, chosen by `ArkCore->_isBootstrapped`:

| | Object system up | Object system not up yet |
| --- | --- | --- |
| Way | registers the class, then `igMetaObject::createInstance` | `new` with the bootstrap constructor, then `initDefaults` and `userInstantiate(0)` |
| Who uses it | everything | the classes the object system itself is made of: fields, metaobjects, pools, internal lists |

`createInstance` follows `_abstractProxy` (a function that names another class to create in place of this one) and refuses an abstract class. The pool is
the caller's, else the one `_poolName` of the class names, else the pool of the handle Current. The order inside a new object:

1. vtable, header word with count 1, pool index;
2. `commission`: every field cleared to zero;
3. `construct`: every field makes what it owns (lists, sub-objects), then `userAllocateFields(1)`;
4. `internalResetFields`: every field takes its default, except those whose construction already gave the value, then `userResetFields(1)`;
5. `initDefaults` and `userInstantiate(0)`;
6. the class counts the instance.

An object read from a file gets steps 1 and 2 before its fields are read. `finishConstructDerivedFromFile` runs the hooks afterwards and calls
`userInstantiate(1)`: the argument tells a hook whether the object came from a file. So it never
gets its defaults; [what the files set instead](values-from-files.md).

A failed allocation is noticed only for a class without run-time fields: `createInstance` adds their size to the address before it compares it with 0. `igObject::operator new` has a fault of its own: when no pool exists, it falls back to
`malloc` and returns the block without skipping the room for the run-time fields.

## Dying

The release that brings the count to 0 calls `internalRelease`: the class's count goes down, then `clean`, `userRelease`, `releaseDefaults`,
`destruct` (each field gives back what it owns), `decommission` (each field cleared) and the block is freed. `destruct` and `decommission` are two passes. An object
reference field uses `_destruct` in the first and `_refCounted` in the second, so the two flags are separate decisions: a field
with only `_destruct` set releases its object once and is zero afterwards.

While the object system is down, only `userRelease`, `releaseDefaults` and `__bootstrapDestruct` run.

Which object of the game keeps which alive, and which pointers are not counted, is in [who owns what](ownership.md).

## What a field does

A field object says where a member lies (`_offset`), how large it is, and which of five ways it is copied, three ways it is reset and four ways it is compared:
the numbers in `_shallowCopyMethod` and the members beside it choose a virtual function.

- **Object references** (`igObjectRefMetaField`). Setting one adds the new reference before it drops the old, so assigning the same object is safe. The object is counted
  when `_refCounted` or `_destruct` is set.
- **Strings** (`igStringMetaField`). The value is an [interned string](lists-and-strings.md#interned-strings), always counted. Setting one ignores the two
  flags.
- **Memory** (`igMemoryRefMetaField`): a block of elements of type `_memType`, which is what a list keeps its elements in. The number of elements is the size of the
  block, not the list's count: counting references up or down visits every cell, also the unused ones, which must therefore be zero.
  - A shallow copy copies the block and shares the objects in it. A deep copy clones the objects too, or copies each block when the elements are blocks.
  - A deep copy of nested blocks reads both outer blocks without testing them for null; the object case does test.
  - A new block is cleared only when its elements are references. Everything else keeps what the memory held.

A copy constructor of a field clears the name, copies the members and allocates its own default value. It is no assignment: a copy onto itself loses
the name and reads its default after replacing it.

## Lists share a field, and correct it

`igDataList` registers `_count`, `_capacity` and `_data`, with `_data` described as bytes. A list class that holds something else must not
change that description, since every list class shares it. `igObjectList::arkRegisterInitialize` and its like therefore clone the inherited `_data` field, give the clone
their element type and put it in the inherited one's place. `beBaseInfoRamList` and the other object lists add nothing and share `igObjectList`'s
clone.

## Class descriptions

A metaobject holds its name, version, field list, parent, children, vtable pointer and instance count. Its index in the object system's list is what a saved file
refers to. `appendToArkCore` looks itself up, adds itself when it is missing, and looks again.

A class handle can exist before the class is registered. `getClassTypeLazy` only makes the empty metaobject, which is enough for a field that wants to name its
element class; `getClassTypeSafe` also registers it. This is how classes that refer to each other get past the start.

## Saving

`getIoSize` and `writeToMemory` go over the fields of `_writeProxy`'s class when there is one. A record starts with two words, the class index and the size.

- A field is written when `_persistent` is 1 and it is no run-time field. Each value is padded to four bytes.
- A saved string is a length word and the text with its zero, padded to four; the padding is not cleared. Null is a zero length. An empty string
  takes 8 bytes and is not the same as null.
- A reference to another object is saved as that object's index in the file, `0xffffffff` when it is not in it. A block's element type is learnt from the object found there.
- On the other byte order, the swap is done in the copy, element by element.
- The reader trusts the length. When the text has its zero inside the length, it is interned from where it lies; otherwise it is copied first.
- The size is computed twice, before and after the fields are written. A hook that changes a value in between makes the stored size wrong.

## Readings that proved wrong

- `__internalNonRefCountedObjectList::search` does not search a list of byte offsets. It compares one string member, chosen by a field object, of the objects in the
  list.
- `igMemoryRefMetaField::traverse` does not release the elements. It calls a visitor for them.
- The register function returns the list of functions that still have to run, not the metaobject.

## Open questions

- Whether retail relies on `append` of the internal lists returning the old count is not known. The callers looked at ignore it.

