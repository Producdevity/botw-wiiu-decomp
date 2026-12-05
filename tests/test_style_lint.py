from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci
import style_lint
from botw_decomp import compiler

CONFIG = (Path(__file__).resolve().parents[1] / ".clang-format").read_text()
CLEAN = 'extern "C" int fn_03000000(int value) { return value + 1; }\n'


def tool(locate):
    try:
        return locate()
    except (style_lint.StyleError, ValueError):
        return None


CLANG_FORMAT = tool(lambda: style_lint.locate_clang_format("clang-format"))
CXX = tool(lambda: compiler.locate("clang++-18" if shutil.which("clang++-18") else None))


def names(text):
    return [message for _, message in style_lint.placeholder_findings(text)]


class PlaceholderTests(unittest.TestCase):
    def test_placeholder_identifiers(self):
        for name in ("Type0", "Type12", "level3", "arg0", "var_r31"):
            self.assertEqual(len(names(f"int {name} = 0;")), 1, name)

    def test_identifiers_that_only_contain_the_pattern_pass(self):
        text = "int fn_02628a3c(); extern int data_100fa660; int ArgType0x; int levelled; int arg; int var_r;"
        self.assertEqual(names(text), [])

    def test_comments_and_strings_are_ignored(self):
        self.assertEqual(names('// Type0 arg1\n/* level2 */ const char* s = "var_r3";\n'), [])

    def test_placeholder_record_names(self):
        for keyword in ("struct", "class", "union"):
            for name in ("Object", "Storage", "ObjectFields"):
                self.assertEqual(len(names(f"{keyword} {name} {{ int a; }};")), 1, (keyword, name))
        self.assertEqual(names("struct ObjectList { int a; };\nstruct Storage2Pool {};"), [])

    def test_line_numbers(self):
        self.assertEqual(style_lint.placeholder_findings("int a;\n\nint arg0;\n")[0][0], 3)

    def test_padding_members(self):
        for member in ("unsigned char pad[4];", "unsigned char storage[24];", "uint8_t padding[8];",
                       "unsigned char _pad3[2];", "u8 data[16];", "int unused;", "int reserved0;",
                       "unsigned gap_4;", "unsigned char unknown_x[4];", "int unknown_;"):
            self.assertEqual(len(names(f"struct Thing {{ {member} }};")), 1, member)

    def test_unknown_gaps_named_by_offset_pass(self):
        text = "struct Thing { unsigned char unknown_0[4]; int count; unsigned char unknown_1c[0x14]; };"
        self.assertEqual(names(text), [])

    def test_padding_outside_a_record_member_scope_passes(self):
        text = ("void f(unsigned char pad) { unsigned char buffer[16]; int gap = 0; }\n"
                "enum Kind { pad, gap };\n"
                "struct Thing { void pad(); int size() { unsigned char scratch[4]; return pad2; } };\n")
        self.assertEqual(names(text), [])

    def test_other_byte_types_are_named_fields(self):
        self.assertEqual(names("struct Thing { char name[16]; unsigned short flags[2]; unsigned char flag; };"), [])

    def test_nested_record_members_are_found(self):
        self.assertEqual(len(names("namespace n { struct A { struct B { unsigned char pad[2]; } b; }; }")), 1)


class DuplicateTests(unittest.TestCase):
    def files(self, count, body="    return {n};\n", offset=0):
        return {f"reconstructions/fn_{0x03000000 + 4 * i:08x}.cpp":
                f'extern "C" int fn_{0x03000000 + 4 * i:08x}() {{\n' + body.format(n=7) +
                f"}}\n// 0x{0x100 + i:x} data_{0x10000000 + 4 * i + offset:08x}\n" for i in range(count)}

    def test_more_than_ten_identical_files_fail(self):
        failures = style_lint.check_duplicates(self.files(11))
        self.assertEqual([failure.gate for failure in failures], [4])
        self.assertIn("docs/style.md", failures[0].message)

    def test_ten_identical_files_pass(self):
        self.assertEqual(style_lint.check_duplicates(self.files(10)), [])

    def test_different_bodies_are_not_grouped(self):
        files = {path: text.replace("7", str(index)) for index, (path, text) in enumerate(self.files(12).items())}
        self.assertEqual(style_lint.check_duplicates(files), [])

    def test_structured_names_with_addresses_normalise(self):
        text = "struct Opaque_02e54e74; void fn_03000000(Opaque_{0}*, int x = 0x{1});"
        files = {f"src/f{i}.cpp": text.format(f"{0x02e54e74 + i:08x}", f"{i:x}") for i in range(11)}
        self.assertEqual(len(style_lint.check_duplicates(files)), 1)


