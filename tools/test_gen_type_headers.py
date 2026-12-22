#!/usr/bin/env python3
"""scripts/gen_type_headers.py writes class-members.tsv rows into the class bodies with the kit's access."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "scripts"))
import gen_type_headers as gth  # noqa: E402

LAYOUTS = {
    "igObject": (0x587198, 2, "sizeof 8", 8, [(0, 4, "    int _vtable;"), (4, 4, "    unsigned int _refCount;")]),
    "igRenderer": (0x1, 1, "sizeof 12", 12, [(8, 4, "    int _visualContext;")]),
}


class TypedDeclaration(unittest.TestCase):
    def test_a_typed_array_keeps_its_dimensions(self):
        self.assertEqual(gth.typed_declaration("igSmartPointer<igImage>", "_cubeImage", "int _cubeImage[6];"),
                         "igSmartPointer<igImage> _cubeImage[6];")

    def test_a_type_replacing_a_float_array_takes_it_whole(self):
        self.assertEqual(gth.typed_declaration("igMatrix44f", "_m", "float _m[16];"), "igMatrix44f _m;")

    def test_a_scalar_and_a_pointer_type(self):
        self.assertEqual(gth.typed_declaration("bool", "_paging", "unsigned char _paging;"), "bool _paging;")
        self.assertEqual(gth.typed_declaration("igTextureAttr *", "_texture"), "igTextureAttr *_texture;")

    def test_the_metafield_kind_decides_the_dimensions(self):
        self.assertEqual(gth.typed_declaration("bool", "_texEnable", "unsigned char _texEnable[16];",
                                               "igBoolArrayMetaField"), "bool _texEnable[16];")
        self.assertEqual(gth.typed_declaration("igVideoFormat", "_videoMode", "int _videoMode[6];",
                                               "igStructMetaField"), "igVideoFormat _videoMode;")
        self.assertEqual(gth.typed_declaration("igSmartPointer<igImage>", "_cubeImage", "int _cubeImage[6];",
                                               "igObjectRefArrayMetaField"), "igSmartPointer<igImage> _cubeImage[6];")


class Access(unittest.TestCase):
    def test_a_label_opens_the_declaration_and_none_is_public(self):
        self.assertEqual(gth.split_access("protected: igObject();"), ("protected", "igObject();"))
        self.assertEqual(gth.split_access("private:static int k;"), ("private", "static int k;"))
        self.assertEqual(gth.split_access("virtual void draw();"), ("public", "virtual void draw();"))

    def test_sections_follow_the_table_order(self):
        lines, access = gth.member_lines(["protected: A();", "protected: A(bool b);", "void f();",
                                          "protected: static int _Meta;", "static void g();"], "public")
        self.assertEqual(lines, ["protected:", "    A();", "    A(bool b);", "public:", "    void f();",
                                 "protected:", "    static int _Meta;", "public:", "    static void g();"])
        self.assertEqual(access, "public")

    def test_the_root_opens_with_its_first_rows_access_and_keeps_its_fields_public(self):
        members = {"igObject": ["protected: igObject();", "virtual void destruct();", "protected: static int *_Meta;"],
                   "igRenderer": ["IG_ABSTRACT_OBJECT_DEFINE(igRenderer)", "protected: static int *k_visualContext;",
                                  "void setVisualContext(int *context);"]}
        out = gth.converted_classes({"igObject": "Core", "igRenderer": "Gui"}, {"igRenderer": "igObject"}, LAYOUTS,
                                    members)
        root = out[out.index("class igObject {"):]
        self.assertEqual(root[:9], ["class igObject {", "protected:", "    igObject();", "public:",
                                    "    virtual void destruct();", "protected:", "    static int *_Meta;", "public:",
                                    "    unsigned int _refCount;"])
        sub = out[out.index("class igRenderer : public Gap::Core::igObject {"):]
        self.assertEqual(sub[:8], ["class igRenderer : public Gap::Core::igObject {", "public:",
                                   "    int _visualContext;", "    IG_ABSTRACT_OBJECT_DEFINE(igRenderer)", "protected:",
                                   "    static int *k_visualContext;", "public:",
                                   "    void setVisualContext(int *context);"])

    def test_a_class_whose_inline_body_names_another_class_follows_it(self):
        members = {"igObject": ["virtual void destruct();"],
                   "igRenderer": ["int isFor() { return Gap::Gui::igWindow::getClassTypeSafe(); }"]}
        layouts = dict(LAYOUTS, igWindow=(0x2, 1, "sizeof 12", 12, [(8, 4, "    int _x;")]))
        out = gth.converted_classes({"igObject": "Core", "igRenderer": "Gui", "igWindow": "Gui"},
                                    {"igRenderer": "igObject", "igWindow": "igObject"}, layouts, members)
        self.assertLess(out.index("class igWindow : public Gap::Core::igObject {"),
                        out.index("class igRenderer : public Gap::Core::igObject {"))

    def test_a_table_without_labels_writes_one_public_section(self):
        members = {"igObject": ["igObject();", "virtual void destruct();"]}
        out = gth.converted_classes({"igObject": "Core"}, {}, LAYOUTS, members)
        root = out[out.index("class igObject {"):]
        self.assertEqual(root[:5], ["class igObject {", "public:", "    igObject();", "    virtual void destruct();",
                                    "    unsigned int _refCount;"])

    def test_a_tree_without_the_retail_split_is_refused(self):
        # a new worktree had no asm/: the header was written with every class ending at its last field
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            with self.assertRaisesRegex(SystemExit, "run `make asm` first"):
                gth.load_instance_sizes(folder, ["igObject", "igNode"])
            with open(folder + "/igNode_Register.s", "w") as out:
                out.write("    li          t2,72\n")
            self.assertEqual(gth.load_instance_sizes(folder, ["igObject", "igNode"]), {"igNode": 72})

    def test_the_kits_reference_union_takes_the_place_of_the_word(self):
        union = ("protected: union { mutable unsigned int _both; struct { mutable unsigned int _refCount : 23; "
                 "unsigned int _memPoolIndex : 9; } _either; } _refAndMemPool;")
        members = {"igObject": ["virtual void destruct();", union]}
        out = gth.converted_classes({"igObject": "Core"}, {}, LAYOUTS, members)
        root = out[out.index("class igObject {"):]
        self.assertEqual(root[:6], ["class igObject {", "public:", "    virtual void destruct();", "protected:",
                                    "    " + union.split(": ", 1)[1], "};"])


class BareNames(unittest.TestCase):
    def test_a_class_goes_by_its_bare_name_inside_and_outside_gap(self):
        out = gth.forward_header({"igObject": "Core", "igRenderer": "Gui", "igAdxFile": "Gap"})
        self.assertIn("namespace Core { class igObject; }", out)
        self.assertIn("class igAdxFile;", out)                       # a class of `Gap` itself
        gap = out[out.index("namespace Gap {"):out.index("}")]
        self.assertIn("using Gui::igRenderer;", gap)
        self.assertFalse(any("igAdxFile;" in line and "using" in line for line in gap))
        outside = out[out.index("}") + 1:]
        self.assertIn("using Gap::Gui::igRenderer;", outside)
        self.assertIn("using Gap::igAdxFile;", outside)
        self.assertNotIn("struct igRenderer;", out)


class SmartPointerInclude(unittest.TestCase):
    def test_the_template_is_read_once_the_root_is_complete(self):
        layouts = dict(LAYOUTS, igRenderer=(0x1, 1, "sizeof 12", 12,
                                            [(8, 4, "    igSmartPointer<igVisualContext> _visualContext;")]))
        members = {"igObject": ["virtual void destruct();"], "igRenderer": ["void setVisualContext(int *context);"]}
        out = gth.converted_classes({"igObject": "Core", "igRenderer": "Gui"}, {"igRenderer": "igObject"}, layouts,
                                    members)
        include = out.index("#include \"dw4/core/igSmartPointer.h\"")
        self.assertEqual(out.count("#include \"dw4/core/igSmartPointer.h\""), 1)
        # after the root's closing braces, before the first class holding a smart pointer
        self.assertEqual(out[include - 3:include], ["};", "}", "}"])
        self.assertLess(out.index("class igObject {"), include)
        self.assertLess(include, out.index("class igRenderer : public Gap::Core::igObject {"))

    def test_no_smart_pointer_member_no_include(self):
        out = gth.converted_classes({"igObject": "Core", "igRenderer": "Gui"}, {"igRenderer": "igObject"}, LAYOUTS,
                                    {"igObject": ["virtual void destruct();"]})
        self.assertNotIn("#include \"dw4/core/igSmartPointer.h\"", out)


if __name__ == "__main__":
    unittest.main()
