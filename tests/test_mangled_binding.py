import hashlib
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
from botw_decomp.rpx import RpxError, check_vtables, parse, reference_bytes, vtable_bytes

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
# Declarations that name the bound methods, as a real unit's class header does.
MENTION = "namespace a { struct b { int inc(int); int get() const; }; }\n"


# Clang places relocated constants in writable .data.rel.ro; GHS keeps vtables read-only.
READ_ONLY = '__attribute__((section(".rodata.vt")))'


def vtable(data, **extra):
    return {"size": len(data), "sha256": hashlib.sha256(data).hexdigest(), **extra}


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
        entry = vtable(bytes(8), bindings={INC: "0x00001000", "fn_00004000": "0x00004000"})
        self.load(row(0x1000, 12, data_bindings={VTABLE: "0x00003000"}, vtables={VTABLE: entry}, **data))
        with self.assertRaisesRegex(ValueError, "conflicting vtable"):
            self.load(row(0x1000, 12, data_bindings={VTABLE: "0x00003000"}, vtables={VTABLE: entry}, **data),
                      row(0x1010, 12, data_bindings={VTABLE: "0x00003008"}, vtables={VTABLE: entry}, **data))
        with self.assertRaisesRegex(ValueError, "conflicting vtable"):
            self.load(row(0x1000, 12, data_bindings={VTABLE: "0x00003000"}, vtables={VTABLE: entry}, **data),
                      row(0x1010, 12, data_bindings={VTABLE: "0x00003000"},
                          vtables={VTABLE: vtable(bytes(16))}, **data))
        invalid = {
            "missing": None, "empty": {}, "extra": {VTABLE: entry, VTABLE + "c": entry},
            "unaligned size": {VTABLE: {**entry, "size": 6}}, "no hash": {VTABLE: {"size": 8}},
            "unknown field": {VTABLE: {**entry, "address": "0x00003000"}},
            "plain slot name": {VTABLE: {**entry, "bindings": {"helper": "0x00004000"}}},
            "wrong slot address": {VTABLE: {**entry, "bindings": {"fn_00004000": "0x00004004"}}},
            "unaligned slot": {VTABLE: {**entry, "bindings": {INC: "0x00004002"}}},
        }
        for name, entries in invalid.items():
            extra = {} if entries is None else {"vtables": entries}
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, "vtable"):
                self.load(row(0x1000, 12, data_bindings={VTABLE: "0x00003000"}, **extra, **data))


    def test_reference_compares_vtable_fields_by_destination(self):
        text = bytes.fromhex("000020044e800020")
        image = parse(make_cafe(text=text, relocations=[(0x1000, 1, "ro", 4)]))
        reference = {"address": "0x00001000", "size": 8, "original_profile": DATA_PROFILE,
                     "data_relocations": [{"offset": 0, "type": 1, "symbol": VTABLE}]}
        self.assertEqual(reference_bytes(image, {**reference, "data_bindings": {VTABLE: "0x00002004"}}), text)
        with self.assertRaises(RpxError):
            reference_bytes(image, {**reference, "data_bindings": {VTABLE: "0x00002000"}})

    def test_vtable_entries_are_checked_against_the_original(self):
        image = parse(make_cafe(text=bytes.fromhex("000020044e800020"), relocations=[(0x1000, 1, "ro", 4)]))
        start, size = 0x2000, 8
        original = vtable_bytes(image, start, size)
        reference = {"id": "fn_00001000", "data_bindings": {VTABLE: f"0x{start:08x}"}}
        check_vtables(image, {**reference, "vtables": {VTABLE: vtable(original)}})
        for entry in (vtable(bytes(size)), vtable(original + bytes(4)),
                      {"size": 4, "sha256": vtable(original)["sha256"]}):
            with self.subTest(entry=entry), self.assertRaisesRegex(RpxError, "vtable"):
                check_vtables(image, {**reference, "vtables": {VTABLE: entry}})


