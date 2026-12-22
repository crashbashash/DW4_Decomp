# `*_GetVTable`: the stack-offset fold

Each reflected class has a function that builds a temporary of the class on the stack and returns its vtable pointer (the kit's
`retrieveVTablePointer`). The 983 of them end in the same **stack-offset fold**:

```
lw   v0,916(v0)        ; slot = *(*(0x586dc8) + 916)   (a byte offset, usually 0)
addu v0,v0,sp          ; v0 = slot + frame pointer
lw   v0,16(v0)         ; return *(void **)(&tmp + slot)      tmp at fp+16
```

Retail folds the temporary's own frame offset (16 in a 32-byte frame, 24 for the 8-byte `igObject` form, 32, 48, ... in larger ones) into
the displacement of the last load. That is a property of the compiler build: 3.0b52, which builds the engine and the game, does it, and
MWCC 3.0-011126, 2.4 and 2.3.3 write `addu v0,v0,sp ; addiu v0,v0,16 ; lw v0,0(v0)` whatever the source says. A fold missing from
such a function means it was compiled under the wrong profile.

About 345 are the plain form (48 to 68 bytes, most of them 60). The larger ones, up to 964 bytes, are the plain core with the members'
constructors and destructors around it: the temporary is a real object, so its smart-pointer and string members are constructed and released,
and the exception table names their destructors.

## The source

A converted class has the function from igen's template, over the class itself ([generated boilerplate](reflection-registration.md#generated-boilerplate)):
the temporary is a class object, and its destructor produces the release code and the exception table. For a class still written as a flat
struct the temporary is a local view with the same members. In a unit with exceptions on the file must be C++: MWCC keeps a 12-byte exception
index record for every function with a frame or a call, and only its C++ front end emits one.

## The addressing rule of the older builds

`python3 scripts/mwcc_addr_probe.py` reproduces it (`--sweep` runs 168 forms). For another version of the game that was built with one of
them:

| Source | Tail |
|---|---|
| `char u[16]; ... u[i]` (value) | `addu v0,i,sp ; lb v0,16(v0)`: folded |
| `int u[4]; ... u[i]` (value) | `sll v0,i,2 ; addu v0,v0,sp ; lw v0,16(v0)`: folded |
| `&u[i]`, `u + i`, `*(T *)((char *)u + i)` | `addu v0,i,sp ; addiu v0,v0,16 ; lw v0,0(v0)`: not folded |
| `int *p; ... *(T *)((char *)p + i + 16)` | `addu v0,p,i ; lw v0,16(v0)`: folded |

The frame offset folds only where an element is read by subscript, and there the load width and the index scale both follow the element's
size. A four-byte load with an unscaled index therefore has no C form under those builds.

## What didn't work

Under 3.0-011126, about 9,000 combinations of type, layout, index expression, declaration order, qualifiers, inlining and flags, in C and
C++, never give the fold, nor do 1,800 permuter candidates. The search was at the wrong level: the compiler build was wrong, not the source.

## Open questions

- Where the accessors were compiled is unproven for 272 of them, which do not stand with their class's other functions; they may come from a
  generated object of their own.
