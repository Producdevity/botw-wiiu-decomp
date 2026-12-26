#!/usr/bin/env python3
"""Scan BOTW_EXPORT registrations against config/functions.tsv and compute exact decomp progress."""
from __future__ import annotations

import argparse
from bisect import bisect_right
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


def _extract_export_symbol(cleaned: str, start_idx: int) -> str:
    """Extract the final argument (symbol expression) of BOTW_EXPORT*(addr, ..., expr)."""
    depth = 1
    i = start_idx
    n = len(cleaned)
    last_comma = start_idx - 1
    while i < n and depth > 0:
        ch = cleaned[i]
        if ch in "([<":
            depth += 1
        elif ch in ")]>":
            depth -= 1
            if depth == 0:
                break
        elif ch == "," and depth == 1:
            last_comma = i
        i += 1
    expr = cleaned[last_comma + 1 : i]
    return " ".join(expr.split())


def scan_export_details(root: Path = ROOT) -> dict[int, tuple[str, str]]:
    """Map exported Wii U address -> (relative .cpp path, registered symbol expression)."""
    details: dict[int, tuple[str, str]] = {}
    for base in (root / "lib", root / "src"):
        if not base.exists():
            continue
        for path in sorted(base.rglob("*.cpp")):
            rel = path.relative_to(root).as_posix()
            if rel.startswith("src/runtime/"):
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            cleaned = re.sub(r"//[^\n]*|/\*[\s\S]*?\*/", " ", text)
            for m in EXPORT_RE.finditer(cleaned):
                addr = int(m.group(1), 16)
                if addr not in details:
                    details[addr] = (rel, _extract_export_symbol(cleaned, m.end()))
    return details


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


def load_units(root: Path = ROOT) -> list[tuple[int, int]]:
    spans: list[tuple[int, int]] = []
    units_path = root / "config/units.tsv"
    if not units_path.is_file():
        return spans
    with units_path.open() as f:
        for row in csv.DictReader(f, delimiter="\t"):
            start = int(row["start"], 16)
            end = int(row["end"], 16)
            if end > start:
                spans.append((start, end))
    spans.sort()
    return spans


def _worst(row: list[float], side: float) -> float:
    total = sum(row)
    return max(max(row) * side * side / (total * total), total * total / (side * side * min(row)))


def _squarify(
    sizes: list[int], x: float, y: float, w: float, h: float
) -> list[tuple[float, float, float, float]]:
    if not sizes or w <= 0 or h <= 0:
        return []
    total = sum(sizes)
    if total <= 0:
        return []
    scale = w * h / total
    areas = [s * scale for s in sizes]
    rects: list[tuple[float, float, float, float]] = []
    idx = 0
    while idx < len(areas):
        side = min(w, h)
        row = [areas[idx]]
        idx += 1
        while idx < len(areas) and _worst(row + [areas[idx]], side) <= _worst(row, side):
            row.append(areas[idx])
            idx += 1
        span = sum(row) / side
        offset = 0.0
        for area in row:
            if w >= h:
                rects.append((x, y + offset, span, area / span))
            else:
                rects.append((x + offset, y, area / span, span))
            offset += area / span
        if w >= h:
            x, w = x + span, w - span
        else:
            y, h = y + span, h - span
    return rects


def _box_path(x: float, y: float, w: float, h: float) -> str:
    return f"M{x:.1f} {y:.1f}h{w:.1f}v{h:.1f}h{-w:.1f}z"


