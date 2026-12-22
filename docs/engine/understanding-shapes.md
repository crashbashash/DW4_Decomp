# What the compilers react to

You made a matched function nicer, and it no longer matches. Or you are writing a function of another version and it comes out almost right. This page is the list of what the compilers react to, by what you see in the instructions.

Nearly all of the program is compiled by Metrowerks' compiler, here called **b52** (3.0 build 52; only zlib and libpng by build 38, [build profiles](build-profiles.md)). The library code of Sony, CRI and newlib is compiled by Sony's GCC and has [its own section](#sonys-gcc-ee-gcc).

## How to use it

1. **See the difference.** `python3 tools/check.py --no-cache --function 0xVA --cand <file>` compares one function and prints the lines that differ. What the repository already says about it: `python3 tools/notes_for.py 0xVA`.
2. **Decide what kind it is.** Look at the whole function, not at the first line that differs: one wrong load near the top changes registers all the way down.

   | You see | Look under |
   | --- | --- |
   | the same instructions, other registers | [registers](#the-same-instructions-in-other-registers-b52) |
   | a load, store or address too many or too few | [loads](#a-load-store-or-address-too-many-or-too-few-b52) |
   | something computed before the loop instead of in it, or the reverse; a jump into a loop | [loops](#loops-b52) |
   | two operands exchanged in one instruction | [operands](#operands-the-other-way-round-b52) |
   | the same instructions in another order | [order](#another-order-b52) |
   | a `nop` behind a branch where the other has an instruction | [delay slots](#delay-slots-b52) |
   | other branches; `sltu`, `xori`, `slt` before a branch; `beq` chains | [tests](#tests-branches-and-switches-b52) |
   | `andi 0xff`, `dsll32`/`dsra32`, `daddiu`, `addu x,x,zero` | [types](#masks-extensions-and-constants-b52) |
   | other offsets from `sp`, another size of the frame | [the frame](#the-stack-frame-b52) |
   | `jal` where the code was in place, or the reverse; an extra small function | [calls](#calls-and-inlining-b52) |
   | code beside VU0 or register instructions that is not optimised | [`asm`](#asm-and-volatile-b52) |

   Or ask with the instructions: `python3 tools/levers.py --symptom "andi 0xff before a branch"`.
3. **Write it as its neighbours are written.** `x > 0` and `!(x <= 0)`, `if (f())` and `if (f() != 0)`, a `for` and a `while` are different to the compiler. The author had habits; the function above yours shows them. `python3 tools/residual_census.py 0xVA --cand <file>` finds matched functions with the same instructions as the ones you miss.
4. **Change one thing at a time**, and say what the change means in C++. A form that matches and that nobody would write is a [stopgap](matching-decomp.md) and needs a comment that says so.

**Look at the class first.** Most entries come down to three habits of the original: fields that refer to objects are smart pointers, values are read through small `const` getters, and lists are used through `getCount()`, `get(i)` and `append()`. The [kit's headers](classes.md) have these functions word for word. Code that reaches into the fields directly is the
usual reason for a difference.

## Causes found

Each entry has what one sees, why, the form of the source that gives it, and a function in the source that has it. The headings and the bold sentences are read by `tools/levers.py`; after an edit run `python3 tools/levers.py --write`.

### The same instructions in other registers (b52)

The compiler gives every value a number when it comes into existence. It then hands out registers beginning with the **highest** number, and each value takes the lowest register that is free. So a value with a late number gets `v0`, `a0`, `s0`; one with an early number gets what is left. The numbers go in this order:

1. the parameters;
2. the function's local variables, in the order they are *declared*, inner blocks included;
3. the parameters, locals and results of inlined functions, in the order they are expanded;
4. values the optimiser makes: a read that occurs twice, something moved out of a loop, the second life of a variable that is used for two things;
5. everything else, while the code is written out.

A local that is set once and used once has no number: its expression is put in its place. So what counts is not only the order of declarations but *whether a value is a variable, a result of a getter, or a repeated read*. To move a value to a later number, take it out of its local and read it through the getter at each use. To move it to an earlier one, give it a
local. `python3 tools/dispatcher/regalloc.py 0xVA <file>` says which value should have which number ([how](register-allocation.md)).

- **Two locals are in each other's register.**
  - *Symptom:* two saved registers, or two of `v0`, `v1`, `a0`…, are exchanged through the whole function and nothing else differs.
  - *Cause:* the order of the declarations.
  - *Spelling:* declare each local where it is first set. That is the original's order in most functions. Where a function is in the older C manner, all locals stand at the top and that order counts.
  - *Unit:* `src/engine/core/igMemoryPoolContext.inc` (0x2f7cc0) (at the top), `src/engine/core/igEventTracker.inc` (0x2dd1c0) (in the block)
- **A value has too high a register: it was a repeated read, not a local.**
  - *Symptom:* a field, an element or a list's array sits one or more registers too high, and the values after it are shifted.
  - *Cause:* a local has an early number. The read written out at each use is shared by the optimiser and has a late one.
  - *Spelling:* no local; `track->_values->get(key)` or `object->_length` at each use.
  - *Unit:* `src/engine/scenegraph/igMorphSequence.inc` (0x1d1a90), `src/engine/core/igMediaFile.inc` (0x2ec980)
- **A value has too high a register: it came from a getter.**
  - *Symptom:* as above, and the value is loaded only once.
  - *Cause:* the result of an inlined function is numbered after every local of the caller. A local that is set from it takes that number instead of its own.
  - *Spelling:* read the member through the class's getter, `node->getPlaySpeed()` instead of `node->_timeScale`. In a longer expression the local keeps its own number.
  - *Unit:* `src/game/beAction2.cpp` (0x377090), `src/engine/core/igObject.inc` (0x2ffe10)
- **An object used as a result is numbered after all plain locals.**
  - *Symptom:* a result (`igResult`) or another small class and a pointer are in each other's register, and no order of declaration helps.
  - *Cause:* a local of a class is taken apart, and its member gets a number after all the function's locals, wherever it was declared.
  - *Spelling:* declare it as its class. If a declaration as `int` matches, something else is wrong.
  - *Unit:* `src/engine/core/igMemoryPool.inc` (0x2f0880)
- **One variable used for two things, or two variables for one.**
  - *Symptom:* the registers fit up to some point in the function and are exchanged from there on; or two loops use different registers for the same index.
  - *Cause:* each later life of a variable gets a new, late number.
  - *Spelling:* try `int i;` once for all loops against `for (int i…)` in each, and a value declared in the block that uses it against one declared at the top.
  - *Unit:* `src/engine/scenegraph/igAnimationCombiner.inc` (0x1acd20)
- **An index that starts at a named value.**
  - *Symptom:* index and end of a loop are in each other's register, and the start is loaded before the end.
  - *Cause:* the start's local disappears, and the index declared in the `for` comes after the end.
  - *Spelling:* `int first = base->_count; int count = fields->_count; for (int i = first; i < count; i++)`.
  - *Unit:* `src/engine/core/igObject.inc` (0x2ffa00)
- **Index and count declared in one `for`.**
  - *Symptom:* the count takes the index's register.
  - *Cause:* the count was declared in front of the loop, so it is numbered first.
  - *Spelling:* `for (int i = 0, count = list->_count; i < count; i++)`.
  - *Unit:* `src/engine/core/igIGBFile.inc` (0x2e8c40)
- **A parameter that is cast at its uses.**
  - *Symptom:* `this` or a parameter is exchanged with the next one, or a member is read through an address computed first (`lw a0,0(v1)`).
  - *Cause:* a local copy with a cast is a new value; a cast at each use makes the address one.
  - *Spelling:* give the parameter its real class. If it has to be a handle or `void *`, one typed local at the place where the original had it.
  - *Unit:* `src/engine/core/igObject.inc` (0x2ff820)
- **An enum that goes through a getter with an `int` parameter.**
  - *Symptom:* an index or a mode has a late register although it is a parameter.
  - *Cause:* the conversion from the enum is a value of its own, shared between the uses.
  - *Spelling:* keep the enum as the parameter's type, as the kit declares it.
  - *Unit:* `src/engine/gfx/igParticleArray.inc` (0x15b280), `src/game/ParticleArray.cpp` (0x3a3c10)
- **A checked cast.**
  - *Symptom:* a pointer that is tested with `isOfType` and used afterwards has the register of the next value, and the branch behind the test keeps a `nop`.
  - *Cause:* written out with `if` and `else` the pointer is a local; through the helper it is the helper's result.
  - *Spelling:* the helper `dw4_cast_or_null<T>(object)`.
  - *Unit:* `src/engine/scenegraph/igBoundingBoxesMaker.inc` (0x1b1fa0)
- **A smart pointer given on whole, or its contents.**
  - *Symptom:* a pointer that is copied from a smart pointer into a field and one that lives through the whole function are exchanged.
  - *Cause:* `field = holder` and `field = holder.p` run two different operators, whose values are numbered at different times.
  - *Spelling:* `field = holder;`, or the owner's `setX(holder)`.
  - *Unit:* `src/engine/gfx/psx2/texture.inc` (0x17be80)
- **`append` in a row.**
  - *Symptom:* in one or several appends, list, value and count rotate among the saved registers.
  - *Cause:* the append was written out, or the list was taken into a local.
  - *Spelling:* `list->append(item)` on the field itself. If the items come from one list read several times, that list is a `T *const` local.
  - *Unit:* `src/engine/scenegraph/igPlanarShadowShader.inc` (0x1d3c00), `src/engine/scenegraph/igSorter.inc` (0x1dc160)
- **The number of neighbours reaches the limit.**
  - *Symptom:* one value is in the lowest saved register instead of the highest, or the reverse, and no order of declaration moves it.
  - *Cause:* a value that lives beside 25 others (32 for floats) is put off and gets its register first of all. One value more or less beside it decides: a constant loaded through `gp` counts as one.
  - *Spelling:* look for a value that lives longer or shorter than in the original: a local declared too early, a read that should be repeated, the order of the statements around the constant. `regalloc.py` names the value.
  - *Unit:* `src/game/beWaterPlain.cpp` (0x3a1290)
- **Floats: x, y, z in another order.**
  - *Symptom:* the three differences of a distance, or a vector's components, take their registers in the order y, x, z or z, y, x.
  - *Cause:* the arguments of a constructor are worked out from the last to the first; a sum of products starts in the middle.
  - *Spelling:* the class's own function: `a.distance2(b)`, `diff = a; diff.subtract(b);`, `v.scale(f)`.
  - *Unit:* `src/engine/maths/igSphere.inc` (0x18d820), `src/engine/viewer/igViewMode.cpp` (0x4658d0)
- **Two reads of an enum compared.**
  - *Symptom:* `lw v1,4(a0); lw a0,global; beq a0,v1`, and yours the other way round.
  - *Cause:* one of the two is declared `int`.
  - *Spelling:* both have the enum's type. In C an enum is an `int`; this works in C++ only.
  - *Unit:* `src/engine/p2core.cpp` (0x1ee750)
- **Two getters compared with `!=`.**
  - *Symptom:* the right one's temporaries come first.
  - *Spelling:* two `bool` locals, set in order: `bool now = …; bool was = …; if (now != was)`.
  - *Cause:* the right operand of `!=` is expanded first.
  - *Unit:* `src/game/beMatCtrl.cpp` (0x38b1f0)
- **A parameter that is changed keeps its register.**
  - *Symptom:* `addiu a2,a2,-4` at the start, where yours puts the result into `v0`.
  - *Cause:* `size -= 4` is joined with the next use. An unsigned constant leaves a conversion, and the statement stays.
  - *Spelling:* `size = size - sizeof(int);` with an `int` size.
  - *Unit:* `src/game/beSaveApi.cpp` (0x3a9a50)
- **`a0` stays free although nothing needs it.**
  - *Symptom:* in one stretch every temporary is one register higher than yours, and a conversion between `float` and `long long` stands near.
  - *Cause:* a fault of b52: after compiling a conversion that calls a helper with a whole number, it keeps the argument's register free in all later ones, in this file and even in the next.
  - *Spelling:* write such conversions as casts, not as calls of `__fixsfdi`. If a file still lacks a function, add it before looking further. In the last case the unit is compiled together with the one before it ([session preludes](../build-system.md#session-preludes)).
  - *Unit:* `src/engine/scenegraph/igAnimationCombiner.inc` (0x1ac140)
- **A text field is set, and two registers are exchanged or the object is loaded too early.**
  - *Symptom:* around the call that enters the text into the string pool, the object's pointer and the new text have each other's register, or the pointer is loaded in front of the call instead of behind it.
  - *Cause:* the assignment was written out. In the original the class has a setter, and the string class's assignment releases the old text through its own member, so the values are numbered in another order (presumably by these two levels of inlining).
  - *Spelling:* the class's setter, `pair->setCategory(category->getName())`. The plain `pair->_category = name` is not the same.
  - *Unit:* `src/game/beFont.cpp` (0x381d70), `src/game/beMessenger.cpp` (0x38d860)

### A load, store or address too many or too few (b52)

Two reads of the same field are joined into one when nothing between them can change it (a call, or a store through a pointer) **and both have the same type, `const` included**. A read through a `const` member function, a `const T &` or a pointer to `const` counts as `const`.

- **A field is loaded twice with nothing in between.**
  - *Symptom:* `lw s1,60(s2); jal f; lw a0,60(s2)`, where yours keeps the first value.
  - *Cause:* one read is plain, the other goes through a `const` getter.
  - *Spelling:* `int id = _threadID; f(getThreadID());`.
  - *Unit:* `src/engine/core/igPsx2Thread.inc` (0x32fd50), `src/engine/dmaChannel.cpp` (0x1f05a0)
- **A field is loaded once where the original loads it twice, inside a loop.**
  - *Symptom:* the body of a loop loads again what the condition has just loaded; or the reverse.
  - *Cause:* when a loop's condition is copied in front of it, a `const` read keeps its mark and a rebuilt address does not. So the two are no longer the same.
  - *Spelling:* the same `const` getter in the condition and in the body, which takes the owner by reference. A pointer to `const` is not the same: it makes an address of its own in front of the loop.
  - *Unit:* `src/game/beNDMWLoadCtrl2.cpp` (0x3f1a80)
- **A field is loaded again after a store to another one.**
  - *Symptom:* yours loads a field once before several stores, the original again after each; or the reverse.
  - *Cause:* a store through a pointer ends the sharing. Values that the original worked out first and stored later were in locals.
  - *Spelling:* one local for each result, then the stores.
  - *Unit:* `src/engine/scenegraph/igProjectiveShadowShader.inc` (0x1d4e60)
- **A scalar is loaded again for every use.**
  - *Symptom:* `lwc1` of the same value before each of three `mul.s`.
  - *Cause:* it was passed as `const float &`, which reads memory each time.
  - *Spelling:* `position.scale(distance)`, the vector's member with a `const float &`.
  - *Unit:* `src/engine/viewer/igViewManager.cpp` (0x464760)
- **An element of an array of pointers is loaded again.**
  - *Symptom:* `p->a = 0; p->b = 0;` loads `p` twice.
  - *Cause:* `p` is an element of an array. A single global would be loaded once.
  - *Spelling:* the array with its index, `p2DmaCurrentPacket[P2_DMA_GIF]->head = 0;`.
  - *Unit:* `src/engine/p2texture.cpp` (0x2097f0)
- **The address of a member is computed and used, instead of the offset.**
  - *Symptom:* `addiu v1,s2,36 … lw v1,0(v1)` for `lw v1,36(s2)`, or an address kept in a saved register.
  - *Cause:* the same address was used in two ways that agree. A read through a pointer to the owner, or `&member` in two places, is enough.
  - *Spelling:* a test or getter that takes the owner by reference or is a member function; read through the getter, store to the field.
  - *Unit:* `src/engine/core/igEventTracker.inc` (0x2e0200)
- **An address in a register across a `switch`, and the byte loaded again.**
  - *Symptom:* `addiu a1,a0,70` before the `switch`, then `lb a0,0(a1) … sb v0,0(a1)` in one case.
  - *Cause:* a pointer to a part of the object is taken before the `switch` and used in the case; the `switch` itself reads through a getter.
  - *Spelling:* `P2TextureFlags *flags = &textures[i]->flags;`.
  - *Unit:* `src/engine/p2texture.cpp` (0x20bb20)
- **A `g &= ~1` loads `g` again although it is in a register.**
  - *Symptom:* `lw v1,g; and v0,v1,v0`.
  - *Cause:* the earlier read was `const`; a plain one would be shared with the change.
  - *Spelling:* the getter that takes `const int *`, or a pointer to `const`, for the earlier read.
  - *Unit:* `src/engine/p2texture.cpp` (0x20bb20)
- **Zero is stored and not loaded again.**
  - *Symptom:* after `flat[1] = 0.0f` the original uses the stored register for `flat[1]`; yours loads it.
  - *Cause:* a load directly behind a store to the same place becomes a copy. Any other load between them prevents it.
  - *Spelling:* the distance as one expression, without locals for the differences.
  - *Unit:* `src/game/beChangePosTransform.cpp` (0x37aae0)
- **A smart pointer is loaded twice when it is released.**
  - *Symptom:* `lw v1,104(sp); beqz v1; … sw v0,4(v1); lw a0,104(sp)`, where yours reads it once.
  - *Cause:* the release reads the member at each use as long as nothing took the object's address. It is a temporary, or a local that only copies one: `Ref x = create();`. Calling a member of the local (`->`, a conversion) takes its address, and the release reads once.
  - *Spelling:* pass a new object on without a local, `field = X::_instantiateRefFromPool(pool);`, or declare the local with `=`.
  - *Unit:* `src/engine/scenegraph/igIniShaderFactory.inc` (0x1c7680)
- **A returned smart pointer: a copy, or a test that cannot fail.**
  - *Symptom:* `lw s0,140(sp); move a0,s0; beqz a0; move v0,s0`; or `sw zero,0(s1); lw a0,0(s1); beqz a0`.
  - *Cause:* the first is `return holder;` where the function returns a plain pointer. The second is `return 0;` in a function that returns a smart pointer.
  - *Spelling:* as said. `return holder.p;` and a default-constructed result give other code.
  - *Unit:* `src/engine/core/igRegistry.inc` (0x307c10)
- **An error code is loaded twice around a comparison.**
  - *Symptom:* `lw a1,g; lw a0,0(v1); lw v1,g; bne a0,v1`, and `a1` is what is returned.
  - *Cause:* comparison and copy both read the constant by reference.
  - *Spelling:* `if (call() == g_resultFailure) return g_resultFailure;`.
  - *Unit:* `src/engine/core/igMemoryPoolContextInfo.inc` (0x2f8ff0)
- **An index minus one is computed and not folded.**
  - *Symptom:* `addiu v1,v0,-1; sll; addu; lw 0(v0)` where yours has `lw -4(v0)`.
  - *Cause:* `_data[_count - 1]` folds. An argument does not.
  - *Spelling:* `stack->get(stack->getCount() - 1)`.
  - *Unit:* `src/engine/scenegraph/igCommonTraversal.inc` (0x1b7af0)
- **A constant stays apart: `1024 - a - 78`.**
  - *Symptom:* `li v1,1024; subu; addiu v1,v1,-78` where yours has one constant.
  - *Cause:* the steps were assignments to one variable, or one side is unsigned and the other signed.
  - *Spelling:* `batch = 1024 - address; batch -= 78;`.
  - *Unit:* `src/engine/renderState.cpp` (0x201a90)
- **A list's capacity is compared, then doubled.**
  - *Symptom:* the same instructions with `v0` and `v1` exchanged around `setCapacity`.
  - *Cause:* the test was written out.
  - *Spelling:* the list's own function, `append(n, …)` or `setCapacity(getCapacity() * 2)`.
  - *Unit:* `src/engine/core/igEventTracker.inc` (0x2dd1c0)
- **A pointer lies in memory and is loaded before each use.**
  - *Symptom:* `sw s1,172(sp); lw a1,172(sp)`, although the value is in a register.
  - *Cause:* its address was taken: it is passed by `T *const *` or `const T &`, or it is the member of a local object with a destructor.
  - *Spelling:* the list's `set`, `find`, `insert` or `sortedFind`, which take their argument so; a scoped object such as `igScopeLock guard(_lock);`.
  - *Unit:* `src/engine/core/igEventTracker.inc` (0x2dd1c0), `src/engine/gfx/psx2/vertex2.inc` (0x17f720)
- **An enum field is loaded through the saved copy of `this`.**
  - *Symptom:* `lw a1,12(s1)` for `lw a1,12(a0)` where a getter is expanded, since the field has its enum type. Or yours is one instruction shorter.
  - *Cause:* the kit's getter converts twice, and a converted value is ordered differently from the plain field.
  - *Spelling:* `return (IG_GFX_ALPHA_FUNCTION)(igEnum)_func;`. It looks redundant and has to stay; `igEnum` is `int`.
  - *Unit:* `src/engine/attrs/igAlphaFunctionAttr.inc` (0x13b6a0)

### Loops (b52)

Libraries are built for size (`-O4,s`): the loop is entered by a jump to its test at the bottom. The game is built for speed (`-O4,p`): the test is copied in front of the loop.

- **A list is walked with a byte offset beside the index.**
  - *Symptom:* the list is loaded once, the count on every pass, and `i * 4` is a register of its own; or, built for size, list and count once and `_data` on every pass. Yours has a pointer that walks, or the count once.
  - *Cause:* the list is reached through a smart pointer and read with `const` functions. Fields read directly are moved out of the loop.
  - *Spelling:* `for (int i = 0; i < _list->getCount(); i++) { Row *row = _list->get(i); … }`, with no local for the list or the count.
  - *Unit:* `src/engine/core/igRegistry.inc` (0x307c10)
- **An argument sits in a saved register before the loop.**
  - *Symptom:* `addiu s6,sp,N` or `lui` in front of the loop, one more register to save, and a frame 16 bytes larger.
  - *Cause:* the argument is converted: a cast, or a callee declared with `int` where it takes a pointer. Conversions are moved out, plain addresses are not.
  - *Spelling:* declare the callee with its real parameters.
  - *Unit:* `src/engine/core/igMediaFile.inc` (0x2ebde0)
- **A division stays in the loop.**
  - *Symptom:* the original divides once, in a block at the end of the function behind a test; yours on every pass.
  - *Cause:* only assignments are moved out this way, and a local that is used once is no assignment any more.
  - *Spelling:* a local with a name that is used in a later block or twice: `float invWidth = 1.0f / (float)width;`.
  - *Unit:* `src/engine/scenegraph/igProjectiveShadowShader.inc` (0x1d49b0)
- **A loop is entered through a small block at the end of the function.**
  - *Symptom:* a jump forward to a block that tests or loads something and jumps to the loop's test.
  - *Cause:* something was moved out of the loop into it. Often it is only the literal bound to a `const T &` parameter, or a `const float` handed on by reference, or an `int` converted to the `size_t` of a callee.
  - *Spelling:* a setter that takes `const T &` called with `0`; the callee's real declaration.
  - *Unit:* `src/game/beNDMWListCtrl.cpp` (0x412600)
- **A constant is loaded on every pass.**
  - *Symptom:* `li v1,1` inside the loop, which yours puts in front of it.
  - *Cause:* there is no place in front of the loop, because it is entered by a `goto` or its test stands in the middle.
  - *Spelling:* the loop as the original had it, usually a search with `break` or a jump to a common end.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x314b50)
- **`i * stride` is multiplied on every pass.**
  - *Symptom:* `mult` in the loop, where yours adds the stride.
  - *Cause:* the stride is `unsigned` and the index `int`; the conversion prevents the change.
  - *Spelling:* the stride in its field's type, `unsigned int`.
  - *Unit:* `src/game/beWaterPlain.cpp` (0x3a1290)
- **A local is read in the loop, half by half.**
  - *Symptom:* one half of a 16-byte key is loaded in front of the loop, the other inside.
  - *Cause:* a local read as another type is not moved.
  - *Spelling:* `__int128 key;`, read as `((long long *)&key)[n]`.
  - *Unit:* `src/engine/p2stateCache.cpp` (0x204ea0)
- **A test of a flag stays at the top of the loop.**
  - *Symptom:* yours loses the test of `result` in the first pass and copies the loop's test behind the body.
  - *Cause:* an `int` that is 0 on every way into the loop is replaced by 0. A variable of an enum type is not.
  - *Spelling:* the value's own type: `IG_TRAVERSAL_RETURN result`, not `int result`.
  - *Unit:* `src/game/beModelCtrl.cpp` (0x390320)
- **A loop's body stands behind the last statement of the function.**
  - *Symptom:* the code jumps to a loop over the three axes of a vector at the function's end, and back. If the loop is kept, only its set-up stands there. With the plain field yours stays in line and is shorter.
  - *Cause:* the body reads a member through an inlined getter that returns a reference. The getter's result is the same in every pass, so it is moved out into a new block, which goes to the end. The address is folded away later and the block stays. Anything else assigned anew in every pass with the same value does this too, such as a constant passed as `const T &`.
  - *Spelling:* the getter, called in the loop: `position[axis] = relative[axis] + data->getPos()[axis]`. Return `const igVec3f &` to read the component by value, `igVec3f &` if a `const float &` is to refer to it.
  - *Unit:* `src/game/beGenerater.cpp` (0x384540), `src/game/beModelCtrl.cpp` (0x3956e0), `src/game/beModelCtrlSC.cpp` (0x3993e0)
- **Two copies of a release at the end of a loop's body.**
  - *Symptom:* a string is released in both arms, and both meet where the cursor advances.
  - *Cause:* one arm is a `continue`, and the cursor advances in the `for`.
  - *Spelling:* `for (…; j++, member = next) { … if (!read) continue; … }`.
  - *Unit:* `src/engine/scenegraph/igIniShaderFactory.inc` (0x1c7680)
- **A pointer that advances by hand.**
  - *Symptom:* the pointer has a register too low, or steps twice.
  - *Cause:* an `offset += 4` of your own is a variable; the compiler makes its own from `&data[i]`. Several `cursor++` in a row are joined two by two, `cursor += n` all of them.
  - *Spelling:* index the array. For a packet, one step for each entry, or a structure for the entry: `cursor.batchEnd++->programCall = …`.
  - *Unit:* `src/engine/p2draw.cpp` (0x1f64a0)

### Operands the other way round (b52)

For `+`, `*`, `&` and `|` the compiler decides itself which side goes first: a plain variable before an expression, a short expression before a long one. A call of an inline function counts as an expression, even when nothing is left of it. Exchanging the two sides in the source therefore often changes nothing.

- **`addu v0,s1,v0` for `addu v0,v0,s1`, and exchanging them in the source does not help.**
  - *Symptom:* one instruction with its two operands exchanged; also `daddu`, `add.s`.
  - *Cause:* one side is a local where the original had a getter, or the reverse.
  - *Spelling:* what the original adds first is a local; what it adds second is a getter's result, a cast or a longer expression. `field = value + getField();` keeps the order as written.
  - *Unit:* `src/game/beCameraMode.cpp` (0x37a900)
- **A sum of two loads.**
  - *Symptom:* `daddu v0,v0,v1` for `daddu v0,v1,v0` in `offset + (time + elapsed)`.
  - *Cause:* one of them goes through a smart pointer's `->`, which is an inline call.
  - *Spelling:* both through the smart pointer, or both read directly.
  - *Unit:* `src/engine/scenegraph/igAnimationCombiner.inc` (0x1ac140)
- **An element of a list plus an index.**
  - *Symptom:* list data and offset added in the other order.
  - *Cause:* `get(i)` returns a value, `operator[]` and `at(i)` a reference. With a reference the order stays as written when the index is moved out of the loop.
  - *Spelling:* try the other of the two.
  - *Unit:* `src/engine/collision/igCollisionGrid.inc` (0x23b820)
- **`x << 4` or `x * 16`.**
  - *Symptom:* the shifted value is added first, and yours second.
  - *Cause:* the two are ordered differently.
  - *Spelling:* a shift, as fixed-point coordinates usually are written.
  - *Unit:* `src/engine/p2core.cpp` (0x1e90c0)
- **A comparison with its sides exchanged.**
  - *Symptom:* `slt zero,count; bnez` for `blez`; `sltu at,max,sum; bnez at` for a result in `v0`.
  - *Cause:* the constant stands on the left, or the sum does. `a <= b` and `b >= a` are different.
  - *Spelling:* `if (capacity >= _count)` with a `capacity` of 0; `if (total + used <= max)`.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x31d640)
- **Two floats loaded in the other order.**
  - *Symptom:* one pair of float registers exchanged in `a + b`.
  - *Cause:* the longer expression is loaded first. A value converted, or read by a getter that returns a copy, counts as longer.
  - *Spelling:* the order of the `add.s` follows the source, the order of the loads does not: in `relative[axis] + data->getPos()[axis]` the second is loaded first. Try the getter before a local.
  - *Unit:* `src/game/beGenerater.cpp` (0x384540)

### Another order (b52)

The scheduler issues two instructions a cycle and lets a load's user wait six. So constants and loads come early and stores late, whatever the source says. The order of the *statements* shows in the registers and in what stands next to a branch. `#pragma schedule off` at the top of a copy of the file shows the code before this step.

- **Two updates of globals have the other registers.**
  - *Symptom:* the same loads, `or` and stores, and the temporaries exchanged.
  - *Cause:* the order of the statements: temporaries are numbered as they are written.
  - *Spelling:* exchange the statements.
  - *Unit:* `src/engine/psx2Lighting.cpp` (0x1f8b50)
- **An instruction at the head of a block that belongs further down.**
  - *Symptom:* a block begins with an `addu` where the original begins with a load, and the branches to it have the `addu` in their slot.
  - *Cause:* a value was put into a local before the expression that uses it. The original had it inside the expression and a second time afterwards.
  - *Spelling:* `newEnd = (oldTop + nb + …) & ~mask; newTop = oldTop + nb;`.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x312ba0)
- **An argument is loaded before the others.**
  - *Symptom:* the fourth argument is loaded before the third, or an address before the text of a message.
  - *Cause:* an argument that is converted is worked out first: `int` to `unsigned`, a byte to an `int`, a pointer to a number. An argument with a call in it comes even earlier.
  - *Spelling:* `(unsigned)block + 8` for a number printed with `%x`; the field and the parameter in their real types.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x31f480)
- **An argument is loaded before a branch that picks another argument.**
  - *Symptom:* `lw a2,…` ahead of the branch of `text != 0 ? text : "…"`.
  - *Cause:* a getter's result is worked out where the call stands, a field when its register is filled. The object of a virtual call is loaded early if it is in a local.
  - *Spelling:* the getter for that argument.
  - *Unit:* `src/engine/core/igEventTracker.inc` (0x2e0200)
- **A 64-bit counter is loaded with `ld` and cut down, or with `lw`.**
  - *Symptom:* `ld; dsll32; dsra32` for some values of a long message and `lw` for others.
  - *Cause:* a cast of the field loads 32 bits; a getter that returns `long long` loads 64.
  - *Spelling:* `(unsigned int)getLocalAllocated()`.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x312ba0)
- **A block begins with an integer load and not with `lwc1`.**
  - *Symptom:* the first two instructions behind a branch are exchanged, in the game's files.
  - *Cause:* a block with a label cannot begin with a float load when it is built for speed. `c ? a : b` has no label behind it, `if`/`else` has.
  - *Spelling:* a conditional expression. If one side is a call with an out-parameter, a function that returns the value.
  - *Unit:* `src/game/beModelCtrl.cpp` (0x396340)
- **A member function's argument is loaded before its object.**
  - *Symptom:* `lw a1,…; jal; lw a0,…` where yours loads `a0` first.
  - *Cause:* a member's arguments come before `this`; those of a plain function are in order.
  - *Spelling:* call the member.
  - *Unit:* `src/engine/core/igArkCore.inc` (0x2d1e40)

### Delay slots (b52)

The slot behind a branch is filled from above if possible, else with the first instruction of the target, else with the first one of the code that follows. The last needs that nothing else jumps there.

- **Every slot in one part of the function is empty.**
  - *Symptom:* three or more `nop`s where yours has the first instruction of the `if`'s body; instructions and registers agree.
  - *Cause:* once the compiler has removed a jump late, it no longer fills slots from the following code, in the whole function. Such a jump comes from a `return;` at the end of the last `if` of a `void` function; from an `else` or `if` body that only copies one variable into another that ends in the same register; from a condition that
    ends in `!x` inside a `?:`; from a `for` with a first clause.
  - *Spelling:* look for the one place that makes the jump, anywhere in the function. If yours is the one with the empty slots, you have introduced one.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x31f480), `src/engine/core/igMediaFile.inc` (0x2ec980)
- **One slot is empty where yours has the next instruction.**
  - *Symptom:* `beqz a2,L; nop; ori a3,a3,0x10; L: li v1,1`.
  - *Cause:* both arms assign: `if (c) v = m | 0x10; else v = m;`. The second is only a copy and leaves an empty block.
  - *Spelling:* a local of its own that both arms set.
  - *Unit:* `src/engine/psx2Lighting.cpp` (0x1f8b50)
- **A constant from behind the `if` is in the slot.**
  - *Symptom:* `bnez t7,L; li s0,2`.
  - *Cause:* the assignment stands after the `if`, and both ways reach it. Written before it, it stays before the branch.
  - *Spelling:* `if (!space) { … } state = 2;`.
  - *Unit:* `src/engine/core/igMediaFile.inc` (0x2ec980)
- **The copy of a parameter is in the slot of the second branch.**
  - *Symptom:* `beqz a0,end; nop; lbu; bnez; move s1,a0`.
  - *Cause:* the typed local is declared inside the first `if`.
  - *Spelling:* declare it there.
  - *Unit:* `src/engine/core/igObject.inc` (0x2ff820)

### Tests, branches and switches (b52)

- **`andi 0xff` before a branch.**
  - *Symptom:* the flag is masked and then tested; or the reverse, yours has the `andi`.
  - *Cause:* a `bool` or `unsigned char` is masked when it is *compared*, not when it is *tested*.
  - *Spelling:* masked: `if (flag == false)`, `if (flag != false)`, `if (f() == 0)`, or `int x = f();`. Not masked: `if (flag)`, `if (!f())`, `f() && g()`. The callee returns `bool` or `unsigned char`; `& 0xFF` is never the source.
  - *Unit:* `src/game/beAction2.cpp` (0x377700), `src/game/beChangePosTransform.cpp` (0x37aae0)
- **`andi 0xffff` or a second `andi 0xff` where the value is used.**
  - *Symptom:* `lhu v0; beqz v0; andi v0,v0,0xffff; subu`.
  - *Cause:* a short type is held in a local, tested as it is and widened later.
  - *Spelling:* `unsigned short offset = record->offset; if (offset) …`. Compared with `!= 0`, or read from the field twice, the mask is gone.
  - *Unit:* `src/engine/core/igMallocMemoryPool.inc` (0x3236a0), `src/engine/gfx/igVertexArray1_1.inc` (0x15f200)
- **`dsll32; dsra32` of a flag before its test.**
  - *Symptom:* a `char` that was just set is extended once more.
  - *Cause:* it is compared with `!= 0`.
  - *Spelling:* `if (fastSpotLight && …)`.
  - *Unit:* `src/engine/psx2Lighting.cpp` (0x1f8b50)
- **`sltu v0,zero,v0; beqz v0` for a flag.**
  - *Symptom:* a test of a bit is turned into 0 or 1 first.
  - *Cause:* it is the result of an inline function that returns `int` or `unsigned char` with `!= 0`. One that returns `bool` is folded into the branch.
  - *Spelling:* the class's own test, as the kit declares it.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x312ba0), `src/engine/core/igEventTracker.inc` (0x2dd1c0)
- **`sltu; xori; bnez` for the first operand of a loop's condition.**
  - *Symptom:* only the first of `*a && *b && …` is turned into 0 or 1.
  - *Cause:* a plain value opens the condition of a `while`. `*a != 0` would be a branch.
  - *Spelling:* `while (*s && *format && *s == *format)`.
  - *Unit:* `src/engine/core/igRegistry.inc` (0x306f10)
- **`sltu v0,zero,v0; xori a1,v0,1` before a call or a branch.**
  - *Symptom:* a flag is turned round and kept in a register.
  - *Cause:* `!x` for a parameter of type `bool`. Before a branch, `!x` is folded into it and only `x ^ true` stays.
  - *Spelling:* `undo->setState(!ls->_enabled)`; `if (compatible ^ true)`.
  - *Unit:* `src/engine/scenegraph/igAttrStackManager.inc` (0x1b0aa0)
- **A chain of `beq`.**
  - *Symptom:* `li v0,K; beq a0,v0,L` for each value, in an odd order.
  - *Cause:* a `switch` with few cases tests them from the last to the first and leaves the bodies in the order of the source. A `case` that does nothing is tested too.
  - *Spelling:* the cases in the reverse of the tests. `case 0: break;` for a value that is tested and goes to the end.
  - *Unit:* `src/engine/gfx/igImage.inc` (0x1586d0)
- **`beq v1,v0,body; nop; b past`.**
  - *Symptom:* two branches for one condition.
  - *Cause:* a `switch` with one case, or an `if` with an empty first arm.
  - *Spelling:* `switch (*data->_fillModeStr) { case 't': …; break; }`.
  - *Unit:* `src/game/beGenerater.cpp` (0x384c40)
- **`addiu t4,c,-99; sltiu at,t4,5`.**
  - *Symptom:* a range is tested with one unsigned comparison.
  - *Cause:* two equalities with neighbouring numbers, or a difference compared as unsigned. `c >= 'c' && c <= 'g'` gives two tests.
  - *Spelling:* `x == A || x == A + 1`, or `(unsigned)(c - 'c') > 4`.
  - *Unit:* `src/engine/core/igMediaFile.inc` (0x2ec980)
- **`addu v1,v1,zero` before a range test or a sum.**
  - *Symptom:* objdump shows it as `move v1,v1`. The compiler's own copies are `daddu`.
  - *Cause:* zero is added late. In a range test it is an enum read through a getter; in a sum, a local that is always 0.
  - *Spelling:* `getAccessMode() == READ_WRITE || getAccessMode() == READ`, the getter returning the enum; `int padding = 0;` for the sum.
  - *Unit:* `src/engine/gfx/psx2/va2support.inc` (0x17f080)
- **`move a3,zero; li a2,8; movn a3,a2,t0`.**
  - *Symptom:* a conditional move begins with the other value.
  - *Cause:* it begins with the arm that is written first.
  - *Spelling:* `p2SpriteRotations == 0 ? 0 : 8`. `!p ? 0 : 8` is turned round.
  - *Unit:* `src/engine/p2stateCache.cpp`
- **Each arm copies its result to the register.**
  - *Symptom:* `b; move s0,v0` and again `move s0,v0`, where yours has one copy behind the join.
  - *Cause:* `if (c) v = f(a); else v = f(b);` is made into one expression.
  - *Spelling:* the arm names the result first: `int r = f(a); v = r;`, or both go through a helper.
  - *Unit:* `src/engine/gfx/igVertexArray2Helper.inc` (0x163810)
- **An early `return` in the middle of the code.**
  - *Symptom:* `b; move v0,zero` inside the function, where the original jumps to its end.
  - *Cause:* `if (bad) return x;` has a return of its own. The original encloses the body in the opposite test.
  - *Spelling:* `if (!bad) { … } return x;`. The reverse is true as well.
  - *Unit:* `src/engine/core/igMemoryPool.inc` (0x2f0880)
- **An arm that assigns a variable to itself.**
  - *Symptom:* `beqz flag; b; move a0,v0` around a call.
  - *Cause:* `pool = flag ? pool : other();` keeps both arms; an `if` loses the empty one.
  - *Spelling:* the conditional expression.
  - *Unit:* `src/engine/core/igFile.inc` (0x2e2fb0)
- **A `nop` before a label or before `jr ra`.**
  - *Symptom:* a load whose value is not used, and a `nop` behind it.
  - *Cause:* a branch to the next instruction was removed late and its slot stayed: `if (p->f) return;` at the end of a function.
  - *Spelling:* look for a test that decides nothing any more.
  - *Unit:* `src/game/GameMain.cpp` (0x259f80)
- **`a || b` as a value: `sltu`, or 1 and then 0.**
  - *Symptom:* one side computes `sltu x,zero,x`, the other loads 1, tests, and overwrites it with 0.
  - *Cause:* not known. Both occur for the same expression. A `bool` declared with it and read more than once gave 1 and 0; an assignment to a variable declared earlier gave `sltu`.
  - *Spelling:* for 1 and 0: `up = true; if (!(stick & STICK_UP) && !(dpad & PAD_UP)) up = false;`
  - *Unit:* `src/game/beSelectCtrl.cpp` (0x39cbf0)

### Masks, extensions and constants (b52)

- **`daddiu v0,zero,1` instead of `li`.**
  - *Symptom:* objdump shows `daddiu`; `li` is `addiu`.
  - *Cause:* the constant has the type `bool`, `unsigned char` or `unsigned short`, or goes into a bit field.
  - *Spelling:* the variable's real type; for a comparison's value `bool flag = a == 4 || a == 5;` in C++.
  - *Unit:* `src/engine/renderState.cpp` (0x1fffb0)
- **`dsll32; dsra32` around a call.**
  - *Symptom:* a value is extended from 32 to 64 bits, or from 16 or 8 bits with shifts of 16 and 24.
  - *Cause:* the declared type differs from the one that is used: a `long long` result kept in an `int`, a `short` parameter.
  - *Spelling:* one declaration with the real types. Two wrong ones can hide each other.
  - *Unit:* `src/engine/core/igIGBFile.inc` (0x2e63e0)
- **A `short` is extended where it is computed, not where it is stored.**
  - *Symptom:* `addu; dsll32 s6,v0,16; dsra32 s6,s6,16`.
  - *Cause:* it is a `short` local that is changed in place.
  - *Spelling:* `slot += slotShifts->get(owner);`.
  - *Unit:* `src/engine/core/igIGBFile.inc` (0x2e63e0)
- **`li s0,-4` is kept for a second use.**
  - *Symptom:* a mask and a subtraction share one register.
  - *Cause:* both constants are unsigned: `p - sizeof(int)` and `& ~3` of an unsigned size.
  - *Spelling:* `sizeof` in the subtraction, sizes unsigned. With one of them signed they stay apart.
  - *Unit:* `src/engine/core/igArenaMemoryPool.inc` (0x315170)
- **`mul.s, mul.s, add.s` instead of `madd.s`.**
  - *Symptom:* a sum of products without the accumulator.
  - *Cause:* it was switched off for the file.
  - *Spelling:* `#pragma usefloatacc off` in that file, and the plain expression.
  - *Unit:* `src/engine/attrs/AttrsLibrary.cpp`
- **Calls of `litodp`, `dpmul`, `dpadd`, `__divdi3`.**
  - *Symptom:* a run of helpers with the same constant.
  - *Cause:* arithmetic on `double` and `long long`. The processor has neither, so the compiler calls functions.
  - *Spelling:* write the arithmetic: `(double)(time / 1000000000) + (double)(time % 1000000000) / 1000000000`.
  - *Unit:* `src/engine/scenegraph/igCommonTraversal.inc` (0x1bb090)
- **A structure is copied piece by piece.**
  - *Symptom:* `ld; sd` pairs, then `lw; sw`, partly through a second address.
  - *Cause:* C++ copies a structure member by member, each in its type; C copies it as a block. A run of fields copied like that is one assignment.
  - *Spelling:* `*p->tag++ = tag;` with the structure's real members. The widths tell the types.
  - *Unit:* `src/engine/p2draw.cpp` (0x1f47c0)
- **A structure is copied with `lq` and `sq`, or by a loop of bytes.**
  - *Symptom:* a local is filled from the data.
  - *Cause:* it has an initialiser. Constant values are copied as a whole, and the size is the structure's real one; values worked out at run time are cleared first and then stored.
  - *Spelling:* `const int origin[2] = { left, top };`.
  - *Unit:* `src/engine/gfx/igVertexArray2Helper.inc` (0x163810)
- **A constant is loaded from memory instead of being built.**
  - *Symptom:* `lwc1` from a word of its own for `0.5f`, or `lb` for a `true`.
  - *Cause:* the literal was passed as `const float &`, `const int &` or `const bool &`. Each call makes an unnamed constant.
  - *Spelling:* the callee's parameter by reference. The constant needs no name.
  - *Unit:* `src/game/beNDMWListCtrl.cpp` (0x412600)
- **A text of one letter is read through `gp`.**
  - *Symptom:* `lh 0(gp)` for `"\n"`, or `strcpy` stays a call where the original copies.
  - *Cause:* the library was built with read-only texts (`-str readonly`).
  - *Spelling:* nothing in the source: the unit's row in `units.tsv`. With it, `strcpy` of a literal into a buffer is a copy of its size.
  - *Unit:* `src/engine/core/igEventTracker.inc` (0x2e0200)
- **`mult; mfhi; sra`, and the sign added.**
  - *Symptom:* a multiplication by a large odd constant.
  - *Cause:* a division by a constant.
  - *Spelling:* `x / N`. The number is found by trying: `2^32 / constant`, shifted.
  - *Unit:* `src/engine/gfx/igParticleArray.inc` (0x15c530)
- **`sltiu` for `slti` after a value got its enum type.**
  - *Symptom:* a range test of an enum is signed in yours and unsigned in the original.
  - *Cause:* the compiler compares an enum of small values as a signed `int`. One with a value above `0x7fffffff` was not tried.
  - *Spelling:* `(unsigned int)method <= LAST`. For two neighbouring values, `method == A || method == B` gives one `sltiu` as well; for three it does not.
  - *Unit:* `src/engine/scenegraph/igTransformSequence1_5.inc` (0x1de040)

### The stack frame (b52)

From the top downwards: locals whose address is taken, in the order of their declaration; then unnamed results of calls, in the order they are made, those of inlined functions behind the caller's; then values that did not fit into registers, 16 bytes each, the *last* declared highest up. Parameters that do not fit have 4 bytes.
`python3 tools/frameslots.py 0xVA --cand <file>` lists both frames side by side with the names of the variables.

- **Two locals have each other's place.**
  - *Symptom:* `136(sp)` and `140(sp)` exchanged.
  - *Cause:* the order of the declarations, or one of them belongs to an inlined function.
  - *Spelling:* declare them in the order of the offsets, from the highest. If one is lower than the caller's own, the code that uses it was a function.
  - *Unit:* `src/engine/core/igMemoryPoolContext.inc` (0x2f69b0)
- **The frame is 16 bytes larger or smaller.**
  - *Symptom:* only the offsets differ.
  - *Cause:* one value more or less has a place: a parameter that was copied into a local or converted (16 instead of 4 bytes); an address that was moved out of a loop.
  - *Spelling:* the parameter in the type the callers have, converted at the call.
  - *Unit:* `src/engine/psx2ParticleFormat.cpp` (0x1fe390), `src/engine/scenegraph/igIntersectTraversal.inc` (0x1cef70)
- **Results of calls that nobody reads have places too.**
  - *Symptom:* `addiu a0,sp,60; lw a0,0(a0)` behind a call, and 4 bytes for each call.
  - *Cause:* the function returns `igResult`, an object.
  - *Spelling:* declare it so. `result = f();` leaves the temporary and copies it; `igResult result = f();` builds it in its place.
  - *Unit:* `src/engine/core/igMemoryPool.inc` (0x2f0880)
- **An object is cleared late and released in another order.**
  - *Symptom:* the zero of a smart pointer or string is stored in the middle of the function.
  - *Cause:* it is built where it is declared, and destroyed in the reverse order.
  - *Spelling:* declare it there.
  - *Unit:* `src/engine/core/igMemoryPoolContext.inc` (0x2f69b0)
- **A parameter that every caller copies first.**
  - *Symptom:* each caller copies a vector to its stack and passes the address.
  - *Cause:* it is passed by value.
  - *Spelling:* `igVec3f position` in the callee, and the field itself as the argument. A small class needs a copy constructor for that; without one it travels in a register.
  - *Unit:* `src/game/beNDMWLoadIntf2.cpp` (0x3e3e00)
- **A float is rebuilt from its bits in several loops.**
  - *Symptom:* `sw v0,N(sp); lwc1 f1,N(sp)`, each loop with its own `N`.
  - *Cause:* one union for all; each later use is a new object.
  - *Spelling:* one `union { int i; float f; } bits;` at the top.
  - *Unit:* `src/engine/gfx/igVertexArray2Helper.inc` (0x163810)
- **Slots of a function with many loops.**
  - *Symptom:* the instructions agree and the places of the values that did not fit do not.
  - *Cause:* the slots follow the numbers of the [registers](#the-same-instructions-in-other-registers-b52), and a variable used in several loops has a new number in each.
  - *Spelling:* read the slots from the highest: they are the declarations in order. The lowest belong to variables that are used again.
  - *Unit:* `src/engine/scenegraph/igAnimationCombiner.inc` (0x1acd20)

### Calls and inlining (b52)

The libraries inline from the innermost call outwards and stop when a function becomes too big: more than 256 steps for one inlined body, 10,000 for the function that receives it.

- **`jal` to a tiny function that is in place everywhere else.**
  - *Symptom:* inside an inlined constructor or helper, even empty functions are called.
  - *Cause:* with everything expanded the helper would be too big, so none of its calls is.
  - *Spelling:* do not take code out into a helper, or put it back: a helper adds a level. The cases of a window's `update()` were written out for this reason.
  - *Unit:* `src/game/beNDMWShopCtrl00.cpp` (0x43cc20)
- **Helpers are called in one very large function only.**
  - *Symptom:* copies of small functions behind it that nothing else uses.
  - *Cause:* the function has passed 10,000 steps. Getters count, although nothing is left of them.
  - *Spelling:* the class's own functions instead of fields: `ram->getRamNo()`.
  - *Unit:* `src/game/beNDMWLoadIntf2.cpp` (0x3e4750)
- **Part of a very large function cannot be taken out into an inline function.**
  - *Symptom:* thousands of words differ, or the getters inside the new function become calls. In the original `igTObjectList::get` is in place and the `igObjectList::get` in it is a `jal`.
  - *Cause:* past the limit only the calls that stand in the function itself are expanded, nothing inside an expanded body. A step that takes code out also makes the function smaller; below the limit everything is expanded.
  - *Spelling:* a body of real calls and plain fields only: no getter, no `setState`, no typed list's `get`; what those give is handed over. If the function falls below the limit, read through more of the getters its classes have.
  - *Unit:* `src/game/beNDMWSaveIntf.cpp` (0x408100)
- **A small function that copies one structure stands behind the function.**
  - *Symptom:* it is called from there and from nowhere else.
  - *Cause:* it is the structure's own `operator=`, which the compiler wrote, in a function past the limit.
  - *Spelling:* nothing: an assignment. The unit's row lists the copy.
  - *Unit:* `src/engine/p2draw.cpp` (0x1f47c0)
- **A virtual function in a class leaves its pointer functions as calls.**
  - *Symptom:* `userRelease` or `clean` calls the smart pointer's functions.
  - *Cause:* its body stands behind the class.
  - *Spelling:* the body in the class.
  - *Unit:* `src/engine/core/igObjectList.inc`
- **A text is tested, looked up in the pool and released later.**
  - *Symptom:* a null test, the pool made on first use, a call, a store.
  - *Cause:* `igStringRef name(chars);`. Without the null test and with a release it is `name = chars;`.
  - *Spelling:* as said.
  - *Unit:* `src/engine/core/igDriverDatabase.inc` (0x2da1c0)
- **A function without frame has an exception record.**
  - *Symptom:* `make check` says `exc=missing`; the instructions agree.
  - *Cause:* something was there that the optimiser removed ([the list](exception-unwind.md#functions-that-need-no-record-and-have-one)).
  - *Spelling:* mostly `*vertex += shift;` with the class's operator.
  - *Unit:* `src/game/beFont.cpp` (0x383ed0)
- **The order of a file's functions or data.**
  - *Symptom:* the functions agree and stand elsewhere.
  - *Cause:* the compiler writes inline virtual functions in the reverse of their declaration, templates behind everything else, and in C uninitialised data from the last definition to the first (in C++ from the first).
  - *Spelling:* the order of the declarations.
  - *Unit:* `src/engine/lua/odl/LuaLibrary.inc` (0x23c440)
- **All arguments of a call are one register further.**
  - *Symptom:* `move a0,a1; j f; move a1,a2`.
  - *Cause:* the function or the callee has a parameter in front that it does not use. The fifth to eighth argument are in `t0` to `t3`, floats in `f12` to `f19`.
  - *Spelling:* the real parameter list; the Xbox version's `ret N` counts it.
  - *Unit:* `src/engine/scenegraph/igCommonTraversal.inc` (0x1b7f50)
- **The address of a function is formed again for each store.**
  - *Symptom:* `lui; addiu` twice for one function.
  - *Cause:* the member it is stored in is a pointer to a function. As an `int` the address stays in a register.
  - *Spelling:* the member's real type.
  - *Unit:* `src/engine/core/igObject.inc` (0x2ff930)

### `asm` and `volatile` (b52)

Both need the owner's approval ([source approvals](source-approvals.md)); an `asm` for a calculation the compiler can write is not wanted.

- **A function with `asm volatile` is not optimised.**
  - *Symptom:* the same product computed twice, every field loaded again, constants loaded in the loop, `x == 4 || x == 5` as two tests.
  - *Cause:* one `asm volatile`, also from an inlined helper, switches the optimiser off for the whole function. A plain `asm { }` does not.
  - *Spelling:* where the original looks like that, `asm volatile { … }`. In such a function every read shows as it was written, so use the getters where it loads twice.
  - *Unit:* `src/engine/gfx/psx2/drawing.inc` (0x16de00)
- **`sltu; xori 1; xori 1; andi 0xff`.**
  - *Symptom:* a value becomes a `bool` with two steps too many.
  - *Cause:* it is the plain conversion. Normally a later step cleans it up, but not in the block behind an `asm volatile`.
  - *Spelling:* `bool interruptsEnabled = interruptEnableStatus() & 1;`.
  - *Unit:* `src/engine/core/igPsx2Semaphore.inc` (0x32ef20)
- **Values beside an `asm` block have other registers.**
  - *Symptom:* a register that no compiler would choose, `andi a2,a0,0xf` with `v1` free.
  - *Cause:* the block names it, and its tests and branches belong to the block.
  - *Spelling:* move the test into the block; or, where the original has a compiler's register, let the block use a C variable.
  - *Unit:* `src/engine/maths/igMatrix44f.inc` (0x192360)
- **Nothing is moved across an `asm` block, or everything is.**
  - *Symptom:* the instructions around the block are in the order of the source.
  - *Cause:* an instruction that names a machine register stops the scheduler. One that uses only C variables does not. `.set noreorder` stops it for all that follow.
  - *Spelling:* C variables as operands, declared in the order of their registers.
  - *Unit:* `src/engine/dmaChannel.cpp` (0x1f00e0)
- **A register is stored and loaded again, or a load is repeated.**
  - *Symptom:* two loads of a global with nothing in between.
  - *Cause:* `volatile`, or a `const` getter beside a plain read, which gives the same and says why.
  - *Spelling:* try the getter first.
  - *Unit:* `src/engine/dmaChannel.cpp` (0x1f05a0)

### Sony's GCC (EE GCC)

For the files of Sony, CRI and newlib. The compiler keeps two memory accesses in order only when their *types* could mean the same place. So types decide the order, not statements. `-da -fsched-verbose-5` writes what the scheduler did (`.sched`, `.sched2`).

- **A load or store stands before or after others.**
  - *Symptom:* a load above a store it stood behind; the registers around it are exchanged as a consequence. No order of statements changes it.
  - *Cause:* `int`, each enum, each pointer type and `float` are separate. Two of different kinds may pass each other. A member of a union may pass nothing.
  - *Spelling:* the field's real type: the enum, the pointer, `void *`, a union. One field declared too plainly (`int`) is enough.
  - *Unit:* `src/cri/sfmpv.c` (0x2a4468)
- **The same function matches or not, depending on the ones before it.**
  - *Symptom:* a slot behind a call has another instruction, or a local whose address is taken is loaded elsewhere.
  - *Cause:* a function that was compiled earlier in the file is known not to throw; and the kind of such a local is left over from what was compiled before.
  - *Spelling:* the files as they are: do not move a function within its file ([spellings that must stay](vendor-spellings.md)).
  - *Unit:* `src/cri/sndf.c` (0x281ac0), `src/cri/sfmpv.c` (0x2a5c28)
- **The last store of a row comes first.**
  - *Symptom:* `+28, +0, +4, …, +24`.
  - *Cause:* of several equal stores, the one that uses a register for the last time goes first.
  - *Spelling:* the fields in their order.
  - *Unit:* `src/cri/mps.c`
- **`bne; nop` where yours has `bnel`.**
  - *Symptom:* the load at the target is not taken into the slot. Also: a store and a load of the same address, one behind the other.
  - *Cause:* it is `volatile`. No plain form gives this.
  - *Spelling:* `volatile`, with an approval.
  - *Unit:* `src/cri/mwsfsvr.c` (0x29ad40)
- **A loop is entered by a jump over a block of loads, and keeps its `mult`.**
  - *Symptom:* `b` to the top of the loop, behind it loads of the row's pointer.
  - *Cause:* the row's pointer is computed before the loop and again at the start of each row.
  - *Spelling:* the same statement at both places.
  - *Unit:* `src/cri/cft.c` (0x284f30)
- **Two pointers step side by side in a search.**
  - *Symptom:* `move v1,s0; addiu v1,v1,size; move s0,v1`.
  - *Cause:* the compiler's own copy.
  - *Spelling:* `for (i = 0; i < n; i++) { p = &table[i]; if (p->field == 0) break; }`.
  - *Unit:* `src/cri/adxamp.c` (0x25b2e8)
- **Two branches share one store, or a result has a fresh register.**
  - *Symptom:* `b` to a common `sw`, where yours stores twice.
  - *Cause:* a local that is set in both arms is one value.
  - *Spelling:* set it in each arm and store it in each arm.
  - *Unit:* `src/cri/sfmpvps2.c` (0x2a97a0)
- **`j` instead of `jal` at the end.**
  - *Symptom:* yours jumps to the last function called and has no frame.
  - *Cause:* a loop statement around the call prevents it, as in a macro with `do { … } while (0)`.
  - *Spelling:* the macro.
  - *Unit:* `src/cri/lsc.c` (0x277798)
- **`jal` and a frame although nothing follows the call.**
  - *Symptom:* a function that only calls another keeps its frame.
  - *Cause:* its result is tested or named and the test has disappeared, or the type changes: `short g(); int f(void) { return g(); }`.
  - *Spelling:* `r = f(h); if (r != 0) return r; return 0;`. Under 2.9 `int r = g(); return r;` is enough.
  - *Unit:* `src/sony/libkernl/iopreset.c` (0x113398)
- **`lui; addiu; lw 0(reg)` for a variable used once.**
  - *Symptom:* the address is built completely first; yours has the low half in the `lw`.
  - *Cause:* it is `volatile`.
  - *Spelling:* `volatile`, with an approval.
  - *Unit:* `src/cri/adxtsvr.c` (0x26da28)
- **An empty loop with some `nop`s.**
  - *Symptom:* a short loop is filled up to five instructions.
  - *Cause:* the processor has a fault with short loops, and the compiler fills them. An `asm` counts as one, however long.
  - *Spelling:* `i = 10000; while (i--);`.
  - *Unit:* `src/sony/libkernl/diei.c` (0x113f20)
- **`ldl; ldr` and `sdl; sdr`.**
  - *Symptom:* 8 bytes are copied without regard to alignment.
  - *Cause:* a structure of `int`s is assigned as a whole.
  - *Spelling:* the assignment.
  - *Unit:* `src/cri/sfmpv.c` (0x2a5c28)

## Looking into the compiler

When the list does not help, these show what the compiler did. All of them work on a copy outside the repository.

| Question | Tool |
| --- | --- |
| Which value has which number, and which order would give the original's registers? | `python3 tools/dispatcher/regalloc.py 0xVA <file>` ([register allocation](register-allocation.md)) |
| Why are two reads joined or not? What was moved out of a loop, and in which step? | b52's own report of its optimiser, below |
| In what order were the instructions written before they were sorted? | `#pragma schedule off` at the top of the copy |
| Which instruction did the scheduler take, and why? | `tools/mwcc_irdump/gdb_schedtrace.py`; for GCC `-da -fsched-verbose-5` |
| Why is a delay slot empty? | `tools/mwcc_irdump/gdb_pcode.py`: the blocks before and after; a line for each jump that was removed |
| Which local has which place in the frame? | `python3 tools/frameslots.py 0xVA --cand <file> --registers` |
| Is a `volatile`, a cast or an `asm` needed? | take it out of a copy and compare. The same bytes: it does nothing. The same size in another order: it only orders. Fewer instructions: it keeps an access ([source approvals](source-approvals.md#testing-a-volatile)) |

### The optimiser's report

b52 can still write down its code after each step. The switch for it is off; `tools/mwcc_irdump/` makes a copy of the compiler with it on.

```sh
python3 tools/mwcc_irdump/make_dump_compiler.py local/mwcps2/3.0b52-030722/mwccps2.exe /tmp/irdump/mwdump.exe
python3 tools/mwcc_irdump/dump.py /tmp/irdump/mwdump.exe /tmp/irdump/t.cpp /tmp/irdump/out --function 0xVA
python3 tools/mwcc_irdump/ph.py /tmp/irdump/out/t.log --list
python3 tools/mwcc_irdump/ph.py /tmp/irdump/out/t.log "after IRO_CommonSubs"
python3 tools/mwcc_irdump/ph.py /tmp/irdump/out/t.log "" --fold --changes --all
```

`--fold` prints statements, `--changes` only the steps that changed something. The steps that matter, in this order:

| Step | Does |
| --- | --- |
| `IRO_CopyAndConstantPropagation`, `IRO_ExpressionPropagation` | put a local's value in its place. An expression only when it is used once and in the same block |
| `IRO_PullOutInvariantAssignments` | moves *assignments* out of loops |
| `IRO_RotateLoop` | copies the test in front of the loop (built for speed) |
| `IRO_DoStrengthReduction` | makes `i * 4` a value of its own that is stepped |
| `IRO_MoveInvariantExpressions` | moves expressions out of loops |
| `IRO_CommonSubs` | joins equal reads and expressions; the new value is made at the second one |
| `IRO_SplitLifetimes` | gives each later life of a variable a number of its own |

The report ends where the code is written out. What the code generator moves out of a loop afterwards has to be read from the instructions. If two equal reads are not joined and the report does not say why, `gdb_cse_compare.py` prints each comparison; `gdb_nodeflags.py` shows the `const` marks.

### The other versions of the game

The GameCube and Xbox games come from the same source, compiled by other compilers. What all three have in common is in the source; what only the PS2 has comes from its compiler. Read the function there (find it by a text or a number it uses), and compile your source with their compilers:

```sh
local/wibo local/mwcc-gc/extracted/GC/2.6/mwcceppc.exe -c -O4,p -proc gekko -Cpp_exceptions on -inline auto t.cpp -o t_gc.o
local/wibo local/xdk-5849/extracted/XDKSetup5849.17/XDK/xbox/bin/vc71/CL.Exe /nologo /c /O2 /EHa /FAs /Fat_xb.asm t.cpp
```

They also settle a function's parameters: the Xbox's `ret N` counts them. Vtables have the same order on the GameCube, so a place in one finds the function in the other. On the Xbox functions of the same name stand together, which shifts the places around them.

### Sony's and CRI's libraries

An SDK's library (`ar x LIB.a`) shows more than its code:

* **Was it C?** `python3 scripts/mdebug_procs.py MEMBER.o` prints two registers for each function. The compiler writes `$29` and `$31`; hand-written assembly has `$0`. An object aligned to 4 bytes, or a loop that does not begin at a multiple of 8, was not compiled by GCC 2.96 either.
* **The order of the statements** is in its line table: the labels `$LM<n>` give the source line of each instruction.
