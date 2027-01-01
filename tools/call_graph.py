"""Local estimates from unconditional direct calls and tail branches to catalog entries."""

from __future__ import annotations

import json
import struct
from collections import defaultdict
from pathlib import Path

from inspect_fn import direct_branch_target, load_rpx_sections


class CallGraph:
    def __init__(self, catalog: dict, exports: set[int], data: bytes, base: int):
        self.catalog = catalog
        self.exports = exports
        self.callers = defaultdict(set)
        self.open_callees = defaultdict(set)
        for addr, row in catalog.items():
            size = row["size"]
            words = struct.unpack_from(f">{size // 4}I", data, addr - base)
            for i, word in enumerate(words):
                if word >> 26 != 18:
                    continue
                pc = addr + 4 * i
                target = direct_branch_target(word, pc)
                if word & 1 and target == pc + 4:
                    continue
                if addr <= target < addr + size or target not in catalog:
                    continue
                self.callers[target].add(addr)
                if target not in exports:
                    self.open_callees[addr].add(target)

    def impact(self, targets: set[int], *, details: bool = False) -> dict:
        callers = set().union(*(self.callers.get(t, ()) for t in targets)) - targets
        pending = callers - self.exports
        covered = {a for a in pending if self.open_callees[a] <= targets}
        result = {
            "open_callers": len(pending),
            "caller_units": len({self.catalog[a]["unit_id"] for a in pending}),
            "caller_bytes": sum(self.catalog[a]["size"] for a in pending),
            "last_open_callee_for": len(covered),
            "exported_callers": len(callers & self.exports),
        }
        if details:
            result["callers_to_reverify"] = [
                f"0x{a:08x}" for a in sorted(callers & self.exports)
            ]
            result["follow_up"] = [f"0x{a:08x}" for a in sorted(covered)]
        return result


def load_graph(root: Path, catalog: dict, exports: set[int]) -> CallGraph:
    config = json.loads((root / ".local/config.json").read_text())
    sections = load_rpx_sections(Path(config["rpx"]))
    text = next(s for s in sections if s["name"] == ".text")
    return CallGraph(catalog, exports, text["data"], text["addr"])
