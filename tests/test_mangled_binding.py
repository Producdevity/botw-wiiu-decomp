import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from botw_decomp import cli, compiler, matching, project, sources
from botw_decomp.data_relocations import DATA_PROFILE, contract
from botw_decomp.elf import Symbol, STT_FUNC
from botw_decomp.rpx import RpxError, parse, reference_bytes

TOOLS = Path(__file__).resolve().parents[1] / "tools"
sys.path.insert(0, str(TOOLS))
import automerge  # noqa: E402
import community  # noqa: E402
from tests.test_data_relocations import make_cafe  # noqa: E402
from tests.test_unit_sources import BODY, UNIT, UnitApi, ci, row  # noqa: E402

# Clang emits these C-linkage names unchanged, so they stand in for GHS-mangled member symbols.
INC = "inc__Q2_1a1bFi"
GET = "get__Q2_1a1bCFv"
VTABLE = "__vtbl__Q2_1a1b"


def bound(address, symbol, size=8, code=None, **extra):
    return row(address, size, code, symbol=symbol, **extra)


class ManifestTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)

    def load(self, *rows):
        project.write_manifest(self.root, {"schema_version": 1, "functions": list(rows)})
        return project.functions(self.root)

    def test_unit_rows_bind_mangled_symbols_and_callees(self):
        rows = self.load(bound(0x1000, INC), row(0x1008, bindings={"__nw__FUi": "0x00002000",
                                                                   "fn_00001000": "0x00001000"}))
        self.assertEqual(rows["fn_00001000"]["symbol"], INC)
        self.assertTrue(project.is_mangled("__ct__Q3_4ksys3snd25ListenerFixPositionActionFRCQ5_4ksys3act2ai10ActionBase7InitArg"))
        self.assertTrue(project.is_vtable("__vtbl__Q2_4sead23SafeStringBase__tm__2_c"))

    def test_invalid_bindings_are_rejected(self):
        cases = {
            "source/symbol": [bound(0x1000, INC, source="reconstructions/fn_00001000.cpp")],
            "source contracts": [bound(0x1000, INC, source_contract={"return": "int", "parameters": []})],
            "same symbol": [bound(0x1000, INC), bound(0x1008, INC)],
            "external binding": [row(0x1000, bindings={"helper": "0x00002000"})],
        }
        for symbol in ("fn_00001008", VTABLE, "plain", "a__", INC + "!"):
            cases[f"source/symbol {symbol}"] = [bound(0x1000, symbol)]
        for name, rows in cases.items():
            with self.subTest(name=name), self.assertRaises(ValueError):
                self.load(*rows)
        self.load(bound(0x1000, INC), bound(0x1008, INC, source="src/other.cpp"))

    def test_vtable_data_bindings(self):
        relocations = [{"offset": 2, "type": 6, "symbol": VTABLE}, {"offset": 6, "type": 4, "symbol": VTABLE}]
        self.assertEqual(contract(12, {VTABLE: 0x3000}, relocations), ((2, 6, VTABLE, 0x3000), (6, 4, VTABLE, 0x3000)))
        with self.assertRaises(ValueError):
            contract(12, {"__vtbl__": 0x3000}, [{"offset": 2, "type": 6, "symbol": "__vtbl__"}])
        data = {"original_profile": DATA_PROFILE, "data_relocations": relocations}
        self.load(row(0x1000, 12, data_bindings={VTABLE: "0x00003000"}, **data))
        with self.assertRaisesRegex(ValueError, "conflicting vtable"):
            self.load(row(0x1000, 12, data_bindings={VTABLE: "0x00003000"}, **data),
                      row(0x1010, 12, data_bindings={VTABLE: "0x00003008"}, **data))


    def test_reference_compares_vtable_fields_by_destination(self):
        text = bytes.fromhex("000020044e800020")
        image = parse(make_cafe(text=text, relocations=[(0x1000, 1, "ro", 4)]))
        reference = {"address": "0x00001000", "size": 8, "original_profile": DATA_PROFILE,
                     "data_relocations": [{"offset": 0, "type": 1, "symbol": VTABLE}]}
        self.assertEqual(reference_bytes(image, {**reference, "data_bindings": {VTABLE: "0x00002004"}}), text)
        with self.assertRaises(RpxError):
            reference_bytes(image, {**reference, "data_bindings": {VTABLE: "0x00002000"}})