class RepositoryCase(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.base = Path(self.temporary.name) / "base"
        self.head = Path(self.temporary.name) / "head"
        self.base.mkdir()
        self.write(self.base, ".clang-format", CONFIG)
        self.write(self.base, "include/botw/shared.h", "#ifndef SHARED_H\n#define SHARED_H\n#endif\n")
        self.write(self.base, "reconstructions/fn_03000000.cpp", "extern \"C\" int fn_03000000(){return (int)1;}\n")
        self.write(self.base, "src/botw_decomp/tool.cpp", "int  tool(){return (int)1;}\n")
        self.git(self.base, "init", "-q")
        self.stage(self.base)
        shutil.copytree(self.base, self.head)

    def git(self, root, *arguments):
        return subprocess.run(["git", "-C", str(root), *arguments], check=True, capture_output=True)

    def stage(self, root):
        self.git(root, "add", "--all")

    def write(self, root, name, text):
        path = root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)

    def seed(self, name, text):
        for root in (self.base, self.head):
            self.write(root, name, text)
            self.stage(root)

    def change(self, name, text):
        self.write(self.head, name, text)
        self.stage(self.head)

    def changes(self):
        return {change.path: change for change in style_lint.changes(self.base, self.head)}


class ChangeTests(RepositoryCase):
    def test_nothing_changed(self):
        self.assertEqual(self.changes(), {})

    def test_new_style_scope(self):
        self.change("reconstructions/fn_03000000.cpp", "int x(){return (int)2;}\n")
        self.change("reconstructions/fn_03000004.cpp", CLEAN)
        self.change("include/botw/shared.h", "#ifndef SHARED_H\n#define SHARED_H\n#define A 1\n#endif\n")
        self.change("include/botw/new.h", "#ifndef NEW_H\n#define NEW_H\n#endif\n")
        self.change("src/botw_decomp/tool.cpp", "int  tool(){return (int)2;}\n")
        self.change("src/unit_03000000.cpp", CLEAN)
        self.change("docs/style.md", "# Style\n")
        changed = self.changes()
        self.assertEqual({name for name, change in changed.items() if change.new_style},
                         {"reconstructions/fn_03000004.cpp", "include/botw/new.h", "src/unit_03000000.cpp"})
        self.assertEqual(set(changed), {"reconstructions/fn_03000000.cpp", "reconstructions/fn_03000004.cpp",
                                        "include/botw/shared.h", "include/botw/new.h", "src/botw_decomp/tool.cpp",
                                        "src/unit_03000000.cpp"})

    def test_modified_unit_files_carry_only_their_added_lines(self):
        self.seed("src/unit_03000000.cpp", "int a;\nint b;\nint c;\n")
        self.change("src/unit_03000000.cpp", "int a;\nint b;\nint d;\nint c;\nint e;\n")
        change = self.changes()["src/unit_03000000.cpp"]
        self.assertTrue(change.new_style)
        self.assertEqual(change.added, frozenset({3, 5}))

    def test_deleted_files_and_pure_deletions_are_ignored(self):
        self.seed("src/unit_03000000.cpp", "int a;\nint b;\n")
        self.change("src/unit_03000000.cpp", "int a;\n")
        (self.head / "reconstructions/fn_03000000.cpp").unlink()
        self.stage(self.head)
        self.assertEqual(self.changes(), {})

    def test_code_moved_from_a_deleted_reconstruction_is_judged_as_existing(self):
        (self.head / "reconstructions/fn_03000000.cpp").unlink()
        self.change("src/units/unit_03000000.cpp",
                    "// moved\nextern \"C\" int fn_03000000() {\n    return (int)1;\n}\n\n"
                    "extern \"C\" int fn_03000004() { return (int)2; }\n")
        change = self.changes()["src/units/unit_03000000.cpp"]
        self.assertEqual(change.added, frozenset({6}))

    def test_code_moved_into_an_existing_unit_file_is_judged_as_existing(self):
        self.seed("src/units/unit_03000000.cpp", "int a;\n")
        (self.head / "reconstructions/fn_03000000.cpp").unlink()
        self.change("src/units/unit_03000000.cpp",
                    "int a;\nextern \"C\" int fn_03000000() { return (int)1; }\nint b = (int)2;\n")
        self.assertEqual(self.changes()["src/units/unit_03000000.cpp"].added, frozenset({3}))

    def test_block_keys_keep_string_contents(self):
        keys = [key for _, _, key in style_lint.top_level_blocks('const char* a = "x y";\nconst char* b = "xy";\n')]
        self.assertEqual(keys, ['constchar*a="x y";', 'constchar*b="xy";'])

    def test_moved_code_needs_its_source_deleted(self):
        self.change("src/units/unit_03000000.cpp", "extern \"C\" int fn_03000000(){return (int)1;}\n")
        self.assertIsNone(self.changes()["src/units/unit_03000000.cpp"].added)

    def test_top_level_blocks_ignore_comments_and_layout(self):
        text = "#include <a.h>\nstruct A {\n  int x; // x\n};\n/* c */ int f(int (*g)(int)) { return g(1); }\n"
        self.assertEqual(style_lint.top_level_blocks(text),
                         [(1, 1, "#include<a.h>"), (2, 4, "structA{intx;};"), (5, 5, "intf(int(*g)(int)){returng(1);}")])


