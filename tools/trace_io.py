#!/usr/bin/env python3
"""Read/write helpers for BOTWTRC1 differential replay trace files (.local/traces/*.btrc)."""

from __future__ import annotations

from dataclasses import dataclass, field
from pathlib import Path
import struct

TRACE_MAGIC = b"BOTWTRC1"
TRACE_VERSION = 1


@dataclass
class TraceMemPatch:
    addr: int
    data: bytes


@dataclass
class TraceOutWrite:
    mode: int  # 0 = relative to gpr[arg_idx] + offset, 1 = absolute guest addr
    arg_idx: int
    offset: int
    data: bytes


@dataclass
class TraceCallMock:
    target: int = 0
    ret_r3: int = 0
    ret_r4: int = 0
    ret_f1: float = 0.0
    out_writes: list[TraceOutWrite] = field(default_factory=list)


@dataclass
class TraceCase:
    entry_addr: int
    gpr: list[int] = field(default_factory=lambda: [0] * 8)
    fpr: list[float] = field(default_factory=lambda: [0.0] * 8)
    mem_patches: list[TraceMemPatch] = field(default_factory=list)
    calls: list[TraceCallMock] = field(default_factory=list)


def save_trace(path: Path, cases: list[TraceCase]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    chunks = [TRACE_MAGIC, struct.pack("<II", TRACE_VERSION, len(cases))]
    for tc in cases:
        gpr = (list(tc.gpr) + [0] * 8)[:8]
        fpr = (list(tc.fpr) + [0.0] * 8)[:8]
        chunks.append(struct.pack("<I", tc.entry_addr))
        chunks.append(struct.pack("<8I", *gpr))
        chunks.append(struct.pack("<8d", *fpr))
        chunks.append(struct.pack("<I", len(tc.mem_patches)))
        for mp in tc.mem_patches:
            chunks.append(struct.pack("<II", mp.addr, len(mp.data)))
            chunks.append(mp.data)
        chunks.append(struct.pack("<I", len(tc.calls)))
        for cm in tc.calls:
            chunks.append(struct.pack("<IIId", cm.target, cm.ret_r3, cm.ret_r4, cm.ret_f1))
            chunks.append(struct.pack("<I", len(cm.out_writes)))
            for ow in cm.out_writes:
                chunks.append(struct.pack("<BBHII", ow.mode, ow.arg_idx, 0, ow.offset, len(ow.data)))
                chunks.append(ow.data)
    path.write_bytes(b"".join(chunks))


def load_trace(path: Path) -> list[TraceCase]:
    buf = path.read_bytes()
    if len(buf) < 16 or buf[:8] != TRACE_MAGIC:
        raise ValueError(f"invalid BOTWTRC1 magic in {path}")
    ver, ncases = struct.unpack_from("<II", buf, 8)
    if ver != TRACE_VERSION:
        raise ValueError(f"unsupported trace version {ver}")
    off = 16
    cases: list[TraceCase] = []
    for _ in range(ncases):
        (entry,) = struct.unpack_from("<I", buf, off)
        off += 4
        gpr = list(struct.unpack_from("<8I", buf, off))
        off += 32
        fpr = list(struct.unpack_from("<8d", buf, off))
        off += 64
        (np,) = struct.unpack_from("<I", buf, off)
        off += 4
        patches: list[TraceMemPatch] = []
        for _ in range(np):
            addr, ln = struct.unpack_from("<II", buf, off)
            off += 8
            patches.append(TraceMemPatch(addr, buf[off : off + ln]))
            off += ln
        (nc,) = struct.unpack_from("<I", buf, off)
        off += 4
        calls: list[TraceCallMock] = []
        for _ in range(nc):
            tgt, r3, r4, f1 = struct.unpack_from("<IIId", buf, off)
            off += 20
            (nw,) = struct.unpack_from("<I", buf, off)
            off += 4
            ows: list[TraceOutWrite] = []
            for _ in range(nw):
                mode, aidx, _pad, ooff, ln = struct.unpack_from("<BBHII", buf, off)
                off += 12
                ows.append(TraceOutWrite(mode, aidx, ooff, buf[off : off + ln]))
                off += ln
            calls.append(TraceCallMock(tgt, r3, r4, f1, ows))
        cases.append(TraceCase(entry, gpr, fpr, patches, calls))
    return cases
