# Vtables, type records and class names

The program has no symbols. The names of its classes were read from three things the compiler and the engine left in it: the type records, the vtables, and the engine's [description of its classes](reflection-metadata.md). All classes and functions have names in the source now. This page has what is still needed: how a
vtable is laid out, what the source has to respect, and how to do the search again with another version of the game.

## The layout

A class with a type record has these three pieces:

```
type record      +0  address of the class's name, "Gap::Bec::beGeneraterInfoWork"
                 +4  address of the list of base classes, or 0

list of bases    {type record of a base, its offset} for every ancestor, the oldest first, then a zero

vtable           +0  address of the type record, or 0
                 +4  0
                 +8  the first virtual function
                 +c  the second, …
```

An object's first word is the address of the vtable's *beginning*, not of its first function. So the function number `k` stands at `+0x08 + 4*k`, counted from 0 through all bases.

* A zero among the functions is one without a body (`= 0`).
* The names include namespace and template arguments.
* **Only Bec's and Ndmw's classes and some lists have type records**, 478 with a vtable. The engine was compiled with `-RTTI off`, and its vtables begin with two zeros.
* Inheritance is single everywhere.

## In the source

A call of a virtual function is written as a call of a member, and the class is declared in its [header](classes.md). Because the place in the table is what the build checks, **the order of a class's virtual functions matters and their names do not**. Adding, removing or moving one shifts all later ones, in every class below.

* A virtual function has one name, in the class that introduces it and in all that override it ([naming](naming.md#what-counts-as-a-name)).
* A virtual function that returns an object gets the address for it in `a0`, so `this` is in `a1`.

## Finding the names in another version

| Step | With | Gives |
| --- | --- | --- |
| 1 | a search for type records, by the layout above | the vtables with a type record, by class (`data/vtables.json`) |
| 2 | `scripts/dump_reflection.py --out` | every class with its fields (`data/reflection.json`) |
| 3 | `scripts/dump_getvtable_vtables.py` | the vtables without a type record (`data/vtables-getvtable.json`) |
| 4 | `scripts/dump_reflection.py --hierarchy` | the base of each class (`data/class-hierarchy.tsv`) |

**A vtable without a type record** gets its class from the function `<Class>::retrieveVTablePointer` (`<Class>_GetVTable` in `symbols.txt`), which every class has. It makes an object on the stack and reads its first word. Traps:

* The table that counts is the *last* one stored before the word is read: a base class's constructor stores its own first. When the constructor is called instead of written out, it is the first one behind the call.
* Only what is *stored* counts. The function also forms the address of the base's table to compare with it.
* The two halves of the address can stand apart.

**A function that stands in several classes' tables** belongs to the class all of them have in common, unless that class's own table has another one there. Two facts limit this:

* The list of bases does not help if one reads only its first entry. That is always `igObject`.
* A base without a vtable of its own, such as the template lists, does not appear anywhere, although its functions do. Rule: a function belongs to class C when the classes that have it are exactly those below C.

**The end of a table** is the next table, a word that is neither zero nor code, or the last function before the zeros that fill up. The longest has 272 functions (`igPsx2VisualContext`).

**Functions that do nothing** exist once for each place, not once for each class: `igObject`'s are at `0x2ff0a0` to `0x2ff1c0`, and hundreds of tables point there.

## Traps of PyGhidra

Each of these fails without a message:

| What | Instead |
| --- | --- |
| `for b in memory.getBlocks()` runs no turn | go by index |
| `memory.getBytes(addr, bytearray(n))` leaves zeros | `jpype.JArray(JByte)(n)`, and `& 0xFF` |
| blocks such as `.comment` start at 0 and spoil the image's bounds | take only blocks of the default address space |
| an exception ends the script with success | catch it around `main()` and print it |
| labels do not accept `<`, `>`, `*` and `,` | replace them; function names do accept them |
| a jump to another function (*thunk*) cannot be renamed | rename the target |