class SourceTests(unittest.TestCase):
    def test_bound_rows_are_defined_while_their_unit_exists(self):
        rows = {r["id"]: r for r in (bound(0x1000, INC), row(0x1008), row(0x1010), bound(0x1018, GET, source="src/other.cpp"))}
        text = 'extern "C" void fn_00001008() {}\n'
        self.assertEqual(sources.unit_definitions(UNIT, text, rows.values()), {"fn_00001000", "fn_00001008"})
        self.assertEqual(sources.unit_definitions(UNIT, None, rows.values()), set())
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.assertEqual(sources.published(root, rows), set())
            (root / "src").mkdir()
            (root / UNIT).write_text(text)
            self.assertEqual(sources.published(root, rows), {"fn_00001000", "fn_00001008"})

    def test_resolution_translates_bound_callees_and_drops_ambiguous_names(self):
        references = {"fn_00001000": bound(0x1000, INC), "fn_00001008": bound(0x1008, GET)}
        caller = row(0x1010, bindings={"fn_00001000": "0x00001000", "fn_00001008": "0x00001008"})
        self.assertEqual(cli.resolution_bindings(caller, references),
                         {"fn_00001000": 0x1000, INC: 0x1000, "fn_00001008": 0x1008, GET: 0x1008})
        clash = row(0x1010, bindings={"fn_00001000": "0x00001000", INC: "0x00002000"})
        self.assertEqual(cli.resolution_bindings(clash, references), {"fn_00001000": 0x1000})
        stale = row(0x1010, bindings={"fn_00001000": "0x00001004"})
        self.assertEqual(cli.resolution_bindings(stale, references), {"fn_00001000": 0x1004})

    def test_ghs_debug_aliases_of_local_functions(self):
        def symbol(index, name, value, binding):
            return Symbol(index, name, value, 8, binding, STT_FUNC, 0, 1)

        local = symbol(1, GET, 0, 0)
        alias = symbol(2, GET + "...2Ftmp.2Ff.", 0, 1)
        elsewhere = symbol(3, INC + "...2Ftmp.2Ff.", 8, 1)
        moved = symbol(4, GET + "...2Fx.", 8, 1)
        self.assertEqual(matching._ghs_local_aliases([local, alias, elsewhere, moved]), {2})


class UnitVerificationTests(unittest.TestCase):
    CALLEE = "386300014e800020"
    CALLER = "7c0802a69421fff0900100144bffffe580010014382100107c0803a64e800020"
    ADDRESS = "3c600000386330004e800020"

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
        self.rows = {r["id"]: r for r in (
            bound(0x1000, INC, 8, self.CALLEE),
            row(0x1010, 32, self.CALLER, bindings={"fn_00001000": "0x00001000"}),
            row(0x1038, 8, "386000024e800020"))}

    def check(self, text):
        (self.root / UNIT).write_text(text)
        return {result["function"]: result for result in
                cli.verify_unit(list(self.rows.values()), self.cxx, self.root, references=self.rows)}

    def test_bound_symbols_match_and_resolve_by_translated_name(self):
        results = self.check(f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
                             f'extern "C" int fn_00001010(int value) {{ return {INC}(value); }}\n'
                             'extern "C" int fn_00001038() { return 2; }\n')
        self.assertEqual({key: value["matched"] for key, value in results.items()},
                         {"fn_00001000": True, "fn_00001010": True, "fn_00001038": True})

    def test_bound_symbol_must_be_emitted(self):
        results = self.check('extern "C" int fn_00001010(int value) { return value; }\n'
                             'extern "C" int fn_00001038() { return 2; }\n')
        self.assertFalse(any(result["matched"] for result in results.values()))
        self.assertIn(f"not emitted: {INC}", results["fn_00001038"]["reason"])

    def test_unbound_name_of_the_callee_stays_unresolved(self):
        self.rows["fn_00001010"]["bindings"] = {"fn_00001000": "0x00001000", INC: "0x00002000"}
        results = self.check(f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
                             f'extern "C" int fn_00001010(int value) {{ return {INC}(value); }}\n'
                             'extern "C" int fn_00001038() { return 2; }\n')
        self.assertFalse(results["fn_00001010"]["matched"])
        self.assertTrue(results["fn_00001038"]["matched"])

    def test_emitted_vtables_must_be_bound_read_only_data(self):
        self.rows["fn_00001038"] = row(0x1038, 12, self.ADDRESS, original_profile=DATA_PROFILE,
                                       data_bindings={VTABLE: "0x00003000"},
                                       data_relocations=[{"offset": 2, "type": 6, "symbol": VTABLE},
                                                         {"offset": 6, "type": 4, "symbol": VTABLE}])
        head = f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
        use = f'extern "C" const int* fn_00001038() {{ return {VTABLE}; }}\n'
        results = self.check(head + f'extern "C" const int {VTABLE}[2] = {{1, 2}};\n' + use)
        self.assertTrue(results["fn_00001000"]["matched"])
        self.assertTrue(results["fn_00001038"]["matched"], results["fn_00001038"].get("reason"))
        for vtable in (f'extern "C" int {VTABLE}[2] = {{1, 2}};\n',
                       f'extern "C" const int {VTABLE}[2] = {{1, 2}};\nextern "C" const int other[2] = {{1, 2}};\n',
                       f'extern "C" const int {VTABLE[:-1]}c[2] = {{1, 2}};\nextern const int {VTABLE}[2];\n'):
            with self.subTest(vtable=vtable):
                results = self.check(head + vtable + use)
                self.assertFalse(results["fn_00001000"]["matched"])
                self.assertIn("unverified allocated section", results["fn_00001000"]["reason"])


class ToolTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)

    def test_ci_selects_bound_rows_of_an_existing_unit(self):
        rows = {r["id"]: r for r in (bound(0x1000, INC), row(0x1008), row(0x1010, source="reconstructions/fn_00001010.cpp"))}
        base, head = self.root / "base", self.root / "head"
        for root in (base, head):
            project.write_manifest(root, {"schema_version": 1, "functions": list(rows.values())})
            subprocess.run(["git", "-C", str(root), "init", "-q"], check=True)
        (head / "src").mkdir()
        (head / UNIT).write_text("// methods\n")
        subprocess.run(["git", "-C", str(head), "add", "--all"], check=True)
        subprocess.run(["git", "-C", str(base), "add", "--all"], check=True)
        self.assertEqual([r["id"] for r in ci.inspect_candidate(base, head, rows)], ["fn_00001000"])

    def test_automerge_counts_bound_rows_only_for_new_units(self):
        rows = {r["id"]: r for r in (bound(0x1000, INC), row(0x1008))}

        def functions(content, declared, status):
            api = UnitApi(content, BODY.format(functions=declared), status)
            published = {UNIT} if status == "modified" else set()
            return [pull["functions"] for pull in automerge.candidates(api, rows, published, self.root)]

        (self.root / "src").mkdir()
        grown = b'extern "C" void fn_00001008() {}\n'
        self.assertEqual(functions(grown, "fn_00001000\nfn_00001008", "added"), [["fn_00001000", "fn_00001008"]])
        self.assertEqual(functions(grown, "fn_00001008", "added"), [])
        (self.root / UNIT).write_bytes(b"// methods\n")
        self.assertEqual(functions(b"// methods\n" + grown, "fn_00001008", "modified"), [["fn_00001008"]])
        self.assertEqual(functions(b"// methods\n" + grown, "fn_00001000\nfn_00001008", "modified"), [])

    def test_community_snapshot_counts_bound_rows(self):
        upstream = self.root / "upstream"
        (upstream / "config/functions").mkdir(parents=True)
        subprocess.run(["git", "-C", str(upstream), "init", "-q", "-b", "main"], check=True)
        (upstream / "config/functions/00000000.json").write_text(json.dumps({"functions": [bound(0x1000, INC), row(0x1008)]}))
        (upstream / UNIT).parent.mkdir()
        (upstream / UNIT).write_text("// methods\n")
        subprocess.run(["git", "-C", str(upstream), "add", "-A"], check=True)
        subprocess.run(["git", "-C", str(upstream), "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                        "commit", "-q", "-m", "snapshot"], check=True)
        (self.root / "local").mkdir()
        subprocess.run(["git", "-C", str(self.root / "local"), "init", "-q", "-b", "main"], check=True)
        _, _, completed = community.git_snapshot(str(upstream), "main", self.root / "local")
        self.assertEqual(completed, {UNIT + "#fn_00001000"})


if __name__ == "__main__":
    unittest.main()