def write_progress_map(
    path: Path,
    target: dict,
    catalog: dict[int, dict],
    exports: dict[int, list[str]],
    units: list[tuple[int, int]],
) -> None:
    """Render a squarified treemap of .text coverage by 1 MiB region and inferred source unit."""
    region_size = 1 << 20
    block_size = 1 << 15
    width = 1000
    header_h = 56
    map_h = 460
    legend_h = 36
    total_h = header_h + map_h + legend_h
    states_spec = (
        ("decompiled", "#2ea043", "Decompiled"),
        ("named", "#1f6feb", "Named"),
        ("remaining", "#21262d", "Remaining .text"),
    )

    # Build contiguous tile layout over .text from units + 32 KiB fallback blocks.
    layout: list[tuple[int, int]] = []

    def add_blocks(cursor: int, stop: int) -> None:
        while cursor < stop:
            end = min(stop, cursor - (cursor % block_size) + block_size)
            layout.append((cursor, end))
            cursor = end

    for sec in target["text"]:
        sec_start = int(sec["address"], 16)
        sec_end = sec_start + int(sec["size"])
        cursor = sec_start
        for u_start, u_end in units:
            if u_end <= sec_start or u_start >= sec_end:
                continue
            cs = max(u_start, cursor)
            ce = min(u_end, sec_end)
            if ce <= cs:
                continue
            add_blocks(cursor, cs)
            layout.append((cs, ce))
            cursor = ce
        add_blocks(cursor, sec_end)

    starts = [s for s, _ in layout]
    tile_counts: dict[int, dict[str, int]] = {
        s: {"decompiled": 0, "named": 0, "remaining": e - s} for s, e in layout
    }

    def mark_span(start: int, end: int, state: str) -> None:
        idx = bisect_right(starts, start) - 1
        cur = start
        while cur < end and 0 <= idx < len(layout):
            ts, te = layout[idx]
            if cur >= te:
                idx += 1
                continue
            stop = min(end, te)
            delta = stop - cur
            c = tile_counts[ts]
            take = min(delta, c["remaining"])
            c[state] += take
            c["remaining"] -= take
            cur = stop
            idx += 1

    prev_end = 0
    for addr in sorted(catalog):
        rec = catalog[addr]
        sz = rec["size"]
        start = max(addr, prev_end)
        end = addr + sz
        if end <= start:
            continue
        prev_end = end
        if addr in exports:
            mark_span(start, end, "decompiled")
        elif rec["name"]:
            mark_span(start, end, "named")

    totals = {k: sum(c[k] for c in tile_counts.values()) for k, _, _ in states_spec}
    whole = sum(totals.values()) or 1
    done_fns = sum(1 for a in exports if a in catalog)
    done_pct = totals["decompiled"] / whole * 100.0
    named_pct = totals["named"] / whole * 100.0
    done_mb = totals["decompiled"] / 1_000_000.0
    total_mb = whole / 1_000_000.0

    regions: dict[int, list[int]] = {}
    for ts in starts:
        regions.setdefault(ts - (ts % region_size), []).append(ts)
    region_keys = sorted(regions)
    region_sizes = [sum(sum(tile_counts[t].values()) for t in regions[rk]) for rk in region_keys]

    fills: dict[str, list[str]] = {k: [] for k, _, _ in states_spec}
    tile_outlines: list[str] = []
    region_outlines: list[str] = []

    for rk, (rx, ry, rw, rh) in zip(
        region_keys, _squarify(region_sizes, 0.0, float(header_h), float(width), float(map_h))
    ):
        members = regions[rk]
        msizes = [sum(tile_counts[t].values()) for t in members]
        for tile, (bx, by, bw, bh) in zip(
            members, _squarify(msizes, rx + 1.0, ry + 1.0, max(rw - 2.0, 0.1), max(rh - 2.0, 0.1))
        ):
            nonzero = sorted(
                ((cnt, st) for st, cnt in tile_counts[tile].items() if cnt > 0),
                key=lambda item: -item[0],
            )
            for (_, st), rect in zip(nonzero, _squarify([cnt for cnt, _ in nonzero], bx, by, bw, bh)):
                fills[st].append(_box_path(*rect))
            if bw * bh >= 9.0:
                tile_outlines.append(_box_path(bx, by, bw, bh))
        region_outlines.append(_box_path(rx, ry, rw, rh))

    bar_x = 12
    bar_w = width - 24
    done_w = bar_w * (totals["decompiled"] / whole)
    named_w = bar_w * (totals["named"] / whole)

    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{total_h}" '
        f'viewBox="0 0 {width} {total_h}" role="img" aria-label="Decompilation coverage map">',
        "<title>U-King.rpx .text coverage map</title>",
        f'<rect width="{width}" height="{total_h}" rx="6" fill="#0d1117"/>',
        '<g font-family="-apple-system,BlinkMacSystemFont,Segoe UI,Helvetica,Arial,sans-serif">',
        f'<text x="12" y="24" font-size="14" font-weight="600" fill="#e6edf3">'
        f"U-King.rpx (.text): {done_pct:.2f}% decompiled</text>",
        f'<text x="{width - 12}" y="24" text-anchor="end" font-size="13" fill="#8b949e">'
        f"{done_fns:,} / {len(catalog):,} functions · {done_mb:.2f} / {total_mb:.2f} MB</text>",
        f'<rect x="{bar_x}" y="34" width="{bar_w}" height="10" rx="5" fill="#21262d"/>',
    ]
    if done_w > 0:
        parts.append(
            f'<rect x="{bar_x}" y="34" width="{max(done_w, 2.0):.1f}" height="10" rx="5" fill="#2ea043"/>'
        )
    if named_w > 0:
        parts.append(
            f'<rect x="{bar_x + done_w:.1f}" y="34" width="{named_w:.1f}" height="10" fill="#1f6feb"/>'
        )
    parts.append("</g>")

    for st, color, _ in states_spec:
        if fills[st]:
            parts.append(f'<path fill="{color}" d="{"".join(fills[st])}"/>')
    parts.append(f'<path fill="none" stroke="#0d1117" stroke-width="0.6" d="{"".join(tile_outlines)}"/>')
    parts.append(f'<path fill="none" stroke="#0d1117" stroke-width="2" d="{"".join(region_outlines)}"/>')

    lx = 12
    ly = header_h + map_h
    parts.append(
        '<g font-family="-apple-system,BlinkMacSystemFont,Segoe UI,Helvetica,Arial,sans-serif" '
        'font-size="12.5" fill="#c9d1d9">'
    )
    for st, color, label in states_spec:
        pct_s = f"{totals[st] / whole * 100.0:.2f}%"
        text = f"{label}: {pct_s}"
        parts.append(f'<rect x="{lx}" y="{ly + 12}" width="12" height="12" rx="2" fill="{color}"/>')
        parts.append(f'<text x="{lx + 18}" y="{ly + 22}">{text}</text>')
        lx += 18 + int(len(text) * 7.4) + 26
    parts.append("</g></svg>\n")
    path.write_text("".join(parts), encoding="utf-8")


