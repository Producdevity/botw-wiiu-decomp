#!/usr/bin/env python3
"""Scan BOTW_EXPORT registrations against config/functions.tsv and compute exact decomp progress."""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import csv
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
EXPORT_RE = re.compile(
    r"\bBOTW_EXPORT(?:_OVERLOAD)?\s*\(\s*(0x[0-9a-fA-F]+)\s*,",
    re.MULTILINE,
)


def load_catalog(root: Path = ROOT) -> dict[int, dict]:
    catalog: dict[int, dict] = {}
    with (root / "config/functions.tsv").open() as f:
        for row in csv.DictReader(f, delimiter="\t"):
            addr = int(row["address"], 16)
            catalog[addr] = {
                "address": addr,
                "size": int(row["size"]),
                "unit_id": row["unit_id"],
                "kind": row["kind"],
                "name": row["name"],
                "switch_file": row["switch_file"],
            }
    return catalog


def scan_exports(root: Path = ROOT) -> tuple[dict[int, list[str]], list[str]]:
    exports: dict[int, list[str]] = defaultdict(list)
    errors: list[str] = []
    for base in (root / "lib", root / "src"):
        if not base.exists():
            continue
        for path in sorted(base.rglob("*.cpp")):
            rel = path.relative_to(root).as_posix()
            if rel.startswith("src/runtime/"):
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            # Strip comments before scanning so commented-out macros do not count.
            cleaned = re.sub(r"//[^\n]*|/\*[\s\S]*?\*/", " ", text)
            for m in EXPORT_RE.finditer(cleaned):
                addr = int(m.group(1), 16)
                exports[addr].append(rel)
    return exports, errors


def subsystem_of(rel_path: str) -> str:
    parts = rel_path.split("/")
    if parts[0] == "lib" and len(parts) >= 2:
        return parts[1]
    if parts[0] == "src" and len(parts) >= 2:
        return parts[1]
    return "Other"


def write_badge(path: Path, pct: float) -> None:
    label = "decompiled"
    value = f"{pct:.2f}%"
    svg = (
        '<svg xmlns="http://www.w3.org/2000/svg" width="150" height="20">'
        '<rect width="84" height="20" rx="3" fill="#555"/>'
        '<rect x="84" width="66" height="20" rx="3" fill="#2ea44f"/>'
        '<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,sans-serif" font-size="11">'
        f'<text x="42" y="14">{label}</text>'
        f'<text x="117" y="14">{value}</text>'
        "</g></svg>\n"
    )
    path.write_text(svg)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Fail if any BOTW_EXPORT is unknown or duplicated")
    parser.add_argument("--json", action="store_true", help="Emit JSON report")
    parser.add_argument("--write-progress", type=Path, help="Write progress.json and badge SVG to directory")
    args = parser.parse_args(argv)

    target = json.loads((ROOT / "config/target.json").read_text())
    text_bytes = int(target["text"][0]["size"])
    catalog = load_catalog(ROOT)
    exports, _ = scan_exports(ROOT)

    issues: list[str] = []
    for addr, files in sorted(exports.items()):
        if len(files) > 1:
            issues.append(f"duplicate BOTW_EXPORT for 0x{addr:08x} in {', '.join(files)}")
        if addr not in catalog:
            issues.append(f"unknown BOTW_EXPORT address 0x{addr:08x} in {files[0]} (not in config/functions.tsv)")

    if args.check and issues:
        for msg in issues:
            print(f"ERROR: {msg}", file=sys.stderr)
        return 1

    done_bytes = 0
    done_fns = 0
    by_sub_bytes: Counter[str] = Counter()
    by_sub_fns: Counter[str] = Counter()
    size_buckets = [
        ("<=64 B", lambda s: s <= 64),
        ("65-255 B", lambda s: 65 <= s <= 255),
        ("256-1023 B", lambda s: 256 <= s < 1024),
        ("1-4 KB", lambda s: 1024 <= s < 4096),
        (">=4 KB", lambda s: s >= 4096),
    ]
    bucket_stats = {}
    for bname, pred in size_buckets:
        all_b = [r for r in catalog.values() if pred(r["size"])]
        done_b = [r for r in all_b if r["address"] in exports]
        bucket_stats[bname] = {
            "done_functions": len(done_b),
            "total_functions": len(all_b),
            "done_bytes": sum(r["size"] for r in done_b),
            "total_bytes": sum(r["size"] for r in all_b),
        }

    for addr, files in exports.items():
        if addr not in catalog:
            continue
        sz = catalog[addr]["size"]
        sub = subsystem_of(files[0])
        done_bytes += sz
        done_fns += 1
        by_sub_bytes[sub] += sz
        by_sub_fns[sub] += 1

    pct = (done_bytes / text_bytes * 100.0) if text_bytes else 0.0
    report = {
        "text_bytes": text_bytes,
        "catalog_functions": len(catalog),
        "catalog_bytes": sum(r["size"] for r in catalog.values()),
        "decompiled_functions": done_fns,
        "decompiled_bytes": done_bytes,
        "decompiled_percent": round(pct, 4),
        "subsystems": {
            k: {"functions": by_sub_fns[k], "bytes": by_sub_bytes[k]}
            for k in sorted(by_sub_bytes, key=lambda x: -by_sub_bytes[x])
        },
        "size_buckets": bucket_stats,
        "issues": issues,
    }

    if args.write_progress:
        args.write_progress.mkdir(parents=True, exist_ok=True)
        (args.write_progress / "progress.json").write_text(json.dumps(report, indent=2) + "\n")
        write_badge(args.write_progress / "progress.svg", pct)

    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print(
            f"Decompiled: {done_fns:,} / {len(catalog):,} functions | "
            f"{done_bytes:,} / {text_bytes:,} bytes ({pct:.3f}% of .text)"
        )
        for sub, info in report["subsystems"].items():
            print(f"  {sub:14s}: {info['functions']:6,d} fns, {info['bytes']:10,d} B")
        if issues:
            print(f"Issues ({len(issues)}):")
            for msg in issues[:10]:
                print(f"  - {msg}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