class SourceTests(unittest.TestCase):
    def test_bound_rows_are_defined_while_their_unit_exists(self):
        rows = {r["id"]: r for r in (bound(0x1000, INC), row(0x1008), row(0x1010), bound(0x1018, GET, source="src/other.cpp"))}
        text = 'extern "C" void fn_00001008() {}\n'
        self.assertEqual(sources.unit_definitions(UNIT, text, rows.values()), {"fn_00001008"})
        self.assertEqual(sources.unit_definitions(UNIT, '// inc\n"inc"\n' + text, rows.values()), {"fn_00001008"})
        self.assertEqual(sources.unit_definitions(UNIT, MENTION + text, rows.values()), {"fn_00001000", "fn_00001008"})
        self.assertEqual(sources.unit_definitions(UNIT, None, rows.values()), set())
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.assertEqual(sources.published(root, rows), set())
            (root / "src").mkdir()
            (root / UNIT).write_text('#include "botw/a/b.h"\n' + text)
            self.assertEqual(sources.published(root, rows), {"fn_00001008"})
            (root / "include/botw/a").mkdir(parents=True)
            (root / "include/botw/a/b.h").write_text('#include "botw/a/c.h"\n')
            (root / "include/botw/a/c.h").write_text(MENTION)
            self.assertEqual(sources.published(root, rows), {"fn_00001000", "fn_00001008"})

    def test_bound_names(self):
        cases = {INC: "inc", GET: "get", "__ct__Q2_1a1bFv": "b", "__dt__1bFv": "b", "__nw__FUi": "__nw",
                 "init___Q3_4ksys3snd25ListenerFixPositionActionFPQ4_4ksys3act2ai15InlineParamPack": "init_",
                 "__ct__Q3_4ksys3snd25ListenerFixPositionActionFRCQ5_4ksys3act2ai10ActionBase7InitArg":
                     "ListenerFixPositionAction", "fn_00001000": None, "__ct__Q2_1aFv": None}
        for symbol, name in cases.items():
            with self.subTest(symbol=symbol):
                self.assertEqual(sources.bound_name(symbol), name)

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
        other_section = Symbol(5, GET + "...2Fy.", 0, 8, 1, STT_FUNC, 0, 2)
        self.assertEqual(matching._ghs_local_aliases([local, alias, elsewhere, moved, other_section]), {2: GET})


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
        (self.root / UNIT).write_text(MENTION + text)
        return {result["function"]: result for result in
                cli.verify_unit(list(self.rows.values()), self.cxx, self.root, references=self.rows)}

    def test_bound_symbols_match_and_resolve_by_translated_name(self):
        results = self.check(f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
                             f'extern "C" int fn_00001010(int value) {{ return {INC}(value); }}\n'
                             'extern "C" int fn_00001038() { return 2; }\n')
        self.assertEqual({key: value["matched"] for key, value in results.items()},
                         {"fn_00001000": True, "fn_00001010": True, "fn_00001038": True})

    def test_only_matched_bound_symbols_must_be_emitted(self):
        text = ('extern "C" int fn_00001010(int value) { return value; }\n'
                'extern "C" int fn_00001038() { return 2; }\n')
        results = self.check(text)
        self.assertEqual(results["fn_00001000"]["status"], "unimplemented")
        self.assertTrue(results["fn_00001038"]["matched"])
        self.rows["fn_00001000"]["status"] = "matched"
        results = self.check(text)
        self.assertFalse(any(result["matched"] for result in results.values()))
        self.assertIn(f"not emitted: {INC}", results["fn_00001038"]["reason"])

    def test_unbound_name_of_the_callee_stays_unresolved(self):
        self.rows["fn_00001010"]["bindings"] = {"fn_00001000": "0x00001000", INC: "0x00002000"}
        results = self.check(f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
                             f'extern "C" int fn_00001010(int value) {{ return {INC}(value); }}\n'
                             'extern "C" int fn_00001038() { return 2; }\n')
        self.assertFalse(results["fn_00001010"]["matched"])
        self.assertTrue(results["fn_00001038"]["matched"])

    def use_vtable(self, entry):
        self.rows["fn_00001038"] = row(0x1038, 12, self.ADDRESS, original_profile=DATA_PROFILE,
                                       data_bindings={VTABLE: "0x00003000"}, vtables={VTABLE: entry},
                                       data_relocations=[{"offset": 2, "type": 6, "symbol": VTABLE},
                                                         {"offset": 6, "type": 4, "symbol": VTABLE}])

    def test_emitted_vtables_must_be_bound_read_only_data(self):
        self.use_vtable(vtable(bytes.fromhex("0000000100000002")))
        head = f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
        use = f'extern "C" const int* fn_00001038() {{ return {VTABLE}; }}\n'
        results = self.check(head + f'extern "C" const int {VTABLE}[2] = {{1, 2}};\n' + use)
        self.assertTrue(results["fn_00001000"]["matched"])
        self.assertTrue(results["fn_00001038"]["matched"], results["fn_00001038"].get("reason"))
        results = self.check(head + f'extern "C" const int {VTABLE}[2] = {{1, 3}};\n' + use)
        self.assertFalse(results["fn_00001000"]["matched"])
        self.assertIn(f"emitted vtable differs from the original: {VTABLE}", results["fn_00001000"]["reason"])
        results = self.check(head + f'extern "C" const int {VTABLE}[3] = {{1, 2, 0}};\n' + use)
        self.assertIn("unverified allocated section", results["fn_00001000"]["reason"])
        for text in (f'extern "C" int {VTABLE}[2] = {{1, 2}};\n',
                       f'extern "C" const int {VTABLE}[2] = {{1, 2}};\nextern "C" const int other[2] = {{1, 2}};\n',
                       f'extern "C" const int {VTABLE[:-1]}c[2] = {{1, 2}};\nextern const int {VTABLE}[2];\n'):
            with self.subTest(text=text):
                results = self.check(head + text + use)
                self.assertFalse(results["fn_00001000"]["matched"])
                self.assertIn("unverified allocated section", results["fn_00001000"]["reason"])

    def test_vtable_slots_resolve_only_through_verified_functions_and_slot_bindings(self):
        head = (f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
                'extern "C" int fn_00004000(int);\nextern "C" int helper(int);\n')
        use = f'extern "C" const void* fn_00001038() {{ return {VTABLE}; }}\n'

        def check(slot, entry):
            self.use_vtable(entry)
            text = f'extern "C" {READ_ONLY} int (*const {VTABLE}[2])(int) = {{0, {slot}}};\n'
            return self.check(head + text + use)

        verified = vtable(bytes.fromhex("0000000000001000"))
        results = check(INC, verified)
        self.assertTrue(results["fn_00001038"]["matched"], results["fn_00001038"].get("reason"))
        bound_slot = vtable(bytes.fromhex("0000000000004000"), bindings={"fn_00004000": "0x00004000"})
        self.assertTrue(check("fn_00004000", bound_slot)["fn_00001038"]["matched"])
        for slot, entry, reason in (("helper", verified, "unverified vtable slot: helper"),
                                    ("fn_00004000", verified, "unverified vtable slot: fn_00004000"),
                                    (INC, bound_slot, "emitted vtable differs")):
            with self.subTest(slot=slot, entry=entry):
                results = check(slot, entry)
                self.assertFalse(results["fn_00001038"]["matched"])
                self.assertIn(reason, results["fn_00001038"]["reason"])

    def test_code_must_reach_vtables_through_their_bound_symbol(self):
        # Source checks reject asm labels, so this compiles directly: the code refers to a local table
        # through its section symbol, bypassing the bound vtable symbol.
        source, obj = self.root / "local.cpp", self.root / "local.o"
        source.write_text(f'static const int table[2] __asm__("{VTABLE}") = {{1, 2}};\n'
                          'extern "C" const int* fn_00001038() { return table; }\n')
        subprocess.run([self.cxx, *compiler.FLAGS, "-c", str(source), "-o", str(obj)], check=True)
        relocations = [{"offset": 2, "type": 6, "symbol": VTABLE}, {"offset": 6, "type": 4, "symbol": VTABLE}]
        result = matching.compare_function_hash(
            obj.read_bytes(), "fn_00001038", hashlib.sha256(bytes.fromhex(self.ADDRESS)).hexdigest(), 12, 0x1038,
            {}, data_bindings={VTABLE: 0x3000}, data_relocations=relocations,
            function_scope={"fn_00001038": {"address": 0x1038, "size": None}},
            vtables={VTABLE: {**vtable(bytes.fromhex("0000000100000002")), "address": 0x3000}})
        self.assertFalse(result["matched"])
        self.assertIn("unaccounted reference to vtable data", result["reason"])

    def test_vtables_may_not_point_at_other_data(self):
        self.use_vtable(vtable(bytes(4)))
        other = VTABLE + "c"
        self.rows["fn_00001040"] = row(0x1040, 12, "3c600000386330084e800020", original_profile=DATA_PROFILE,
                                       data_bindings={other: "0x00003008"},
                                       vtables={other: vtable(bytes.fromhex("00003000"))},
                                       data_relocations=[{"offset": 2, "type": 6, "symbol": other},
                                                         {"offset": 6, "type": 4, "symbol": other}])
        results = self.check(f'extern "C" __attribute__((noinline)) int {INC}(int value) {{ return value + 1; }}\n'
                             f'extern "C" const int {VTABLE}[1] = {{0}};\n'
                             f'extern "C" {READ_ONLY} const void* const {other}[1] = {{{VTABLE}}};\n'
                             f'extern "C" const int* fn_00001038() {{ return {VTABLE}; }}\n'
                             f'extern "C" const void* const* fn_00001040() {{ return {other}; }}\n')
        self.assertFalse(results["fn_00001038"]["matched"])
        self.assertIn(f"unverified vtable slot: {VTABLE}", results["fn_00001038"]["reason"])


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
        (head / UNIT).write_text(MENTION)
        subprocess.run(["git", "-C", str(head), "add", "--all"], check=True)
        subprocess.run(["git", "-C", str(base), "add", "--all"], check=True)
        self.assertEqual([r["id"] for r in ci.inspect_candidate(base, head, rows)], ["fn_00001000"])
        (base / "src").mkdir()
        (base / UNIT).write_text(MENTION)
        subprocess.run(["git", "-C", str(base), "add", "--all"], check=True)
        (head / UNIT).write_text('extern "C" void fn_00001008() {}\n')
        with self.assertRaisesRegex(ci.VerificationError, "cannot be removed.*fn_00001000"):
            ci.inspect_candidate(base, head, rows)

    def test_automerge_counts_bound_rows_only_for_new_units(self):
        rows = {r["id"]: r for r in (bound(0x1000, INC), row(0x1008))}

        def functions(content, declared, status):
            api = UnitApi(content, BODY.format(functions=declared), status)
            published = {UNIT} if status == "modified" else set()
            return [pull["functions"] for pull in automerge.candidates(api, rows, published, self.root)]

        (self.root / "src").mkdir()
        grown = MENTION.encode() + b'extern "C" void fn_00001008() {}\n'
        self.assertEqual(functions(grown, "fn_00001000\nfn_00001008", "added"), [["fn_00001000", "fn_00001008"]])
        self.assertEqual(functions(grown, "fn_00001008", "added"), [])
        self.assertEqual(functions(grown[len(MENTION):], "fn_00001008", "added"), [["fn_00001008"]])
        (self.root / UNIT).write_bytes(MENTION.encode())
        self.assertEqual(functions(MENTION.encode() + grown, "fn_00001008", "modified"), [["fn_00001008"]])
        self.assertEqual(functions(MENTION.encode() + grown, "fn_00001000\nfn_00001008", "modified"), [])

    def test_automerge_reads_mentions_from_changed_headers(self):
        rows = {r["id"]: r for r in (bound(0x1000, INC), row(0x1008))}
        (self.root / "include/botw").mkdir(parents=True)
        (self.root / "include/botw/b.h").write_text("// empty\n")
        old = b'#include "botw/b.h"\n'
        new = old + b'extern "C" void fn_00001008() {}\n'
        self.assertEqual(automerge.unit_additions(UNIT, old, new, rows, self.root), {"fn_00001008"})
        header = {"include/botw/b.h": b"// empty\n" + MENTION.encode()}
        self.assertEqual(automerge.unit_additions(UNIT, old, new, rows, self.root, header),
                         {"fn_00001000", "fn_00001008"})

    def test_community_snapshot_counts_bound_rows(self):
        upstream = self.root / "upstream"
        (upstream / "config/functions").mkdir(parents=True)
        subprocess.run(["git", "-C", str(upstream), "init", "-q", "-b", "main"], check=True)
        (upstream / "config/functions/00000000.json").write_text(json.dumps({"functions": [bound(0x1000, INC), row(0x1008)]}))
        (upstream / UNIT).parent.mkdir()
        (upstream / "include/botw").mkdir(parents=True)
        (upstream / "include/botw/b.h").write_text(MENTION)
        (upstream / UNIT).write_text('#include "botw/b.h"\n')
        subprocess.run(["git", "-C", str(upstream), "add", "-A"], check=True)
        subprocess.run(["git", "-C", str(upstream), "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                        "commit", "-q", "-m", "snapshot"], check=True)
        (self.root / "local").mkdir()
        subprocess.run(["git", "-C", str(self.root / "local"), "init", "-q", "-b", "main"], check=True)
        _, _, completed = community.git_snapshot(str(upstream), "main", self.root / "local")
        self.assertEqual(completed, {UNIT + "#fn_00001000"})


if __name__ == "__main__":
    unittest.main()
