"""Mutation selection on dual-layout C++ source."""

import unittest

from mutate import candidate_mutants


class MutationTests(unittest.TestCase):
    def test_guest_layout_filters_native_branches(self):
        for guard in ("!BOTW_GUEST_LAYOUT", "BOTW_NATIVE_LAYOUT"):
            source = f"""void f() {{
#if {guard}
    if (size == 0) {{
        size = size + 1;
    }}
#else
#if BOTW_GUEST_LAYOUT
    size = size - 1;
#endif
#endif
}}
"""
            self.assertEqual([(k, n) for k, n, _ in candidate_mutants(source, 12)], [("flip_minus", 8)])

    def test_batch_sampling_preserves_line_numbers(self):
        source = "void f() {\n" + "    n = n + 1;\n" * 100 + "}\n"
        mutants = candidate_mutants(source, 2)
        self.assertEqual([line for _, line, _ in mutants], [2, 52])
        for _, line, mutated in mutants:
            self.assertEqual(mutated.count("n - 1"), 1)
            self.assertIn("n - 1", mutated.splitlines()[line - 1])

    def mutants(self, line):
        return candidate_mutants("void f() {\n" + line + "\n}\n", 12)

    def test_member_access_and_template_closers(self):
        for line in (
            "obj->reset();",
            "std::atomic<gptr<Heap>> heap;",
            "call<void>(node->data);",
        ):
            self.assertEqual(self.mutants(line), [])

    def test_template_declaration_on_function_line(self):
        source = "template <class T> bool f(T n) {\n    return n > 0;\n}\n"
        [(kind, line, _)] = candidate_mutants(source, 12)
        self.assertEqual((kind, line), ("flip_gt", 2))

    def test_real_operators_on_same_line(self):
        for source, expected in [
            ("return obj->size > 2;", "return obj->size >= 2;"),
            ("return static_cast<u32>(n) < 3;", "return static_cast<u32>(n) <= 3;"),
            ("return read<be<u32>>(p) >> 3;", "return read<be<u32>>(p) << 3;"),
            ('return f("==") + n; // !=', 'return f("==") - n; // !='),
        ]:
            [(_, line, mutated)] = self.mutants(source)
            self.assertEqual(mutated.splitlines()[line - 1], expected)