class NameGateTests(RepositoryCase):
    def test_added_src_file_is_checked_entirely(self):
        self.change("src/unit_03000000.cpp", "struct Object { unsigned char pad[4]; };\nint arg0;\n")
        change = self.changes()["src/unit_03000000.cpp"]
        text = (self.head / change.path).read_text()
        self.assertEqual([failure.line for failure in style_lint.check_names(text, change)], [1, 1, 2])

    def test_a_repeated_finding_on_one_line_is_reported_once(self):
        change = style_lint.Change("src/unit_03000000.cpp", "A", None)
        self.assertEqual(len(style_lint.check_names("int arg0 = arg0;\n", change)), 1)

    def test_modified_src_file_is_judged_on_added_lines(self):
        old = "struct Object { int a; };\nint arg0;\n"
        self.seed("src/unit_03000000.cpp", old)
        self.change("src/unit_03000000.cpp", old + "int level1;\nint fine;\n")
        change = self.changes()["src/unit_03000000.cpp"]
        failures = style_lint.check_names((self.head / change.path).read_text(), change)
        self.assertEqual([(failure.line, failure.gate) for failure in failures], [(3, 3)])


@unittest.skipUnless(CLANG_FORMAT, "pinned clang-format is not installed")
class FormatGateTests(RepositoryCase):
    def failures(self):
        config = self.base / ".clang-format"
        return [failure for change in self.changes().values() if change.new_style
                for failure in style_lint.check_format(CLANG_FORMAT, config, self.head, change)]

    def test_formatted_file_passes(self):
        self.change("src/unit_03000000.cpp", CLEAN)
        self.assertEqual(self.failures(), [])

    def test_unformatted_file_fails_with_line(self):
        self.change("src/unit_03000000.cpp", 'extern "C" int fn_03000000(int value){\n  return value+1;}\n')
        failures = self.failures()
        self.assertTrue(failures)
        self.assertEqual({failure.gate for failure in failures}, {1})
        self.assertEqual(failures[0].line, 1)

    def test_include_order_is_left_alone(self):
        self.change("src/unit_03000000.cpp", '#include "botw/z.h"\n#include "botw/a.h"\n')
        self.assertEqual(self.failures(), [])

    def test_modified_file_is_judged_on_added_lines(self):
        old = "int  legacy( ){return 1;}\n"
        self.seed("src/unit_03000000.cpp", old)
        self.change("src/unit_03000000.cpp", old + CLEAN)
        self.assertEqual(self.failures(), [])
        self.change("src/unit_03000000.cpp", old + "int  other( ){return 1;}\n")
        self.assertEqual([failure.line for failure in self.failures()], [2])

    def test_wrong_version_is_refused(self):
        with mock.patch.object(style_lint, "clang_format_version", return_value="1.0.0"):
            with self.assertRaisesRegex(style_lint.StyleError, style_lint.CLANG_FORMAT_VERSION):
                style_lint.locate_clang_format("clang-format")


