"""Synthetic differential inputs supplement the standard fuzz iterations."""

from __future__ import annotations

from itertools import chain
from pathlib import Path

from trace_io import save_trace

from . import (
    actor_param,
    ai_enemy_misc,
    amiibo,
    archive,
    array_runtime,
    beam_horse_cases,
    broad_phase,
    byml,
    byml_callers,
    flags,
    gpu_buffer,
    havok,
    heap,
    lyzalfos_flame,
    map_object,
    mii,
    placement,
    player,
    query_check_actor_action,
    resource,
    resource_callers,
    resource_table,
    root_action_cases,
    static_compound,
    szs,
    terrain,
    transition,
    ui,
    xlink2,
)


def write_cases(path: Path, addresses: list[str], *, linked: bool = True) -> bool:
    selected = {int(a, 16) for a in addresses}
    cases = [
        case
        for case in chain(
            heap.cases(),
            ai_enemy_misc.cases(linked),
            flags.cases(linked),
            player.cases(linked),
            query_check_actor_action.cases(linked),
            havok.cases(),
            mii.cases(),
            resource.cases(),
            resource_table.cases(linked),
            transition.cases(linked),
            resource_callers.cases(),
            root_action_cases.cases(linked),
            actor_param.cases(),
            amiibo.cases(linked),
            archive.cases(),
            array_runtime.cases(),
            byml.cases(),
            byml_callers.cases(),
            lyzalfos_flame.cases(linked),
            map_object.cases(),
            gpu_buffer.cases(),
            szs.cases(),
            placement.cases(),
            terrain.cases(),
            beam_horse_cases.cases(linked),
            broad_phase.cases(),
            static_compound.cases(),
            ui.ui_cases(linked),
            ui.update_cases(),
            ui.accessor_cases(),
            xlink2.cases(linked),
        )
        if not selected or case.entry_addr in selected
    ]
    if cases:
        save_trace(path, cases)
    return bool(cases)
