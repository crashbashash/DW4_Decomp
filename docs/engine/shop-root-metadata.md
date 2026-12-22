# Generic shop-root factory and metadata

The shop root's class metadata: factory, accessors and registrar of `beNDMWShopCtrl00` (`3b8d90..3b8f4c`) in
[beNDMWShopCtrl00.inc](../../src/game/ndmw/beNDMWShopCtrl00.inc), and the accessor of its parent's metadata at `3b65b0`.

## Factory and published metadata

SUBWND's lifecycle calls factory3b8d90 at3d5ba0 for modes1,3–9. The factory first
calls EnsureRegistered3b8ea0, then reads the **current** published handle58ae30
and calls `igMetaObject_CreateInstance` with that metadata and the original
allocator. It does not directly call a C++ shop constructor or replace shared
allocation/metadata behavior. The returned instance address is forwarded.

ResolveMetaObject3b8dd0 reads the same handle. A null pointer, or a non-null
metadata `_validity` word36 without bit4, calls EnsureRegistered. It returns the
handle reloaded after that callback; the callback may publish a different object.
It does not assume registration succeeded or force another validity check.
GetMetaObject3b8f30 simply forwards that result. EnsureRegistered supplies the
original registrar callback to `igMetaObject_RunStaticInit`; the shared runner
and registrar own repetition/validity policy.

The published parent accessor3b65b0 returns the current word58b010 directly.
It does not register or resolve the parent. The registrar's literal argument3
points to this three-instruction body.

The descriptive Create/ResolveMetaObject/EnsureRegistered/GetPublishedMetaObject
names come from body and registrar evidence through the
[name generator](../../scripts/seed_names_shop_root_metadata.py). They do not claim
original C++ method spellings. Existing reflection-owned names are retained.

## Registrar contract and parent class

Register3b8ec0 first invokes the shared registration preamble3b0a10, then forwards
this full eleven-argument tuple to `igMetaObject_RegisterClass`:

| Argument | Value / meaning |
| --- | --- |
| 0 | 0, concrete metadata |
| 1 | 58ae30, published ShopCtrl00 handle |
| 2 | 3bb630, base `beNDMWWindowCtrl` registrar |
| 3 | 3b65b0, published WindowCtrl metadata accessor |
| 4 | 3b8f30, own metadata accessor |
| 5 | 5115a0, original class name `beNDMWShopCtrl00` |
| 6 | 84, declared instance size |
| 7 | 3b8e20, vtable getter |
| 8–10 | Zero: no own field-adder or extra callback vector |

The first eight arguments use EE registers; the remaining three are 64-bit stack
slots 0/8/16. The registrar returns the shared callback-state address.

The [shared registrar contract](reflection-registration.md) establishes that
arguments 2/3 are base registrar/accessor. In particular **3bb630 is not an instance
constructor**. Reflection
records no own ShopCtrl00 fields and identifies WindowCtrl as its parent. WindowCtrl
has inherited window fields plus `_nowProcKazu`80.

## Temporary vtable object

GetVTable3b8e20 uses a128-byte private frame with a temporary object at32. It calls
`igObject_InitHeader`, captures the object-system pointer at586dc8, clears the
seven inherited reference cells at object52..76, and publishes vtable53feb0.
The reference fields are `_subWindow`, `_mother`, `_textCloseTypeList`,
`_textCloseNameList`, `_modelCloseInfoNameList`, `_modelCloseRamNoList` and
`_modelCloseSeqNameList` from `beNDMWWindow` reflection.

It reads the result through the captured system's byte offset916 into the
temporary, republishes53feb0 and invokes [cleanup3b6430(temporary,0)](window-object-lifetime.md). The captured
result is returned even if cleanup changes the same temporary cell. Uninitialized
non-reference fields are not zeroed. Header construction and cleanup are separate
services.

The ordinary vtable at53feb0 has the two-word RTTI header. Its raw byte92
contains update4267b0 (RTTI-array vfunc index21); tree update3f6490 loads byte92
at3f64bc and calls it at3f64c0. This gives a concrete next runtime dependency.
Do not mix these raw offsets with header-free GetVTable-slot numbering.

## Evidence and remaining matching work

```sh
python3 testing/test_lua_engine_dependencies.py
make check
make link
make typed-check
```

The lazy76-byte body needs one explicit retail padding NOP and a
label preserving the null branch's direct entry at the registration call. The
non-null/not-ready path executes the NOP. This follows the existing convention,
without claiming the original C++ source spelling. The116-byte vtable getter is in
[beNDMWShopCtrl00.inc](../../src/game/ndmw/beNDMWShopCtrl00.inc). It retains its
original no-op within readable C++ under the established project convention.

The root's runtime is in [window tree and shop root](window-tree-and-shop-root.md), the base controller's cleanup in
[window object cleanup](window-object-lifetime.md).