@unittest.skipUnless(CXX, "clang++ is not installed")
class CastGateTests(RepositoryCase):
    def failures(self):
        return [failure for change in self.changes().values() if change.new_style
                for failure in style_lint.check_casts(CXX, self.head, change)]

    def test_c_style_casts_fail_with_line(self):
        self.change("src/unit_03000000.cpp", 'extern "C" int f(void* p) {\n    return *(int*)p;\n}\n')
        failures = self.failures()
        self.assertEqual([(failure.gate, failure.line) for failure in failures], [(2, 2)])

    def test_functional_and_c_plus_plus_casts_pass(self):
        self.change("src/unit_03000000.cpp", 'extern "C" int f(void* p, long n) {\n'
                    "    return *static_cast<int*>(p) + int(n) + unsigned(n);\n}\n")
        self.assertEqual(self.failures(), [])

    def test_unchanged_header_casts_do_not_count(self):
        self.seed("include/botw/cast.h", "inline int get(void* p) { return *(int*)p; }\n")
        self.change("src/unit_03000000.cpp",
                    '#include "botw/cast.h"\nextern "C" int f(void* p) { return get(p); }\n')
        self.assertEqual(self.failures(), [])

    def test_added_header_is_checked(self):
        self.change("include/botw/cast.h", "inline int get(void* p) { return *(int*)p; }\n")
        self.assertEqual([failure.path for failure in self.failures()], ["include/botw/cast.h"])

    def test_modified_file_is_judged_on_added_lines(self):
        old = 'extern "C" int old(void* p) { return *(int*)p; }\n'
        self.seed("src/unit_03000000.cpp", old)
        self.change("src/unit_03000000.cpp", old + CLEAN)
        self.assertEqual(self.failures(), [])

    def test_missing_include_cannot_be_analysed(self):
        self.change("src/unit_03000000.cpp", '#include "botw/missing.h"\n')
        with self.assertRaisesRegex(style_lint.StyleError, "cannot check casts"):
            self.failures()