def _badge_color(pct: float) -> str:
    if pct >= 95.0:
        return "#4c1"
    if pct >= 80.0:
        return "#97ca00"
    if pct >= 60.0:
        return "#a4a61d"
    if pct >= 40.0:
        return "#dfb317"
    if pct >= 20.0:
        return "#fe7d37"
    return "#e05d44"


def write_badge(path: Path, label: str, pct: float) -> None:
    value = f"{pct:.2f}%"
    label_w = max(68, int(len(label) * 6.8) + 16)
    value_w = max(56, int(len(value) * 6.8) + 14)
    total_w = label_w + value_w
    color = _badge_color(pct)
    svg = (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{total_w}" height="20">'
        f'<rect width="{label_w}" height="20" rx="3" fill="#555"/>'
        f'<rect x="{label_w}" width="{value_w}" height="20" rx="3" fill="{color}"/>'
        '<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,sans-serif" font-size="11">'
        f'<text x="{label_w / 2:.1f}" y="14">{label}</text>'
        f'<text x="{label_w + value_w / 2:.1f}" y="14">{value}</text>'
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
    fn_pct = (done_fns / len(catalog) * 100.0) if catalog else 0.0
    report = {
        "text_bytes": text_bytes,
        "catalog_functions": len(catalog),
        "catalog_bytes": sum(r["size"] for r in catalog.values()),
        "decompiled_functions": done_fns,
        "decompiled_functions_percent": round(fn_pct, 4),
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
        write_badge(args.write_progress / "progress.svg", "progress", pct)
        write_badge(args.write_progress / "fn-progress.svg", "functions", fn_pct)
        write_progress_map(
            args.write_progress / "progress-map.svg", target, catalog, exports, load_units(ROOT)
        )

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
