"""Run differential checks and distinguish mismatches from runner failures."""

from __future__ import annotations

import json
import subprocess


def runner_results(proc: subprocess.CompletedProcess) -> list[dict]:
    try:
        data = json.loads(proc.stdout)
    except json.JSONDecodeError as exc:
        raise RuntimeError(
            f"invalid diff_runner output (exit {proc.returncode})"
        ) from exc
    if not isinstance(data, dict):
        raise RuntimeError(f"invalid diff_runner response (exit {proc.returncode})")
    if not data.get("ok") or not isinstance(data.get("results"), list):
        raise RuntimeError(data.get("error", "missing diff_runner results"))
    results = data["results"]
    # Exit 1 is expected for a reported differential mismatch.
    if proc.returncode != 0 and not (
        proc.returncode == 1 and any(not r["passed"] for r in results)
    ):
        raise RuntimeError(f"unexpected diff_runner exit {proc.returncode}")
    return results


def run_shards(
    command: list[str], jobs: int, *, timeout: float | None = None
) -> list[dict]:
    processes = []
    try:
        for index in range(jobs):
            shard = ["--shard", f"{index}/{jobs}"] if jobs > 1 else []
            processes.append(
                subprocess.Popen(
                    command + shard,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.PIPE,
                    text=True,
                )
            )
        outputs = [proc.communicate(timeout=timeout) for proc in processes]
    except subprocess.TimeoutExpired as exc:
        raise RuntimeError(f"diff_runner shard timed out after {timeout:g}s") from exc
    finally:
        for proc in processes:
            if proc.poll() is None:
                proc.kill()
                proc.communicate()
    results = []
    for proc, (out, err) in zip(processes, outputs):
        if not out.strip():
            raise RuntimeError(err or f"diff_runner exited with code {proc.returncode}")
        results.extend(
            runner_results(
                subprocess.CompletedProcess(proc.args, proc.returncode, out, err)
            )
        )
    return results