@unittest.skipUnless(CLANG_FORMAT and CXX, "clang-format and clang++ are required")
class RunTests(RepositoryCase):
    def run_gates(self):
        return style_lint.run(self.base, self.head, CXX, "clang-format")

    def test_unchanged_checkout_passes(self):
        self.assertEqual(self.run_gates(), [])

    def test_modified_legacy_reconstruction_is_exempt(self):
        self.change("reconstructions/fn_03000000.cpp", "extern \"C\" int fn_03000000(){return (int)2;}\n")
        self.assertEqual(self.run_gates(), [])

    def test_added_reconstruction_gets_format_and_cast_gates(self):
        self.change("reconstructions/fn_03000004.cpp", "extern \"C\" int fn_03000004(){return (int)2;}\n")
        self.assertEqual({failure.gate for failure in self.run_gates()}, {1, 2})

    def test_clean_new_style_files_pass(self):
        self.change("reconstructions/fn_03000004.cpp", CLEAN.replace("03000000", "03000004"))
        self.change("src/unit_03000000.cpp", "struct Record {\n    unsigned char unknown_0[4];\n    int count;\n};\n")
        self.assertEqual(self.run_gates(), [])

    def test_placeholder_names_fail_only_in_src(self):
        self.change("src/unit_03000000.cpp", "struct Object {\n    int count;\n};\n")
        self.change("reconstructions/fn_03000004.cpp",
                    'extern "C" int fn_03000004(int arg0) { return arg0; }\n')
        self.assertEqual([(failure.path, failure.gate) for failure in self.run_gates()],
                         [("src/unit_03000000.cpp", 3)])

    def test_bulk_modification_of_legacy_files_fails(self):
        for index in range(11):
            name = f"reconstructions/fn_{0x03000010 + 4 * index:08x}.cpp"
            self.seed(name, "int a;\n")
            self.change(name, f'extern "C" int fn_{0x03000010 + 4 * index:08x}() {{ return 1; }}\n')
        self.assertEqual({failure.gate for failure in self.run_gates()}, {4})

    def test_identical_files_of_moved_code_pass(self):
        for index in range(11):
            name = f"fn_{0x03000010 + 4 * index:08x}"
            self.seed(f"reconstructions/{name}.cpp", f'extern "C" int {name}() {{ return 1; }}\n')
            (self.head / f"reconstructions/{name}.cpp").unlink()
            self.change(f"src/units/unit_{0x03000010 + 4 * index:08x}.cpp", f'extern "C" int {name}() {{ return 1; }}\n')
        self.assertEqual(self.run_gates(), [])

    def test_existing_identical_files_rewritten_identically_pass(self):
        for index in range(11):
            name = f"fn_{0x03000010 + 4 * index:08x}"
            self.seed(f"src/units/unit_{name[3:]}.cpp", f'extern "C" int {name}() {{ return 1 + 1; }}\n')
            self.change(f"src/units/unit_{name[3:]}.cpp", f'extern "C" int {name}() {{ return 2; }}\n')
        self.assertEqual(self.run_gates(), [])
        self.change("src/units/unit_03000100.cpp", 'extern "C" int fn_03000100() { return 2; }\n')
        self.assertEqual({failure.gate for failure in self.run_gates()}, {4})

    def test_existing_identical_files_that_grow_fail(self):
        for index in range(11):
            name = f"fn_{0x03000010 + 4 * index:08x}"
            self.seed(f"src/units/unit_{name[3:]}.cpp", f'extern "C" int {name}() {{ return 2; }}\n')
            self.change(f"src/units/unit_{name[3:]}.cpp", f'extern "C" int {name}() {{ return 1 + 1; }}\n')
        self.assertEqual({failure.gate for failure in self.run_gates()}, {4})

    def test_base_revision_compares_with_a_commit(self):
        identity = ["-c", "user.name=t", "-c", "user.email=t@t"]
        self.git(self.head, *identity, "commit", "-qm", "base")
        self.change("src/unit_03000000.cpp", "struct Object {\n    int count;\n};\n")
        arguments = ["--candidate", str(self.head), "--base", "HEAD", "--compiler", CXX]
        with mock.patch("sys.stderr"), mock.patch("sys.stdout"):
            self.assertEqual(style_lint.main(arguments), 1)
            self.change("src/unit_03000000.cpp", "struct Record {\n    int count;\n};\n")
            self.assertEqual(style_lint.main(arguments), 0)

    def test_ci_style_option_uses_the_trusted_checkout(self):
        self.change("src/unit_03000000.cpp", "struct Record {\n    int count;\n};\n")
        arguments = ["--candidate", str(self.head), "--compiler", CXX, "--style"]
        with mock.patch.object(ci, "ROOT", self.base), mock.patch("sys.stderr"), mock.patch("sys.stdout"):
            self.assertEqual(ci.main(arguments), 0)
            self.change("src/unit_03000000.cpp", "int arg0;\n")
            self.assertEqual(ci.main(arguments), 1)

    def test_ci_check_style_raises_with_every_failure(self):
        self.change("src/unit_03000000.cpp", "struct Object {\n    int count;\n};\n")
        with self.assertRaisesRegex(ci.VerificationError, "docs/style.md"):
            ci.check_style(self.base, self.head, CXX)

    def test_ci_check_style_reports_missing_clang_format(self):
        self.change("src/unit_03000000.cpp", CLEAN)
        with self.assertRaisesRegex(ci.VerificationError, "was not found"):
            ci.check_style(self.base, self.head, CXX, "no-such-clang-format")


if __name__ == "__main__":
    unittest.main()
