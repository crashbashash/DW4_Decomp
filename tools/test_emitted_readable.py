#!/usr/bin/env python3
"""A compiler-emitted function is judged by the member definition its unit-objects.json name points at."""
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress  # noqa: E402

SOURCE = """#include "holder.h"
struct Guard { igObject *p; ~Guard() { igRelease(p); } };
template <int kind> struct Holder { igObject *p; ~Holder() { igObject *q = p; if (q) igRelease(q); } };
struct Implicit { Guard g; };
struct BadImplicit { Guard f12; int vfunc_3(); };
template <class T> void evaluate(T &out, const T &value, float time) { out = value * time; }
struct Bad { igObject *p; ~Bad() { FUN_00123456(p); } };
void beCamera_Update(int camera) {
    Guard g;
    Holder<3> r;
    FUN_00123456(camera);
}
"""
HEADER = """template <class T> struct igSmartPointer {
    T *p;
    ~igSmartPointer() { igRelease(p); }
};
typedef struct beInfo { int _vtable; int _ramList; } beInfo;
class beInfo : public igInfo { public: igSmartPointer<beRam> _ramList; IG_OBJECT_DEFINE(beInfo) };
class beOdd : public igInfo { public: beView_00123456 *_odd; };
"""


class DemangleMember(unittest.TestCase):
    def test_compiler_names(self):
        self.assertEqual(progress.demangle_member("__dt__9ObjRef<5>Fv"), ("ObjRef", "~ObjRef"))
        self.assertEqual(progress.demangle_member("__dt__25igSmartPointer<8igObject>Fv"),
                         ("igSmartPointer", "~igSmartPointer"))
        self.assertEqual(progress.demangle_member("__ct__14NewDataListRefFRC14AllocatorValue"),
                         ("NewDataListRef", "NewDataListRef"))
        self.assertEqual(progress.demangle_member("release__9StringRefFPPc"), ("StringRef", "release"))
        self.assertEqual(progress.demangle_member("igRelease__FP8igObject"), (None, "igRelease"))
        self.assertEqual(progress.demangle_member("evaluate<7igVec2f>__FR7igVec2fRC7igVec2ff_v"), (None, "evaluate"))
        self.assertEqual(progress.demangle_member("__ct__Q33Gap3Bec12beLuaWrapperFv"),
                         ("beLuaWrapper", "beLuaWrapper"))

    def test_a_plain_symbol_is_no_member(self):
        self.assertIsNone(progress.demangle_member("FUN_00336440"))
        self.assertIsNone(progress.demangle_member("igSmartPointer_igObjectList_Destruct"))


class EmittedNames(unittest.TestCase):
    def test_a_unit_owner_is_named_by_its_rows_symbol(self):
        rows = {"0x00200000": {"symbol": "prepare__3FooFv", "emitted": {"update__3FooFv": "0x00200010"}}}
        with mock.patch.dict(progress._EMITTED_NAMES, clear=True), \
                mock.patch.object(progress.json, "load", return_value=rows):
            self.assertEqual(progress._emitted_names(0x200000), ["prepare__3FooFv"])
            self.assertEqual(progress._emitted_names(0x200010), ["update__3FooFv"])


class MethodShaped(unittest.TestCase):
    def test_a_function_defined_as_a_member_is_no_free_method(self):
        # a symbol whose unit-objects.json name is a member's (`Gap::Lua::igLuaState::runString`), a free function, a slot
        syms = [(0x100, 0x54, "igLuaState_RunString"), (0x200, 0x210, "igCommonTraversal_TraverseAttrSet"),
                (0x500, 0x12c, "Gap__Attrs__igAttrDefaultManager__vfunc_23")]
        paths = {name: "src/engine/unit.cpp" for _va, _n, name in syms}
        compiled = {"igLuaState_RunString": "runString__Q33Gap3Lua10igLuaStateFPCc"}
        self.enterContext(mock.patch.object(progress.units.unitobjects, "source_name",
                                            side_effect=lambda name: compiled.get(name, name)))
        self.assertEqual(progress.method_shaped(syms, paths, {"igLuaState", "igCommonTraversal"}), (1, 0x210, 1))

    def test_member_class(self):
        self.assertEqual(progress.member_class("setVisualContext__10igRendererFP15igVisualContext"), "igRenderer")
        self.assertIsNone(progress.member_class("igRelease__FP8igObject"))
        self.assertIsNone(progress.member_class("igRenderer_SetVisualContext"))


class EmittedFunctions(unittest.TestCase):
    def judge(self, symbol, compiler_names):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "beCamera.cpp")
            with open(path, "w") as fh:
                fh.write(SOURCE)
            with open(os.path.join(tmp, "holder.h"), "w") as fh:
                fh.write(HEADER)
            with mock.patch.object(progress, "_symbol_address", return_value=0x200000), \
                    mock.patch.object(progress, "_emitted_names", return_value=compiler_names), \
                    mock.patch.dict(progress._HEADER_TEXTS, clear=True):
                return progress.readable_failures(symbol, path, {})

    def test_a_member_in_the_file_is_judged_alone(self):
        self.assertEqual(self.judge("Guard_Destruct", ["__dt__5GuardFv"]), [])

    def test_a_template_member_is_judged_alone(self):
        self.assertEqual(self.judge("Holder_3_Destruct", ["__dt__9Holder<3>Fv"]), [])

    def test_a_member_in_an_included_header_is_judged_alone(self):
        self.assertEqual(self.judge("igSmartPointer_igObject_Destruct",
                                    ["__dt__25igSmartPointer<8igObject>Fv"]), [])

    def test_a_function_template_is_judged_alone(self):
        self.assertEqual(self.judge("Camera_EvaluateFloat", ["evaluate<f>__FRfRCff_v"]), [])

    def test_a_member_nothing_defines_is_judged_by_its_class(self):
        self.assertEqual(self.judge("Implicit_Destruct", ["__dt__8ImplicitFv"]), [])
        self.assertEqual(self.judge("BadImplicit_Destruct", ["__dt__11BadImplicitFv"]), ["virtuals"])

    def test_the_member_text_still_fails_on_its_own_terms(self):
        self.assertEqual(self.judge("Bad_Destruct", ["__dt__3BadFv"]), ["addresses", "references"])

    def test_an_implicit_member_is_judged_by_its_class(self):
        # neither is written out: the flat C view of the class, with its vtable word, is not what they compile from
        self.assertEqual(self.judge("beInfo_Destroy", ["__dt__Q33Gap3Bec6beInfoFv"]), [])
        self.assertEqual(self.judge("beInfo_GetPublishedMetaObject", ["getClassMeta__Q33Gap3Bec6beInfoFv"]), [])
        self.assertEqual(self.judge("beOdd_Destroy", ["__dt__Q33Gap3Bec5beOddFv"]), ["addresses"])

    def test_an_unknown_member_falls_back_to_the_whole_file(self):
        self.assertIn("references", self.judge("Missing_Destruct", ["__dt__7MissingFv"]))
        self.assertIn("references", self.judge("Plain_Destruct", []))


if __name__ == "__main__":
    unittest.main()
