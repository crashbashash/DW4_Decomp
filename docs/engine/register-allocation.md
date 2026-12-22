# How the compiler hands out registers

For the case that the instructions are right and only the registers differ. Which form of the source changes which register is in [the list](understanding-shapes.md#the-same-instructions-in-other-registers-b52); this page is the rule behind it and the tool that applies it. It holds for `b52` and `combat`, and was read from the
compiler and checked: replaying it gives the compiler's own result for all but 5 of 3,251 functions tried.

## The rule

Each value is a *node* with a number, given when the value comes into existence. Two values that live at the same time are *neighbours* and need different registers. There are 25 registers for whole numbers and 32 for floats.

1. **Joining.** A copy `b = a` whose two sides never live at the same time becomes one node, and the *lower* number stays. So a plain copy of a parameter changes nothing.
2. **Putting aside.** The compiler goes through the nodes from the lowest number up and puts each one aside that has fewer than 25 neighbours left; its neighbours then have one less. It repeats this until nothing moves.
3. **Being stuck.** If all that are left have 25 or more, it puts aside the one that is cheapest: uses (eight times as much for each loop around them) divided by neighbours. Then on with step 2.
4. **Handing out.** In the reverse order, each node gets the lowest register that no neighbour has: `v0`, `v1`, `a0`…, `t0`…, `s0` to `s7`, `t8`, `t9`, `s8`.

What follows from it:

* **What is put aside last chooses first.** Usually that is the highest number.
* **A value that lives across a call has 19 neighbours from the start**, the registers a call destroys. With six more it is stuck.
* **A value at the limit** changes its place when one other value more or less lives beside it. That is why a line that seems to have nothing to do with it moves a register.
* A function that runs out of registers is done twice, and only the second time counts.

## The tool

```sh
python3 tools/dispatcher/regalloc.py 0xVA src/<library>/<file>.cpp
```

It runs the real compiler, watches it do this (with `gdb`), compares with the original's registers and looks for the smallest change that would give them: other numbers, one value more or less alive beside another, two values that are one variable, a copy that stays. It prints the change with the names of the variables. A file of its own with the library's header
and the one function takes a second, a whole library a minute. [All options](../../tools/dispatcher/README.md).

Reading its answer:

| It says | Try |
| --- | --- |
| this one's number below that one's | give it a local, or declare it earlier |
| above | no local: read it again at each use, or through the getter |
| the first has to be between a class's member and an optimiser's value | it is a conversion: an enum passed as `int`, a `const` parameter |
| one more value alive beside it | something was read earlier or is used later in the original |
| merge the two | they are one variable |
| nothing found | the difference is in the instructions. Look there first |

`tools/dispatcher/regalloc_trace.py` shows the whole course for a large function, `regalloc_sim.py` replays it with changes. They were made for [the combat function](game-ram.md#if-you-change-onmessage) with its 41,864 bytes, where a value decided about in one `case` moved `this` in all others: it is in `s4` only if in none of 22 cases six values are stuck at the same time.
`--only-case N` empties all others and shows which one is to blame.

When reading instructions for what is alive: the one behind a branch, in its delay slot, is executed on both ways.
