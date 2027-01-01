#!/usr/bin/env python3
"""Build candidate C++ and run the Espresso PPC32 differential verification oracle (+ optional mutation testing)."""
from __future__ import annotations

import argparse
import json
import os
import platform
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from runner import run_shards
from verification_cases import write_cases
from worktree import changed_paths

ROOT = Path(__file__).resolve().parents[1]
EXPORT_RE = re.compile(r"\bBOTW_EXPORT(?:_OVERLOAD)?\s*\(\s*(0x[0-9a-fA-F]+)\s*,")


def lib_ext() -> str:
    return ".dylib" if platform.system() == "Darwin" else ".so"


def ensure_built(build_dir: Path, native: bool = False) -> None:
    if not (build_dir / "build.ninja").is_file():
        subprocess.run(
            [
                "cmake", "-B", str(build_dir), "-G", "Ninja",
                f"-DBOTW_NATIVE_LAYOUT={'ON' if native else 'OFF'}",
            ],
            cwd=ROOT,
            stdout=sys.stderr,
            check=True,
        )
    subprocess.run(["cmake", "--build", str(build_dir)], cwd=ROOT, stdout=sys.stderr, check=True)


def exports_in_file(path: Path) -> list[str]:
    text = path.read_text(encoding="utf-8", errors="replace")
    cleaned = re.sub(r"//[^\n]*|/\*[\s\S]*?\*/", " ", text)
    return [m.group(1).lower() for m in EXPORT_RE.finditer(cleaned)]


def changed_files(base: str) -> tuple[list[Path], list[Path]]:
    cpps: list[Path] = []
    headers: list[Path] = []
    for p in changed_paths(ROOT, base):
        rel = p.relative_to(ROOT).as_posix()
        if not rel.startswith(("lib/", "src/", "include/")) or rel.startswith("src/runtime/"):
            continue
        if p.suffix == ".cpp":
            cpps.append(p)
        elif p.suffix in (".h", ".hpp"):
            headers.append(p)
    return cpps, headers


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--addr", action="append", default=[], help="Verify an address (repeatable, e.g. 0x030c48dc)")
    parser.add_argument("--file", type=Path, action="append", default=[], help="Verify all BOTW_EXPORTs in file")
    parser.add_argument("--changed", metavar="BASE", help="Verify all changed .cpp files against git BASE")
    parser.add_argument("--callers", action="store_true", help="Also verify exported direct callers of the selected addresses")
    parser.add_argument("--iters", type=int, default=2000, help="Fuzz iterations per function (default 2000)")
    parser.add_argument("--min-coverage", type=float, default=0.75, help="Minimum instruction coverage ratio (default 0.75)")
    parser.add_argument("--allow-ulp", type=int, default=0, help="Allowed floating-point ULP tolerance (default 0)")
    parser.add_argument("--follow", choices=("all", "target", "none"), default="all", help="Follow all exports (all), only targeted file/addrs (target), or none (none)")
    parser.add_argument("--trace", type=Path, help="Optional BOTWTRC1 replay trace file (e.g. .local/traces/...)")
    parser.add_argument("--mutate", action="store_true", help="Run mutation testing on targeted files")
    parser.add_argument("--check-native", action="store_true", help="Also verify BOTW_NATIVE_LAYOUT=ON compiles")
    parser.add_argument("--no-build", action="store_true", help="Skip incremental cmake build")
    parser.add_argument("--jobs", type=int, default=0, help="Parallel diff_runner workers (0 = auto)")
    parser.add_argument("--verbose", action="store_true", help="Print every passing function even on large runs")
    parser.add_argument("--json", action="store_true", help="Emit raw JSON report")
    args = parser.parse_args(argv)

    if args.callers and not (args.file or args.addr or args.changed):
        parser.error("--callers requires an explicit selection")
    if args.mutate and len(args.addr) > 1:
        parser.error("mutation testing accepts at most one --addr filter. Use --file for batches")

    cfg_path = ROOT / ".local/config.json"
    if not cfg_path.is_file():
        print("ERROR: .local/config.json missing. Run: python3 tools/setup.py --game PATH", file=sys.stderr)
        return 2
    cfg = json.loads(cfg_path.read_text())
    target = json.loads((ROOT / "config/target.json").read_text())

    guest_build = ROOT / "build/guest"
    if not args.no_build:
        ensure_built(guest_build, native=False)
        if args.check_native:
            ensure_built(ROOT / "build/native", native=True)

    target_files: list[Path] = [p.resolve() for p in args.file]
    changed_headers: list[Path] = []
    if args.changed:
        changed_cpps, changed_headers = changed_files(args.changed)
        target_files.extend(changed_cpps)

    explicit_selection = bool(args.addr or args.file or args.changed)
    if args.mutate and args.addr and not target_files:
        print("ERROR: --mutate requires --file (or --changed with .cpp files); cannot mutate from --addr alone.", file=sys.stderr)
        return 2

    filter_addrs = [addr.lower() for addr in args.addr]
    for fpath in target_files:
        filter_addrs.extend(exports_in_file(fpath))

    if explicit_selection and not filter_addrs:
        if changed_headers:
            hdrs = ", ".join(h.relative_to(ROOT).as_posix() for h in changed_headers[:5])
            print(
                f"ERROR: --changed {args.changed} matched only header files ({hdrs}) and 0 .cpp exports; "
                "pass affected --file or --addr explicitly.",
                file=sys.stderr,
            )
        else:
            print("ERROR: target selection matched 0 BOTW_EXPORT addresses.", file=sys.stderr)
        return 2

    if args.callers:
        import progress
        from call_graph import load_graph

        graph = load_graph(ROOT, progress.load_catalog(), set(progress.scan_exports()[0]))
        selected = {int(addr, 16) for addr in filter_addrs}
        filter_addrs.extend(graph.impact(selected, details=True)["callers_to_reverify"])

    with tempfile.TemporaryDirectory(prefix="botw-verify-") as temp:
        args.mutation_trace = args.trace
        if not args.trace:
            trace = Path(temp) / "synthetic.btrc"
            if write_cases(trace, filter_addrs):
                args.trace = trace
                if args.mutate:
                    isolated = Path(temp) / "mutation.btrc"
                    if write_cases(isolated, filter_addrs, linked=False):
                        args.mutation_trace = isolated
        return run_verification(args, cfg, target, guest_build, filter_addrs, target_files)


