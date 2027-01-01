#!/usr/bin/env python3
"""Automated C++ mutation tester: injects deliberate 1-op bugs and confirms diff_runner catches them."""
from __future__ import annotations

import argparse
import json
import os
import platform
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from runner import run_shards

ROOT = Path(__file__).resolve().parents[1]
EXPORT_RE = re.compile(r"\bBOTW_EXPORT(?:_OVERLOAD)?\s*\(\s*(0x[0-9a-fA-F]+)\s*,")

MUTATION_RULES: list[tuple[str, str, str]] = [
    ("flip_eq", r"==", "!="),
    ("flip_ne", r"!=", "=="),
    ("flip_lt", r"(?<!<)<(?![<=])", "<="),
    ("flip_gt", r"(?<!>)(?:(?<=--)|(?<!-))>(?![>=])", ">="),
    ("flip_le", r"<=", "<"),
    ("flip_ge", r">=", ">"),
    ("flip_plus", r"(?<!\+)\+(?![+=])", "-"),
    ("flip_minus", r"(?<!-)-(?![->=])", "+"),
    ("flip_xor", r"\^(?!=)", "|"),
    ("flip_shl", r"<<(?!=)", ">>"),
    ("flip_shr", r">>(?!=)", "<<"),
    ("flip_and", r"&&", "||"),
    ("flip_or", r"\|\|", "&&"),
]


def lib_ext() -> str:
    return ".dylib" if platform.system() == "Darwin" else ".so"


_TEMPLATE_ARGS = re.compile(r"(?<=[a-zA-Z0-9_])<[^<>;{}]*>")
_NON_CODE = re.compile(r"""//.*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""")


def strip_block_comments(line: str, in_block_comment: bool) -> tuple[str, bool]:
    out: list[str] = []
    i = 0
    n = len(line)
    while i < n:
        if in_block_comment:
            end = line.find("*/", i)
            if end == -1:
                out.append(" " * (n - i))
                return "".join(out), True
            out.append(" " * (end + 2 - i))
            i = end + 2
            in_block_comment = False
            continue
        if line[i] in ('"', "'"):
            quote = line[i]
            j = i + 1
            while j < n and line[j] != quote:
                j += 2 if line[j] == "\\" else 1
            j = min(j + 1, n)
            out.append(line[i:j])
            i = j
            continue
        if line.startswith("//", i):
            out.append(line[i:])
            return "".join(out), False
        if line.startswith("/*", i):
            end = line.find("*/", i + 2)
            if end == -1:
                out.append(" " * (n - i))
                return "".join(out), True
            out.append(" " * (end + 2 - i))
            i = end + 2
            continue
        out.append(line[i])
        i += 1
    return "".join(out), False


def operator_candidates(line: str, in_block_comment: bool = False) -> str:
    """Mask non-operators while preserving source offsets, including nested template closers."""
    def mask(match: re.Match) -> str:
        return " " * len(match.group())

    cleaned, _ = strip_block_comments(line, in_block_comment)
    code = _NON_CODE.sub(mask, cleaned)
    while True:
        code, count = _TEMPLATE_ARGS.subn(mask, code)
        if not count:
            return code


