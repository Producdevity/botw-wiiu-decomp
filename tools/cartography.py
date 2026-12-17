#!/usr/bin/env python3
"""Read-only binary cartography and ISA/ABI census over the local U-King.rpx.

Produces aggregate MB budgets per subsystem/middleware bucket, classifies
uncataloged .text gaps, and measures ISA/ABI features relevant to oracle coverage.
Never emits raw RPX bytes or disassembly.
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import json
from pathlib import Path
import re
import struct
import sys
import zlib

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import progress  # noqa: E402

SHT_SYMTAB = 2
SHT_RELA = 4
SHT_NOBITS = 8
SHT_RPL_IMPORTS = 0x80000002
SHF_ALLOC = 2
SHF_EXECINSTR = 4
SHF_RPL_ZLIB = 0x08000000


def load_rpx(rpx_path: Path):
    raw = rpx_path.read_bytes()
    shoff, _, _, _, shentsize, shnum, shstrndx = struct.unpack_from(">IIIHHHH", raw, 32)
    secs = []
    for i in range(shnum):
        name_off, typ, flags, addr, off, size, link, info, _, _ = struct.unpack_from(
            ">10I", raw, shoff + i * shentsize
        )
        data = bytearray()
        if typ != SHT_NOBITS and size:
            chunk = raw[off : off + size]
            if flags & SHF_RPL_ZLIB:
                usize = struct.unpack_from(">I", chunk, 0)[0]
                data = bytearray(zlib.decompress(chunk[4:]))
                size = usize
            else:
                data = bytearray(chunk)
        secs.append(
            {
                "index": i,
                "name_off": name_off,
                "type": typ,
                "flags": flags,
                "addr": addr,
                "size": size,
                "link": link,
                "info": info,
                "data": data,
            }
        )
    shstr = bytes(secs[shstrndx]["data"])
    for s in secs:
        o = s["name_off"]
        s["name"] = shstr[o : shstr.index(b"\0", o)].decode("utf-8", "replace")

    symbols = []
    for s in secs:
        if s["type"] == SHT_SYMTAB and s["link"] < shnum:
            strtab = bytes(secs[s["link"]]["data"])
            buf = s["data"]
            for j in range(len(buf) // 16):
                st_name, st_val, st_size, st_info, _, st_shndx = struct.unpack_from(
                    ">IIIBBH", buf, j * 16
                )
                end = strtab.find(b"\0", st_name)
                nm = strtab[st_name:end].decode("utf-8", "replace") if end >= 0 else ""
                symbols.append((nm, st_val, st_size, st_info, st_shndx))
            break

    text_idx = next(s["index"] for s in secs if s["name"] == ".text" and (s["flags"] & SHF_EXECINSTR))
    text_import_calls: list[tuple[int, str]] = []

    for s in secs:
        if s["type"] != SHT_RELA or s["info"] >= shnum:
            continue
        tgt = secs[s["info"]]
        if not tgt["data"] or not (tgt["flags"] & SHF_ALLOC) or tgt["type"] == SHT_RPL_IMPORTS:
            continue
        taddr = tgt["addr"]
        tdata = tgt["data"]
        tlen = len(tdata)
        buf = s["data"]
        is_text_rela = s["info"] == text_idx
        for j in range(len(buf) // 12):
            off, rinfo, addend = struct.unpack_from(">IIi", buf, j * 12)
            rtype = rinfo & 0xFF
            sym_idx = rinfo >> 8
            if rtype == 0 or sym_idx >= len(symbols):
                continue
            nm, sval, _, _, shndx = symbols[sym_idx]
            if is_text_rela and 0 < shndx < shnum and secs[shndx]["type"] == SHT_RPL_IMPORTS:
                sname = secs[shndx]["name"]
                lib = sname.split("_", 1)[1] if "_" in sname else sname
                text_import_calls.append((off, lib))
            rel_off = off - taddr
            if rel_off < 0 or rel_off + 4 > tlen:
                continue
            val = (sval + addend) & 0xFFFFFFFF
            if rtype == 1:  # R_PPC_ADDR32
                struct.pack_into(">I", tdata, rel_off, val)
            elif rtype == 4:  # R_PPC_ADDR16_LO
                struct.pack_into(">H", tdata, rel_off, val & 0xFFFF)
            elif rtype == 5:  # R_PPC_ADDR16_HI
                struct.pack_into(">H", tdata, rel_off, (val >> 16) & 0xFFFF)
            elif rtype == 6:  # R_PPC_ADDR16_HA
                struct.pack_into(">H", tdata, rel_off, ((val + 0x8000) >> 16) & 0xFFFF)
            elif rtype == 10:  # R_PPC_REL24
                insn = struct.unpack_from(">I", tdata, rel_off)[0]
                delta = (val - off) & 0x03FFFFFC
                struct.pack_into(">I", tdata, rel_off, (insn & 0xFC000003) | delta)
            elif rtype == 11:  # R_PPC_REL14
                insn = struct.unpack_from(">I", tdata, rel_off)[0]
                delta = (val - off) & 0x0000FFFC
                struct.pack_into(">I", tdata, rel_off, (insn & 0xFFFF0003) | delta)
            elif rtype == 26:  # R_PPC_REL32
                struct.pack_into(">I", tdata, rel_off, (val - off) & 0xFFFFFFFF)
    return secs, text_import_calls


def extract_cstr(rodata_spans: list[tuple[int, int, bytes]], addr: int) -> str | None:
    for lo, hi, buf in rodata_spans:
        if lo <= addr < hi:
            off = addr - lo
            end = buf.find(b"\0", off, min(hi - lo, off + 192))
            if end <= off:
                return None
            raw = buf[off:end]
            if len(raw) < 3:
                return None
            if all(0x20 <= b <= 0x7E for b in raw):
                return raw.decode("ascii")
            return None
    return None


STRICT_PATTERNS: list[tuple[str, re.Pattern[str]]] = [
    ("Havok", re.compile(r"^(?:hk|hkp|hka|hknp|hkai|hkcd|hkb|hkgp|hkx)[A-Z][A-Za-z0-9_]{2,}$|Havok|hkBase|hkSerialize|hkCollide|hkDynamics")),
    ("sead", re.compile(r"\bsead::|sead/|ExpHeap|FrmHeap|UnitHeap|SeparateHeap|SafeString|SzsDecompressor|DirectResource|ArchiveRes|ControllerMgr|FileDevice")),
    ("agl", re.compile(r"\bagl::|agl/|agl_|ShaderProgram|TextureSampler|RenderBuffer|DrawContext|LightMap|UniformBlock|DisplayList")),
    ("gsys", re.compile(r"\bgsys::|gsys/|ModelScene|ModelUnit|Layer3D|SystemTask|ModelNW")),
    ("xlink2", re.compile(r"\bxlink2::|xlink2/|XLink|ResAssetCallTable|UserInstance[SE]Link")),
    ("EventFlow", re.compile(r"\bevfl::|EventFlow|Flowchart")),
    ("UI_eui_lyt", re.compile(r"\bnn::ui2d|\bnw::lyt|\beui::|bflyt|bflan|bflim")),
    ("Sound_aal", re.compile(r"\bnn::atk|\bnw::snd|\baal::|bfsar|bfstm|bfwav|SoundArchive")),
    ("VFX_eft", re.compile(r"\bnn::vfx|\bnw::eft|EmitterSet|Ptcl")),
    ("KingSystem", re.compile(r"\bksys::|KingSystem|BaseProc|ActorMgr|WorldMgr|MapMgr|GameData|ResourceMgr")),
    ("Game_uking", re.compile(r"\buking::|Enemy_|Weapon_|Armor_|Npc_|FldObj_|DgnObj_|CDungeon|MainField")),
    ("GHS_CRT_STL", re.compile(r"__ghs|__cxa|__vtbl|std::|bad_alloc|length_error|out_of_range|__eprintf")),
]


def classify_from_name(name: str, sw_file: str) -> str | None:
    blob = f"{name} {sw_file}"
    if not blob.strip():
        return None
    if "uking::" in blob or "src/Game/" in blob:
        return "Game_uking"
    if "ksys::" in blob or "KingSystem/" in blob:
        return "KingSystem"
    if "sead::" in blob or "sead/" in blob:
        return "sead"
    if "agl::" in blob or "agl/" in blob:
        return "agl"
    if "gsys::" in blob or "gsys/" in blob:
        return "gsys"
    if "xlink2::" in blob or "xlink2/" in blob:
        return "xlink2"
    if "evfl::" in blob or "EventFlow/" in blob:
        return "EventFlow"
    if "eui::" in blob or "ui2d" in blob or "lyt::" in blob:
        return "UI_eui_lyt"
    if "aal::" in blob or "atk::" in blob:
        return "Sound_aal"
    if re.search(r"\bhk[A-Z]|hkp[A-Z]|hka[A-Z]|hkai[A-Z]|hknp[A-Z]|hkStubs", blob):
        return "Havok"
    return None


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rpx", type=Path, help="Path to local U-King.rpx (default: .local/config.json)")
    parser.add_argument("--json", action="store_true", help="Emit JSON summary")
    args = parser.parse_args(argv)

    rpx_path = args.rpx
    if rpx_path is None:
        cfg = json.loads((ROOT / ".local/config.json").read_text())
        rpx_path = Path(cfg["rpx"])

    secs, text_import_calls = load_rpx(rpx_path)
    text_sec = next(s for s in secs if s["name"] == ".text" and (s["flags"] & SHF_EXECINSTR))
    text_addr = text_sec["addr"]
    text_data = bytes(text_sec["data"])
    text_size = len(text_data)

    rodata_spans = [
        (s["addr"], s["addr"] + len(s["data"]), bytes(s["data"]))
        for s in secs
        if (s["flags"] & SHF_ALLOC) and not (s["flags"] & SHF_EXECINSTR) and s["data"] and s["type"] != SHT_RPL_IMPORTS
    ]

    catalog = progress.load_catalog(ROOT)
    exports, _ = progress.scan_exports(ROOT)
    sorted_addrs = sorted(catalog)

    # 1. Analyze uncataloged .text gaps
    gap_pad_bytes = 0
    gap_code_bytes = 0
    gap_data_bytes = 0
    gap_code_blocks = 0
    cursor = text_addr
    for a in sorted_addrs:
        if a > cursor:
            g_off = cursor - text_addr
            g_len = a - cursor
            words = struct.unpack_from(f">{g_len // 4}I", text_data, g_off)
            if all(w in (0, 0x60000000) for w in words):
                gap_pad_bytes += g_len
            elif any(w in (0x4E800020, 0x7C0802A6) for w in words):
                gap_code_bytes += g_len
                gap_code_blocks += 1
            else:
                gap_data_bytes += g_len
        cursor = max(cursor, a + catalog[a]["size"])
    if text_addr + text_size > cursor:
        gap_pad_bytes += (text_addr + text_size) - cursor

    # Map import call sites to their containing unit_id
    unit_imports: dict[str, Counter[str]] = defaultdict(Counter)
    for off, lib in text_import_calls:
        idx = bisect_right(sorted_addrs, off) - 1
        if idx >= 0:
            fa = sorted_addrs[idx]
            if off < fa + catalog[fa]["size"]:
                unit_imports[catalog[fa]["unit_id"]][lib] += 1

    unit_funcs: dict[str, list[int]] = defaultdict(list)
    for a, rec in catalog.items():
        unit_funcs[rec["unit_id"]].append(a)

    unit_votes: dict[str, Counter[str]] = defaultdict(Counter)

    isa_fn_counts: Counter[str] = Counter()
    isa_fn_bytes: Counter[str] = Counter()
    unsupported_ops: Counter[str] = Counter()

    # Opcodes supported in tools/oracle/ppc_vm.cpp
    SUP_OP = {4, 7, 8, 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31,
              32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52,
              53, 54, 55, 56, 57, 59, 60, 61, 63}
    SUP_OP31_XO = {0, 4, 19, 20, 23, 24, 26, 28, 32, 54, 55, 60, 86, 87, 119, 124, 144, 150, 151,
                   183, 215, 246, 247, 278, 279, 284, 311, 316, 339, 343, 371, 375, 407, 412, 439,
                   444, 467, 476, 534, 535, 536, 567, 597, 598, 599, 631, 662, 663, 695, 725, 727,
                   759, 790, 792, 824, 854, 918, 922, 954, 982, 983, 1014}
    SUP_OP31_XO9 = {8, 10, 11, 40, 75, 104, 136, 138, 200, 202, 232, 234, 235, 266, 459, 491}
    SUP_OP19_XO = {0, 16, 33, 129, 150, 193, 225, 257, 289, 417, 449, 528}
    SUP_OP59_XO5 = {18, 20, 21, 22, 24, 25, 28, 29, 30, 31}
    SUP_OP63_XO10 = {0, 12, 14, 15, 32, 38, 40, 64, 70, 72, 134, 136, 264, 583, 711}
    SUP_OP63_XO5 = {18, 20, 21, 22, 23, 25, 26, 28, 29, 30, 31}
    SUP_OP4_XO5 = {10, 11, 12, 13, 14, 15, 18, 20, 21, 23, 24, 25, 26, 28, 29, 30, 31}
    SUP_OP4_XO10 = {0, 32, 40, 64, 72, 96, 136, 264, 528, 560, 592, 624}

    save_rest_targets: set[int] = set()
    for a, rec in catalog.items():
        if rec["size"] <= 80:
            off = a - text_addr
            if 0 <= off and off + rec["size"] <= text_size:
                w0 = struct.unpack_from(">I", text_data, off)[0]
                if ((w0 >> 16) & 31) == 11 and (w0 >> 26) in (32, 36, 50, 54) and 14 <= ((w0 >> 21) & 31) <= 31:
                    save_rest_targets.add(a)

    for a, rec in catalog.items():
        sz = rec["size"]
        uid = rec["unit_id"]
        c0 = classify_from_name(rec["name"], rec["switch_file"])
        if c0:
            unit_votes[uid][c0] += 5

        off = a - text_addr
        if off < 0 or off + sz > text_size or (sz & 3):
            continue
        words = struct.unpack_from(f">{sz // 4}I", text_data, off)
        hi_val = [0] * 32
        hi_valid = [False] * 32

        flags = set()
        for i, w in enumerate(words):
            pc = a + i * 4
            op = w >> 26
            rd = (w >> 21) & 31
            ra = (w >> 16) & 31

            if op not in SUP_OP:
                unsupported_ops[f"op{op}"] += 1
                flags.add("unsupported_insn")
            elif op == 31:
                xo = (w >> 1) & 1023
                xo9 = (w >> 1) & 511
                if xo not in SUP_OP31_XO and xo9 not in SUP_OP31_XO9:
                    unsupported_ops[f"op31_xo{xo}"] += 1
                    flags.add("unsupported_insn")
                if xo in (20, 150):
                    flags.add("atomic_lwarx_stwcx")
            elif op == 19:
                xo = (w >> 1) & 1023
                if xo not in SUP_OP19_XO:
                    unsupported_ops[f"op19_xo{xo}"] += 1
                    flags.add("unsupported_insn")
                if xo == 528 and (w & 1):
                    flags.add("indirect_bctrl")
            elif op == 59:
                xo5 = (w >> 1) & 31
                if xo5 not in SUP_OP59_XO5:
                    unsupported_ops[f"op59_xo{xo5}"] += 1
                    flags.add("unsupported_insn")
                if xo5 == 24:
                    flags.add("fres_frsqrte")
            elif op == 63:
                xo10 = (w >> 1) & 1023
                xo5 = (w >> 1) & 31
                if xo10 not in SUP_OP63_XO10 and xo5 not in SUP_OP63_XO5:
                    unsupported_ops[f"op63_xo{xo10}"] += 1
                    flags.add("unsupported_insn")
                if xo5 == 26:
                    flags.add("fres_frsqrte")
            elif op == 4:
                flags.add("paired_singles")
                xo5 = (w >> 1) & 31
                xo10 = (w >> 1) & 1023
                xo6 = (w >> 1) & 63
                if xo5 not in SUP_OP4_XO5 and xo10 not in SUP_OP4_XO10 and xo6 not in (6, 7, 38, 39):
                    unsupported_ops[f"op4_xo{xo10}"] += 1
                    flags.add("unsupported_insn")
                if xo5 in (24, 26):
                    flags.add("fres_frsqrte")

            if op in (56, 57, 60, 61):
                flags.add("paired_singles")
            if op in (46, 47):
                flags.add("lmw_stmw")
            if op in (14, 32, 34, 36, 38, 40, 42, 44, 48, 50, 52, 54) and ra in (2, 13):
                flags.add("sda_r2_r13")

            if op == 18:
                li = w & 0x03FFFFFC
                if li & 0x02000000:
                    li -= 0x04000000
                tgt = (pc + li) & 0xFFFFFFFF
                if tgt in save_rest_targets:
                    flags.add("out_of_line_save_rest")
                if tgt == 0x03F78708:
                    unit_votes[uid]["Havok"] += 20
                if w & 1:
                    for r in range(3, 13):
                        hi_valid[r] = False
            elif op == 15 and ra == 0:
                hi_val[rd] = (w & 0xFFFF) << 16
                hi_valid[rd] = True
            elif op == 14 and ra != 0 and hi_valid[ra]:
                simm = struct.unpack(">h", struct.pack(">H", w & 0xFFFF))[0]
                ea = (hi_val[ra] + simm) & 0xFFFFFFFF
                s = extract_cstr(rodata_spans, ea)
                if s:
                    for bname, pat in STRICT_PATTERNS:
                        if pat.search(s):
                            unit_votes[uid][bname] += 3
                hi_valid[rd] = False
            elif op == 24 and hi_valid[rd]:
                ea = hi_val[rd] | (w & 0xFFFF)
                s = extract_cstr(rodata_spans, ea)
                if s:
                    for bname, pat in STRICT_PATTERNS:
                        if pat.search(s):
                            unit_votes[uid][bname] += 3
                hi_valid[ra] = False
            elif op in (14, 15, 31, 32, 34, 40, 42):
                hi_valid[rd] = False

        for fl in flags:
            isa_fn_counts[fl] += 1
            isa_fn_bytes[fl] += sz

    unit_order = sorted(unit_funcs.keys(), key=lambda u: min(unit_funcs[u]))
    unit_bucket: dict[str, str] = {}
    for uid in unit_order:
        votes = unit_votes[uid]
        if votes:
            unit_bucket[uid] = votes.most_common(1)[0][0]
        else:
            unit_bucket[uid] = "Unclassified"

    # Propagate across contiguous link-order runs of identical neighbors (link archive order)
    for _ in range(4):
        for i in range(1, len(unit_order) - 1):
            u = unit_order[i]
            if unit_bucket[u] == "Unclassified":
                prev_b = unit_bucket[unit_order[i - 1]]
                next_b = unit_bucket[unit_order[i + 1]]
                if prev_b == next_b and prev_b != "Unclassified":
                    unit_bucket[u] = prev_b

    # Fallback by non-coreinit CafeOS import library
    for uid in unit_order:
        if unit_bucket[uid] != "Unclassified":
            continue
        imps = {k: v for k, v in unit_imports[uid].items() if k != "coreinit"}
        if imps:
            top_lib = max(imps, key=imps.get)
            if top_lib == "gx2":
                unit_bucket[uid] = "GX2_Graphics"
            elif "snd" in top_lib:
                unit_bucket[uid] = "Sound_aal"
            else:
                unit_bucket[uid] = "nn_CafeOS"

    bucket_all = defaultdict(lambda: {"fns": 0, "bytes": 0, "done_bytes": 0, "named_bytes": 0, "units": 0})
    bucket_tail = defaultdict(lambda: {"fns": 0, "bytes": 0, "done_bytes": 0, "units": 0})

    for uid, addrs in unit_funcs.items():
        b = unit_bucket[uid]
        bucket_all[b]["units"] += 1
        in_tail = False
        for a in addrs:
            rec = catalog[a]
            sz = rec["size"]
            bucket_all[b]["fns"] += 1
            bucket_all[b]["bytes"] += sz
            if a in exports:
                bucket_all[b]["done_bytes"] += sz
            if rec["name"]:
                bucket_all[b]["named_bytes"] += sz
            if a >= 0x03C80000:
                in_tail = True
                bucket_tail[b]["fns"] += 1
                bucket_tail[b]["bytes"] += sz
                if a in exports:
                    bucket_tail[b]["done_bytes"] += sz
        if in_tail:
            bucket_tail[b]["units"] += 1

    report = {
        "text_bytes": text_size,
        "catalog_bytes": sum(r["size"] for r in catalog.values()),
        "gaps": {
            "padding_bytes": gap_pad_bytes,
            "code_like_bytes": gap_code_bytes,
            "code_like_blocks": gap_code_blocks,
            "data_table_bytes": gap_data_bytes,
        },
        "buckets_all": dict(sorted(bucket_all.items(), key=lambda kv: -kv[1]["bytes"])),
        "buckets_tail_0x03c80000_plus": dict(sorted(bucket_tail.items(), key=lambda kv: -kv[1]["bytes"])),
        "isa_abi_census": {
            k: {"functions": isa_fn_counts[k], "bytes": isa_fn_bytes[k]}
            for k in sorted(isa_fn_bytes, key=lambda x: -isa_fn_bytes[x])
        },
        "unsupported_opcodes": dict(unsupported_ops.most_common(15)),
        "save_rest_helper_count": len(save_rest_targets),
    }

    if args.json:
        print(json.dumps(report, indent=2))
        return 0

    print(f"=== Full .text Cartography ({text_size/1e6:.3f} MB total, {report['catalog_bytes']/1e6:.3f} MB cataloged) ===")
    print(f"{'Bucket':16s} {'Units':>6s} {'Fns':>8s} {'Total MB':>9s} {'Done MB':>8s} {'Open MB':>8s} {'Named MB':>9s}")
    for b, d in report["buckets_all"].items():
        print(
            f"{b:16s} {d['units']:6d} {d['fns']:8d} {d['bytes']/1e6:9.3f} "
            f"{d['done_bytes']/1e6:8.3f} {(d['bytes']-d['done_bytes'])/1e6:8.3f} {d['named_bytes']/1e6:9.3f}"
        )
    print("\n=== Tail Region 0x03c80000-0x04347000 Breakdown ===")
    for b, d in report["buckets_tail_0x03c80000_plus"].items():
        print(f"  {b:16s}: {d['units']:4d} units, {d['fns']:6d} fns, {d['bytes']/1e6:6.3f} MB (done {d['done_bytes']/1e6:.3f} MB)")
    print("\n=== Uncataloged .text Gaps ===")
    g = report["gaps"]
    print(
        f"  padding={g['padding_bytes']/1e3:.1f} KB, code-like={g['code_like_bytes']/1e3:.1f} KB "
        f"({g['code_like_blocks']} blocks), data/jump-tables={g['data_table_bytes']/1e3:.1f} KB"
    )
    print("\n=== ISA / ABI Census (all cataloged functions) ===")
    for k, d in report["isa_abi_census"].items():
        print(f"  {k:24s}: {d['functions']:6d} fns, {d['bytes']/1e6:6.3f} MB")
    print(f"  detected _save/_rest helpers: {report['save_rest_helper_count']}")
    print(f"  unsupported PPCVM opcodes: {report['unsupported_opcodes'] or 'NONE (100% ISA coverage)'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