def run_verification(args: argparse.Namespace, cfg: dict, target: dict, guest_build: Path,
                     filter_addrs: list[str], target_files: list[Path]) -> int:
    runner = guest_build / "tools/oracle/diff_runner"
    lib_path = guest_build / f"libbotw_decomp{lib_ext()}"

    base_cmd = [
        str(runner),
        "--rpx", cfg["rpx"],
        "--sha256", target["rpx_sha256"],
        "--lib", str(lib_path),
        "--func-table", str(ROOT / "config/functions.tsv"),
        "--iters", str(args.iters),
        "--allow-ulp", str(args.allow_ulp),
        "--follow", args.follow,
    ]
    if args.trace:
        base_cmd.extend(["--trace", str(args.trace.resolve())])

    all_results = []
    dedup_addrs: list[str] = []
    if filter_addrs:
        seen = set()
        for addr in filter_addrs:
            if addr not in seen:
                seen.add(addr)
                dedup_addrs.append(addr)

    cpu_n = min(os.cpu_count() or 1, 8)
    jobs = args.jobs if args.jobs > 0 else (1 if (len(dedup_addrs) > 0 and len(dedup_addrs) < 16) else cpu_n)
    if len(dedup_addrs) > 0:
        jobs = min(jobs, len(dedup_addrs))

    temp_addrs_path: Path | None = None
    try:
        extra_filter: list[str] = []
        if len(dedup_addrs) == 1:
            extra_filter = ["--addr", dedup_addrs[0]]
        elif len(dedup_addrs) > 1:
            with tempfile.NamedTemporaryFile("w", prefix="botw_addrs_", suffix=".txt", delete=False) as tf:
                temp_addrs_path = Path(tf.name)
                tf.write("\n".join(dedup_addrs) + "\n")
            extra_filter = ["--addrs-file", str(temp_addrs_path)]

        all_results = run_shards(base_cmd + extra_filter, jobs)
    except RuntimeError as exc:
        print(str(exc), file=sys.stderr)
        return 1
    finally:
        if temp_addrs_path is not None and temp_addrs_path.exists():
            temp_addrs_path.unlink(missing_ok=True)

    passed = 0
    failed = 0
    low_cov = 0
    returned_addrs = {r["address"].lower() for r in all_results if "address" in r}
    if len(returned_addrs) != len(all_results):
        print("ERROR: runner reported duplicate or unaddressed exports", file=sys.stderr)
        return 1
    if dedup_addrs and returned_addrs.difference(dedup_addrs):
        print("ERROR: runner returned unrequested exports", file=sys.stderr)
        return 1
    missing_addrs = [a for a in dedup_addrs if a not in returned_addrs]
    for ma in missing_addrs:
        failed += 1
        all_results.append(
            {
                "address": ma,
                "name": "<missing>",
                "signature": "",
                "size": 0,
                "passed": False,
                "iters_passed": 0,
                "iters_total": args.iters,
                "insns_covered": 0,
                "insns_total": 0,
                "coverage": 0.0,
                "elapsed_ms": 0.0,
                "reason": "requested address missing from compiled guest library exports",
            }
        )

    for r in all_results:
        if r.get("name") == "<missing>":
            continue
        cov_ok = r["coverage"] >= args.min_coverage
        completed_ok = r["iters_completed"] > 0
        if r["passed"] and cov_ok and completed_ok:
            passed += 1
        else:
            if not r["passed"]:
                failed += 1
            elif not completed_ok:
                failed += 1
                r["passed"] = False
                r["reason"] = (
                    f"all {r['iters_total']} iterations faulted or timed out (0 completed)"
                )
            else:
                low_cov += 1
                r["passed"] = False
                r["reason"] = f"coverage {r['coverage']:.2%} below threshold {args.min_coverage:.0%}"

    mutate_report = None
    if args.mutate and failed == 0 and low_cov == 0:
        mut_files = target_files if target_files else []
        if not mut_files and not args.addr:
            mut_files = sorted(
                p for base in (ROOT / "lib", ROOT / "src") if base.exists()
                for p in base.rglob("*.cpp")
                if not p.relative_to(ROOT).as_posix().startswith("src/runtime/")
            )
        if mut_files:
            mcmd = [sys.executable, str(ROOT / "tools/mutate.py"), "--json", "--jobs", str(args.jobs)]
            for mf in mut_files:
                mcmd.extend(["--file", str(mf)])
            if args.addr:
                mcmd.extend(["--addr", args.addr[0]])
            mutation_trace = getattr(args, "mutation_trace", None)
            if mutation_trace:
                mcmd.extend(["--trace", str(mutation_trace.resolve())])
            mp = subprocess.run(mcmd, capture_output=True, text=True, check=False)
            if mp.returncode and mp.stderr:
                print(mp.stderr.strip(), file=sys.stderr)
            if mp.stdout.strip():
                mutate_report = json.loads(mp.stdout)
            if mp.returncode != 0:
                failed += 1

    summary = {
        "passed": passed,
        "failed": failed,
        "low_coverage": low_cov,
        "total": len(all_results),
        "results": all_results,
    }
    if mutate_report is not None:
        summary["mutation"] = mutate_report

    if args.json:
        print(json.dumps(summary, indent=2))
    else:
        show_passes = args.verbose or len(all_results) <= 40
        for r in all_results:
            if r["passed"] and not show_passes:
                continue
            tag = "PASS" if r["passed"] else "FAIL"
            extra = f" — {r.get('reason', '')}" if not r["passed"] else ""
            timed_out = r.get("iters_timed_out", 0)
            unfinished = f" ({timed_out} hit the step limit)" if timed_out else ""
            print(
                f"[{tag}] {r['address']} {r['name']} ({r['size']} B, {r['signature']}) "
                f"{r['iters_passed']}/{r['iters_total']} iters{unfinished}, "
                f"cov {r['coverage']*100:.1f}% ({r['insns_covered']}/{r['insns_total']}), "
                f"{r['elapsed_ms']:.1f} ms{extra}"
            )
        if mutate_report is not None:
            kr = mutate_report.get("kill_rate")
            kr_str = f"{kr*100:.1f}%" if kr is not None else "N/A"
            print(
                f"Mutation testing: {mutate_report['killed']}/{mutate_report['total']} killed "
                f"({kr_str}), {mutate_report['survived']} survived, "
                f"{mutate_report['skipped_uncompilable']} skipped, "
                f"{mutate_report['runner_errors']} runner errors"
            )
        print(f"Summary: {passed}/{len(all_results)} passed, {failed} failed, {low_cov} low-coverage")

    return 0 if (failed == 0 and low_cov == 0 and len(all_results) > 0) else 1


if __name__ == "__main__":
    raise SystemExit(main())
