#!/usr/bin/env python3
"""Cross-version symbol matcher for Wii U USA v208 U-King.rpx <-> Switch 1.5.0.

Read-only by default: writes high-confidence candidate names to .local/matched_symbols.tsv
and prints precision/recall diagnostics. Never modifies config/functions.tsv.

Matching tiers:
  1A (havok_typeinfo) : Deterministic Havok hkTypeInfo static-init extraction
                        (class name, finishLoadedObject, cleanupLoadedObject, vtable).
  1B (vtable_slot)    : GHS vtable slot-method inheritance + Switch CSV cross-check.
  1C (vtable_ctor)    : Direct GHS vtable-store constructor/destructor detection.
  1D (rodata_rtti)    : Unique .rodata class/RTTI string anchoring -> vtable propagation.
  2  (unit_1to1)      : Single-class unit_id 1-to-1 unmatched method alignment vs Switch CSV.
"""

from __future__ import annotations

import argparse
import collections
import csv
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import cartography as C  # noqa: E402

PURE_STUB = 0x0420CF58
HK_CLASS_CTOR = 0x03F78708
HK_TYPEINFO_FINISH = 0x0420CE94


def load_config() -> dict:
    p = ROOT / ".local" / "config.json"
    return json.loads(p.read_text()) if p.exists() else {}


def load_functions_tsv(path: Path) -> dict[int, dict]:
    fns: dict[int, dict] = {}
    with path.open() as f:
        for r in csv.DictReader(f, delimiter="\t"):
            addr = int(r["address"], 16)
            fns[addr] = {
                "address": addr,
                "size": int(r["size"]),
                "unit_id": r["unit_id"].strip(),
                "kind": r["kind"].strip(),
                "name": r["name"].strip(),
                "file": r["switch_file"].strip(),
            }
    return fns


def strip_params(demangled: str) -> str:
    """Strip function parameter list while preserving template angle brackets."""
    depth_angle = 0
    for i, ch in enumerate(demangled):
        if ch == "<":
            depth_angle += 1
        elif ch == ">" and depth_angle > 0:
            depth_angle -= 1
        elif ch == "(" and depth_angle == 0:
            return demangled[:i].strip()
    return demangled.strip()


def normalize_sw_name(raw_demangled: str) -> str:
    base = strip_params(raw_demangled)
    # Remove leading return types if present (e.g. "void foo::bar")
    if " " in base:
        # Careful with "operator new" / template spaces
        depth = 0
        last_space = -1
        for i, ch in enumerate(base):
            if ch == "<":
                depth += 1
            elif ch == ">" and depth > 0:
                depth -= 1
            elif ch == " " and depth == 0:
                if not base[i + 1 :].startswith(("operator", "const", "volatile")):
                    last_space = i
        if last_space >= 0 and "operator" not in base[last_space:]:
            base = base[last_space + 1 :]
    if "::" in base:
        cls, meth = base.rsplit("::", 1)
        short = cls.split("::")[-1]
        if meth == "ctor":
            base = f"{cls}::{short}"
        elif meth == "dtor":
            base = f"{cls}::~{short}"
    return base


def batch_demangle(names: list[str]) -> list[str]:
    mangled_idx = [i for i, n in enumerate(names) if n.startswith("_Z")]
    if not mangled_idx:
        return names
    inp = "\n".join(names[i] for i in mangled_idx) + "\n"
    res = subprocess.run(
        ["c++filt", "-n"],
        input=inp,
        text=True,
        capture_output=True,
        check=True,
    )
    demangled_lines = res.stdout.splitlines()
    out = list(names)
    for idx, dm in zip(mangled_idx, demangled_lines):
        out[idx] = dm
    return out


def load_switch_csv(csv_path: Path):
    """Return (sw_by_name, sw_by_class, sw_short_to_classes) over all demangled Switch symbols."""
    rows: list[tuple[int, str, str, str]] = []
    raw_names: list[str] = []
    with csv_path.open() as f:
        for r in csv.DictReader(f):
            nm = r["Name"].strip()
            if not nm:
                continue
            rows.append((int(r["Size"]), r["Quality"].strip(), r["Address"].strip(), nm))
            raw_names.append(nm)

    demangled = batch_demangle(raw_names)

    sw_by_name: dict[str, list[tuple[int, str, str]]] = collections.defaultdict(list)
    sw_by_class: dict[str, list[tuple[str, int, str, str]]] = collections.defaultdict(list)
    sw_short_to_classes: dict[str, set[str]] = collections.defaultdict(set)

    for (sz, qual, addr, _raw), dm in zip(rows, demangled):
        base = normalize_sw_name(dm)
        if not base or base.startswith("_Z"):
            continue
        sw_by_name[base].append((sz, qual, addr))
        if "::" in base:
            cls, meth = base.rsplit("::", 1)
            sw_by_class[cls].append((meth, sz, qual, base))
            short = cls.split("::")[-1]
            if "<" not in short and len(short) >= 4:
                sw_short_to_classes[short].add(cls)
    return sw_by_name, sw_by_class, sw_short_to_classes