def candidate_mutants(source: str, max_mutants: int) -> list[tuple[str, int, str]]:
    lines = source.splitlines(keepends=True)
    mutants: list[tuple[str, int, str]] = []
    in_body = 0
    # None keeps both branches of a condition unrelated to the selected layout.
    pp_stack: list[bool | None] = []
    in_export = False
    in_template = False
    in_block_comment = False
    for idx, line in enumerate(lines):
        cleaned_line, next_block_comment = strip_block_comments(line, in_block_comment)
        stripped = cleaned_line.strip()
        if stripped.startswith("#if"):
            guard = re.fullmatch(r"#if\s+(!?)\s*BOTW_(GUEST|NATIVE)_LAYOUT", stripped.split("//")[0].strip())
            active = (guard[2] == "GUEST") != bool(guard[1]) if guard else None
            pp_stack.append(active)
            in_block_comment = next_block_comment
            continue
        if stripped.startswith("#elif") and pp_stack:
            pp_stack[-1] = None
            in_block_comment = next_block_comment
            continue
        if stripped.startswith("#else") and pp_stack:
            if pp_stack[-1] is not None:
                pp_stack[-1] = not pp_stack[-1]
            in_block_comment = next_block_comment
            continue
        if stripped.startswith("#endif") and pp_stack:
            pp_stack.pop()
            in_block_comment = next_block_comment
            continue
        if False in pp_stack:
            in_block_comment = next_block_comment
            continue
        if in_export or stripped.startswith("BOTW_EXPORT"):
            in_export = ";" not in stripped
            in_block_comment = next_block_comment
            continue
        if in_template or stripped.startswith(("template ", "template<")):
            in_template = ">" not in stripped
            in_body += cleaned_line.count("{") - cleaned_line.count("}")
            in_block_comment = next_block_comment
            continue
        if stripped.startswith(("#", "//", "/*", "*", "BOTW_EXPORT", "BOTW_CHECK", "constexpr")):
            in_body += cleaned_line.count("{") - cleaned_line.count("}")
            in_block_comment = next_block_comment
            continue
        if in_body > 0 and stripped and not stripped.startswith(("namespace", "class", "struct", "public:", "private:", "protected:")):
            code = operator_candidates(line, in_block_comment)
            for mname, pat, repl in MUTATION_RULES:
                m = re.search(pat, code)
                if not m:
                    continue
                mutated_line = line[: m.start()] + repl + line[m.end() :]
                if mutated_line != line:
                    mutants.append((mname, idx, mutated_line))
                    break  # At most 1 mutant per source line to spread coverage evenly.
        in_body += cleaned_line.count("{") - cleaned_line.count("}")
        in_block_comment = next_block_comment
    if max_mutants <= 0:
        return []
    if len(mutants) > max_mutants:
        step = len(mutants) / max_mutants
        mutants = [mutants[int(i * step)] for i in range(max_mutants)]
    return [
        (kind, idx + 1, "".join(lines[:idx] + [line] + lines[idx + 1 :]))
        for kind, idx, line in mutants
    ]


