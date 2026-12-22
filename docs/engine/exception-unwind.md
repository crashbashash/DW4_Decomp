# The exception tables

The game was compiled with C++ exceptions on (the engine's libraries mostly were not). For every function that calls something, the compiler then writes a record of what to clean up if an exception passes through. The game throws hardly any, but the records are there, and they say more about the original source than the code does: **which local
objects have a destructor, and from where to where they live.** `make check` compares them.

## What is there

| Where | |
| --- | --- |
| index, from `0x546fb0` | 4,622 records of 12 bytes, in the order of the functions: address; size, plus 1 if there is no table; the table, or a summary of the saved registers |
| tables, from `0x542ae0` | 514 |

`tools/exceptions.py --write` finds them in the original and writes `config/SLUS-20836/exceptions.txt`.

## Reading a table

Numbers are packed: a first byte with its lowest bit 0 is the number times two. With the lowest bits `01` the number has another byte, with `011` two more, the highest first.

```
header     number of saved registers (+0x40: and of saved floats), size of the frame, where they are saved
ranges     distance from the end of the last range, length, action        … ended by 0
actions    kind, place, address of the destructor
```

* A place in the code is the address a call returns to, so 8 behind the call. A range of length 0 is one call.
* An action's place is an offset in the frame. For the kinds with `0x20` added it is a register and an offset.
* `0x80` added to the kind marks the last action; without it the next follows. Inner objects come first.

| Kind | Destroys |
| --- | --- |
| `02` | a local object |
| `06` | a base class of `this` |
| `07` | a member of `this` |
| `01` | nothing; goes on with another action |

## What it says about the source

* **Which destructor, and which copy of it.** Two smart pointers to different classes have destructors of their own, with the same instructions and different addresses. The table names the right one. How they are put into the unit's rows is in [emitted functions](emitted-functions.md).
* **The scope of a local.** Its range begins behind the call that makes it and ends with its block. A range of one or two calls is a temporary, or a block of its own.
* **What `make check` reports** about a function whose record differs:

| | Meaning |
| --- | --- |
| `exc=extra` | ours has a record and the original none: exceptions were off, or it was C |
| `exc=missing` | the reverse: it was C++ with exceptions on |
| `exc=differ` | an object is missing, too many, or lives too long |

## Functions that need no record and have one

Seven small functions without a frame or a call have a record. The compiler decides early, and something in the source was still there then and optimised away later. That happens with

* a conversion between whole numbers and floats, or a `double`;
* an inlined copy constructor or assignment of a class;
* an inlined member that adds to its floats from a class passed by `const` reference, such as `operator+=` with `x += other.x`. `x = x + other.x` does not do it;
* an inlined `const` member whose `float` is used;
* a local with a destructor that does nothing.

A function that stores constants or copies a plain structure has none. So `beNDMWItemBase::getRevisionColor` stores its colour with the class's own `operator=`, and `beFont::alignLines` moves the points with `*vertex += shift`; written out by hand the instructions are the same, but the record is missing.