def extract_rodata_strings(rodata: dict) -> dict[int, str]:
    raddr = rodata["addr"]
    rdata = rodata["data"]
    out: dict[int, str] = {}
    for m in re.finditer(rb"[\x20-\x7e]{3,160}\x00", rdata):
        out[raddr + m.start()] = m.group(0)[:-1].decode("ascii", "ignore")
    return out


def scan_ghs_vtables(rodata: dict, fn_addrs: set[int]) -> list[tuple[int, list[int]]]:
    """Scan .rodata for GHS vtables: {0, 0} header followed by (this_adj, fn_ptr) pairs."""
    rdata = rodata["data"]
    raddr = rodata["addr"]
    nwords = len(rdata) // 4
    words = struct.unpack_from(f">{nwords}I", rdata, 0)
    vtables: list[tuple[int, list[int]]] = []
    i = 0
    while i + 4 <= nwords:
        if words[i] == 0 and words[i + 1] == 0:
            j = i + 2
            slots: list[int] = []
            while j + 1 < nwords:
                adj = words[j]
                fp = words[j + 1]
                if (adj == 0 or adj >= 0xFFFF0000) and (fp in fn_addrs or fp == PURE_STUB):
                    slots.append(fp)
                    j += 2
                else:
                    break
            if len(slots) >= 2:
                vtables.append((raddr + i * 4, slots))
                i = j
                continue
        i += 1
    return vtables


def scan_text_xrefs(
    text: dict,
    fns: dict[int, dict],
    ro_lo: int,
    ro_hi: int,
    ro_strs: dict[int, str],
    vtable_addrs: set[int],
):
    """Single-pass PPC instruction scan over all cataloged functions."""
    taddr = text["addr"]
    tdata = text["data"]
    tlen = len(tdata)
    fn_strs: dict[int, list[int]] = collections.defaultdict(list)
    fn_vtables: dict[int, set[int]] = collections.defaultdict(set)
    fn_calls: dict[int, set[int]] = collections.defaultdict(set)
    vt_lookup: dict[int, int] = {}
    for v in vtable_addrs:
        vt_lookup[v] = v
        vt_lookup[v + 8] = v

    for addr, info in fns.items():
        sz = info["size"]
        off = addr - taddr
        if off < 0 or off + sz > tlen or (sz & 3):
            continue
        n = sz // 4
        words = struct.unpack_from(f">{n}I", tdata, off)
        hi: dict[int, int] = {}
        for idx, w in enumerate(words):
            op = w >> 26
            if op == 18:  # b / bl
                li = w & 0x03FFFFFC
                if li & 0x02000000:
                    li -= 0x04000000
                tgt = (addr + idx * 4 + li) & 0xFFFFFFFF
                if tgt in fns and tgt != addr:
                    fn_calls[addr].add(tgt)
            elif op == 15:  # lis rD, imm
                rd = (w >> 21) & 31
                ra = (w >> 16) & 31
                if ra == 0:
                    hi[rd] = (w & 0xFFFF) << 16
            elif op == 14:  # addi rD, rA, simm
                rd = (w >> 21) & 31
                ra = (w >> 16) & 31
                if ra in hi:
                    simm = w & 0xFFFF
                    if simm & 0x8000:
                        simm -= 0x10000
                    val = (hi[ra] + simm) & 0xFFFFFFFF
                    if ro_lo <= val < ro_hi:
                        if val in ro_strs:
                            fn_strs[addr].append(val)
                        va = vt_lookup.get(val)
                        if va is not None:
                            fn_vtables[addr].add(va)
                    hi.pop(rd, None)
            elif op == 24:  # ori rA, rS, uimm
                rs = (w >> 21) & 31
                ra = (w >> 16) & 31
                if rs in hi:
                    val = (hi[rs] | (w & 0xFFFF)) & 0xFFFFFFFF
                    if ro_lo <= val < ro_hi:
                        if val in ro_strs:
                            fn_strs[addr].append(val)
                        va = vt_lookup.get(val)
                        if va is not None:
                            fn_vtables[addr].add(va)
                    hi.pop(ra, None)
            elif op in (32, 33, 34, 35, 40, 42):
                rd = (w >> 21) & 31
                hi.pop(rd, None)
    return fn_strs, fn_vtables, fn_calls


