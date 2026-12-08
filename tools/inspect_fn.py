#!/usr/bin/env python3
"""Private local inspection helper: writes disassembly, callees, strings and Switch reference into .local/work/."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import zlib

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import progress  # noqa: E402


def load_rpx_sections(rpx_path: Path):
    raw = rpx_path.read_bytes()
    shoff, _, _, _, shentsize, shnum, shstrndx = struct.unpack_from(">IIIHHHH", raw, 32)
    secs = []
    for i in range(shnum):
        name_off, typ, flags, addr, off, size, link, info, _, _ = struct.unpack_from(
            ">10I", raw, shoff + i * shentsize
        )
        data = b""
        if typ != 8 and size:
            chunk = raw[off : off + size]
            if flags & 0x08000000:
                usize = struct.unpack_from(">I", chunk, 0)[0]
                data = zlib.decompress(chunk[4:])
                size = usize
            else:
                data = chunk
        secs.append({"index": i, "name_off": name_off, "type": typ, "flags": flags, "addr": addr, "size": size, "link": link, "info": info, "data": data})
    shstr = secs[shstrndx]["data"]
    for s in secs:
        o = s["name_off"]
        s["name"] = shstr[o : shstr.index(b"\0", o)].decode("utf-8", "replace")
    return secs


def disassemble_words(words: list[int], base_addr: int) -> list[str]:
    objdump = shutil.which("llvm-objdump") or shutil.which("/opt/homebrew/opt/llvm/bin/llvm-objdump")
    if not objdump:
        return [f"0x{base_addr + i*4:08x}:  {w:08x}" for i, w in enumerate(words)]
    # Emit a tiny raw big-endian PPC binary and disassemble with llvm-objdump --disassemble-all -m powerpc
    mc = shutil.which("llvm-mc") or shutil.which("/opt/homebrew/opt/llvm/bin/llvm-mc")
    if mc:
        hex_in = "\n".join(
            f"0x{(w>>24)&0xFF:02x} 0x{(w>>16)&0xFF:02x} 0x{(w>>8)&0xFF:02x} 0x{w&0xFF:02x}"
            for w in words
        )
        p = subprocess.run(
            [mc, "-disassemble", "-triple=powerpc-unknown-eabi", "-mcpu=750"],
            input=hex_in,
            capture_output=True,
            text=True,
        )
        if p.returncode == 0:
            out = []
            lines = [l.strip() for l in p.stdout.splitlines() if l.strip() and not l.strip().startswith(".")]
            for i, w in enumerate(words):
                asm = lines[i] if i < len(lines) else f".long 0x{w:08x}"
                out.append(f"0x{base_addr + i*4:08x}:  {w:08x}    {asm}")
            return out
    return [f"0x{base_addr + i*4:08x}:  {w:08x}" for i, w in enumerate(words)]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", help="Function address (0xXXXXXXXX) or name substring")
    args = parser.parse_args(argv)

    cfg = json.loads((ROOT / ".local/config.json").read_text())
    catalog = progress.load_catalog(ROOT)

    if args.target.lower().startswith("0x"):
        addr = int(args.target, 16)
        row = catalog.get(addr)
    else:
        q = args.target.lower()
        row = next((r for r in catalog.values() if q in r["name"].lower()), None)
    if not row:
        print(f"Function not found: {args.target}", file=sys.stderr)
        return 1

    addr = row["address"]
    size = row["size"]
    secs = load_rpx_sections(Path(cfg["rpx"]))
    text = next(s for s in secs if s["name"] == ".text")
    off = addr - text["addr"]
    words = list(struct.unpack_from(f">{size // 4}I", text["data"], off))

    # Extract direct bl / branch callees
    callees = []
    for i, w in enumerate(words):
        pc = addr + i * 4
        if (w >> 26) == 18 and (w & 1):
            li = w & 0x03FFFFFC
            if li & 0x02000000:
                li -= 0x04000000
            t = (pc + li) & 0xFFFFFFFF
            if t != pc + 4:
                info = catalog.get(t)
                callees.append({"pc": f"0x{pc:08x}", "target": f"0x{t:08x}", "name": info["name"] if info else ""})

    asm_lines = disassemble_words(words, addr)
    work_dir = ROOT / f".local/work/fn_{addr:08x}"
    work_dir.mkdir(parents=True, exist_ok=True)
    (work_dir / "disasm.s").write_text("\n".join(asm_lines) + "\n")

    meta = {
        "address": f"0x{addr:08x}",
        "size": size,
        "unit_id": row["unit_id"],
        "kind": row["kind"],
        "name": row["name"],
        "switch_file": row["switch_file"],
        "callees": callees,
    }
    sw_repo = cfg.get("switch_repo")
    if sw_repo and row["switch_file"]:
        sw_path = Path(sw_repo) / row["switch_file"]
        if sw_path.is_file():
            meta["switch_source_path"] = str(sw_path)

    (work_dir / "meta.json").write_text(json.dumps(meta, indent=2) + "\n")
    print(json.dumps({"work_dir": str(work_dir), **meta}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
