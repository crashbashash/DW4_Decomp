# How a class registers itself

How a class tells the object system what it is: `igArkRegister` in [igMetaObject.inc](../../src/engine/core/igMetaObject.inc). What the
description is used for afterwards is in [objects and metadata](objects-and-metadata.md).

## What a class passes

| Argument | Meaning |
| --- | --- |
| `abstract` | an abstract class gives no vtable and cannot be created |
| `metaObjectPtr` | the class's `_Meta` |
| `parentRegisterFunc`, `parentMetaFunc` | the parent's registration and its metaobject |
| `metaFunc` | the class's own metaobject |
| `name`, `size` | the name, and the size of an instance |
| `vtable` | makes a temporary object and returns its vtable pointer ([its form](toolchain.md#telling-builds-apart)) |
| `initializeFunc` | adds the fields |
| `userFunc` | one function to run after the registration, only the first time |
| `defFuncs` | a list, ended by zero, of functions to run after the registration |

## The order

`_validity` has one bit for each thing done: parent known (1), fields added (2), layout done (4), and at work (8).

1. A class that is already at work returns at once. Two classes that need each other therefore do not run in a circle.
2. The parent registers. The class takes over its vtable, sizes and fields. The field objects are shared, not copied.
3. Name, size and vtable are stored, and the class adds its own fields.
4. The class enters the object system's list, which gives it its index.
5. Its vtable may move to the scratchpad. The game asks for this with `moveVTablesToScratchPad = 1`, for the classes the object system has a list of.
6. `validate` lays the fields out. Then the functions to run later are collected, the parent's first.

What comes back is that list of functions, not the class. The caller, the other `igArkRegister`, runs them and frees the list. A field that names another class
gets that class's empty metaobject at once; the functions of the list register it.

## Layout

`validate` numbers the class's own fields behind the inherited ones. A field that replaced an inherited one counts as own. Run-time fields are not numbered; they are placed backwards from the
start of the object, so their offsets are negative, and together they give `_runTimeSize`.

- Every field is asked for its alignment. A run-time field is placed by it. For all others the class only records it: their offsets are neither checked nor moved.
- The end of the last field is worked out and then not used.

## Generated boilerplate

The original libraries did not write this code by hand: the kit's `igen.exe` (alchemy-kit_202309
`bin/igen.exe`) wrote each library's `ODLSource.cpp` from its class descriptions, and its templates are
DW4's boilerplate statement for statement. Each class has, in retail address order (functions the linker dropped left out): `_Meta` and the `k_<field>`
handles, `_instantiateFromPool`, `getClassTypeLazy`, `getClassTypeSafe`, `retrieveVTablePointer`, `arkRegister`, `arkRegisterInternal` and `arkRegisterInitialize`.
`getClassMetaSafe` and `getClassMeta` are inline members the compiler writes out where their address is taken.

`arkRegisterInternal` calls the library's latch and then `igArkRegister`; its table of functions to run later is `regFunctions`. `arkRegisterInitialize` has four
tables, `instFuncs`, `names`, `enumStorage` and `offsets`, the metaobject in a local, `start` from the number of inherited fields, and one block for each field that needs more than that and
for each inherited field the class changes.

A function stored in a metafield member that reflection types as a word is stored through a
function-pointer lvalue: the kit member is a function pointer, and as a word MWCC keeps the address in a
register for a second store.

## Open questions

* Each of the fifteen 24-byte `Gap::_lib<Library>_Init` latches (the kit declares one a library) heads one library's block of classes, and
  every class registrar calls the latch of its own block first (303 for `_libBec_Init`, 163 for
  `_libNdmw_Init`). Nothing but the latch reads its `g_<Library>Library_registered` byte, so what the
  flag was for in the original libraries is not established.
