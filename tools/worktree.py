"""Git file selection shared by local verification and lint."""

from __future__ import annotations

import subprocess
from pathlib import Path


def changed_paths(root: Path, base: str) -> list[Path]:
    def paths(*args: str) -> set[Path]:
        output = subprocess.check_output(["git", "-C", str(root), *args], text=True)
        return {root / name for name in output.split("\0") if name}

    tracked = paths("diff", "--name-only", "--diff-filter=ACMR", "-z", base, "--")
    new_sources = paths(
        "ls-files",
        "--others",
        "--exclude-standard",
        "-z",
        "--",
        "src",
        "lib",
        "include",
    )
    return sorted(tracked | new_sources)


def added_exports(root: Path, base: str, exports: dict[int, list[str]]) -> set[int]:
    """Find new registrations, excluding addresses moved from modified or deleted files."""
    import re

    from progress import EXPORT_RE

    changed = {p.relative_to(root).as_posix() for p in changed_paths(root, base)}
    candidates = {
        addr for addr, files in exports.items() if changed.intersection(files)
    }
    previous = subprocess.check_output(
        [
            "git",
            "diff",
            "--no-renames",
            "--diff-filter=MDT",
            "--name-only",
            "-z",
            base,
            "--",
            "src",
            "lib",
        ],
        cwd=root,
        text=True,
    )
    for name in previous.split("\0"):
        if not name.endswith(".cpp") or name.startswith("src/runtime/"):
            continue
        source = subprocess.check_output(
            ["git", "show", f"{base}:{name}"], cwd=root, text=True, errors="replace"
        )
        code = re.sub(r"//[^\n]*|/\*[\s\S]*?\*/", " ", source)
        candidates.difference_update(int(addr, 16) for addr in EXPORT_RE.findall(code))
    return candidates
