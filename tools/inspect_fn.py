#!/usr/bin/env python3
"""Private local inspection helper: writes disassembly, export-annotated callees, Switch reference, and optional Ghidra C into .local/work/."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import progress  # noqa: E402

GHIDRA_BATCH_JAVA = r"""
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.SourceType;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileReader;
import java.io.FileWriter;
import java.nio.file.Files;

public class DecompileBatch extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            throw new IllegalArgumentException("Expected manifest path");
        }
        Memory mem = currentProgram.getMemory();
        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(currentProgram);
        try (BufferedReader br = new BufferedReader(new FileReader(args[0]))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty()) continue;
                String[] parts = line.split("\t");
                long addrVal = Long.parseUnsignedLong(parts[0], 16);
                String binPath = parts[1];
                String outPath = parts[2];
                byte[] bytes = Files.readAllBytes(new File(binPath).toPath());
                Address addr = toAddr(addrVal);
                String blkName = String.format("fn_%08x", addrVal);
                if (mem.getBlock(blkName) == null) {
                    mem.createInitializedBlock(blkName, addr, new FileInputStream(binPath), bytes.length, monitor, false)
                       .setExecute(true);
                }
                disassemble(addr);
                Function fn = getFunctionAt(addr);
                if (fn == null) {
                    fn = createFunction(addr, blkName);
                }
                if (fn == null) {
                    continue;
                }
                DecompileResults res = ifc.decompileFunction(fn, 30, monitor);
                if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    try (FileWriter fw = new FileWriter(outPath)) {
                        fw.write(res.getDecompiledFunction().getC());
                    }
                }
            }
        } finally {
            ifc.dispose();
        }
    }
}
"""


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


def annotate_decomp_symbols(
    c_text: str,
    catalog: dict[int, dict],
    export_details: dict[int, tuple[str, str]],
) -> str:
    def repl(match: re.Match[str]) -> str:
        raw_addr = int(match.group(1), 16)
        exp = export_details.get(raw_addr)
        info = catalog.get(raw_addr)
        if exp:
            return f"{match.group(0)} /* {exp[1]} @ {exp[0]} */"
        if info and info.get("name"):
            return f"{match.group(0)} /* {info['name']} */"
        return match.group(0)

    return re.sub(r"\b(?:FUN_|func_0x)([0-9a-fA-F]{8})\b", repl, c_text)


def run_ghidra_batch(
    jobs: list[tuple[int, bytes, Path]],
    catalog: dict[int, dict],
    export_details: dict[int, tuple[str, str]],
) -> None:
    if not jobs:
        return
    headless = shutil.which("analyzeHeadless")
    if not headless:
        print("Warning: analyzeHeadless not found on PATH; skipping Ghidra pseudocode.", file=sys.stderr)
        return
    with tempfile.TemporaryDirectory(prefix="botw_ghidra_") as tmp:
        tmp_dir = Path(tmp)
        proj_dir = tmp_dir / "proj"
        proj_dir.mkdir()
        script_dir = tmp_dir / "scripts"
        script_dir.mkdir()
        (script_dir / "DecompileBatch.java").write_text(GHIDRA_BATCH_JAVA)
        dummy_bin = tmp_dir / "dummy.bin"
        dummy_bin.write_bytes(b"\x60\x00\x00\x00")
        manifest_lines = []
        staged_outputs: list[tuple[Path, Path]] = []
        for addr, raw_bytes, out_path in jobs:
            bin_path = tmp_dir / f"fn_{addr:08x}.bin"
            bin_path.write_bytes(raw_bytes)
            staged_path = tmp_dir / f"fn_{addr:08x}.c"
            staged_outputs.append((staged_path, out_path))
            manifest_lines.append(f"{addr:08x}\t{bin_path}\t{staged_path}")
        manifest = tmp_dir / "manifest.tsv"
        manifest.write_text("\n".join(manifest_lines) + "\n")
        cmd = [
            headless,
            str(proj_dir),
            "botw_batch",
            "-import",
            str(dummy_bin),
            "-loader",
            "BinaryLoader",
            "-loader-baseAddr",
            "0x00001000",
            "-processor",
            "PowerPC:BE:32:default",
            "-noanalysis",
            "-scriptPath",
            str(script_dir),
            "-postScript",
            "DecompileBatch.java",
            str(manifest),
            "-deleteProject",
        ]
        p = subprocess.run(cmd, capture_output=True, text=True)
        if p.returncode != 0:
            print(f"Warning: analyzeHeadless exited with {p.returncode}", file=sys.stderr)
            if p.stderr:
                print(p.stderr[-800:], file=sys.stderr)
        for staged_path, out_path in staged_outputs:
            if staged_path.is_file():
                annotated = annotate_decomp_symbols(staged_path.read_text(), catalog, export_details)
                tmp_final = out_path.with_suffix(".c.tmp")
                tmp_final.write_text(annotated)
                tmp_final.replace(out_path)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("targets", nargs="+", help="Function address(es) (0xXXXXXXXX) or name substring(s)")
    parser.add_argument(
        "--ghidra",
        action="store_true",
        help="Cache Ghidra headless C pseudocode in .local/work/fn_XXXXXXXX/decomp.c",
    )
    parser.add_argument(
        "--force-ghidra",
        action="store_true",
        help="Regenerate cached Ghidra C pseudocode even if decomp.c already exists",
    )
    args = parser.parse_args(argv)

    cfg = json.loads((ROOT / ".local/config.json").read_text())
    catalog = progress.load_catalog(ROOT)
    export_details = progress.scan_export_details(ROOT)

    rows = []
    for target in args.targets:
        if target.lower().startswith("0x"):
            addr = int(target, 16)
            row = catalog.get(addr)
        else:
            q = target.lower()
            exact = [r for r in catalog.values() if r["name"].lower() == q]
            matches = exact if exact else [r for r in catalog.values() if q in r["name"].lower()]
            if len(matches) > 1:
                sample = ", ".join(f"0x{r['address']:08x} ({r['name']})" for r in matches[:5])
                print(
                    f"Warning: {len(matches)} matches for '{target}'; using first: {sample}",
                    file=sys.stderr,
                )
            row = matches[0] if matches else None
        if not row:
            print(f"Function not found: {target}", file=sys.stderr)
            return 1
        rows.append(row)

    secs = load_rpx_sections(Path(cfg["rpx"]))
    text = next(s for s in secs if s["name"] == ".text")

    results = []
    ghidra_jobs: list[tuple[int, bytes, Path]] = []
    pending_meta: list[tuple[Path, dict]] = []

    for row in rows:
        addr = row["address"]
        size = row["size"]
        off = addr - text["addr"]
        raw_bytes = text["data"][off : off + size]
        words = list(struct.unpack_from(f">{size // 4}I", text["data"], off))

        callees = []
        indirect_calls = []
        fn_end = addr + size
        for i, w in enumerate(words):
            pc = addr + i * 4
            if (w >> 26) == 18:
                lk = w & 1
                aa = (w >> 1) & 1
                li = w & 0x03FFFFFC
                if li & 0x02000000:
                    li -= 0x04000000
                t = (li if aa else (pc + li)) & 0xFFFFFFFF
                if (lk and t != pc + 4) or (not lk and not (addr <= t < fn_end)):
                    info = catalog.get(t)
                    entry = {
                        "pc": f"0x{pc:08x}",
                        "target": f"0x{t:08x}",
                        "kind": "bl" if lk else "tail",
                        "name": info["name"] if info else "",
                    }
                    exp = export_details.get(t)
                    if exp:
                        entry["exported_in"] = exp[0]
                        entry["symbol"] = exp[1]
                    callees.append(entry)
            elif w == 0x4E800421:
                indirect_calls.append({"pc": f"0x{pc:08x}", "kind": "bctrl"})
            elif w == 0x4E800420:
                indirect_calls.append({"pc": f"0x{pc:08x}", "kind": "bctr"})

        asm_lines = disassemble_words(words, addr)
        work_dir = ROOT / f".local/work/fn_{addr:08x}"
        work_dir.mkdir(parents=True, exist_ok=True)
        (work_dir / "disasm.s").write_text("\n".join(asm_lines) + "\n")

        decomp_path = work_dir / "decomp.c"
        if (args.ghidra or args.force_ghidra) and (args.force_ghidra or not decomp_path.is_file()):
            ghidra_jobs.append((addr, raw_bytes, decomp_path))

        meta = {
            "address": f"0x{addr:08x}",
            "size": size,
            "unit_id": row["unit_id"],
            "kind": row["kind"],
            "name": row["name"],
            "switch_file": row["switch_file"],
            "callees": callees,
        }
        if indirect_calls:
            meta["indirect_calls"] = indirect_calls
        sw_repo = cfg.get("switch_repo")
        if sw_repo and row["switch_file"]:
            sw_path = Path(sw_repo) / row["switch_file"]
            if sw_path.is_file():
                meta["switch_source_path"] = str(sw_path)
        pending_meta.append((work_dir, meta))

    if ghidra_jobs:
        run_ghidra_batch(ghidra_jobs, catalog, export_details)

    for work_dir, meta in pending_meta:
        decomp_path = work_dir / "decomp.c"
        if decomp_path.is_file():
            meta["decomp_c"] = str(decomp_path)
        (work_dir / "meta.json").write_text(json.dumps(meta, indent=2) + "\n")
        results.append({"work_dir": str(work_dir), **meta})

    if len(results) == 1:
        print(json.dumps(results[0], indent=2))
    else:
        print(json.dumps(results, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
