#!/usr/bin/env python3
"""Automated C++ mutation tester: injects deliberate 1-op bugs and confirms diff_runner catches them."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import platform
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
EXPORT_RE = re.compile(r"\bBOTW_EXPORT(?:_OVERLOAD)?\s*\(\s*(0x[0-9a-fA-F]+)\s*,")

MUTATION_RULES: list[tuple[str, str, str]] = [
    ("flip_eq", r"==", "!="),
    ("flip_ne", r"!=", "=="),
    ("flip_lt", r"(?<!<)<(?![<=])", "<="),
    ("flip_gt", r"(?<!>)>(?![>=])", ">="),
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


def candidate_mutants(source: str, max_mutants: int) -> list[tuple[str, int, str]]:
    lines = source.splitlines(keepends=True)
    mutants: list[tuple[str, int, str]] = []
    in_body = 0
    # Track #if BOTW_GUEST_LAYOUT ... #else ... #endif so we never waste mutant slots on
    # native-only #else branches that are not compiled under -DBOTW_NATIVE_LAYOUT=0.
    pp_stack: list[tuple[bool, bool]] = []  # (is_guest_guard, in_else)
    for idx, line in enumerate(lines):
        stripped = line.strip()
        if stripped.startswith("#if"):
            is_guest = "BOTW_GUEST_LAYOUT" in stripped and not stripped.startswith("#ifndef")
            pp_stack.append((is_guest, False))
            continue
        if stripped.startswith("#else"):
            if pp_stack:
                pp_stack[-1] = (pp_stack[-1][0], True)
            continue
        if stripped.startswith("#endif"):
            if pp_stack:
                pp_stack.pop()
            continue
        if any(is_g and in_e for is_g, in_e in pp_stack):
            continue
        if stripped.startswith(("#", "//", "/*", "*", "BOTW_EXPORT", "BOTW_CHECK", "constexpr")):
            in_body += line.count("{") - line.count("}")
            continue
        if in_body > 0 and stripped and not stripped.startswith(("namespace", "class", "struct", "public:", "private:", "protected:")):
            for mname, pat, repl in MUTATION_RULES:
                m = re.search(pat, line)
                if not m:
                    continue
                # Avoid mutating template angle brackets or header paths
                if mname in ("flip_lt", "flip_gt") and ("<" in line and ">" in line and ("static_cast" in line or "reinterpret_cast" in line or "be<" in line or "gptr<" in line or "call<" in line or "std::" in line)):
                    continue
                mutated_line = line[: m.start()] + repl + line[m.end() :]
                if mutated_line != line:
                    new_src = "".join(lines[:idx] + [mutated_line] + lines[idx + 1 :])
                    mutants.append((mname, idx + 1, new_src))
                    if len(mutants) >= max_mutants:
                        return mutants
                    break  # At most 1 mutant per source line to spread coverage evenly.
        in_body += line.count("{") - line.count("}")
    return mutants


def compile_single_lib(cpp_path: Path, out_lib: Path) -> bool:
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
        "-DBOTW_NATIVE_LAYOUT=0", "-fno-strict-aliasing",
        *inc_flags,
        str(cpp_path), str(runtime_lib),
        "-o", str(out_lib),
    ]
    p = subprocess.run(cmd, capture_output=True, text=True)
    return p.returncode == 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--file", type=Path, action="append", required=True)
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

    with tempfile.TemporaryDirectory(prefix="botw-mutate-") as tmp:
        tmp_dir = Path(tmp)
        for fpath in args.file:
            fpath = fpath.resolve()
            src = fpath.read_text(encoding="utf-8")
            mutants = candidate_mutants(src, args.max_mutants)
            for idx, (mname, line_no, msrc) in enumerate(mutants):
                mcpp = tmp_dir / f"mut_{idx}.cpp"
                mlib = tmp_dir / f"mut_{idx}{lib_ext()}"
                mcpp.write_text(msrc, encoding="utf-8")
                if not compile_single_lib(mcpp, mlib):
                    skipped += 1
                    continue
                cmd = [
                    str(runner),
                    "--rpx", cfg["rpx"],
                    "--sha256", target["rpx_sha256"],
                    "--lib", str(mlib),
                    "--func-table", str(ROOT / "config/functions.tsv"),
                    "--iters", str(args.iters),
                ]
                if args.addr:
                    cmd.extend(["--addr", args.addr])
                if args.trace:
                    cmd.extend(["--trace", str(args.trace.resolve())])
                p = subprocess.run(cmd, capture_output=True, text=True)
                if p.returncode != 0:
                    killed += 1
                else:
                    survived.append({"file": fpath.relative_to(ROOT).as_posix(), "line": line_no, "kind": mname})

    total = killed + len(survived)
    if total == 0 and skipped > 0:
        kill_rate = 0.0
        ok = False
    else:
        kill_rate = (killed / total) if total > 0 else 1.0
        ok = kill_rate >= args.min_kill_rate
    report = {
        "ok": ok,
        "killed": killed,
        "survived": len(survived),
        "skipped_uncompilable": skipped,
        "total": total,
        "kill_rate": round(kill_rate, 4),
        "survivors": survived,
    }
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print(f"Mutation score: {killed}/{total} killed ({kill_rate*100:.1f}%), {skipped} skipped")
        for s in survived:
            print(f"  SURVIVED: {s['file']}:{s['line']} ({s['kind']})")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
