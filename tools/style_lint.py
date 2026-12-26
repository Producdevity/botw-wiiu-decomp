#!/usr/bin/env python3
"""Fast CI style, hygiene, and safety lint gate."""
from __future__ import annotations

import argparse
from pathlib import Path
import re
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import progress  # noqa: E402

FORBIDDEN_CODE_RE = re.compile(
    r"\b(?:asm|__asm|__asm__|_Pragma|__pragma)\b|^\s*#\s*(?:embed|include_next|pragma(?!\s+once\b))\b",
    re.MULTILINE,
)
PLACEHOLDER_RE = re.compile(r"\b(?:var_r[0-9]{1,2}|arg[0-9]+|ObjectFields)\b")
DISASM_COMMENT_RE = re.compile(r"//\s*0x0[234][0-9a-fA-F]{6}:\s+[0-9a-fA-F]{8}\b")
ABI_CALL_ADDR_RE = re.compile(r"\bbotw::abi::(?:tail_)?call\s*<[^>]+>\s*\(\s*(0x[0-9a-fA-F]+)u?")
FORBIDDEN_EXTS = {".rpx", ".rpl", ".nso", ".wua", ".wud", ".wux", ".sav"}


def warn_newly_added_exported_abi_calls(base: str, cpp_files: list[Path]) -> None:
    if not cpp_files:
        return
    export_details = progress.scan_export_details(ROOT)
    rel_paths = [p.relative_to(ROOT).as_posix() for p in cpp_files]
    diff = subprocess.check_output(
        ["git", "-C", str(ROOT), "diff", "--unified=0", base, "--", *rel_paths],
        text=True,
    )
    cur_file = ""
    warnings = 0
    for line in diff.splitlines():
        if line.startswith("+++ b/"):
            cur_file = line[6:]
            continue
        if not line.startswith("+") or line.startswith("+++"):
            continue
        code = line[1:].split("//", 1)[0]
        for m in ABI_CALL_ADDR_RE.finditer(code):
            addr = int(m.group(1), 16)
            exp = export_details.get(addr)
            if not exp:
                continue
            exp_file, sym = exp
            if "::" not in sym or "fn_" in sym:
                continue
            warnings += 1
            if warnings <= 20:
                print(
                    f"STYLE NOTE: {cur_file} adds botw::abi::call(0x{addr:08x}) "
                    f"for already-exported {sym} ({exp_file}); prefer direct C++ call if accessible.",
                    file=sys.stderr,
                )
    if warnings > 20:
        print(f"STYLE NOTE: ... and {warnings - 20} more exported abi::call additions.", file=sys.stderr)


def candidate_files(base: str | None) -> list[Path]:
    if base:
        out = subprocess.check_output(
            ["git", "-C", str(ROOT), "diff", "--name-only", "--diff-filter=AM", base],
            text=True,
        )
        return [ROOT / line.strip() for line in out.splitlines() if line.strip()]
    out = subprocess.check_output(["git", "-C", str(ROOT), "ls-files"], text=True)
    return [ROOT / line.strip() for line in out.splitlines() if line.strip()]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", help="Lint only files added/modified since git BASE")
    parser.add_argument("--no-format", action="store_true", help="Skip clang-format check")
    args = parser.parse_args(argv)

    files = [p for p in candidate_files(args.base) if p.is_file()]
    errors: list[str] = []
    cpp_files: list[Path] = []

    for p in files:
        rel = p.relative_to(ROOT).as_posix()
        if rel.startswith(".local/") or rel.startswith(".agents/"):
            errors.append(f"private path must not be committed: {rel}")
        if p.suffix.lower() in FORBIDDEN_EXTS:
            errors.append(f"forbidden binary file: {rel}")
        if p.suffix in (".cpp", ".h") and (
            rel.startswith("lib/") or rel.startswith("src/") or rel.startswith("include/")
        ):
            cpp_files.append(p)
            text = p.read_text(encoding="utf-8", errors="replace")
            if DISASM_COMMENT_RE.search(text):
                errors.append(f"raw disassembly comment detected in {rel}")
            if not rel.startswith("include/botw/") and not rel.startswith("src/runtime/"):
                stripped = re.sub(r"//[^\n]*|/\*[\s\S]*?\*/", " ", text)
                if FORBIDDEN_CODE_RE.search(stripped):
                    errors.append(f"inline assembly or pragma forbidden in {rel}")
                if PLACEHOLDER_RE.search(stripped):
                    errors.append(f"placeholder identifier detected in {rel}")

    if not args.no_format and cpp_files:
        cf = shutil.which("clang-format")
        if not cf:
            errors.append("clang-format not found in PATH")
        else:
            batch_size = 250
            for start in range(0, len(cpp_files), batch_size):
                batch = cpp_files[start : start + batch_size]
                p = subprocess.run(
                    [cf, "--dry-run", "--Werror", *[str(x) for x in batch]],
                    cwd=ROOT,
                    capture_output=True,
                    text=True,
                )
                if p.returncode != 0:
                    errors.append("clang-format failed:\n" + p.stderr.strip())
                    break

    # Validate all BOTW_EXPORT addresses against config/functions.tsv
    rc = progress.main(["--check"])
    if rc != 0:
        errors.append("progress.py --check reported invalid or duplicate BOTW_EXPORT addresses")

    if errors:
        for e in errors:
            print(f"STYLE ERROR: {e}", file=sys.stderr)
        return 1

    if args.base and cpp_files:
        warn_newly_added_exported_abi_calls(args.base, cpp_files)

    print(f"style_lint: OK ({len(cpp_files)} C++ files checked)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
