"""Local contributor commands and public hash verification."""
import argparse
from difflib import unified_diff
import hashlib
import os
import json
from pathlib import Path
import shutil
import subprocess
import sys

from concurrent.futures import ThreadPoolExecutor

from . import compiler, private_storage, sources, symbols
from .game_input import resolve_game
from .context import write_context
from .draft import write_draft
from .disassembly import disassemble
from .elf import SHN_UNDEF, STT_FUNC, parse_object
from .matching import compare_function, compare_function_hash, compare_function_set
from .project import ROOT, compilation_members, functions, local_config, read_json, write_json
from .rpx import check_vtables, load, reference_bytes


def emit(value):
    print(json.dumps(value, indent=2, sort_keys=True))


def resolution_bindings(row: dict, references: dict) -> dict[str, int]:
    """Callee names a row may reference: its bindings, plus the mangled symbol each bound row defines.

    A name that would resolve to two addresses is dropped, so a reference to it fails as unresolved.
    """
    names, ambiguous = {}, set()
    for key, value in row.get("bindings", {}).items():
        address = int(value, 16)
        bound = references.get(key)
        aliases = [key]
        if bound is not None and bound["symbol"] != key and int(bound["address"], 16) == address:
            aliases.append(bound["symbol"])
        for name in aliases:
            if names.setdefault(name, address) != address:
                ambiguous.add(name)
    return {name: address for name, address in names.items() if name not in ambiguous}


def verify(row: dict, cxx: str, root: Path = ROOT, image=None, source: Path | None = None,
           references: dict | None = None, *, diffs: dict | None = None) -> dict:
    if sources.is_unit_source(row["source"]):
        return verify_unit([row], cxx, root, image, source, references, diffs=diffs)[0]
    attempts = []
    for profile in compiler.profiles(row):
        differences = None if diffs is None else {}
        result = verify_profile(row, cxx, root, image, source, profile, references, differences)
        if differences:
            diffs[profile] = differences
        if result.get("matched"):
            return result
        attempts.append(result)
    return {**attempts[-1], "attempts": attempts} if len(attempts) > 1 else attempts[0]


