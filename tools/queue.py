#!/usr/bin/env python3
"""Complexity-ranked work queue for humans and AI agents."""
from __future__ import annotations

import argparse
from collections import defaultdict
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import progress  # noqa: E402


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--subsystem", help="Filter by switch_file or name prefix (e.g. KingSystem, Game, sead, uking::ai)")
    parser.add_argument("--named-only", action="store_true", help="Only show functions with known Switch/Wii U names")
    parser.add_argument("--min-size", type=int, default=8)
    parser.add_argument("--max-size", type=int, default=65536)
    parser.add_argument("--group-by-file", action="store_true", help="Rank by Switch source file / class")
    parser.add_argument("--limit", type=int, default=25)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args(argv)

    catalog = progress.load_catalog(ROOT)
    exports, _ = progress.scan_exports(ROOT)

    open_rows = []
    for addr, row in catalog.items():
        if addr in exports:
            continue
        if not (args.min_size <= row["size"] <= args.max_size):
            continue
        if args.named_only and not row["name"]:
            continue
        if args.subsystem:
            q = args.subsystem.lower()
            if q not in row["name"].lower() and q not in row["switch_file"].lower():
                continue
        open_rows.append(row)

    if args.group_by_file:
        groups: dict[str, list[dict]] = defaultdict(list)
        for r in open_rows:
            key = r["switch_file"] or r["unit_id"] or "unassigned"
            groups[key].append(r)
        ranked = sorted(
            (
                {
                    "file": k,
                    "open_functions": len(v),
                    "open_bytes": sum(x["size"] for x in v),
                    "max_fn_size": max(x["size"] for x in v),
                    "sample_addr": f"0x{v[0]['address']:08x}",
                }
                for k, v in groups.items()
            ),
            key=lambda g: (-g["open_bytes"], g["max_fn_size"]),
        )[: args.limit]
        if args.json:
            print(json.dumps(ranked, indent=2))
        else:
            for g in ranked:
                print(
                    f"{g['open_bytes']:7,d} B | {g['open_functions']:3d} fns (max {g['max_fn_size']:5d} B) | "
                    f"{g['sample_addr']} | {g['file']}"
                )
        return 0

    # Default ranking: named functions first, then moderate-to-high byte value
    open_rows.sort(key=lambda r: (0 if r["name"] else 1, r["size"], r["address"]))
    out = [
        {
            "address": f"0x{r['address']:08x}",
            "size": r["size"],
            "unit_id": r["unit_id"],
            "kind": r["kind"],
            "name": r["name"],
            "switch_file": r["switch_file"],
        }
        for r in open_rows[: args.limit]
    ]
    if args.json:
        print(json.dumps(out, indent=2))
    else:
        for r in out:
            nm = r["name"] or r["unit_id"]
            sf = f" [{r['switch_file']}]" if r["switch_file"] else ""
            print(f"{r['address']} | {r['size']:5d} B | {r['kind']:16s} | {nm}{sf}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
