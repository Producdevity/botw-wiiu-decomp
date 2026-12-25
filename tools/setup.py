#!/usr/bin/env python3
"""Verify the user's local Wii U USA v208 U-King.rpx (dump folder, raw RPX, or .wua) and record .local/config.json."""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        while chunk := f.read(1 << 20):
            h.update(chunk)
    return h.hexdigest()


def build_wua_reader() -> Path:
    reader_bin = ROOT / ".local/bin/wua_reader"
    if reader_bin.is_file():
        return reader_bin
    cxx = shutil.which("clang++") or shutil.which("g++")
    cc = shutil.which("clang") or shutil.which("gcc")
    if not cxx or not cc:
        raise RuntimeError("C and C++ compilers required to build wua_reader")
    reader_bin.parent.mkdir(parents=True, exist_ok=True)
    zarch_dir = ROOT / "third_party/zarchive"
    # sha_256.c relies on implicit void* conversions, so it has to be compiled as C.
    sha_obj = reader_bin.parent / "sha_256.o"
    subprocess.run([cc, "-O2", "-c", str(zarch_dir / "src/sha_256.c"), "-o", str(sha_obj)], check=True)
    cmd = [
        cxx, "-std=c++20", "-O2",
        f"-I{zarch_dir / 'include'}",
        str(ROOT / "tools/wua_reader.cpp"),
        str(zarch_dir / "src/zarchivereader.cpp"),
        str(sha_obj),
        "-lzstd", "-o", str(reader_bin),
    ]
    subprocess.run(cmd, check=True)
    return reader_bin


def extract_wua(wua_path: Path, dest: Path, expected_sha: str) -> Path:
    """Extract the U-King.rpx matching expected_sha; an archive can hold the base game next to the update."""
    reader_bin = build_wua_reader()
    listing = subprocess.run(
        [str(reader_bin), "list", str(wua_path)], check=True, capture_output=True, text=True
    ).stdout
    dest.parent.mkdir(parents=True, exist_ok=True)
    partial = dest.with_suffix(".rpx.partial")
    try:
        for entry in json.loads(listing):
            with partial.open("wb") as out:
                subprocess.run([str(reader_bin), "read", str(wua_path), entry["path"]], check=True, stdout=out)
            if sha256_file(partial) == expected_sha:
                partial.replace(dest)
                return dest
    finally:
        partial.unlink(missing_ok=True)
    raise RuntimeError(f"No U-King.rpx in {wua_path.name} matches USA v208")


def find_matching_rpx(game_path: Path, expected_sha: str) -> Path:
    game_path = game_path.expanduser().resolve()
    if game_path.is_file():
        if game_path.suffix.lower() == ".wua":
            return extract_wua(game_path, ROOT / ".local/game/U-King.rpx", expected_sha)
        if sha256_file(game_path) != expected_sha:
            raise RuntimeError("Supplied RPX SHA-256 does not match USA v208")
        return game_path
    if game_path.is_dir():
        for cand in sorted(game_path.rglob("U-King.rpx")):
            if sha256_file(cand) == expected_sha:
                return cand
        for cand in sorted(game_path.rglob("*.wua")):
            try:
                return find_matching_rpx(cand, expected_sha)
            except RuntimeError:
                continue
    raise RuntimeError(f"No matching USA v208 U-King.rpx found under {game_path}")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", type=Path, required=True, help="Path to dump folder, .wua, or U-King.rpx")
    parser.add_argument("--switch-repo", type=Path, help="Optional local checkout of zeldaret/botw for reference lookups")
    args = parser.parse_args(argv)

    target = json.loads((ROOT / "config/target.json").read_text())
    expected_sha = target["rpx_sha256"]
    src_rpx = find_matching_rpx(args.game, expected_sha)

    local_rpx = ROOT / ".local/game/U-King.rpx"
    local_rpx.parent.mkdir(parents=True, exist_ok=True)
    if src_rpx != local_rpx:
        shutil.copy2(src_rpx, local_rpx)
    if sha256_file(local_rpx) != expected_sha:
        raise RuntimeError("Copied RPX failed SHA-256 verification")

    cfg_path = ROOT / ".local/config.json"
    cfg = json.loads(cfg_path.read_text()) if cfg_path.is_file() else {}
    cfg["rpx"] = str(local_rpx)
    cfg["rpx_sha256"] = expected_sha
    if args.switch_repo:
        cfg["switch_repo"] = str(args.switch_repo.expanduser().resolve())
    cfg_path.write_text(json.dumps(cfg, indent=2, sort_keys=True) + "\n")
    print(json.dumps({"status": "ready", "rpx": str(local_rpx), "sha256": expected_sha}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
