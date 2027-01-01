"""Local selection must include new translation units before staging."""

import subprocess
import tempfile
import unittest
from pathlib import Path

from worktree import changed_paths


class WorktreeTests(unittest.TestCase):
    def test_tracked_and_new_sources(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            subprocess.run(["git", "init", "-q"], cwd=root, check=True)
            base = subprocess.check_output(
                ["git", "write-tree"], cwd=root, text=True
            ).strip()
            (root / "src").mkdir()
            (root / "src/staged.cpp").touch()
            subprocess.run(["git", "add", "src/staged.cpp"], cwd=root, check=True)
            (root / "src/new file.cpp").touch()
            (root / "src/ignored.cpp").touch()
            (root / ".gitignore").write_text("ignored.cpp\n")
            (root / "scratch.cpp").touch()
            self.assertEqual(
                changed_paths(root, base),
                [root / "src/new file.cpp", root / "src/staged.cpp"],
            )

    def test_move_is_not_new(self):
        from progress import scan_exports
        from worktree import added_exports

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            subprocess.run(["git", "init", "-q"], cwd=root, check=True)
            (root / "src").mkdir()
            original = root / "src/original.cpp"
            original.write_text("BOTW_EXPORT(0x10, &f);\n// BOTW_EXPORT(0x20, &g);\n")
            subprocess.run(["git", "add", "src"], cwd=root, check=True)
            base = subprocess.check_output(
                ["git", "write-tree"], cwd=root, text=True
            ).strip()
            original.rename(root / "src/moved.cpp")
            (root / "src/new.cpp").write_text("BOTW_EXPORT_OVERLOAD(0x20, Sig, &g);\n")
            self.assertEqual(added_exports(root, base, scan_exports(root)[0]), {0x20})