def verify_profile(row: dict, cxx: str, root: Path, image, source: Path | None, profile: str,
                   references: dict | None = None, differences: dict | None = None) -> dict:
    source = source or root / row["source"]
    result = {"function": row["id"], "compiler_profile": profile}
    if not source.is_file():
        return {**result, "status": "unimplemented", "matched": False}
    try:
        diagnostic = {} if differences is None else {"differences": differences}
        if row.get("compile_with"):
            members = compilation_members(row, functions(root) if references is None else references)
            paths = [source if member["id"] == row["id"] else root / member["source"] for member in members]
            obj = compiler.compile_sources(cxx, paths, root / "include", profile)
            originals = None if image is None else {member["symbol"]: reference_bytes(image, member) for member in members}
            group = compare_function_set(obj, members, originals, **diagnostic)
            compared = next((item for item in group["results"] if item["symbol"] == row["symbol"]),
                            {"matched": False, "status": "rejected", "reason": group["reason"]})
            return {**result, **compared, "compiler": compiler.identity(cxx, profile),
                    "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
                    "compilation_set": [member["id"] for member in members],
                    "supporting_source_sha256": {member["id"]: hashlib.sha256(path.read_bytes()).hexdigest()
                                                 for member, path in zip(members, paths)},
                    "supporting_checks": [item for item in group["results"] if item["symbol"] != row["symbol"]]}
        obj = compiler.compile_source(cxx, source, root / "include", profile)
        address = int(row["address"], 16)
        bindings = resolution_bindings(row, references or {})
        data_bindings = {key: int(value, 16) for key, value in row.get("data_bindings", {}).items()}
        if image is not None:
            original = reference_bytes(image, row)
            if hashlib.sha256(original).hexdigest() != row["sha256"]:
                raise ValueError("reference manifest disagrees with supplied RPX")
            compared = compare_function(obj, row["symbol"], original, address, bindings, data_bindings=data_bindings, data_relocations=row.get("data_relocations", []),
                                        import_relocations=row.get("import_relocations"),
                                        code_relocations=row.get("code_relocations"), **diagnostic)
        else:
            compared = compare_function_hash(obj, row["symbol"], row["sha256"], row["size"], address, bindings, data_bindings=data_bindings, data_relocations=row.get("data_relocations", []),
                                        import_relocations=row.get("import_relocations"),
                                        code_relocations=row.get("code_relocations"))
        return {**result, **compared, "compiler": compiler.identity(cxx, profile),
                "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest()}
    except (ValueError, OSError, subprocess.TimeoutExpired) as error:
        return {**result, "status": "rejected", "matched": False, "reason": str(error)}


def verify_unit(selected: list[dict], cxx: str, root: Path = ROOT, image=None, source: Path | None = None,
                references: dict | None = None, *, diffs: dict | None = None) -> list[dict]:
    """Compile a unit file once per needed profile and check each selected row by its symbol.

    Every explicit `fn_` definition and every bound mangled symbol is placed at its original
    address, so calls between them resolve; a row only matches under one of its own allowed profiles.
    """
    unit = selected[0]["source"]
    if any(row["source"] != unit for row in selected):
        raise ValueError("verify_unit needs rows from one source")
    references = functions(root) if references is None else references
    unit_rows = [row for row in references.values() if row["source"] == unit]
    path = source or root / unit
    results = {}
    pending = []
    if not path.is_file():
        defined = set()
    else:
        try:
            compiler.check_source(path)
            defined = sources.unit_definitions(unit, path.read_text(encoding="utf-8"), unit_rows,
                                               sources.header_reader(root / "include"))
        except (ValueError, OSError) as error:
            return [{"function": row["id"], "compiler_profile": compiler.profiles(row)[0],
                     "status": "rejected", "matched": False, "reason": str(error)} for row in selected]
    members = [references[key] for key in sorted(defined) if key in references
               and references[key]["source"] == unit]
    foreign = sorted(defined - {member["id"] for member in members})
    for row in selected:
        if row["id"] not in defined:
            results[row["id"]] = {"function": row["id"], "compiler_profile": compiler.profiles(row)[0],
                                  "status": "unimplemented", "matched": False}
        elif foreign:
            results[row["id"]] = {"function": row["id"], "compiler_profile": compiler.profiles(row)[0],
                                  "status": "rejected", "matched": False,
                                  "reason": "unit defines functions assigned to other sources: " + ", ".join(foreign)}
        else:
            pending.append(row)
    # A bound row the unit does not emit is unimplemented; one whose status is matched must be emitted.
    scope = {member["symbol"]: {"address": int(member["address"], 16), "size": None,
                                "required": not sources.binds_symbol(member) or member["status"] == "matched"}
             for member in members}
    vtables = {name: {**entry, "address": int(row["data_bindings"][name], 16)}
               for row in unit_rows for name, entry in row.get("vtables", {}).items()}
    if image is not None:
        for row in unit_rows:
            check_vtables(image, row)
    order = []
    for row in pending:
        order.extend(profile for profile in compiler.profiles(row) if profile not in order)
    attempts = {row["id"]: [] for row in pending}
    for profile in order:
        wanted = [row for row in pending if row["id"] not in results and profile in compiler.profiles(row)]
        if not wanted:
            continue
        differences = None if diffs is None else {}
        try:
            obj = compiler.compile_source(cxx, path, root / "include", profile)
            common = {"compiler": compiler.identity(cxx, profile),
                      "source_sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
                      "unit_source": unit, "unit_functions": len(members)}
            compared = {}
            emitted = {symbol.name for symbol in parse_object(obj).symbols
                       if symbol.type == STT_FUNC and symbol.section_index != SHN_UNDEF}
            for row in wanted:
                if row["symbol"] not in emitted and not scope[row["symbol"]]["required"]:
                    compared[row["id"]] = {"status": "unimplemented", "matched": False,
                                           "reason": f"not emitted: {row['symbol']}"}
                    continue
                bindings = resolution_bindings(row, references)
                options = {"vtables": vtables, "data_bindings": {key: int(value, 16) for key, value in row.get("data_bindings", {}).items()},
                           "data_relocations": row.get("data_relocations", []),
                           "import_relocations": row.get("import_relocations"),
                           "code_relocations": row.get("code_relocations"), "function_scope": scope}
                address = int(row["address"], 16)
                if image is not None:
                    original = reference_bytes(image, row)
                    if hashlib.sha256(original).hexdigest() != row["sha256"]:
                        raise ValueError("reference manifest disagrees with supplied RPX")
                    diagnostic = {} if differences is None else {"differences": differences}
                    compared[row["id"]] = compare_function(obj, row["symbol"], original, address, bindings,
                                                           **options, **diagnostic)
                else:
                    compared[row["id"]] = compare_function_hash(obj, row["symbol"], row["sha256"], row["size"],
                                                                address, bindings, **options)
        except (ValueError, OSError, subprocess.TimeoutExpired) as error:
            common = {}
            compared = {row["id"]: {"status": "rejected", "matched": False, "reason": str(error)} for row in wanted}
        if differences:
            diffs[profile] = differences
        for row in wanted:
            result = {"function": row["id"], "compiler_profile": profile, **compared[row["id"]], **common}
            if result.get("matched"):
                results[row["id"]] = result
            else:
                attempts[row["id"]].append(result)
    for row in pending:
        if row["id"] not in results:
            tried = attempts[row["id"]]
            results[row["id"]] = {**tried[-1], "attempts": tried} if len(tried) > 1 else tried[0]
    return [results[row["id"]] for row in selected]


def verify_many(selected: list[dict], cxx: str, root: Path = ROOT, image=None,
                references: dict | None = None, workers: int = 1) -> list[dict]:
    """Verify rows in order; rows that share a unit file compile together."""
    groups: dict[str, list[dict]] = {}
    tasks = []
    for row in selected:
        if sources.is_unit_source(row["source"]):
            if row["source"] not in groups:
                groups[row["source"]] = []
                tasks.append(groups[row["source"]])
            groups[row["source"]].append(row)
        else:
            tasks.append([row])

    def run(task):
        if sources.is_unit_source(task[0]["source"]):
            return verify_unit(task, cxx, root, image, references=references)
        return [verify(task[0], cxx, root=root, image=image, references=references)]

    with ThreadPoolExecutor(max_workers=max(1, workers)) as pool:
        found = {row["id"]: result for task, batch in zip(tasks, pool.map(run, tasks))
                 for row, result in zip(task, batch)}
    return [found[row["id"]] for row in selected]


def write_diffs(root: Path, function: str, diffs: dict, rows: dict) -> list[str]:
    if not diffs:
        return []
    parts = (".local", "diffs", function)
    paths = []
    with private_storage.directory(root, parts) as directory:
        for stale in os.listdir(directory):
            if stale.endswith(".diff"):
                os.unlink(stale, dir_fd=directory)
        for profile, differences in diffs.items():
            for symbol, (expected, actual) in differences.items():
                address = int(rows[symbol]["address"], 16)
                before = disassemble(expected, address, symbol).splitlines(keepends=True)
                after = disassemble(actual, address, symbol).splitlines(keepends=True)
                data = "".join(unified_diff(before, after, fromfile="original", tofile="relocated candidate"))
                filename = f"{symbol}-{profile}.diff"
                if not private_storage.create_file(directory, filename, data.encode("utf-8")):
                    raise ValueError("diff file already exists")
                paths.append(str(Path(*parts, filename)))
    return paths


DIAGNOSTIC_KEYS = ("compiler_profile", "status", "reason", "first_difference", "actual_size", "expected_size")


def compact_failure(result: dict) -> dict:
    attempts = result.get("attempts", [result])
    return {"function": result["function"],
            "attempts": [{key: attempt[key] for key in DIAGNOSTIC_KEYS if key in attempt} for attempt in attempts]}


def summary(rows: dict, results: list[dict], batches: dict | None = None) -> dict:
    matched = [r for r in results if r["matched"]]
    report = {"pilot_functions": len(rows), "implemented_functions": len(results),
              "matched_functions": len(matched),
              "matched_bytes": sum(rows[r["function"]]["size"] for r in matched),
              "pilot_bytes": sum(r["size"] for r in rows.values()),
              "scope": "pilot only; not whole-game completion", "results": results}
    if batches is not None:
        if (not isinstance(batches, dict) or batches.get("schema_version") != 1 or
                not isinstance(batches.get("batches"), list)):
            raise ValueError("unsupported batch catalog schema")
        batch_ids, assigned = set(), set()
        report["batches"] = []
        for batch in batches["batches"]:
            if not isinstance(batch, dict):
                raise ValueError("invalid batch entry")
            key, members = batch.get("id"), batch.get("functions")
            if (not isinstance(key, str) or not key or key in batch_ids or
                    not isinstance(members, list) or
                    any(not isinstance(member, str) or member not in rows for member in members) or
                    len(set(members)) != len(members) or assigned.intersection(members)):
                raise ValueError("invalid batch identifier or function membership")
            batch_ids.add(key)
            assigned.update(members)
            selected = [r for r in results if r["function"] in members]
            accepted = [r for r in selected if r["matched"]]
            report["batches"].append({
                "id": key, "functions": len(members),
                "bytes": sum(rows[member]["size"] for member in members),
                "checked_functions": len(selected),
                "checked_bytes": sum(rows[r["function"]]["size"] for r in selected),
                "matched_functions": len(accepted),
                "matched_bytes": sum(rows[r["function"]]["size"] for r in accepted),
                "scope": "checked and matched counts cover this invocation only; not whole-game completion",
            })
    return report


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    setup = commands.add_parser("setup", help="select your dump executable and configure a local compiler")
    setup.add_argument("--game", "--rpx", dest="rpx", metavar="PATH", type=Path, required=True,
                       help="Your own dump folder, .wua archive or U-King.rpx")
    setup.add_argument("--compiler")
    commands.add_parser("doctor", help="check original, compiler and reference manifest")
    commands.add_parser("list", help="list pilot tasks without requiring the game")
    packet = commands.add_parser("packet", help="prepare private context from your original")
    packet.add_argument("function")
    check = commands.add_parser("check", help="compile and compare reconstructed functions")
    check.add_argument("function", nargs="?")
    check.add_argument("--all", action="store_true")
    check.add_argument("--source", type=Path)
    check.add_argument("--hash-only", action="store_true", help="use public hashes; no RPX required")
    check.add_argument("--diff", action="store_true", help="save private instruction diffs for a single function")
    check.add_argument("--compiler")
    check.add_argument("--summary", action="store_true", help="print totals and failures; keep the full report in .local/last-check.json")
    progress = commands.add_parser("progress", help="rebuild implementations and report pilot matches")
    progress.add_argument("--compiler")
    progress.add_argument("--summary", action="store_true", help="print totals and failures; keep the full report in .local/last-check.json")
    args = parser.parse_args(argv)
    try:
        rows = functions()
        target = read_json(ROOT / "config/target.json")
        if args.command == "setup":
            game = resolve_game(args.rpx, ROOT, prepare=True, compiler=args.compiler)
            image = load(game.rpx, target["rpx_sha256"])
            for row in rows.values():
                if hashlib.sha256(reference_bytes(image, row)).hexdigest() != row["sha256"]:
                    raise ValueError(f"reference disagrees with original: {row['id']}")
                check_vtables(image, row)
            cxx = compiler.locate(args.compiler)
            identity = compiler.version(cxx)
            profiles = {p for r in rows.values() for p in compiler.profiles(r)}
            identities = {profile: compiler.identity(cxx, profile) for profile in sorted(profiles)}
            write_json(ROOT / ".local/config.json", {"rpx": str(game.rpx), "game": str(game.source),
                       "compiler": cxx, "compiler_version": identity})
            emit({"status": "configured", "target": target["id"], "rpx_sha256": image.sha256, "input": game.describe(),
                  "compilers": identities, "verified_reference_functions": len(rows)})
            return 0
        if args.command == "list":
            emit({"target": target["id"], "functions": list(rows.values())})
            return 0
        if args.command == "doctor":
            settings = local_config()
            image = load(Path(settings["rpx"]), target["rpx_sha256"])
            identity = compiler.version(settings["compiler"])
            profiles = {p for r in rows.values() for p in compiler.profiles(r)}
            identities = {profile: compiler.identity(settings["compiler"], profile) for profile in sorted(profiles)}
            for row in rows.values():
                if hashlib.sha256(reference_bytes(image, row)).hexdigest() != row["sha256"]:
                    raise ValueError(f"reference disagrees with original: {row['id']}")
                check_vtables(image, row)
            emit({"status": "ready", "target": target["id"], "compilers": identities,
                  "reference_functions": len(rows), "gh_available": shutil.which("gh") is not None,
                  "historical_ghs_version": "unconfirmed"})
            return 0
        if args.command == "packet":
            row = rows.get(args.function)
            if row is None:
                raise ValueError("unknown function")
            semantic_name = symbols.load(ROOT).get(args.function)
            settings = local_config()
            image = load(Path(settings["rpx"]), target["rpx_sha256"])
            data = reference_bytes(image, row)
            if hashlib.sha256(data).hexdigest() != row["sha256"]:
                raise ValueError("reference mismatch")
            path = ROOT / ".local/packets" / args.function
            path.mkdir(parents=True, exist_ok=True)
            (path / "original.bin").write_bytes(data)
            (path / "disassembly.txt").write_text(disassemble(data, int(row["address"], 16), row["symbol"]), encoding="utf-8")
            write_json(path / "task.json", {**row, "target": target["id"], "semantic_name": semantic_name,
                       "compiler_profiles": {p: compiler.flags(p) for p in compiler.profiles(row)},
                       "local_only": "Do not publish original.bin, disassembly or compiled objects.",
                       "source_guidance": "Use the exact exported symbol and preserve any pinned source_contract. Infer unpinned types from original caller and callee evidence."})
            write_context(ROOT, path, row, rows, image)
            drafted = write_draft(ROOT, path, row, rows, data)
            emit({"packet": str(path), "context": str(path / "context.json"),
                  "source": row["source"], "symbol": row["symbol"],
                  **({"draft": drafted} if drafted else {})})
            return 0
        hash_only = args.command == "progress" or args.hash_only
        diff_requested = getattr(args, "diff", False)
        if diff_requested and (args.all or hash_only or not args.function):
            raise ValueError("--diff requires one function and its local original bytes")
        settings = {} if hash_only else local_config()
        cxx = compiler.locate(args.compiler or settings.get("compiler"))
        identity = compiler.version(cxx)
        image = None if hash_only else load(Path(settings["rpx"]), target["rpx_sha256"])
        all_requested = args.command == "progress" or args.all
        if all_requested:
            if getattr(args, "function", None) or getattr(args, "source", None):
                raise ValueError("--all cannot be combined with a function or source override")
            published = sources.published(ROOT, rows)
            selected = [r for r in rows.values() if r["id"] in published]
        else:
            if not args.function or args.function not in rows:
                raise ValueError("select a function or --all")
            selected = [rows[args.function]]
        if not selected:
            raise ValueError("no reconstructed sources selected")
        batch_path = ROOT / "config/batches.json"
        batches = read_json(batch_path) if batch_path.is_file() else None
        diffs = {} if diff_requested else None
        if all_requested:
            results = verify_many(selected, cxx, root=ROOT, image=image, references=rows)
        else:
            results = [verify(selected[0], cxx, root=ROOT, image=image, source=getattr(args, "source", None),
                              references=rows, diffs=diffs)]
        profiles = {p for r in selected for p in compiler.profiles(r)}
        report = {"target": target["id"], "compilers": {p: compiler.identity(cxx, p) for p in sorted(profiles)},
                  "reference": "public SHA-256" if hash_only else "local original bytes", **summary(rows, results, batches)}
        if diff_requested:
            report["diffs"] = write_diffs(ROOT, args.function, diffs, rows)
        write_json(ROOT / ".local/last-check.json", report)
        if args.summary:
            emit({**{key: value for key, value in report.items() if key not in ("results", "batches", "compilers")},
                  "failures": [compact_failure(result) for result in results if not result["matched"]]})
        else:
            emit(report)
        return 0 if all(r["matched"] for r in results) else 1
    except (ValueError, KeyError, OSError, subprocess.TimeoutExpired) as error:
        emit({"status": "error", "reason": str(error)})
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