def extract_havok_typeinfo(
    text: dict,
    fns: dict[int, dict],
    ro_strs: dict[int, str],
    fn_vtables: dict[int, set[int]],
) -> tuple[dict[int, tuple[str, str, str]], dict[int, str]]:
    """Extract deterministic Havok hkTypeInfo registrations from static init functions."""
    taddr = text["addr"]
    tdata = text["data"]
    tlen = len(tdata)
    t_lo, t_hi = taddr, taddr + tlen

    matches: dict[int, tuple[str, str, str]] = {}
    vtable_to_hk: dict[int, str] = {}

    for addr, info in fns.items():
        if addr < 0x03C80000 or addr >= 0x04350000:
            continue
        sz = info["size"]
        off = addr - taddr
        if off < 0 or off + sz > tlen or (sz & 3):
            continue
        n = sz // 4
        words = struct.unpack_from(f">{n}I", tdata, off)
        calls_hk = False
        for idx, w in enumerate(words):
            if (w >> 26) == 18:
                li = w & 0x03FFFFFC
                if li & 0x02000000:
                    li -= 0x04000000
                tgt = (addr + idx * 4 + li) & 0xFFFFFFFF
                if tgt == HK_CLASS_CTOR or tgt == HK_TYPEINFO_FINISH:
                    calls_hk = True
                    break
        if not calls_hk:
            continue

        regs: dict[int, int] = {}
        mem_writes: dict[int, int] = {}
        for idx, w in enumerate(words):
            op = w >> 26
            rd = (w >> 21) & 31
            ra = (w >> 16) & 31
            if op == 15 and ra == 0:  # lis
                regs[rd] = (w & 0xFFFF) << 16
            elif op == 14:  # addi / li
                simm = w & 0xFFFF
                if simm & 0x8000:
                    simm -= 0x10000
                if ra == 0:
                    regs[rd] = simm & 0xFFFFFFFF
                elif ra in regs:
                    regs[rd] = (regs[ra] + simm) & 0xFFFFFFFF
                else:
                    regs.pop(rd, None)
            elif op == 24:  # ori
                rs = rd
                if rs in regs:
                    regs[ra] = (regs[rs] | (w & 0xFFFF)) & 0xFFFFFFFF
                else:
                    regs.pop(ra, None)
            elif op == 31 and ((w >> 1) & 1023) == 444:  # mr
                rs = rd
                rb = (w >> 11) & 31
                if rs == rb:
                    if rs in regs:
                        regs[ra] = regs[rs]
                    else:
                        regs.pop(ra, None)
            elif op == 36:  # stw
                rs = rd
                simm = w & 0xFFFF
                if simm & 0x8000:
                    simm -= 0x10000
                if ra in regs and rs in regs:
                    dst = (regs[ra] + simm) & 0xFFFFFFFF
                    mem_writes[dst] = regs[rs]
            elif op == 18:  # bl
                for clob in range(3, 13):
                    regs.pop(clob, None)

        for base, name_ptr in list(mem_writes.items()):
            cname = ro_strs.get(name_ptr)
            if not cname or not cname.startswith("hk"):
                continue
            scoped_ptr = mem_writes.get(base + 4)
            scoped = ro_strs.get(scoped_ptr, "") if scoped_ptr else ""
            if not scoped.startswith("!"):
                continue
            fin_fn = mem_writes.get(base + 8, 0)
            cln_fn = mem_writes.get(base + 12, 0)
            if fin_fn in fns and t_lo <= fin_fn < t_hi:
                matches.setdefault(
                    fin_fn, (f"{cname}::finishLoadedObject", "1A_havok_typeinfo", f"init=0x{addr:08x}")
                )
                # finishLoadedObject constructs the object in-place and stores its concrete GHS vtable.
                fin_vts = fn_vtables.get(fin_fn, set())
                if len(fin_vts) == 1:
                    vtable_to_hk[next(iter(fin_vts))] = cname
            if cln_fn in fns and t_lo <= cln_fn < t_hi:
                matches.setdefault(
                    cln_fn, (f"{cname}::cleanupLoadedObject", "1A_havok_typeinfo", f"init=0x{addr:08x}")
                )

    return matches, vtable_to_hk


