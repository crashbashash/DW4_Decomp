"""Tests for tools/sourceapprovals.py: inline asm and volatile need the owner's approval row."""
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sourceapprovals as sa  # noqa: E402


class SourceApprovals(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.mkdtemp(dir=os.path.join(sa.ROOT, "build"))

    def write(self, name, text):
        path = os.path.join(self.dir, name)
        with open(path, "w") as fh:
            fh.write(text)
        return path

    def test_plain_function_needs_nothing(self):
        path = self.write("a.c", "int f(int *p) { return *p; }\n")
        self.assertIsNone(sa.problem(path, "f", {}))

    def test_volatile_needs_a_row(self):
        path = self.write("a.c", "int f(int *p) { return *(volatile int *)p; }\n")
        self.assertIn("1 volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "f", {("volatile", "f"): (1, "#x")}))

    def test_a_new_use_voids_the_row(self):
        path = self.write("a.c", "int f(int *p) { return *(volatile int *)p + *(volatile int *)p; }\n")
        self.assertIn("covers 1", sa.problem(path, "f", {("volatile", "f"): (1, "#x")}))

    def test_asm_needs_a_row_but_sync_does_not(self):
        path = self.write("a.c", 'void f(void) { asm("nop"); }\n')
        self.assertIn("1 asm", sa.problem(path, "f", {}))
        path = self.write("b.c", 'void f(void) { asm("sync"); }\n')
        self.assertIsNone(sa.problem(path, "f", {}))

    def test_an_instruction_builtin_is_asm(self):
        path = self.write("a.c", "void f(void) { __I_nop(); }\n")
        self.assertEqual(sa.uses(path, "f")["asm"], 1)
        self.assertIn("1 asm", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "f", {("asm", "f"): (1, "#x")}))

    def test_a_sync_and_ei_statement_needs_no_asm_row(self):
        path = self.write("a.c", 'void f(void) { __asm__ __volatile__("sync\\nei\\n"); }\n')
        self.assertEqual(sa.uses(path, "f")["asm"], 0)

    def test_a_statement_with_a_row_is_approved(self):
        path = self.write("a.c", 'void f(void) { asm("nop"); }\n')
        self.assertEqual(len(sa.approved_statements([path], {("asm", "f"): (1, "#x")})), 1)
        self.assertEqual(sa.approved_statements([path], {}), set())

    def test_a_voided_row_approves_nothing(self):
        path = self.write("a.c", 'void f(void) { asm("nop"); asm("nop"); }\n')
        self.assertEqual(sa.approved_statements([path], {("asm", "f"): (1, "#x")}), set())

    def test_hardware_is_not_an_approval(self):
        path = self.write("a.c", 'void f(void) { asm("sync"); }\n')
        self.assertEqual(sa.approved_statements([path], {("asm", "f"): (1, "#x")}), set())

    def test_an_inline_helper_needs_every_caller_approved(self):
        path = self.write("a.c", 'static inline void h(void) { asm("nop"); }\n'
                                 "void f(void) { h(); }\nvoid g(void) { h(); }\n")
        self.assertEqual(sa.approved_statements([path], {("asm", "f"): (1, "#x")}), set())
        rows = {("asm", "f"): (1, "#x"), ("asm", "g"): (1, "#x")}
        self.assertEqual(len(sa.approved_statements([path], rows)), 1)

    def test_a_helper_nothing_calls_is_not_approved(self):
        path = self.write("a.c", 'static inline void h(void) { asm("nop"); }\nvoid f(void) { }\n')
        self.assertEqual(sa.approved_statements([path], {("asm", "f"): (1, "#x")}), set())

    def test_a_header_needs_every_including_function_approved(self):
        header = self.write("h.h", 'static inline void h(void) { asm("nop"); }\n')
        one = self.write("a.c", '#include "h.h"\nvoid f(void) { h(); }\n')
        two = self.write("b.c", '#include "h.h"\nvoid g(void) { h(); }\n')
        paths = [header, one, two]
        self.assertEqual(sa.approved_statements(paths, {("asm", "f"): (1, "#x")}), set())
        rows = {("asm", "f"): (1, "#x"), ("asm", "g"): (1, "#x")}
        self.assertEqual({path for path, _start in sa.approved_statements(paths, rows)}, {header})

    def test_an_asm_function_needs_an_asm_function_row(self):
        path = self.write("a.cpp", "asm void f(void) {\n    jr ra\n    nop\n}\n")
        self.assertEqual(sa.uses(path, "f")["asm-function"], 1)
        self.assertFalse(sa.approved_asm_function(path, "f", {}))
        self.assertTrue(sa.approved_asm_function(path, "f", {("asm-function", "f"): (1, "#x")}))

    def test_an_asm_function_row_does_not_approve_c(self):
        path = self.write("a.c", "int f(int a) { return a; }\n")
        self.assertEqual(sa.uses(path, "f")["asm-function"], 0)
        self.assertFalse(sa.approved_asm_function(path, "f", {("asm-function", "f"): (1, "#x")}))

    def test_an_asm_function_is_found_without_the_pragma(self):
        path = self.write("a.cpp", "asm void f(void) {\n    nop\n}\n")
        self.assertIn("f", sa.unitprofiles.asm_body_names(path))

    def test_an_asm_function_in_a_fragment_is_found(self):
        # a unity unit's `#include "src/..."` fragment is compiled as part of the unit
        folder = tempfile.mkdtemp(dir=os.path.join(sa.ROOT, "src"))
        try:
            rel = os.path.relpath(folder, sa.ROOT)
            with open(os.path.join(folder, "frag.inc"), "w") as fh:
                fh.write("asm void g(void) {\n    nop\n}\n")
            unit = os.path.join(folder, "unit.cpp")
            with open(unit, "w") as fh:
                fh.write('#include "%s/frag.inc"\nvoid f(void) { }\n' % rel)
            self.assertIn("g", sa.unitprofiles.asm_body_names(unit))
            self.assertEqual(sa.uses(unit, "g")["asm-function"], 1)
        finally:
            import shutil
            shutil.rmtree(folder)

    def test_comments_and_strings_do_not_count(self):
        path = self.write("a.c", '/* volatile */ char *f(void) { return "volatile"; } // asm("nop")\n')
        self.assertIsNone(sa.problem(path, "f", {}))

    def test_another_functions_use_does_not_reach(self):
        path = self.write("a.c", "int f(int *p) { return *p; }\nint g(int *p) { return *(volatile int *)p; }\n")
        self.assertIsNone(sa.problem(path, "f", {}))
        self.assertIn("volatile", sa.problem(path, "g", {}))

    def test_inline_helper_reaches_only_its_callers(self):
        path = self.write("a.c", "static inline int h(int *p) { return *(volatile int *)p; }\n"
                                 "int f(int *p) { return h(p); }\nint g(int *p) { return *p; }\n")
        self.assertIn("volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "g", {}))

    def test_file_scope_declaration_reaches_the_functions_that_use_it(self):
        path = self.write("a.c", "struct S { volatile int v; };\nint f(struct S *s) { return s->v; }\nint g(void) { return 1; }\n")
        self.assertIn("1 volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "g", {}))

    def test_a_volatile_global_reaches_only_its_users(self):
        path = self.write("a.c", "extern volatile int a;\nextern volatile int b;\nextern int c;\n"
                                 "int f(void) { return a + b; }\nint g(void) { return c; }\n"
                                 "int h(void) { return a; }\n")
        self.assertIn("2 volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "g", {}))
        self.assertIn("1 volatile", sa.problem(path, "h", {}))

    def test_a_namespace_in_a_header_does_not_join_what_follows_it(self):
        # `namespace N { … }` ends without a `;`: the macro after it is none of the namespace's declarations
        self.write("h.h", "namespace N {\nvoid *take(int size);\n}\n")
        path = self.write("a.cpp", '#include "h.h"\n#define IN_ORDER(w) asm { .set noreorder } w asm { .set reorder }\n'
                                   "int f(int size) { return N::take(size) != 0; }\n"
                                   "int g(int *p) { IN_ORDER(*p = 1;) return 0; }\n")
        self.assertIsNone(sa.problem(path, "f", {}))
        self.assertIn("2 asm", sa.problem(path, "g", {}))

    def test_a_linkage_block_in_a_header_does_not_join_the_files_globals(self):
        # a header's `#ifdef __cplusplus` / `extern "C" {` opens the block on one line and closes it on another
        self.write("h.h", '#ifdef __cplusplus\nextern "C" {\n#endif\nint open(const char *name);\n'
                          '#ifdef __cplusplus\n}\n#endif\n')
        path = self.write("a.c", '#include "h.h"\nvolatile int q;\nint f(void) { return q; }\n'
                                 'int g(void) { return open("x"); }\n')
        self.assertIn("1 volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "g", {}))

    def test_a_type_reached_through_another_type_counts(self):
        path = self.write("a.c", "typedef struct { volatile int n; } Q;\ntypedef struct { Q *q; } D;\n"
                                 "int f(D *d) { return d->q->n; }\nint g(void) { return 0; }\n")
        self.assertIn("1 volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "g", {}))

    def test_defines_tells_a_member_from_an_emitted_copy(self):
        path = self.write("a.c", "int f(void) { return 0; }\nint g(void) { return 1; }\n")
        self.assertTrue(sa.defines(path, "g"))
        self.assertFalse(sa.defines(path, "h"))

    def test_each_register_macro_reaches_only_its_users(self):
        path = self.write("a.c", "#define A ((volatile int *)0x1000F520)\n#define B ((volatile int *)0x1000F590)\n"
                                 "int f(void) { return *A; }\nint g(void) { return *A + *B; }\n")
        self.assertIn("1 volatile", sa.problem(path, "f", {}))
        self.assertIn("2 volatile", sa.problem(path, "g", {}))

    def test_a_parameter_name_links_nothing(self):
        path = self.write("a.c", "extern volatile int header;\nvoid g(char *header);\n"
                                 "int f(char *header) { return header[0]; }\nint h(void) { g(0); return 0; }\n")
        self.assertIsNone(sa.problem(path, "h", {}))

    def test_a_member_name_does_not_reach_its_type(self):
        path = self.write("a.c", "typedef struct C { long long base; } C;\nextern volatile C clock;\n"
                                 "int f(char *base) { return base[0]; }\nint g(void) { return (int)clock.base; }\n")
        self.assertIsNone(sa.problem(path, "f", {}))
        self.assertIn("1 volatile", sa.problem(path, "g", {}))

    def test_a_shared_keyword_is_not_a_use(self):
        path = self.write("a.c", "extern volatile unsigned int a;\nunsigned int g(unsigned int x) { return x; }\n")
        self.assertIsNone(sa.problem(path, "g", {}))

    def test_a_single_function_file_follows_the_same_rule(self):
        path = self.write("a.c", "extern volatile int a;\nint g(int x) { return x; }\n")
        self.assertIsNone(sa.problem(path, "g", {}))

    def test_strings_do_not_shift_the_statements(self):
        path = self.write("a.c", 'char *s = "a;b{c";\nextern volatile int a;\nint f(void) { return a; }\n'
                                 "int g(void) { return 0; }\n")
        self.assertIn("1 volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "g", {}))

    def test_project_header_counts_only_where_reached(self):
        self.write("h.h", '#define M(x) asm("multu %1,%1" : : "d"(x))\n'
                          'static inline void di(void) { asm volatile("di"); }\n')
        path = self.write("a.c", '#include "h.h"\nvoid f(int x) { M(x); }\nvoid g(void) { di(); }\n'
                                 "int h(int x) { return x; }\n")
        self.assertEqual(sa.problem(path, "f", {}), "1 asm without an approval row")
        self.assertEqual(sa.problem(path, "g", {}), "1 asm without an approval row; 1 volatile without an approval row")
        self.assertIsNone(sa.problem(path, "h", {}))

    def test_a_slice_of_the_reachable_text_is_that_text_blanked_by_its_spans(self):
        # what `_reachable_text` means, built the slow way: every definition not kept and every statement not
        # reached spaced out, newlines kept; the counts read windows of it without building it
        text = ('#define M(x) asm("nop")\ntypedef struct { volatile int n; } Q;\nextern Q q;\nextern volatile int v;\n'
                "static inline int h(void) { return v; }\nint f(void) { M(1); return q.n + h(); }\n"
                "int g(void) {\n  return 0;\n}\n")
        for name in ("f", "g", "h"):
            reach = sa._Reach(text, name)
            defs, _bodies, statements = reach.plan[:3]
            gone = [(s, e) for key, _nm, s, e in defs if key not in reach.keep]
            gone += [(s, e) for k, (s, e, _keys, _passes) in enumerate(statements) if k not in reach.reached()]
            expected = "".join(" " if c != "\n" and any(s <= i < e for s, e in gone) else c
                               for i, c in enumerate(text))
            self.assertEqual(sa._reachable_text(text, name), expected, name)
            for start in range(len(text)):
                self.assertEqual(sa._reachable_slice(text, reach, start, start + 3), expected[start:start + 3])

    def test_table_rows_are_checked(self):
        path = self.write("t.tsv", "volatile\tf\t1\t#x\n")
        self.assertEqual(sa.load(path), {("volatile", "f"): (1, "#x")})
        for bad in ("nop\tf\t1\t#x\n", "volatile\tf\t0\t#x\n", "volatile\tf\t1\n", "volatile\tf\t1\t#x\nvolatile\tf\t1\t#y\n"):
            with self.assertRaises(ValueError):
                sa.load(self.write("t.tsv", bad))

    def test_a_local_decl_row_is_keyed_by_the_declared_symbol(self):
        path = self.write("t.tsv", "local-decl\t_ctype_\t2\t#x\n")
        self.assertEqual(sa.load(path), {("local-decl", "_ctype_"): (2, "#x")})
        with self.assertRaises(ValueError):
            sa.load(self.write("t.tsv", "local-decl\t_ctype_\t0\t#x\n"))

    def test_a_local_decl_row_is_stale_unless_its_count_holds(self):
        rows = {("local-decl", "a"): (2, "#x"), ("local-decl", "b"): (1, "#x"), ("local-decl", "c"): (1, "#x")}
        out = sa.stale(rows, {}, {"a": 2, "b": 3})
        self.assertEqual(out, ["local-decl b: the row covers 1, the source has 3",
                               "local-decl c: no local declaration left"])

    def test_a_local_decl_row_is_no_function_row(self):
        # not read as a function: no definition lookup, no alias, no approval of a function's asm
        path = self.write("a.c", 'void f(void) { asm("nop"); }\n')
        rows = {("local-decl", "f"): (1, "#x")}
        self.assertIn("1 asm", sa.problem(path, "f", rows))
        self.assertEqual(sa.approved_statements([path], rows), set())
        self.assertEqual(sa._aliases(rows), {})

    MEMBERS = """typedef struct Tim { volatile int count; volatile int rate; int plain; } Tim;
struct Ply { int id; Tim tim; volatile int pending; };
int reach(struct Ply *p) { return p->tim.plain; }
int cast(struct Ply *p) { return *(volatile int *)&p->id; }
"""

    def test_a_volatile_member_row_covers_the_functions_that_reach_the_type(self):
        path = self.write("a.c", self.MEMBERS)
        self.assertIn("3 volatile", sa.problem(path, "reach", {}))
        rows = {("volatile-member", "Tim"): (2, "#x"), ("volatile-member", "Ply"): (1, "#x")}
        self.assertIsNone(sa.problem(path, "reach", rows))
        del rows[("volatile-member", "Ply")]
        self.assertIn("1 volatile", sa.problem(path, "reach", rows))

    def test_a_volatile_member_row_does_not_cover_a_functions_own_use(self):
        path = self.write("a.c", self.MEMBERS)
        rows = {("volatile-member", "Tim"): (2, "#x"), ("volatile-member", "Ply"): (1, "#x")}
        self.assertIn("1 volatile", sa.problem(path, "cast", rows))
        rows[("volatile", "cast")] = (1, "#x")
        self.assertIsNone(sa.problem(path, "cast", rows))

    def test_another_volatile_member_voids_the_row(self):
        path = self.write("a.c", self.MEMBERS)
        rows = {("volatile-member", "Tim"): (1, "#x"), ("volatile-member", "Ply"): (1, "#x")}
        self.assertIn("2 volatile", sa.problem(path, "reach", rows))

    def test_a_volatile_member_row_does_not_cover_a_variable_of_the_type(self):
        path = self.write("a.c", "struct T { volatile int a; } volatile g;\nint f(void) { return g.a; }\n")
        self.assertIn("1 volatile", sa.problem(path, "f", {("volatile-member", "T"): (1, "#x")}))

    def test_a_volatile_member_row_reads_the_type_from_a_header(self):
        self.write("t.h", "typedef struct T { volatile int a; int b; } T;\n")
        path = self.write("a.c", '#include "t.h"\nint f(T *t) { return t->b; }\n')
        self.assertIn("1 volatile", sa.problem(path, "f", {}))
        self.assertIsNone(sa.problem(path, "f", {("volatile-member", "T"): (1, "#x")}))

    def test_a_volatile_member_row_is_stale_unless_its_count_holds(self):
        rows = {("volatile-member", name): (count, "#x") for name, count in (("A", 2), ("B", 1), ("C", 1), ("D", 1))}
        with mock.patch.object(sa, "_volatile_types", return_value={"A": {2}, "B": {3}, "D": {1, 2}}):
            self.assertEqual(sa.stale(rows, {}), [
                "volatile-member B: the row covers 1, the type has 3",
                "volatile-member C: no definition of the type has a volatile member",
                "volatile-member D: the row covers 1, the type has 1 and 2"])

    def test_the_types_with_volatile_members_are_found_in_the_tree(self):
        for name in ("include", "src"):
            os.makedirs(os.path.join(self.dir, name))
        self.write(os.path.join("include", "t.h"), "typedef struct Tag { volatile int a; volatile int b; } T;\n")
        self.write(os.path.join("src", "a.c"), "struct U { int a; };\nint f(volatile int *p) { return *p; }\n")
        self.assertEqual(sa._volatile_types(self.dir), {"Tag": {2}, "T": {2}})

    def test_the_shipped_local_decl_rows_hold(self):
        import declarations
        rows = {s: c for (k, s), (c, _e) in sa.load().items() if k == "local-decl"}
        declared = declarations.index(sa.ROOT).local_declared
        self.assertEqual({s: declared.get(s, 0) for s in rows}, rows)

    def test_the_shipped_table_has_no_stale_row(self):
        self.assertEqual(sa.stale(), [])

    def test_a_row_naming_a_member_by_its_symbol_counts_that_member(self):
        # compiler-names.tsv binds the compiler name apply__Q33Gap2Sg11igTraversalFP6igNode to the symbol, and the
        # library unit defines other `apply`s, one with an asm statement of its own
        symbol = "Gap__Bec__beHitLandModelTraversal__vfunc_23"
        self.enterContext(mock.patch.object(sa, "_bound", return_value={symbol: ["apply__Q33Gap2Sg11igTraversalFP6igNode"]}))
        path = self.write("a.cpp", 'void igOther::apply(igNode *root) { asm("nop"); }\n'
                                   'void igTraversal::apply(igNode *root) { asm("nop"); asm("nop"); }\n'
                                   "void igLast::apply(igNode *root) { }\n")
        self.assertEqual(sa.definition(path, symbol), "igTraversal::apply")
        self.assertEqual(sa.definition(path, "apply__Q33Gap2Sg11igTraversalFP6igNode"), "igTraversal::apply")
        self.assertEqual(sa.uses(path, symbol)["asm"], 2)
        rows = {("asm", symbol): (2, "#x")}
        index = {symbol: path, "apply": path}
        self.assertEqual(sa.stale(rows, index), [])
        self.assertEqual(sa.stale({("asm", symbol): (1, "#x")}, index),
                         ["asm %s: the row covers 1, the source has 2" % symbol])
        # igTraversal::apply's two statements are approved, igOther::apply's is not
        text = open(path).read()
        self.assertEqual({start for _path, start in sa.approved_statements([path], rows, index)},
                         {text.index('asm("nop"); asm'), text.rindex('asm("nop"); }')})
        # listed once, under the symbol; the other `apply`s under their bare name
        self.assertEqual([(name, why) for name, _path, why in sa.awaiting(index, rows) if _path == path],
                         [("apply", "1 asm without an approval row")])
        self.assertIn((symbol, path, "2 asm without an approval row"), sa.awaiting(index, {}))

    def test_an_inline_helper_is_not_listed_as_awaiting_approval(self):
        path = self.write("a.c", 'static inline int h(void) { volatile int x; asm("nop"); return x; }\n'
                                 "int f(void) { return h(); }\n")
        waiting = {name for name, _path, _why in sa.awaiting({"h": path, "f": path}, {})}
        self.assertIn("f", waiting)
        self.assertNotIn("h", waiting)

    def test_the_semaphore_interrupt_helper_answers_through_its_callers(self):
        # interruptEnableStatus (static inline) is covered by igPsx2Semaphore_Signal/_Wait's rows
        index = sa._index()
        self.assertIn("interruptEnableStatus", index)
        listed = {name for name, _path, _why in sa.awaiting(index)}
        self.assertNotIn("interruptEnableStatus", listed)
        self.assertFalse({"igPsx2Semaphore_Signal", "igPsx2Semaphore_Wait"} & listed)


if __name__ == "__main__":
    unittest.main()
