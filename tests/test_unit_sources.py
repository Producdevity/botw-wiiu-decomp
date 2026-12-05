import base64
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import unittest.mock

from botw_decomp import cli, compiler, project, sources

TOOLS = Path(__file__).resolve().parents[1] / "tools"
sys.path.insert(0, str(TOOLS))
import automerge  # noqa: E402
import community  # noqa: E402

spec = importlib.util.spec_from_file_location("unit_ci", TOOLS / "ci.py")
ci = importlib.util.module_from_spec(spec)
spec.loader.exec_module(ci)

UNIT = "src/unit_00001000.cpp"


def row(address, size=8, code=None, source=UNIT, **extra):
    key = f"fn_{address:08x}"
    digest = hashlib.sha256(bytes.fromhex(code) if code else key.encode()).hexdigest()
    return {"id": key, "address": f"0x{address:08x}", "size": size, "sha256": digest,
            "symbol": key, "source": source, "status": "unmatched", **extra}


class DefinitionScanTests(unittest.TestCase):
    def test_finds_namespace_scope_definitions_only(self):
        text = '''
#include "botw/a.h"
#define fn_000000ff() {}
extern "C" void fn_00000001(int);
extern "C" void fn_00000002(int value) { fn_00000001(value); if (fn_00000003(value)) {} }
extern "C" {
void fn_00000004() {}
}
namespace a::b { namespace {
extern "C" __attribute__((noinline)) int fn_00000005(int (*f)(int)) { return f(0); }
} }
struct S { void fn_00000006() {} };
static void (*pointer)() = fn_00000007;
// extern "C" void fn_00000008() {}
const char* text = "fn_00000009() {}";
MACRO(fn_0000000a) {}
'''
        self.assertEqual(sources.defined_functions(text), {"fn_00000002", "fn_00000004", "fn_00000005"})

    def test_source_paths(self):
        self.assertTrue(sources.valid_source("fn_00000001", "reconstructions/fn_00000001.cpp"))
        self.assertTrue(sources.valid_source("fn_00000001", "src/KingSystem/act/actFoo.cpp"))
        for path in ("reconstructions/fn_00000002.cpp", "src/botw_decomp/x.cpp", "src/../x.cpp",
                     "src/x.h", "units/x.cpp", "src/a b.cpp"):
            with self.subTest(path=path):
                self.assertFalse(sources.valid_source("fn_00000001", path))

    def test_published_uses_definitions_for_unit_rows(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            rows = {r["id"]: r for r in (row(0x1000), row(0x1008), row(0x1010, source="reconstructions/fn_00001010.cpp"))}
            (root / "src").mkdir()
            (root / UNIT).write_text('extern "C" int fn_00001008();\nextern "C" int fn_00001000() { return 1; }\n')
            self.assertEqual(sources.published(root, rows), {"fn_00001000"})
            (root / "reconstructions").mkdir()
            (root / "reconstructions/fn_00001010.cpp").write_text("")
            self.assertEqual(sources.published(root, rows), {"fn_00001000", "fn_00001010"})


class ManifestTests(unittest.TestCase):
    def test_unit_sources_are_accepted_and_compile_with_is_not(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            first, second = row(0x1000), row(0x1008)
            project.write_manifest(root, {"schema_version": 1, "functions": [first, second]})
            self.assertEqual(set(project.functions(root)), {first["id"], second["id"]})
            first["compile_with"] = [second["id"]]
            project.write_manifest(root, {"schema_version": 1, "functions": [first, second]})
            with self.assertRaisesRegex(ValueError, "unit file is one compilation"):
                project.functions(root)
            project.write_manifest(root, {"schema_version": 1, "functions": [row(0x1000, source="src/botw_decomp/x.cpp")]})
            with self.assertRaisesRegex(ValueError, "source/symbol"):
                project.functions(root)


class UnitVerificationTests(unittest.TestCase):
    CALLEE = "386300014e800020"
    CALLER = "7c0802a69421fff0900100144bffffe580010014382100107c0803a64e800020"

    def setUp(self):
        try:
            self.cxx = compiler.locate(os.environ.get("BOTW_CXX"))
        except ValueError:
            self.skipTest("Clang not installed")
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        (self.root / "include").mkdir()
        (self.root / "src").mkdir()
        callee = row(0x1000, 8, self.CALLEE)
        caller = row(0x1010, 32, self.CALLER, bindings={"fn_00001000": "0x00001000"})
        self.rows = {r["id"]: r for r in (callee, caller, row(0x1030), row(0x1038, 8, "386000024e800020"))}

    def check(self, text, keys=None):
        (self.root / UNIT).write_text(text)
        selected = [self.rows[key] for key in (keys or sorted(self.rows))]
        return {result["function"]: result for result in
                cli.verify_unit(selected, self.cxx, self.root, references=self.rows)}

    def test_compiles_once_and_resolves_calls_between_definitions(self):
        calls = []
        original = compiler.compile_source

        def counted(*args, **kwargs):
            calls.append(args)
            return original(*args, **kwargs)

        source = ('namespace {\ninline int twice(int value) { return value * 2; }\n}\n'
                  'extern "C" __attribute__((noinline)) int fn_00001000(int value) { return value + 1; }\n'
                  'extern "C" int fn_00001010(int value) { return fn_00001000(value); }\n'
                  'extern "C" int fn_00001038() { return twice(1); }\n')
        with unittest.mock.patch.object(compiler, "compile_source", side_effect=counted):
            results = self.check(source)
        self.assertEqual(len(calls), 1)
        self.assertTrue(results["fn_00001000"]["matched"])
        self.assertTrue(results["fn_00001010"]["matched"])
        self.assertTrue(results["fn_00001038"]["matched"])
        self.assertEqual(results["fn_00001030"]["status"], "unimplemented")
        self.assertEqual(results["fn_00001010"]["unit_functions"], 3)

    def test_unverified_helpers_are_unreachable_from_matches(self):
        results = self.check('__attribute__((noinline)) int helper(int value) { return value + 1; }\n'
                             'extern "C" int fn_00001010(int value) { return helper(value); }\n'
                             'extern "C" int fn_00001038() { return 2; }\n')
        self.assertTrue(results["fn_00001038"]["matched"])
        self.assertFalse(results["fn_00001010"]["matched"])
        self.assertIn("unverified local function", results["fn_00001010"]["reason"])

    def test_definitions_the_scan_cannot_see_are_rejected(self):
        results = self.check('#define DEFINE(name, value) extern "C" int name() { return value; }\n'
                             'DEFINE(fn_00001000, 1)\nextern "C" int fn_00001038() { return 2; }\n')
        self.assertFalse(results["fn_00001038"]["matched"])
        self.assertIn("macro-generated: fn_00001000", results["fn_00001038"]["reason"])

    def test_functions_assigned_elsewhere_are_rejected(self):
        self.rows["fn_00001000"] = dict(self.rows["fn_00001000"], source="reconstructions/fn_00001000.cpp")
        results = self.check('extern "C" int fn_00001000(int value) { return value + 1; }\n'
                             'extern "C" int fn_00001038() { return 2; }\n', ["fn_00001038"])
        self.assertIn("assigned to other sources: fn_00001000", results["fn_00001038"]["reason"])

    def test_single_check_uses_the_unit(self):
        (self.root / UNIT).write_text('extern "C" int fn_00001038() { return 2; }\n')
        self.assertTrue(cli.verify(self.rows["fn_00001038"], self.cxx, root=self.root, references=self.rows)["matched"])


class UnitCiTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.base = Path(self.temporary.name) / "base"
        self.head = Path(self.temporary.name) / "head"
        self.rows = {r["id"]: r for r in (row(0x1000), row(0x1008), row(0x1010, source="reconstructions/fn_00001010.cpp"))}
        for root in (self.base, self.head):
            project.write_manifest(root, {"schema_version": 1, "functions": list(self.rows.values())})
            self.write(root, UNIT, 'extern "C" void fn_00001000() {}\n')
            subprocess.run(["git", "-C", str(root), "init", "-q"], check=True)
            subprocess.run(["git", "-C", str(root), "add", "--all"], check=True)

    @staticmethod
    def write(root, name, text):
        path = root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)

    def inspect(self, text):
        self.write(self.head, UNIT, text)
        subprocess.run(["git", "-C", str(self.head), "add", "--all"], check=True)
        return [r["id"] for r in ci.inspect_candidate(self.base, self.head, self.rows)]

    def test_selects_defined_rows_of_a_unit(self):
        self.assertEqual(self.inspect('extern "C" void fn_00001000() {}\nextern "C" void fn_00001008();\n'),
                         ["fn_00001000"])
        self.assertEqual(self.inspect('extern "C" void fn_00001000() {}\nextern "C" void fn_00001008() {}\n'),
                         ["fn_00001000", "fn_00001008"])

    def test_unit_must_define_only_its_own_rows_explicitly(self):
        for text in ('extern "C" void fn_00001010() {}\n', 'MACRO(fn_00001000)\n'):
            with self.subTest(text=text), self.assertRaisesRegex(ci.VerificationError, "unit file must define"):
                self.inspect(text)

    def test_matched_unit_row_cannot_disappear(self):
        self.rows["fn_00001008"]["status"] = "matched"
        with self.assertRaisesRegex(ci.VerificationError, "fn_00001008"):
            self.inspect('extern "C" void fn_00001000() {}\n')

    def test_existing_unit_definition_cannot_be_removed(self):
        with self.assertRaisesRegex(ci.VerificationError, "cannot be removed.*fn_00001000"):
            self.inspect('extern "C" void fn_00001008() {}\n')

    def test_unassigned_unit_path_is_rejected(self):
        self.write(self.head, "src/other.cpp", 'extern "C" void fn_00001000() {}\n')
        with self.assertRaisesRegex(ci.VerificationError, "no trusted reference"):
            self.inspect('extern "C" void fn_00001000() {}\n')

    def test_shards_keep_a_unit_together(self):
        rows = [row(0x1000), row(0x1010, source="reconstructions/fn_00001010.cpp"), row(0x1008)]
        self.assertEqual([r["id"] for r in ci.shard_rows(rows, 0, 2)], ["fn_00001000", "fn_00001008"])
        self.assertEqual([r["id"] for r in ci.shard_rows(rows, 1, 2)], ["fn_00001010"])


BODY = """## Functions

{functions}

## Models

| Role | Model | Reasoning / effort |
| --- | --- | --- |
| Implementation | human | human |
"""


class UnitApi:
    repository = "example/decomp"

    def __init__(self, content, body, status="modified"):
        self.content, self.body, self.status = content, body, status

    def route(self, suffix):
        return f"repos/{self.repository}/{suffix}"

    def open_pulls(self):
        return [{"number": 9, "draft": False, "body": self.body, "base": {"ref": "master"},
                 "head": {"sha": "b" * 40, "repo": {"full_name": "someone/decomp"}}}]

    def pages(self, path):
        return [{"filename": UNIT, "status": self.status, "sha": "d" * 40}]

    def call(self, method, path, payload=None):
        if path.endswith("check-runs?per_page=100"):
            return {"check_runs": [{"id": 1, "name": name, "conclusion": "success"}
                                   for name in automerge.REQUIRED_CHECKS]}
        if path.endswith("git/blobs/" + "d" * 40):
            return {"sha": "d" * 40, "encoding": "base64", "size": len(self.content),
                    "content": base64.b64encode(self.content).decode()}
        raise AssertionError(path)


class UnitAutomergeTests(unittest.TestCase):
    OLD = b'extern "C" void fn_00001000() {}\n'

    def setUp(self):
        self.rows = {r["id"]: r for r in (row(0x1000), row(0x1008), row(0x1010))}
        self.rows["fn_00001010"]["source"] = "src/other.cpp"
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        (self.root / "src").mkdir()
        (self.root / UNIT).write_bytes(self.OLD)

    def functions(self, content, declared, status="modified", published=frozenset({UNIT})):
        api = UnitApi(content, BODY.format(functions=declared), status)
        return [pull["functions"] for pull in automerge.candidates(api, self.rows, set(published), self.root)]

    def test_added_definitions_must_equal_the_functions_list(self):
        grown = self.OLD + b'extern "C" void fn_00001008() {}\n'
        self.assertEqual(self.functions(grown, "fn_00001008"), [["fn_00001008"]])
        self.assertEqual(self.functions(grown, "fn_00001000\nfn_00001008"), [])
        self.assertEqual(self.functions(grown, "none"), [])

    def test_edits_removals_and_foreign_definitions_wait_for_review(self):
        for content in (b'extern "C" void fn_00001000() { }\nextern "C" void fn_00001008() {}\n',
                        b'// kept nothing\n',
                        self.OLD + b'extern "C" void fn_00001010() {}\n'):
            with self.subTest(content=content):
                self.assertEqual(self.functions(content, "fn_00001008"), [])

    def test_new_unit_file_is_added_not_modified(self):
        (self.root / UNIT).unlink()
        self.assertEqual(self.functions(self.OLD, "fn_00001000", "added", frozenset()), [["fn_00001000"]])
        self.assertEqual(self.functions(self.OLD, "fn_00001000", "modified", frozenset()), [])

    def test_overlay_replaces_and_restores_a_unit_file(self):
        subprocess.run(["git", "-C", str(self.root), "init", "-q"], check=True)
        subprocess.run(["git", "-C", str(self.root), "add", UNIT], check=True)
        subprocess.run(["git", "-C", str(self.root), "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                        "commit", "-q", "-m", "unit"], check=True)
        pull = {"contents": {UNIT: self.OLD + b"// grown\n"}}
        automerge.overlay(self.root, [pull])
        self.assertEqual(pull["replaced"], [UNIT])
        automerge.remove(self.root, [pull])
        self.assertEqual((self.root / UNIT).read_bytes(), self.OLD)


class UnitCommunityTests(unittest.TestCase):
    def test_unit_functions_complete_by_definition(self):
        rows = [row(0x1000), row(0x1008)]
        parsed = community.parse_functions({"functions": rows}, {UNIT + "#fn_00001000"})
        self.assertEqual({key: value["status"] for key, value in parsed.items()},
                         {"fn_00001000": "matched", "fn_00001008": "unmatched"})

    def test_snapshot_reads_unit_definitions(self):
        with tempfile.TemporaryDirectory() as directory:
            upstream, local = Path(directory) / "upstream", Path(directory) / "local"
            for root in (upstream, local):
                root.mkdir()
                subprocess.run(["git", "-C", str(root), "init", "-q", "-b", "main"], check=True)
            (upstream / "config/functions").mkdir(parents=True)
            (upstream / "config/functions/00000000.json").write_text(json.dumps({"functions": [row(0x1000)]}))
            (upstream / "src/botw_decomp").mkdir(parents=True)
            (upstream / "src/botw_decomp/x.py").write_text("fn_00001008() {}\n")
            (upstream / UNIT).write_text('extern "C" void fn_00001008();\nextern "C" void fn_00001000() {}\n')
            subprocess.run(["git", "-C", str(upstream), "add", "-A"], check=True)
            subprocess.run(["git", "-C", str(upstream), "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                            "commit", "-q", "-m", "snapshot"], check=True)
            _, _, completed = community.git_snapshot(str(upstream), "main", local)
            self.assertEqual(completed, {UNIT + "#fn_00001000"})


if __name__ == "__main__":
    unittest.main()