def size_compatible(wiiu_sz: int, sw_sizes: list[int], lo: float = 0.25, hi: float = 4.5) -> bool:
    if not sw_sizes or not wiiu_sz:
        return True
    for s in sw_sizes:
        if wiiu_sz <= 32 and s <= 32:
            return True
        if s > 0 and lo <= (wiiu_sz / s) <= hi:
            return True
    return False


def run_matcher(
    fns: dict[int, dict],
    seed_names: dict[int, str],
    vtables: list[tuple[int, list[int]]],
    fn_strs: dict[int, list[int]],
    fn_vtables: dict[int, set[int]],
    fn_calls: dict[int, set[int]],
    ro_strs: dict[int, str],
    sw_by_name: dict[str, list[tuple[int, str, str]]],
    sw_by_class: dict[str, list[tuple[str, int, str, str]]],
    sw_short_to_classes: dict[str, set[str]],
    havok_matches: dict[int, tuple[str, str, str]],
    vtable_to_hk: dict[int, str],
) -> dict[int, tuple[str, str, str]]:
    """Run all matching tiers using seed_names as known anchors."""
    known: dict[int, str] = dict(seed_names)
    out: dict[int, tuple[str, str, str]] = {}

    def record(addr: int, name: str, tier: str, ev: str) -> bool:
        if addr in known or addr not in fns:
            return False
        known[addr] = name
        out[addr] = (name, tier, ev)
        return True

    unit_fns: dict[str, list[int]] = collections.defaultdict(list)
    for a, info in fns.items():
        unit_fns[info["unit_id"]].append(a)

    vt_by_addr: dict[int, list[int]] = {va: slots for va, slots in vtables}
    fn_to_vts: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for va, slots in vtables:
        for idx, fp in enumerate(slots):
            fn_to_vts[fp].append((va, idx))

    vt_ref_fns: dict[int, list[int]] = collections.defaultdict(list)
    for fn, vset in fn_vtables.items():
        for va in vset:
            vt_ref_fns[va].append(fn)

    # --- Tier 1A: Havok hkTypeInfo ---
    for addr, (nm, tier, ev) in havok_matches.items():
        record(addr, nm, tier, ev)

    # Identify each vtable's concrete owner class using ONLY non-trivial (>24 B) own slots
    # (dtor / RTTI / unique-to-1-vtable virtual overrides) so GHS per-TU inline base-class stubs
    # (ActionBase::isFinished/leave_/init_, <=24 B) never misattribute a derived vtable.
    def infer_vt_class(va: int, slots: list[int]) -> str | None:
        if va in vtable_to_hk:
            return vtable_to_hk[va]
        # 1. Exact concrete markers: dtor or RTTI virtuals in slots 0..3.
        for idx, fp in enumerate(slots[:4]):
            nm = known.get(fp)
            if not nm or "::" not in nm:
                continue
            cls, meth = nm.rsplit("::", 1)
            if meth.startswith("~") or meth in (
                "checkDerivedRuntimeTypeInfo",
                "getRuntimeTypeInfo",
            ):
                if fns[fp]["size"] > 24 and len(fn_to_vts[fp]) <= 2:
                    return cls
        # 2. Unique non-trivial slots (appearing in only this vtable, size > 24 B).
        cls_votes: collections.Counter[str] = collections.Counter()
        for fp in slots:
            if fp not in fns or fns[fp]["size"] <= 24 or len(fn_to_vts[fp]) != 1:
                continue
            nm = known.get(fp)
            if not nm or "::" not in nm:
                continue
            cls, meth = nm.rsplit("::", 1)
            cls_votes[cls] += 1
        if len(cls_votes) == 1:
            return next(iter(cls_votes))
        return None

    vt_class: dict[int, str] = {}
    for va, slots in vtables:
        c = infer_vt_class(va, slots)
        if c:
            vt_class[va] = c

    # --- Tier 1D: Anchor unanchored vtables via unique .rodata Switch class short names ---
    # Require length >= 8 to avoid generic English words ("Escape", "Grab") colliding with
    # actor/action strings in derived classes.
    for va, slots in vtables:
        if va in vt_class:
            continue
        cand_classes: collections.Counter[str] = collections.Counter()
        probe_fns = [
            fp for fp in slots if fp in fns and fns[fp]["size"] > 24 and len(fn_to_vts[fp]) == 1
        ]
        probe_fns.extend(vt_ref_fns.get(va, []))
        for fp in set(probe_fns):
            for saddr in fn_strs.get(fp, ()):
                s = ro_strs.get(saddr, "")
                if len(s) < 8:
                    continue
                cset = sw_short_to_classes.get(s)
                if cset and len(cset) == 1:
                    cand_classes[next(iter(cset))] += 1
        if len(cand_classes) == 1:
            vt_class[va] = next(iter(cand_classes))

    # Build slot-method signatures for anchored vtables.
    vt_slot_methods: dict[int, dict[int, str]] = {}
    for va, slots in vtables:
        smap: dict[int, str] = {}
        for idx, fp in enumerate(slots):
            nm = known.get(fp)
            if nm and "::" in nm:
                _, meth = nm.rsplit("::", 1)
                smap[idx] = "~" if meth.startswith("~") else meth
        if smap:
            vt_slot_methods[va] = smap

    # Index non-trivial shared slots (size > 16 B, shared across 2..600 vtables) for inheritance peers.
    slot_to_anchored_vts: dict[tuple[int, int], list[int]] = collections.defaultdict(list)
    for va, slots in vtables:
        if va not in vt_slot_methods:
            continue
        for idx, fp in enumerate(slots):
            if fp != PURE_STUB and fp in fns and fns[fp]["size"] > 16 and 2 <= len(fn_to_vts[fp]) <= 600:
                slot_to_anchored_vts[(idx, fp)].append(va)

    # Also build exact-length + slot-pattern peer index using non-trivial shared slots.
    # --- Tier 1B: Vtable slot propagation (strict Switch CSV + size validation) ---
    for va, slots in vtables:
        cls = vt_class.get(va)
        if not cls or cls not in sw_by_class:
            continue
        cls_short = cls.split("::")[-1]
        peer_hits: collections.Counter[int] = collections.Counter()
        for idx, fp in enumerate(slots):
            if fp == PURE_STUB or fp not in fns or fns[fp]["size"] <= 16:
                continue
            for peer_va in slot_to_anchored_vts.get((idx, fp), ()):
                if peer_va != va:
                    peer_hits[peer_va] += 1

        slot_votes: dict[int, collections.Counter[str]] = collections.defaultdict(collections.Counter)
        # Prefer peers with exact same slot count, then prefix-compatible peers (>=2 shared non-trivial slots).
        for peer_va, shared in peer_hits.items():
            if shared < 2:
                continue
            peer_slots = vt_by_addr[peer_va]
            same_len = len(peer_slots) == len(slots)
            w = shared * (3 if same_len else 1)
            pmap = vt_slot_methods[peer_va]
            for idx, meth in pmap.items():
                if idx < len(slots) and idx < len(peer_slots):
                    slot_votes[idx][meth] += w

        for idx, fp in enumerate(slots):
            if fp == PURE_STUB or fp in known or fp not in fns:
                continue
            # Never assign small inline stubs (<=24 B): GHS emits per-TU copies of base virtuals.
            if fns[fp]["size"] <= 24:
                continue
            votes = slot_votes.get(idx)
            if not votes:
                continue
            top = votes.most_common(2)
            if len(top) > 1 and top[0][1] < top[1][1] * 3:
                continue
            meth = top[0][0]
            cand = f"{cls}::~{cls_short}" if meth == "~" else f"{cls}::{meth}"
            sw_entries = sw_by_name.get(cand)
            if not sw_entries:
                continue
            sw_sizes = [e[0] for e in sw_entries]
            wiiu_sz = fns[fp]["size"]
            if meth not in ("~", "checkDerivedRuntimeTypeInfo", "getRuntimeTypeInfo"):
                if not size_compatible(wiiu_sz, sw_sizes):
                    continue
            # Only attribute slot to `cls` if fp belongs uniquely to `cls`'s vtable(s)
            # (never misattribute an inherited base-class implementation to a derived class).
            if len(fn_to_vts[fp]) > 1:
                owners = {vt_class.get(pva) for pva, _ in fn_to_vts[fp]}
                if owners != {cls}:
                    continue
            record(fp, cand, "1B_vtable_slot", f"vt=0x{va:08x}:slot{idx}")

    # --- Tier 1C: Direct vtable-store constructor/destructor detection ---
    class_to_vts: dict[str, list[int]] = collections.defaultdict(list)
    for va, cls in vt_class.items():
        class_to_vts[cls].append(va)

    known_names_set = set(known.values())
    for cls, vlist in class_to_vts.items():
        if cls not in sw_by_class or len(vlist) != 1:
            continue
        va = vlist[0]
        slots_set = set(vt_by_addr[va])
        cls_short = cls.split("::")[-1]
        ctor_name = f"{cls}::{cls_short}"
        dtor_name = f"{cls}::~{cls_short}"
        ctor_sw = sw_by_name.get(ctor_name, [])
        dtor_sw = sw_by_name.get(dtor_name, [])

        ref_unnamed = [fn for fn in vt_ref_fns.get(va, []) if fn not in known and fn in fns]
        dtor_cands = [fn for fn in ref_unnamed if fn in slots_set]
        if len(dtor_cands) == 1 and dtor_sw and dtor_name not in known_names_set:
            if record(dtor_cands[0], dtor_name, "1C_vtable_dtor", f"vt=0x{va:08x}"):
                known_names_set.add(dtor_name)

        if len(ctor_sw) == 1 and ctor_name not in known_names_set:
            ctor_cands = [
                fn
                for fn in ref_unnamed
                if fn not in slots_set
                and size_compatible(fns[fn]["size"], [ctor_sw[0][0]], lo=0.25, hi=4.0)
            ]
            if len(ctor_cands) == 1:
                if record(ctor_cands[0], ctor_name, "1C_vtable_ctor", f"vt=0x{va:08x}"):
                    known_names_set.add(ctor_name)

    # --- Tier 2A: Monotonic order-sandwiched interval alignment inside anchored units ---
    # Between two consecutive anchored methods (a1 -> sa1) and (a2 -> sa2) of the same class C
    # in the same Wii U unit_id (with sa1 < sa2), if the count of intermediate >24 B Wii U fns
    # equals the count of intermediate >24 B Switch methods of class C and every pair is
    # size-compatible, align them 1-to-1 in source declaration order.
    sw_unique_addr: dict[str, int] = {}
    for nm, entries in sw_by_name.items():
        if len(entries) == 1:
            sw_unique_addr[nm] = int(entries[0][2], 16)
    sw_cls_ordered: dict[str, list[tuple[int, int, str]]] = {}
    for cls, items in sw_by_class.items():
        # Collect unique-address methods of this class sorted by Switch address
        seen_a: set[int] = set()
        ordered: list[tuple[int, int, str]] = []
        for _meth, sz, _q, base in items:
            sa = sw_unique_addr.get(base)
            if sa is not None and sa not in seen_a:
                seen_a.add(sa)
                ordered.append((sa, sz, base))
        ordered.sort()
        sw_cls_ordered[cls] = ordered

    for uid, addrs in unit_fns.items():
        addrs_sorted = sorted(addrs)
        # Group anchored functions in this unit by class
        anchors_by_cls: dict[str, list[tuple[int, int, int, str]]] = collections.defaultdict(list)
        for pos, a in enumerate(addrs_sorted):
            nm = known.get(a)
            if not nm or "::" not in nm or fns[a]["size"] <= 24:
                continue
            sa = sw_unique_addr.get(nm)
            if sa is None:
                continue
            cls = nm.rsplit("::", 1)[0]
            anchors_by_cls[cls].append((pos, a, sa, nm))

        for cls, alist in anchors_by_cls.items():
            if len(alist) < 2:
                continue
            sw_ord = sw_cls_ordered.get(cls)
            if not sw_ord:
                continue
            sw_pos_map = {sa: idx for idx, (sa, _sz, _nm) in enumerate(sw_ord)}
            for i in range(len(alist) - 1):
                p1, a1, sa1, _nm1 = alist[i]
                p2, a2, sa2, _nm2 = alist[i + 1]
                if sa1 >= sa2:
                    continue
                sp1 = sw_pos_map.get(sa1)
                sp2 = sw_pos_map.get(sa2)
                if sp1 is None or sp2 is None or sp2 <= sp1 + 1:
                    continue
                # Ensure no anchor of a DIFFERENT class sits between p1 and p2
                mid_w = addrs_sorted[p1 + 1 : p2]
                if any(a in known and not known[a].startswith(cls + "::") for a in mid_w):
                    continue
                # Exclude vtable-slot functions from pure order alignment (virtuals are handled
                # with higher precision by Tier 1B, and GHS can reorder inline/virtual definitions).
                w_un = [
                    a for a in mid_w if a not in known and fns[a]["size"] > 24 and a not in fn_to_vts
                ]
                s_mid = [
                    (sa, sz, nm)
                    for sa, sz, nm in sw_ord[sp1 + 1 : sp2]
                    if sz > 24 and nm not in known_names_set
                ]
                if not w_un or len(w_un) != len(s_mid):
                    continue
                if any(a not in known and fns[a]["size"] > 24 and a in fn_to_vts for a in mid_w):
                    continue
                # Verify every pair has tight size compatibility (0.35 <= wiiu/sw <= 3.0)
                if all(size_compatible(fns[wa]["size"], [ssz], lo=0.35, hi=3.0) for wa, (_sa, ssz, _nm) in zip(w_un, s_mid)):
                    for wa, (_sa, _ssz, snm) in zip(w_un, s_mid):
                        if record(wa, snm, "2A_order_sandwich", f"unit={uid}:0x{a1:08x}..0x{a2:08x}"):
                            known_names_set.add(snm)

    # --- Tier 2B: Single-class unit_id 1-to-1 unmatched method alignment ---
    for uid, addrs in unit_fns.items():
        unit_classes: set[str] = set()
        named_cnt = 0
        for a in addrs:
            nm = known.get(a)
            if nm and "::" in nm:
                unit_classes.add(nm.rsplit("::", 1)[0])
                named_cnt += 1
        if named_cnt < 2 or len(unit_classes) != 1:
            continue
        cls = next(iter(unit_classes))
        if cls not in sw_by_class:
            continue
        unnamed_real = [a for a in addrs if a not in known and fns[a]["size"] > 24]
        cls_short = cls.split("::")[-1]
        sw_rem: dict[str, list[int]] = collections.defaultdict(list)
        for meth, sz, _q, base in sw_by_class[cls]:
            if (
                base not in known_names_set
                and sz > 24
                and meth not in (cls_short, f"~{cls_short}", "checkDerivedRuntimeTypeInfo", "getRuntimeTypeInfo")
            ):
                sw_rem[base].append(sz)
        if len(unnamed_real) == 1 and len(sw_rem) == 1:
            a = unnamed_real[0]
            cand_nm, sw_sizes = next(iter(sw_rem.items()))
            if size_compatible(fns[a]["size"], sw_sizes, lo=0.30, hi=3.5):
                if record(a, cand_nm, "2_unit_1to1", f"unit={uid}"):
                    known_names_set.add(cand_nm)

    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--rpx", type=Path, help="Path to U-King.rpx (defaults to .local/config.json)")
    ap.add_argument(
        "--switch-repo",
        type=Path,
        help="Path to local zeldaret/botw checkout (defaults to switch_repo in .local/config.json)",
    )
    ap.add_argument("--out", type=Path, default=ROOT / ".local" / "matched_symbols.tsv")
    ap.add_argument(
        "--validate-holdout",
        action="store_true",
        help="Run a 20%% deterministic holdout benchmark against existing named anchors",
    )
    args = ap.parse_args()

    cfg = load_config()
    rpx_path = args.rpx or Path(cfg.get("rpx", ""))
    if not rpx_path.exists():
        print(f"ERROR: U-King.rpx not found at {rpx_path}", file=sys.stderr)
        return 1
    switch_repo_val = args.switch_repo or (
        Path(cfg["switch_repo"]) if cfg.get("switch_repo") else None
    )
    if switch_repo_val is None:
        print(
            "ERROR: zeldaret/botw checkout not configured. Pass --switch-repo PATH or run "
            "python3 tools/setup.py --switch-repo PATH.",
            file=sys.stderr,
        )
        return 1
    sw_csv = switch_repo_val / "data" / "uking_functions.csv"
    if not sw_csv.exists():
        print(f"ERROR: Switch uking_functions.csv not found at {sw_csv}", file=sys.stderr)
        return 1

    print(f"Loading RPX ({rpx_path.name}), functions.tsv, and demangling Switch CSV...")
    secs, _ = C.load_rpx(rpx_path)
    text = next(s for s in secs if s["name"] == ".text" and (s["flags"] & C.SHF_EXECINSTR))
    rodata = next(s for s in secs if s["name"] == ".rodata")
    fns = load_functions_tsv(ROOT / "config" / "functions.tsv")
    sw_by_name, sw_by_class, sw_short_to_classes = load_switch_csv(sw_csv)
    ro_strs = extract_rodata_strings(rodata)
    vtables = scan_ghs_vtables(rodata, set(fns.keys()))
    vtable_addrs = {va for va, _ in vtables}
    fn_strs, fn_vtables, fn_calls = scan_text_xrefs(
        text, fns, rodata["addr"], rodata["addr"] + rodata["size"], ro_strs, vtable_addrs
    )
    havok_matches, vtable_to_hk = extract_havok_typeinfo(text, fns, ro_strs, fn_vtables)
    print(
        f"Indexed: {len(fns):,} fns, {len(vtables):,} GHS vtables, {len(sw_by_name):,} Switch symbols "
        f"({len(sw_by_class):,} classes), {len(havok_matches):,} Havok hkTypeInfo fns, "
        f"{len(vtable_to_hk):,} Havok vtables"
    )

    all_named = {a: info["name"] for a, info in fns.items() if info["name"]}

    if args.validate_holdout:
        holdout = {a: nm for a, nm in all_named.items() if (a // 4) % 5 == 0}
        train = {a: nm for a, nm in all_named.items() if (a // 4) % 5 != 0}
        preds = run_matcher(
            fns,
            train,
            vtables,
            fn_strs,
            fn_vtables,
            fn_calls,
            ro_strs,
            sw_by_name,
            sw_by_class,
            sw_short_to_classes,
            havok_matches,
            vtable_to_hk,
        )
        by_tier = collections.defaultdict(lambda: [0, 0])
        sample_wrong = []
        for a, (pred_nm, tier, ev) in preds.items():
            if a not in holdout:
                continue
            truth = holdout[a]
            if pred_nm == truth:
                by_tier[tier][0] += 1
            else:
                by_tier[tier][1] += 1
                if len(sample_wrong) < 10:
                    sample_wrong.append((a, tier, pred_nm, truth, ev))
        print(f"\n=== 20% Holdout Validation ({len(holdout):,} held-out anchors) ===")
        tot_ok = tot_bad = 0
        for tier, (ok, bad) in sorted(by_tier.items()):
            tot_ok += ok
            tot_bad += bad
            prec = 100.0 * ok / (ok + bad) if (ok + bad) else 0.0
            print(f"  {tier:20s}: {ok:5d} correct, {bad:4d} wrong ({prec:6.2f}% precision)")
        tot_prec = 100.0 * tot_ok / (tot_ok + tot_bad) if (tot_ok + tot_bad) else 0.0
        print(f"  {'TOTAL':20s}: {tot_ok:5d} correct, {tot_bad:4d} wrong ({tot_prec:6.2f}% precision)")
        if sample_wrong:
            print("  Sample mismatches:")
            for a, tier, pred_nm, truth, ev in sample_wrong:
                print(f"    0x{a:08x} [{tier}] pred={pred_nm} truth={truth} ({ev})")

    preds = run_matcher(
        fns,
        all_named,
        vtables,
        fn_strs,
        fn_vtables,
        fn_calls,
        ro_strs,
        sw_by_name,
        sw_by_class,
        sw_short_to_classes,
        havok_matches,
        vtable_to_hk,
    )
    tier_fns = collections.Counter()
    tier_bytes = collections.Counter()
    for a, (_nm, tier, _ev) in preds.items():
        tier_fns[tier] += 1
        tier_bytes[tier] += fns[a]["size"]

    print(
        f"\n=== Newly Matched Unnamed Functions ({len(preds):,} fns, "
        f"{sum(tier_bytes.values())/1048576:.2f} MB) ==="
    )
    for tier in sorted(tier_fns):
        print(
            f"  {tier:20s}: {tier_fns[tier]:6d} fns, {tier_bytes[tier]/1024:9.1f} KB "
            f"({100.0*tier_bytes[tier]/36994060:.2f}% .text)"
        )

    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open("w", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["address", "size", "unit_id", "tier", "name", "evidence"])
        for a in sorted(preds):
            nm, tier, ev = preds[a]
            w.writerow([f"0x{a:08x}", fns[a]["size"], fns[a]["unit_id"], tier, nm, ev])
    print(f"Wrote {len(preds):,} candidate symbols to {args.out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
