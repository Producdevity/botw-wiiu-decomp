"""Synthetic call graph tests. No game inputs required."""

import struct
import unittest

from call_graph import CallGraph
from inspect_fn import direct_branch_target


class CallGraphTests(unittest.TestCase):
    def test_branch_addressing(self):
        self.assertEqual(direct_branch_target(0x4BFFFFFC, 0), 0xFFFFFFFC)
        self.assertEqual(direct_branch_target(0x48000022, 0x1000), 0x20)

    def test_batch_impact(self):
        catalog = {
            addr: {"size": size, "unit_id": unit}
            for addr, size, unit in [
                (0, 12, "a"),
                (12, 4, "a"),
                (16, 4, "b"),
                (20, 4, "c"),
                (24, 4, "c"),
            ]
        }
        words = [
            0x48000015,
            0x48000011,
            0x48000011,  # Two calls to 20 and one to 24.
            0x48000008,
            0x48000005,
            0x48000004,
            0x4BFFFFFD,
        ]
        graph = CallGraph(catalog, {12}, struct.pack(">7I", *words), 0)
        self.assertEqual(graph.callers[20], {0, 12, 24})
        self.assertEqual(graph.impact({20})["last_open_callee_for"], 1)
        batch = graph.impact({20, 24}, details=True)
        self.assertEqual(batch["open_callers"], 1)
        self.assertEqual(batch["caller_bytes"], 12)
        self.assertEqual(batch["caller_units"], 1)
        self.assertEqual(batch["follow_up"], ["0x00000000"])
        self.assertEqual(batch["callers_to_reverify"], ["0x0000000c"])