def compile_single_lib(cpp_path: Path, out_lib: Path, dependencies: Path | None = None) -> bool:
    cxx = shutil.which("clang++") or shutil.which("c++")
    if not cxx:
        raise RuntimeError("No C++ compiler found")
    runtime_lib = ROOT / "build/guest/libbotw_runtime.a"
    inc_flags = [
        f"-I{ROOT / 'include'}",
        f"-I{ROOT / 'lib/sead/include'}",
        f"-I{ROOT / 'lib/agl/include'}",
        f"-I{ROOT / 'lib/gsys/include'}",
        f"-I{ROOT / 'lib/EventFlow/include'}",
        f"-I{ROOT / 'lib/xlink2/include'}",
        f"-I{ROOT / 'lib/hkStubs/include'}",
        f"-I{ROOT / 'src'}",
    ]
    cmd = [
        cxx, "-std=c++20", "-O1", "-fPIC", "-shared",
        "-DBOTW_NATIVE_LAYOUT=0", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks",
        *inc_flags,
        str(cpp_path),
        *([str(dependencies)] if dependencies else []),
        str(runtime_lib),
        "-o", str(out_lib),
    ]
    p = subprocess.run(cmd, capture_output=True, text=True, check=False)
    return p.returncode == 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--file", type=Path, action="append", required=True)
    parser.add_argument("--jobs", type=int, default=0, help="Workers for large mutation batches (0 = auto)")
    parser.add_argument("--timeout", type=float, default=300, help="Seconds per mutation shard (0 = unlimited)")
    parser.add_argument("--addr", help="Optional single address filter")
    parser.add_argument("--max-mutants", type=int, default=12, help="Max mutants per file (default 12)")
    parser.add_argument(
        "--iters", type=int, default=1000, help="Iterations per mutant (default 1000)"
    )
    parser.add_argument("--min-kill-rate", type=float, default=0.85, help="Minimum kill rate (default 0.85)")
    parser.add_argument("--trace", type=Path, help="Optional BOTWTRC1 replay trace file")
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args(argv)

    cfg = json.loads((ROOT / ".local/config.json").read_text())
    target = json.loads((ROOT / "config/target.json").read_text())
    runner = ROOT / "build/guest/tools/oracle/diff_runner"

    killed = 0
    survived = []
    skipped = 0
    runner_errors = []

    def run_isolated(mlib: Path, iterations: int) -> tuple[str, str]:
        cmd = [
            str(runner),
            "--rpx", cfg["rpx"],
            "--sha256", target["rpx_sha256"],
            "--lib", str(mlib),
            "--func-table", str(ROOT / "config/functions.tsv"),
            "--iters", str(iterations),
        ]
        cmd.extend(["--addrs-file", str(addresses)])
        if args.trace:
            cmd.extend(["--trace", str(args.trace.resolve())])
        jobs = max(1, args.jobs or min(4, os.cpu_count() or 1))
        if iterations * len(selected) < 16000:
            jobs = 1
        jobs = min(jobs, len(selected))
        try:
            results = run_shards(cmd, jobs, timeout=args.timeout or None)
        except RuntimeError as exc:
            return "error", str(exc)
        if len(results) != len(selected) or {int(r["address"], 16) for r in results} != selected:
            return "error", "runner export set differs from requested set"
        for result in results:
            if not result.get("passed", False):
                return "killed", f"mismatch at {result['address']}"
        return "survived", ""

    with tempfile.TemporaryDirectory(prefix="botw-mutate-") as tmp:
        tmp_dir = Path(tmp)
        addresses = tmp_dir / "exports.txt"
        dependencies = ROOT / "build/guest/libbotw_mutation_deps.a"
        subprocess.run(["cmake", "--build", str(ROOT / "build/guest"), "--target", "botw_mutation_deps"],
                       check=True, stdout=sys.stderr)
        # A concurrent rebuild can replace the archive between mutant links.
        snapshot = tmp_dir / dependencies.name
        try:
            os.link(dependencies, snapshot)
        except OSError:
            shutil.copyfile(dependencies, snapshot)
        dependencies = snapshot
        for fidx, fpath in enumerate(args.file):
            fpath = fpath.resolve()
            rel = fpath.relative_to(ROOT).as_posix()
            src = fpath.read_text(encoding="utf-8")
            cleaned = re.sub(r"//[^\n]*|/\*[\s\S]*?\*/", " ", src)
            selected = {int(a, 16) for a in EXPORT_RE.findall(cleaned)}
            if args.addr:
                selected.intersection_update({int(args.addr, 16)})
            if not selected:
                runner_errors.append({"file": rel, "stage": "no_matching_exports"})
                continue
            addresses.write_text("".join(f"0x{a:08x}\n" for a in sorted(selected)))
            base_cpp = tmp_dir / f"base_{fidx}.cpp"
            base_lib = tmp_dir / f"base_{fidx}{lib_ext()}"
            base_cpp.write_text(src, encoding="utf-8")
            if not compile_single_lib(base_cpp, base_lib, dependencies):
                runner_errors.append({"file": rel, "stage": "baseline_compile"})
                continue
            bstatus, berr = run_isolated(base_lib, args.iters)
            if bstatus != "survived":
                runner_errors.append({"file": rel, "stage": "baseline_run", "detail": berr or bstatus})
                continue

            mutants = candidate_mutants(src, args.max_mutants)
            for idx, (mname, line_no, msrc) in enumerate(mutants):
                mcpp = tmp_dir / f"mut_{fidx}_{idx}.cpp"
                mlib = tmp_dir / f"mut_{fidx}_{idx}{lib_ext()}"
                mcpp.write_text(msrc, encoding="utf-8")
                if not compile_single_lib(mcpp, mlib, dependencies):
                    skipped += 1
                    continue
                preview = min(16, args.iters) if len(selected) >= 16 else args.iters
                mstatus, merr = run_isolated(mlib, preview)
                if mstatus == "survived" and preview < args.iters:
                    mstatus, merr = run_isolated(mlib, args.iters)
                if mstatus == "killed":
                    killed += 1
                elif mstatus == "survived":
                    survived.append({"file": rel, "line": line_no, "kind": mname})
                else:
                    runner_errors.append({"file": rel, "line": line_no, "kind": mname, "detail": merr})

    total = killed + len(survived)
    if runner_errors:
        kill_rate = round(killed / total, 4) if total > 0 else None
        ok = False
    elif total == 0:
        kill_rate = None
        ok = skipped == 0
    else:
        kill_rate = round(killed / total, 4)
        ok = (killed / total) >= args.min_kill_rate
    report = {
        "ok": ok,
        "killed": killed,
        "survived": len(survived),
        "skipped_uncompilable": skipped,
        "runner_errors": len(runner_errors),
        "total": total,
        "kill_rate": kill_rate,
        "survivors": survived,
        "errors": runner_errors,
    }
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        kr_str = f"{kill_rate*100:.1f}%" if kill_rate is not None else "N/A"
        print(
            f"Mutation score: {killed}/{total} killed ({kr_str}), "
            f"{skipped} skipped, {len(runner_errors)} runner errors"
        )
        for s in survived:
            print(f"  SURVIVED: {s['file']}:{s['line']} ({s['kind']})")
        for e in runner_errors:
            print(f"  ERROR: {e}")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
