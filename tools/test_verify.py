"""A failed runner must not turn a partial result into a passing batch."""

import json
import subprocess
import sys
import unittest

from runner import run_shards, runner_results


class RunnerTests(unittest.TestCase):
    def process(self, code, passed):
        data = {"ok": True, "results": [{"passed": passed}]}
        return subprocess.CompletedProcess([], code, json.dumps(data))

    def test_mismatch_is_a_result(self):
        self.assertEqual(runner_results(self.process(1, False)), [{"passed": False}])

    def test_crash_and_truncated_json(self):
        with self.assertRaises(RuntimeError):
            runner_results(self.process(-5, True))
        with self.assertRaises(RuntimeError):
            runner_results(subprocess.CompletedProcess([], 0, '{"ok":true,'))

    def test_many_shards(self):
        command = [
            sys.executable,
            "-c",
            """import json, sys
print(json.dumps({"ok": True, "results": [{"shard":sys.argv[-1]}]}))""",
        ]
        self.assertEqual(run_shards(command, 2), [{"shard": "0/2"}, {"shard": "1/2"}])

    def test_partial_shard_failure_raises(self):
        command = [
            sys.executable,
            "-c",
            """import json, sys
if sys.argv[-1] == "1/2":
    sys.stderr.write("shard failed\\n")
    sys.exit(2)
print(json.dumps({"ok": True, "results": [{"passed": True}]}))""",
        ]
        with self.assertRaises(RuntimeError):
            run_shards(command, 2)

    def test_timeout_is_an_error(self):
        with self.assertRaisesRegex(RuntimeError, "timed out"):
            run_shards(
                [sys.executable, "-c", "import time; time.sleep(10)"], 2, timeout=0.1
            )
