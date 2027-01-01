#!/usr/bin/env python3
"""Complexity-ranked work queue for humans and AI agents."""
from __future__ import annotations

import argparse
import json
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import progress  # noqa: E402


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--subsystem", help="Filter by switch_file or name prefix (e.g. KingSystem, Game, sead, uking::ai)")
    parser.add_argument("--named-only", action="store_true", help="Only show functions with known Switch/Wii U names")
    parser.add_argument("--min-size", type=int, default=8)
    parser.add_argument("--max-size", type=int, default=65536)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--by-callers", action="store_true", help="Rank by distinct open direct callers (local RPX)")
    modes.add_argument("--impact-since", metavar="BASE", help="Analyze newly registered exports relative to a Git revision")
    modes.add_argument("--impact", nargs="+", metavar="TARGET", help="Analyze addresses or unit IDs together (local RPX, ignores queue filters)")
    modes.add_argument("--group-by-file", action="store_true", help="Rank by Switch source file / class")
    parser.add_argument("--limit", type=int, default=25)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args(argv)

    catalog = progress.load_catalog(ROOT)
    exports, _ = progress.scan_exports(ROOT)

    if args.by_callers or args.impact or args.impact_since:
        from call_graph import load_graph

        if args.impact_since:
            from worktree import added_exports

            targets = added_exports(ROOT, args.impact_since, exports) & catalog.keys()
            if not targets:
                parser.error("no new exports")
        elif args.impact:
            targets = set()
            for key in args.impact:
                if key.startswith("unit_"):
                    matches = {a for a, r in catalog.items() if r["unit_id"] == key}
                else:
                    try:
                        matches = {int(key, 16)} & catalog.keys()
                    except ValueError:
                        matches = set()
                if not matches:
                    parser.error(f"unknown address or unit: {key}")
                targets.update(matches - exports.keys())
            if not targets:
                parser.error("no open targets")
        try:
            graph = load_graph(ROOT, catalog, set(exports))
        except OSError:
            parser.error("cannot read local reference inputs. Run tools/setup.py first")
        if args.impact or args.impact_since:
            report = graph.impact(targets, details=args.json)
            report["added_targets" if args.impact_since else "open_targets"] = len(targets)
            if args.json:
                report["targets"] = [f"0x{a:08x}" for a in sorted(targets)]
            report["target_bytes"] = sum(catalog[a]["size"] for a in targets)
            print(json.dumps(report, indent=2) if args.json else " | ".join(
                f"{key}={value}" for key, value in report.items()
            ))
            return 0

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

    if args.by_callers:
        for row in open_rows:
            row.update(graph.impact({row["address"]}))
        open_rows.sort(key=lambda r: (-r["open_callers"], -r["caller_units"], r["address"]))
    else:
        open_rows.sort(key=lambda r: (0 if r["name"] else 1, r["size"], r["address"]))
    out = [dict(r, address=f"0x{r['address']:08x}") for r in open_rows[: args.limit]]
    if args.json:
        print(json.dumps(out, indent=2))
    else:
        for r in out:
            nm = r["name"] or r["unit_id"]
            sf = f" [{r['switch_file']}]" if r["switch_file"] else ""
            if args.by_callers:
                print(f"{r['open_callers']:5d} open callers | {r['caller_units']:4d} units | "
                      f"{r['exported_callers']:5d} exported callers | ", end="")
            print(f"{r['address']} | {r['size']:5d} B | {r['kind']:16s} | {nm}{sf}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
