# The guard family: the `sltu` in a flag test

About 1,057 small functions test a flag as `andi ; sltu v0,zero,v0 ; bnez`. The `sltu` is the conversion of the flag test to
a `bool` value, so it takes a source form that converts it. The motif also appears inside larger functions: 1,083 times in 1,071
functions of the image.

## 1. What the functions are

They are the metaobject accessors igen generates, with an "initialise if not ready" guard:

```
addiu sp,sp,-16          ; lui at,%hi(igVisualContextAttrDefaultManager::_Meta)
sd    ra,0(sp)           ; lw v0,%lo(igVisualContextAttrDefaultManager::_Meta)(at)
beqz  v0,.Lcall          ; nop
lw    v0,36(v0)          ; andi v0,v0,0x4
sltu  v0,zero,v0         ; bnez v0,.Lend
nop                      ; nop
.Lcall:  jal X ; nop
.Lend:   lui at,%hi(igVisualContextAttrDefaultManager::_Meta) ; ld ra,0(sp)
         lw v0,%lo(igVisualContextAttrDefaultManager::_Meta)(at) ; jr ra ; addiu sp,sp,16
```

`if (!g || !(g->_validity & 4)) X(); return g;`: the global is loaded exactly twice (null test, return), and the flag test is
materialised.

## 2. The source form

```cpp
if (!g || ((g->_validity & 4) != 0) == false) {
    X();
}
return g;
```

The comparison of a `bool` with `false` is the conversion. This form matches under every MWCC build measured (3.0, 3.0.3, 3.0b38, 3.0b50
and 3.0b52). What the other spellings give:

* a bare condition, `!(g->f & 4)`, compiles to `andi` and a branch, without the `sltu`;
* a `bool` *cast*, `(bool)(g->f & 4)`, is folded away;
* a `bool` initialised in its declaration loads the global before the null test;
* `bool t = g && (g->f & 4);` materialises both operands, with a second `sltu` on the pointer;
* an assignment to a named `bool` inside the condition, `!(t = g->f & 4)`, matches under 3.0 and 3.0.3 and differs under 3.0b52;
* under 3.0b38 and 3.0.3 an `unsigned char` flag compared with 0 keeps the `sltu` too.

It has to be C++: only C++ has `bool`, and MWCC takes the language from the file extension. The global must not be small data: retail
reaches it with `lui`/`lw`, and a plain pointer of four bytes goes through `gp` unless the unit's data threshold is below that.

## 3. The two variants

| Variant | Functions | Size | Where | The dead `nop` |
| --- | --- | --- | --- | --- |
| **A** | 550 | 72 bytes (18 instructions) | `0x130060` ×501, `0x44b8d0` ×49 | none |
| **B** | 507 | 76 bytes (19 instructions) | `0x334460` ×483, `0x4586f0` ×24 | one, just before the merged `jal` |

B is A with one `nop` more on the fall-through path. The two sit in separate stretches of the image because the difference is the
library's flags: `,s` for A and `,p` for B. Under `,p` the scheduler pads the branch target, so the same source gives both, and no `asm { nop }`
is needed. The callees differ in the same way: A's are three-instruction tail jumps, B's are 32-byte wrappers that keep their frame.

## 4. The one-call wrappers

> MWCC's **C** front end turns `void f(void) { X(); }` into a two-instruction `j`. Its **C++** front end keeps the frame.

Retail's wrappers of one call are C++, 1,085 functions of 28 or 32 bytes:

| Size | Shape | Source |
| --- | --- | --- |
| 28 | `addiu sp,-16 ; sd ra ; jal X ; nop ; ld ra ; jr ra ; addiu sp,sp,16` | `void f(void) { X(); }` |
| 32 | the same, with `lui aX` before and `addiu aX` in the `jal` delay slot | `void f(void) { X(DAT_arg); }` |

Others return a constant (`li` in the delay slot), hold a `sync` barrier or a `beq`, or set up more arguments: the EE convention passes
the first eight integer arguments in `a0`-`a3` and `t0`-`t3`, so a `t` register set before the call is an argument too.

## What didn't work

Under MWCC 3.0-011126, which does not pad the branch target, no source without `asm` gives variant B: about 500 hand-written forms and a
590-case grammar sweep, every `-O` level and `-opt` keyword, C mode, compiling the guard with its callee, and 1.65 million permuter iterations.
`-O1` and `-O2` give 19 instructions with the pad but an unscheduled prologue. A dead statement does produce a `nop`, at the place where it
stands, and at the one place that would match the optimiser folds it away. A family that resists every spelling under one compiler is a
sign that the compiler or its flags are wrong.
