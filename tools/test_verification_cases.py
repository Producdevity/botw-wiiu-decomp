"""Synthetic traces can be selected and replayed without storing game data."""
import tempfile
import unittest
from pathlib import Path

from trace_io import load_trace
from verification_cases import write_cases


class VerificationCaseTests(unittest.TestCase):
    def test_selects_only_requested_entries(self):
        with tempfile.TemporaryDirectory() as tmp:
            trace = Path(tmp) / "cases.btrc"
            self.assertFalse(write_cases(trace, ["0x00000000"]))
            self.assertFalse(trace.exists())
            requested = ["0x030a9eb8", "0x03f8b108", "0x037e6bb0"]
            self.assertTrue(write_cases(trace, requested))
            cases = load_trace(trace)
            self.assertEqual({case.entry_addr for case in cases}, {int(a, 16) for a in requested})
            self.assertTrue(all(case.mem_patches for case in cases))
