#!/usr/bin/env python3
"""Build candidate C++ and run the Espresso PPC32 differential verification oracle (+ optional mutation testing)."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import platform
import re
import subprocess
import sys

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
            check=True,
        )
    subprocess.run(["cmake", "--build", str(build_dir)], cwd=ROOT, check=True)


def exports_in_file(path: Path) -> list[str]:
    text = path.read_text(encoding="utf-8", errors="replace")
    cleaned = re.sub(r"//[^\n]*|/\*[\s\S]*?\*/", " ", text)
    return [m.group(1).lower() for m in EXPORT_RE.finditer(cleaned)]


def changed_cpp_files(base: str) -> list[Path]:
    out = subprocess.check_output(
        ["git", "-C", str(ROOT), "diff", "--name-only", "--diff-filter=AM", base],
        text=True,
    )
    files = []
    for line in out.splitlines():
        p = ROOT / line.strip()
        if p.suffix == ".cpp" and (line.startswith("lib/") or line.startswith("src/")) and not line.startswith("src/runtime/"):
            files.append(p)
    return files


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--addr", help="Verify a single function address (e.g. 0x030c48dc)")
    parser.add_argument("--file", type=Path, action="append", default=[], help="Verify all BOTW_EXPORTs in file")
    parser.add_argument("--changed", metavar="BASE", help="Verify all changed .cpp files against git BASE")
    parser.add_argument("--iters", type=int, default=2000, help="Fuzz iterations per function (default 2000)")
    parser.add_argument("--min-coverage", type=float, default=0.75, help="Minimum instruction coverage ratio (default 0.75)")
    parser.add_argument("--allow-ulp", type=int, default=0, help="Allowed floating-point ULP tolerance (default 0)")
    parser.add_argument("--mutate", action="store_true", help="Run mutation testing on targeted files")
    parser.add_argument("--check-native", action="store_true", help="Also verify BOTW_NATIVE_LAYOUT=ON compiles")
    parser.add_argument("--no-build", action="store_true", help="Skip incremental cmake build")
    parser.add_argument("--json", action="store_true", help="Emit raw JSON report")
    args = parser.parse_args(argv)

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
    if args.changed:
        target_files.extend(changed_cpp_files(args.changed))

    filter_addrs: list[str] = []
    if args.addr:
        filter_addrs.append(args.addr.lower())
    for fpath in target_files:
        filter_addrs.extend(exports_in_file(fpath))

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
    ]

    all_results = []
    if filter_addrs:
        # Deduplicate while preserving order
        seen = set()
        for addr in filter_addrs:
            if addr in seen:
                continue
            seen.add(addr)
            proc = subprocess.run(base_cmd + ["--addr", addr], capture_output=True, text=True)
            if not proc.stdout.strip():
                print(proc.stderr, file=sys.stderr)
                return 1
            data = json.loads(proc.stdout)
            all_results.extend(data.get("results", []))
    else:
        proc = subprocess.run(base_cmd, capture_output=True, text=True)
        if not proc.stdout.strip():
            print(proc.stderr, file=sys.stderr)
            return 1
        data = json.loads(proc.stdout)
        all_results.extend(data.get("results", []))

    passed = 0
    failed = 0
    low_cov = 0
    for r in all_results:
        cov_ok = r["coverage"] >= args.min_coverage
        if r["passed"] and cov_ok:
            passed += 1
        else:
            if not r["passed"]:
                failed += 1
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
            mcmd = [sys.executable, str(ROOT / "tools/mutate.py"), "--json"]
            for mf in mut_files:
                mcmd.extend(["--file", str(mf)])
            if args.addr:
                mcmd.extend(["--addr", args.addr])
            mp = subprocess.run(mcmd, capture_output=True, text=True)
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
        for r in all_results:
            tag = "PASS" if r["passed"] else "FAIL"
            extra = f" — {r.get('reason', '')}" if not r["passed"] else ""
            print(
                f"[{tag}] {r['address']} {r['name']} ({r['size']} B, {r['signature']}) "
                f"{r['iters_passed']}/{r['iters_total']} iters, "
                f"cov {r['coverage']*100:.1f}% ({r['insns_covered']}/{r['insns_total']}), "
                f"{r['elapsed_ms']:.1f} ms{extra}"
            )
        if mutate_report is not None:
            print(
                f"Mutation testing: {mutate_report['killed']}/{mutate_report['total']} killed "
                f"({mutate_report['kill_rate']*100:.1f}%)"
            )
        print(f"Summary: {passed}/{len(all_results)} passed, {failed} failed, {low_cov} low-coverage")

    return 0 if (failed == 0 and low_cov == 0 and len(all_results) > 0) else 1


if __name__ == "__main__":
    raise SystemExit(main())
