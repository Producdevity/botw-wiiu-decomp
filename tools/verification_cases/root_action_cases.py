"""Synthetic traces for AssassinBossRoot, AssassinBossIronBallAttack, DgnObjDlcGondolaCreateTag, and EnemyNormal."""

from __future__ import annotations

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def _pack(value: int | float) -> bytes:
    if isinstance(value, float):
        return struct.pack(">f", value)
    return struct.pack(">I", value & 0xFFFFFFFF)


def _mp(addr: int, *vals: int | float | bytes) -> TraceMemPatch:
    return TraceMemPatch(
        addr,
        b"".join(v if isinstance(v, bytes) else _pack(v) for v in vals),
    )


def _assassin_boss_root_destroy_cases(linked: bool) -> list[TraceCase]:
    entry = 0x024F32E4
    base = 0x88400000
    self_ptr = base
    actor = base + 0x1000
    actor_vt = base + 0x2000
    iron_ball_num = base + 0x2100
    link0 = base + 0x2200
    link1 = base + 0x2240
    link2 = base + 0x2280
    spare_link = base + 0x22C0
    link_mgr = base + 0x2300
    handle_obj = base + 0x2340
    target_actor = base + 0x2400
    target_vt = base + 0x2600
    cb_tgt0 = base + 0x2700
    cb_tgt1 = base + 0x2740
    cb_tgt2 = base + 0x2780
    cb_tgt3 = base + 0x27C0
    cb_vt = base + 0x2800

    fn_actor_rtti = 0x04009400
    fn_target_rtti = 0x04009404
    fn_cb_dtor = 0x04009408

    def base_patches(
        *,
        has_num: bool = True,
        num_val: int = 0,
        actor_ptr: int = actor,
        rtti_guard0: int = 1,
        rtti_guard1: int = 1,
        cb_targets: tuple[int, int, int, int] = (0, 0, 0, 0),
    ) -> list[TraceMemPatch]:
        return [
            _mp(self_ptr, actor_ptr, 0, 0, 0x100CEE38),
            _mp(self_ptr + 0x20, 0),
            _mp(self_ptr + 0x18C, 0),
            _mp(self_ptr + 0x1A4, 0),
            _mp(self_ptr + 0x1B4, iron_ball_num if has_num else 0),
            _mp(self_ptr + 0x1BC + 0x08, cb_targets[3]),
            _mp(self_ptr + 0x1D4 + 0x08, cb_targets[2]),
            _mp(self_ptr + 0x1EC + 0x08, cb_targets[1]),
            _mp(self_ptr + 0x204 + 0x08, cb_targets[0]),
            _mp(iron_ball_num, num_val),
            _mp(actor + 0xE8, actor_vt),
            _mp(actor_vt + 0x0C, fn_actor_rtti),
            _mp(target_actor + 0xE8, target_vt),
            _mp(target_vt + 0x0C, fn_target_rtti),
            _mp(cb_tgt0 + 0x1C, cb_vt),
            _mp(cb_tgt1 + 0x1C, cb_vt),
            _mp(cb_tgt2 + 0x1C, cb_vt),
            _mp(cb_tgt3 + 0x1C, cb_vt),
            _mp(cb_vt + 0x64, fn_cb_dtor),
            _mp(0x104867BC, rtti_guard0),
            _mp(0x104867B8, 0x100CED08),
            _mp(0x10485CD8, rtti_guard1),
            _mp(0x10485CDC, 0x100CEC28),
            _mp(link0, link_mgr, 1, bytes([1, 0, 0, 0])),
            _mp(link1, link_mgr, 0xFFFFFFFF, bytes([0, 0, 0, 0])),
            _mp(link2, link_mgr, 7, bytes([2, 0, 0, 0])),
            _mp(spare_link, link_mgr, 5, bytes([3, 0, 0, 0])),
        ]

    def mock_dtor_tail(flags: int, cb_count: int) -> list[TraceCallMock]:
        calls = [TraceCallMock(0x0378DA14) for _ in range(3)]
        calls.extend(TraceCallMock(fn_cb_dtor) for _ in range(cb_count))
        if linked:
            calls.extend(TraceCallMock(0x0378DA14) for _ in range(6))
            calls.append(TraceCallMock(0x037B7D90))
        else:
            calls.append(TraceCallMock(0x024F5DB4))
        if flags & 1:
            calls.append(TraceCallMock(0x0308E6D0))
        return calls

    def mock_release_post() -> list[TraceCallMock]:
        if linked:
            return [TraceCallMock(0x031F9D20)]
        return [TraceCallMock(0x030E0984), TraceCallMock(0x031F9D70)]

    return [
        # 1. Null self -> immediate return.
        TraceCase(entry_addr=entry, gpr=[0, 1], mem_patches=[], calls=[]),
        # 2. Null mIronBallNum_s, flags=0, no callback targets.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=base_patches(has_num=False),
            calls=mock_dtor_tail(0, 0),
        ),
        # 3. Lazy RTTI init + null actor.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=base_patches(has_num=True, actor_ptr=0, rtti_guard0=0),
            calls=mock_dtor_tail(0, 0),
        ),
        # 4. Actor RTTI fails + flags=1 (operator delete) + all 4 callbacks non-null.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 1],
            mem_patches=base_patches(
                has_num=True,
                cb_targets=(cb_tgt0, cb_tgt1, cb_tgt2, cb_tgt3),
            ),
            calls=[
                TraceCallMock(fn_actor_rtti, ret_r3=0),
                *mock_dtor_tail(1, 4),
            ],
        ),
        # 5. Full loop (i=0 inactive, i=1 link_id==-1, i=2 target!=0+rtti=1) + SpareBall0 (rtti=0).
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=base_patches(has_num=True, num_val=3, rtti_guard1=0),
            calls=[
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030B0FBC)]),
                # i = 0: inactive link
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link0),
                TraceCallMock(0x0378DA88, ret_r3=0),
                TraceCallMock(0x03126CB0),
                # i = 1: active link with link_id == -1
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link1),
                TraceCallMock(0x0378DA88, ret_r3=1),
                TraceCallMock(0x031F9DC0),
                *mock_release_post(),
                TraceCallMock(0x03126CB0),
                # i = 2: active link with target != 0, lazy RTTI init, rtti=1, handle!=0
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link2),
                TraceCallMock(0x0378DA88, ret_r3=1),
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=1),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030BB69C),
                *mock_release_post(),
                TraceCallMock(0x03126CB0),
                # SpareBall0: active link with target != 0, rtti=0, handle!=0
                TraceCallMock(0x031271F0, ret_r3=spare_link),
                TraceCallMock(0x0378DA88, ret_r3=1),
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=0),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030BB69C),
                *mock_release_post(),
                TraceCallMock(0x03126CB0),
                *mock_dtor_tail(0, 0),
            ],
        ),
        # 6. i=0 target==0 & handle==0 + SpareBall0 link_id==-1.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=[
                *base_patches(has_num=True, num_val=1),
                _mp(spare_link, link_mgr, 0xFFFFFFFF, bytes([0, 0, 0, 0])),
            ],
            calls=[
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030B0FBC)]),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link0),
                TraceCallMock(0x0378DA88, ret_r3=1),
                TraceCallMock(0x0378D87C, ret_r3=0),
                TraceCallMock(0x0378D8DC, ret_r3=0),
                *mock_release_post(),
                TraceCallMock(0x03126CB0),
                TraceCallMock(0x031271F0, ret_r3=spare_link),
                TraceCallMock(0x0378DA88, ret_r3=1),
                TraceCallMock(0x031F9DC0),
                *mock_release_post(),
                TraceCallMock(0x03126CB0),
                *mock_dtor_tail(0, 0),
            ],
        ),
        # 7. num_val == 0 + SpareBall0 inactive.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=base_patches(has_num=True, num_val=0),
            calls=[
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030B0FBC)]),
                TraceCallMock(0x031271F0, ret_r3=spare_link),
                TraceCallMock(0x0378DA88, ret_r3=0),
                TraceCallMock(0x03126CB0),
                *mock_dtor_tail(0, 0),
            ],
        ),
    ]


def _assassin_boss_root_init_cases(linked: bool) -> list[TraceCase]:
    entry = 0x024F3738
    base = 0x88410000
    self_ptr = base
    heap_ptr = base + 0x400
    iron_ball_num = base + 0x500

    base_init_addr = 0x025E7548 if linked else 0x024F5ED4

    return [
        # 1. Base init fails -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, heap_ptr],
            mem_patches=[_mp(self_ptr + 0x1B4, iron_ball_num), _mp(iron_ball_num, 2)],
            calls=[TraceCallMock(base_init_addr, ret_r3=0)],
        ),
        # 2. Base init succeeds, iron_ball_num == 0 -> only SpareBall registered.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, heap_ptr],
            mem_patches=[_mp(self_ptr + 0x1B4, iron_ball_num), _mp(iron_ball_num, 0)],
            calls=[
                TraceCallMock(base_init_addr, ret_r3=1),
                TraceCallMock(0x024F6BCC),
            ],
        ),
        # 3. Base init succeeds, iron_ball_num == 3 -> 3 IronBalls + SpareBall.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, heap_ptr],
            mem_patches=[_mp(self_ptr + 0x1B4, iron_ball_num), _mp(iron_ball_num, 3)],
            calls=[
                TraceCallMock(base_init_addr, ret_r3=1),
                TraceCallMock(0x024F6BCC),
                TraceCallMock(0x024F6BCC),
                TraceCallMock(0x024F6BCC),
                TraceCallMock(0x024F6BCC),
            ],
        ),
    ]


def _assassin_boss_iron_ball_enter_cases() -> list[TraceCase]:
    entry = 0x020F0014
    base = 0x88420000
    self_ptr = base
    flags_buf = base + 0x200

    return [
        # 1. Count == 0 -> sets mField30 = 0 and Flag_Changeable without touching buffer.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=[
                _mp(self_ptr + 0x08, bytes([0, 0, 0, 0x01])),
                _mp(self_ptr + 0x28, 0, 0, 0x12345678),
            ],
            calls=[],
        ),
        # 2. Negative count -> early return.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=[
                _mp(self_ptr + 0x08, bytes([0, 0, 0, 0x00])),
                _mp(self_ptr + 0x28, 0xFFFFFFFE, flags_buf, 7),
            ],
            calls=[],
        ),
        # 3. Positive count == 4 -> clears all 4 spawned flags and preserves other flag bits.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, 0],
            mem_patches=[
                _mp(self_ptr + 0x08, bytes([0, 0, 0, 0x11])),
                _mp(self_ptr + 0x28, 4, flags_buf, 99),
                _mp(flags_buf, bytes([1, 2, 3, 4])),
            ],
            calls=[],
        ),
    ]


def _assassin_boss_iron_ball_calc_cases(linked: bool) -> list[TraceCase]:
    entry = 0x020F0054
    base = 0x88430000
    self_ptr = base
    self_vt = base + 0x200
    actor = base + 0x1000
    actor_vt = base + 0x2000
    as_ctrl = base + 0x2100
    num_ptr = base + 0x2200
    atk_ptr = base + 0x2204
    parts_str = base + 0x2210
    ss_vt = base + 0x2240
    slots_buf = base + 0x2400
    spawned_buf = base + 0x2600
    link0 = base + 0x2700
    link1 = base + 0x2720
    link2 = base + 0x2740
    link_final = base + 0x2760
    link_mgr = base + 0x2780
    handle_obj = base + 0x27C0
    target_actor = base + 0x2800
    target_vt = base + 0x2A00
    mtx_buf = base + 0x2B00

    fn_actor_rtti = 0x04009500
    fn_target_rtti = 0x04009504
    fn_ss_term = 0x04009508
    fn_vec_a = 0x0400950C
    fn_vec_b = 0x04009510

    def base_patches(
        *,
        actor_ptr: int = actor,
        num_val: int = 3,
        atk_val: int = 2,
        spawned: bytes = b"\x01\x00\x00\x00",
        rtti_guard0: int = 1,
        rtti_guard1: int = 1,
    ) -> list[TraceMemPatch]:
        return [
            _mp(self_ptr, actor_ptr, 0, 0, self_vt),
            _mp(self_ptr + 0x10, num_ptr, atk_ptr, parts_str, ss_vt),
            _mp(self_ptr + 0x20, 3, slots_buf, 3, spawned_buf, 0),
            _mp(self_vt + 0x104, fn_vec_a),
            _mp(self_vt + 0x10C, fn_vec_b),
            _mp(ss_vt + 0x1C, fn_ss_term),
            _mp(num_ptr, num_val, atk_val),
            _mp(parts_str, b"Ball\x00\x00\x00\x00"),
            _mp(spawned_buf, spawned),
            _mp(slots_buf + 0 * 0x5C + 0x58, 0),
            _mp(slots_buf + 1 * 0x5C + 0x58, 0),
            _mp(slots_buf + 2 * 0x5C + 0x58, 0),
            _mp(actor + 0xE8, actor_vt),
            _mp(actor + 0x204, 1.5),
            _mp(actor + 0x214, 2.5),
            _mp(actor + 0x224, -3.5),
            _mp(actor + 0x394, as_ctrl),
            _mp(actor_vt + 0x0C, fn_actor_rtti),
            _mp(target_actor + 0xE8, target_vt),
            _mp(target_vt + 0x0C, fn_target_rtti),
            _mp(0x104867BC, rtti_guard0),
            _mp(0x104867B8, 0x1001E148),
            _mp(0x10485CD8, rtti_guard1),
            _mp(0x10485CDC, 0x1001E0D8),
            _mp(link0, link_mgr, 0xFFFFFFFF, bytes([0, 0, 0, 0])),
            _mp(link1, link_mgr, 4, bytes([1, 0, 0, 0])),
            _mp(link2, link_mgr, 9, bytes([2, 0, 0, 0])),
            _mp(link_final, link_mgr, 0xFFFFFFFF, bytes([0, 0, 0, 0])),
            _mp(mtx_buf + 0x0C, 10.0),
            _mp(mtx_buf + 0x1C, 20.0),
            _mp(mtx_buf + 0x2C, 30.0),
            # Fallback matrix returned by linked getActorSubPtrA_030e3a9c when actorRef+4 == 0.
            _mp(0x10549864 + 0x0C, 10.0),
            _mp(0x10549864 + 0x1C, 20.0),
            _mp(0x10549864 + 0x2C, 30.0),
        ]

    def mock_get_mtx() -> list[TraceCallMock]:
        if linked:
            return []
        return [TraceCallMock(0x030E3A9C, ret_r3=mtx_buf)]

    def mock_ref_dtor() -> list[TraceCallMock]:
        return [TraceCallMock(0x031F9D20 if linked else 0x031F9D70)]

    def mock_dispatch_final() -> list[TraceCallMock]:
        if not linked:
            return [TraceCallMock(0x02B38A6C, ret_r3=1)]
        return [
            TraceCallMock(0x031F9DC0),
            TraceCallMock(0x02B38A20, ret_r3=1),
            TraceCallMock(0x031F9D20),
        ]

    def mock_vec_tail() -> list[TraceCallMock]:
        return [
            TraceCallMock(
                fn_vec_a,
                out_writes=[TraceOutWrite(0, 1, 0, _pack(1.0) + _pack(2.0) + _pack(3.0))],
            ),
            TraceCallMock(
                fn_vec_b,
                out_writes=[TraceOutWrite(0, 1, 0, _pack(4.0) + _pack(5.0) + _pack(6.0))],
            ),
            TraceCallMock(0x0378DCE8),
            TraceCallMock(0x0378DC60),
            TraceCallMock(0x02022594),
            *mock_dispatch_final(),
        ]

    return [
        # 1. AS check fails -> early return.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(),
            calls=[TraceCallMock(0x0370F324, ret_r3=0)],
        ),
        # 2. AS check passes (clears mActor), lazy RTTI init, null actor -> early return.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(rtti_guard0=0),
            calls=[
                TraceCallMock(
                    0x0370F324,
                    ret_r3=1,
                    out_writes=[TraceOutWrite(1, 0, self_ptr, _pack(0))],
                )
            ],
        ),
        # 3. AS check passes, actor RTTI fails -> early return.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(0x0370F324, ret_r3=1),
                TraceCallMock(fn_actor_rtti, ret_r3=0),
            ],
        ),
        # 4. iron_ball_num <= 0 -> direct lookup with best_idx == -1, buffer clamps to slot 0.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(num_val=0),
            calls=[
                TraceCallMock(0x0370F324, ret_r3=1),
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030B0FBC)]),
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link_final),
                *mock_vec_tail(),
            ],
        ),
        # 5. iron_ball_num == 3: i=0 skipped (spawned), i=1 link_id==-1 (dist 50), i=2 valid target (dist 10).
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(num_val=3, spawned=b"\x01\x00\x00\x00", rtti_guard1=0),
            calls=[
                TraceCallMock(0x0370F324, ret_r3=1),
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030B0FBC)]),
                # i = 1: link_id == -1
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link0),
                TraceCallMock(0x031F9DC0),
                *mock_get_mtx(),
                TraceCallMock(0x03C6FD44, ret_f1=50.0),
                *mock_ref_dtor(),
                # i = 2: link_id == 4, handle!=0, target!=0, lazy RTTI init, rtti=1, closer dist
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link1),
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=1),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030BB69C),
                *mock_get_mtx(),
                TraceCallMock(0x03C6FD44, ret_f1=10.0),
                *mock_ref_dtor(),
                # Final lookup for best_idx == 2
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link_final),
                *mock_vec_tail(),
            ],
        ),
        # 6. iron_ball_num == 2: i=0 target rtti=0 (dist 20), i=1 target==0 & handle==0 (dist 30 -> keep 0).
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(num_val=2, spawned=b"\x00\x00\x00\x00"),
            calls=[
                TraceCallMock(0x0370F324, ret_r3=1),
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030B0FBC)]),
                # i = 0: target!=0, rtti=0 -> casts to null, handle!=0
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link1),
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=0),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030BB69C),
                *mock_get_mtx(),
                TraceCallMock(0x03C6FD44, ret_f1=20.0),
                *mock_ref_dtor(),
                # i = 1: handle==0, target==0, larger dist -> keeps best_idx == 0
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link2),
                TraceCallMock(0x0378D87C, ret_r3=0),
                TraceCallMock(0x0378D8DC, ret_r3=0),
                *mock_get_mtx(),
                TraceCallMock(0x03C6FD44, ret_f1=30.0),
                *mock_ref_dtor(),
                # Final lookup for best_idx == 0
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ret_r3=link_final),
                *mock_vec_tail(),
            ],
        ),
    ]


def _gondola_calc_cases(linked: bool) -> list[TraceCase]:
    entry = 0x020752F0
    base = 0x88440000
    self_ptr = base
    interval_ptr = base + 0x800
    world_mgr = base + 0x900
    dt0_ptr = base + 0x9E0
    dt1_ptr = base + 0x9E4
    ptrs_buf = base + 0xA00
    node0 = base + 0xB00
    node1 = base + 0xB40

    def mock_reg_link() -> list[TraceCallMock]:
        if linked:
            return [
                TraceCallMock(0x0378C788, ret_r3=0),
                TraceCallMock(0x0378C7B0, ret_r3=0),
            ]
        return [TraceCallMock(0x02075120)]

    def base_patches(
        *,
        init_slots: list[tuple[int, int]] | None = None,
        cur_slot: tuple[int, int] = (0, 0),
        timer: float = 1.0,
        interval: float = 5.0,
        slot_idx: int = 1,
        dt0: float = 0.25,
        dt1: float = 0.5,
        arr_size: int = 0,
        arr_cap: int = 0,
        arr_elems: tuple[int, ...] = (),
    ) -> list[TraceMemPatch]:
        slots = init_slots if init_slots is not None else [(0, 0)] * 5
        patches = [
            _mp(self_ptr + 0x18, interval_ptr),
            _mp(self_ptr + 0x20, arr_size, arr_cap, ptrs_buf, 0),
            _mp(self_ptr + 0x670, cur_slot[0], bytes([cur_slot[1], 0, 0, 0])),
            _mp(self_ptr + 0x6AC, timer),
            _mp(interval_ptr, interval),
            _mp(0x1047C258, world_mgr),
            _mp(0x1054ABA0 - 4, 0, slot_idx, slot_idx),
            _mp(world_mgr + 0xCC, dt0_ptr, dt1_ptr, dt0_ptr),
            _mp(dt0_ptr, dt0, dt1),
            _mp(node0, 0, 0, 0),
            _mp(node1, 0, 0, 0),
        ]
        for i, (w0, b4) in enumerate(slots):
            patches.append(_mp(self_ptr + 0x648 + i * 8, w0, bytes([b4, 0, 0, 0])))
        if arr_elems:
            patches.append(_mp(ptrs_buf, *arr_elems))
        return patches

    return [
        # 1. Initial slots 0 (word0!=0) & 1 (byte4!=0) active; core_idx=1; new_timer == interval (exact bound); empty array.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(
                init_slots=[(1, 0), (0, 1), (0, 0), (0, 0), (0, 0)],
                timer=4.5,
                interval=5.0,
                slot_idx=1,
                dt0=0.25,
                dt1=0.5,
            ),
            calls=[
                *mock_reg_link(),
                *mock_reg_link(),
                TraceCallMock(0x020077C4, ret_r3=1),
            ],
        ),
        # 2. slot_idx >= 3 (clamps to +0xCC), timer > interval, cur_slot empty -> spawns & resets timer; 2 alive elems.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(
                cur_slot=(0, 0),
                timer=4.5,
                interval=4.6,
                slot_idx=5,
                dt0=0.5,
                arr_size=2,
                arr_cap=2,
                arr_elems=(node0, node1),
            ),
            calls=[
                TraceCallMock(0x020077C4, ret_r3=0),
                *mock_reg_link(),
                *([] if linked else [TraceCallMock(0x02074D90)]),
                TraceCallMock(0x0378DA88, ret_r3=1),
                TraceCallMock(0x0378DA88, ret_r3=1),
            ],
        ),
        # 3. timer > interval, cur_slot word0!=0 (skip spawn); array [alive, dead] -> erases dead & restarts.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(
                cur_slot=(1, 0),
                timer=5.0,
                interval=5.0,
                slot_idx=1,
                dt1=0.5,
                arr_size=2,
                arr_cap=32,
                arr_elems=(node0, node1),
            ),
            calls=[
                TraceCallMock(0x020077C4, ret_r3=0),
                *mock_reg_link(),
                TraceCallMock(0x0378DA88, ret_r3=1),
                TraceCallMock(0x0378DA88, ret_r3=0),
                TraceCallMock(0x0378DA14),
                *(
                    []
                    if linked
                    else [
                        TraceCallMock(
                            0x0308EB18,
                            out_writes=[TraceOutWrite(0, 0, 0, _pack(1))],
                        )
                    ]
                ),
                TraceCallMock(0x0378DA88, ret_r3=1),
            ],
        ),
        # 4. timer > interval, cur_slot byte4!=0 (skip spawn); 1 dead element erased.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr],
            mem_patches=base_patches(
                cur_slot=(0, 1),
                timer=5.0,
                interval=4.0,
                slot_idx=0,
                dt0=0.5,
                arr_size=1,
                arr_cap=32,
                arr_elems=(node0,),
            ),
            calls=[
                TraceCallMock(0x020077C4, ret_r3=0),
                *mock_reg_link(),
                TraceCallMock(0x0378DA88, ret_r3=0),
                TraceCallMock(0x0378DA14),
                *(
                    []
                    if linked
                    else [
                        TraceCallMock(
                            0x0308EB18,
                            out_writes=[TraceOutWrite(0, 0, 0, _pack(0))],
                        )
                    ]
                ),
            ],
        ),
    ]


def _gondola_handle_message_cases(linked: bool) -> list[TraceCase]:
    entry = 0x02075810
    base = 0x88450000
    self_ptr = base
    msg_ptr = base + 0x800
    msg_vt = base + 0x840
    type_buf = base + 0x880
    type2_buf = base + 0x884
    user_data = base + 0x8C0
    sender_buf = base + 0x900
    recv_mismatch_w0 = base + 0x920
    recv_mismatch_w1 = base + 0x930
    recv_match = base + 0x940
    ptrs20 = base + 0xA00
    ptrs234 = base + 0xA40
    link0 = base + 0xB00
    link1 = base + 0xB20
    link2 = base + 0xB40
    link3 = base + 0xB60
    link_mgr = base + 0xB80
    handle_obj = base + 0xBC0
    target_actor = base + 0xC00
    target_vt = base + 0xE00

    fn_msg_type = 0x04009600
    fn_msg_data = 0x04009604
    fn_msg_sender = 0x04009608
    fn_target_rtti = 0x0400960C

    def base_patches(
        *,
        type0: int = 0x08000041,
        type1: int = 0x03000003,
        arr20: tuple[int, ...] = (),
        arr234: tuple[int, ...] = (),
        rtti_guard: int = 1,
    ) -> list[TraceMemPatch]:
        patches = [
            _mp(self_ptr + 0x20, len(arr20), 32, ptrs20, 0),
            _mp(self_ptr + 0x234, len(arr234), 64, ptrs234, 0),
            _mp(msg_ptr, msg_vt),
            _mp(msg_vt + 0x14, fn_msg_sender),
            _mp(msg_vt + 0x24, fn_msg_type),
            _mp(msg_vt + 0x2C, fn_msg_data),
            _mp(type_buf, type0, type1),
            _mp(user_data, 0, 0, 0, 0),
            _mp(sender_buf, 0x11223344, 0x55667788, 0x99AABBCC, 0xDDEEFF00),
            _mp(recv_mismatch_w0, 0xAAAAAAAA, 0x55667788),
            _mp(recv_mismatch_w1, 0x11223344, 0xBBBBBBBB),
            _mp(recv_match, 0x11223344, 0x55667788),
            _mp(target_actor + 0xE8, target_vt),
            _mp(target_vt + 0x0C, fn_target_rtti),
            _mp(0x10485CD8, rtti_guard),
            _mp(0x10485CDC, 0x1000C8E8),
            _mp(link0, link_mgr, 0xFFFFFFFF, bytes([0, 0, 0, 0])),
            _mp(link1, link_mgr, 5, bytes([1, 0, 0, 0])),
            _mp(link2, link_mgr, 6, bytes([2, 0, 0, 0])),
            _mp(link3, link_mgr, 7, bytes([3, 0, 0, 0])),
        ]
        if arr20:
            patches.append(_mp(ptrs20, *arr20))
        if arr234:
            patches.append(_mp(ptrs234, *arr234))
        return patches

    def mock_ref_dtor() -> list[TraceCallMock]:
        return [TraceCallMock(0x031F9D20 if linked else 0x031F9D70)]

    return [
        # 1. type0 == 0x08000041, user_data != 0, empty array.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(type0=0x08000041, arr20=()),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_data, ret_r3=user_data),
                TraceCallMock(0x0378DC60),
                TraceCallMock(0x02022594),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
            ],
        ),
        # 2. type0 == 0x08000041: idx=0 (link_id==-1), idx=1 (mismatch w0), idx=2 (mismatch w1), idx=3 (match -> erase).
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(
                type0=0x08000041,
                arr20=(link0, link1, link2, link3),
                rtti_guard=0,
            ),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_data, ret_r3=user_data),
                TraceCallMock(0x0378DC60),
                TraceCallMock(0x02022594),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                # idx = 0: link_id == -1
                TraceCallMock(0x031F9DC0),
                *mock_ref_dtor(),
                # idx = 1: lazy RTTI init, rtti=1, ref+4 set, word0 mismatch
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=1),
                TraceCallMock(
                    0x031F9DC0,
                    out_writes=[TraceOutWrite(0, 0, 4, _pack(target_actor))],
                ),
                TraceCallMock(0x030BB69C),
                TraceCallMock(0x030E0414, ret_r3=recv_mismatch_w0),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                *mock_ref_dtor(),
                # idx = 2: word0 matches, word1 mismatch
                TraceCallMock(0x0378D87C, ret_r3=0),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=1),
                TraceCallMock(
                    0x031F9DC0,
                    out_writes=[TraceOutWrite(0, 0, 4, _pack(target_actor))],
                ),
                TraceCallMock(0x030E0414, ret_r3=recv_mismatch_w1),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                *mock_ref_dtor(),
                # idx = 3: exact match -> erase & return false
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=1),
                TraceCallMock(
                    0x031F9DC0,
                    out_writes=[TraceOutWrite(0, 0, 4, _pack(target_actor))],
                ),
                TraceCallMock(0x030BB69C),
                TraceCallMock(0x030E0414, ret_r3=recv_match),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                TraceCallMock(0x0378DA14),
                *([] if linked else [TraceCallMock(0x0308EB18)]),
                *mock_ref_dtor(),
            ],
        ),
        # 3. type0 == 0x08000041: idx=0 rtti==0 (casts to null), idx=1 target==0 -> finishes loop.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(type0=0x08000041, arr20=(link1, link2)),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_data, ret_r3=user_data),
                TraceCallMock(0x0378DC60),
                TraceCallMock(0x02022594),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                # idx = 0: target rtti == 0
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=0),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030BB69C),
                *mock_ref_dtor(),
                # idx = 1: target == 0
                TraceCallMock(0x0378D87C, ret_r3=0),
                TraceCallMock(0x0378D8DC, ret_r3=0),
                *mock_ref_dtor(),
            ],
        ),
        # 4. type0 == 0x08000041 with user_data == 0 -> falls through to type1 == 0x03000003.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(
                type0=0x08000041,
                type1=0x03000003,
                arr20=(link0, link1),
                arr234=(link2, link3),
            ),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_data, ret_r3=0),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
                TraceCallMock(0x020755B0),
                TraceCallMock(0x020755B0),
                TraceCallMock(0x020755B0),
                TraceCallMock(0x020755B0),
            ],
        ),
        # 5. type0 != 0x08000041, type1 == 0x03000004 (upper bound) -> both arrays processed.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(
                type0=0x01000001,
                type1=0x03000004,
                arr20=(link0,),
                arr234=(link1,),
            ),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
                TraceCallMock(0x020755B0),
                TraceCallMock(0x020755B0),
            ],
        ),
        # 6. type1 == 0x03000002 (below range) -> early return false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(type0=0x01000001, type1=0x03000002),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
            ],
        ),
        # 7. type1 == 0x03000005 (above range) -> early return false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(type0=0x01000001, type1=0x03000005),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
            ],
        ),
    ]


def _enemy_normal_handle_message_cases(linked: bool) -> list[TraceCase]:
    entry = 0x025C6F80
    base = 0x88460000
    self_ptr = base
    self_vt = base + 0x400
    actor = base + 0x1000
    actor_vt = base + 0x1C00
    actor_sub39c = base + 0x1D00
    actor_sub78 = base + 0x1E00
    actor_sub3b0 = base + 0x2100
    buf_arr = base + 0x2140
    entry0 = base + 0x2200
    entry2 = base + 0x2400
    msg_ptr = base + 0x2600
    msg_vt = base + 0x2640
    type_buf = base + 0x2680
    type2_buf = base + 0x2684
    data_buf = base + 0x26C0
    sender_buf = base + 0x2700
    sub_vt = base + 0x2740
    mgr_obj = base + 0x2780
    rng_obj = base + 0x27C0

    fn_msg_type = 0x04009700
    fn_msg_data = 0x04009704
    fn_msg_sender = 0x04009708
    fn_actor_rtti = 0x0400970C
    fn_sub_reset = 0x04009710
    fn_self_24c = 0x04009714
    fn_self_184 = 0x04009718
    fn_self_16c = 0x0400971C

    def base_patches(
        *,
        type0: int = 0x01000001,
        type1: int = 0x080000B3,
        flag10c: int = 0,
        flag140: int = 0,
        flag164: int = 0,
        flag1d4: int = 0,
        flags28c: int = 2,
        mgr_ptr: int = mgr_obj,
        buf_size: int = 3,
        entry0_flag: int = 1,
        entry2_flag: int = 1,
    ) -> list[TraceMemPatch]:
        return [
            _mp(self_ptr, actor, 0, 0, self_vt),
            _mp(self_vt + 0x16C, fn_self_16c),
            _mp(self_vt + 0x184, fn_self_184),
            _mp(self_vt + 0x24C, fn_self_24c),
            _mp(self_ptr + 0x10C, bytes([flag10c, 0, 0, 0]), sub_vt),
            _mp(self_ptr + 0x140, bytes([flag140, 0, 0, 0])),
            _mp(self_ptr + 0x164, bytes([flag164, 0, 0, 0])),
            _mp(self_ptr + 0x1D4, bytes([flag1d4, 0, 0, 0]), sub_vt),
            _mp(self_ptr + 0x228, bytes([0, 0, 0, 0]), sub_vt),
            _mp(self_ptr + 0x28C, flags28c),
            _mp(sub_vt + 0x1C, fn_sub_reset),
            _mp(actor + 0xE8, actor_vt),
            _mp(actor + 0x39C, actor_sub39c),
            _mp(actor + 0x3B0, actor_sub3b0),
            _mp(actor_sub3b0 + 0x14, 0x02000000),
            _mp(actor_vt + 0x0C, fn_actor_rtti),
            _mp(actor_sub39c + 0x78, actor_sub78),
            _mp(actor_sub78 + 0x240, buf_size, buf_arr),
            _mp(buf_arr, entry0, entry0, entry2),
            _mp(entry0 + 0x120, bytes([entry0_flag, 0, 0, 0])),
            _mp(entry2 + 0x120, bytes([entry2_flag, 0, 0, 0])),
            _mp(msg_ptr, msg_vt),
            _mp(msg_vt + 0x14, fn_msg_sender),
            _mp(msg_vt + 0x24, fn_msg_type),
            _mp(msg_vt + 0x2C, fn_msg_data),
            _mp(type_buf, type0, type1),
            _mp(data_buf, 0, 0, 0, 0),
            _mp(sender_buf, 0x12345678, 0x23456789, 0x3456789A, 0x456789AB, 0xDEADBEEF),
            _mp(0x10463578, mgr_ptr),
            _mp(0x1046C948, rng_obj),
            _mp(rng_obj, 0x11111111, 0x22222222, 0x33333333, 0x44444444),
            _mp(0x104867BC, 1),
            _mp(0x104867B8, 0x1016D5BC),
            _mp(0x104868F4, 1),
            _mp(0x104868F8, 0x1016D58C),
        ]

    def mock_rand_and_helper() -> list[TraceCallMock]:
        if linked:
            return []
        return [
            TraceCallMock(0x030C499C, ret_r3=0x40000000),
            TraceCallMock(0x025C239C),
        ]

    return [
        # 1. type0 == 0x080000bf, data != 0, sub_comp != 0 -> calls 0x02498ccc, returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(type0=0x080000BF),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_data, ret_r3=data_buf),
                TraceCallMock(0x0378DC60),
                TraceCallMock(0x04005140),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                (
                    TraceCallMock(fn_actor_rtti, ret_r3=1)
                    if linked
                    else TraceCallMock(0x0294F338, ret_r3=actor + 0x934)
                ),
                TraceCallMock(0x02498CCC),
                TraceCallMock(0x0378DA14),
                TraceCallMock(fn_sub_reset),
            ],
        ),
        # 2. type0 == 0x080000bf, data != 0, sub_comp == 0 -> skips 0x02498ccc, returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(type0=0x080000BF),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_data, ret_r3=data_buf),
                TraceCallMock(0x0378DC60),
                TraceCallMock(0x04005140),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                *(
                    [
                        TraceCallMock(fn_actor_rtti, ret_r3=0),
                        TraceCallMock(fn_actor_rtti, ret_r3=0),
                    ]
                    if linked
                    else [TraceCallMock(0x0294F338, ret_r3=0)]
                ),
                TraceCallMock(0x0378DA14),
                TraceCallMock(fn_sub_reset),
            ],
        ),
        # 3. type0 == 0x080000bf, data == 0 -> falls through, flag10c == 1 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(type0=0x080000BF, flag10c=1),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_msg_data, ret_r3=0),
            ],
        ),
        # 4. flag10c == 0, vcall 0x24c != 0 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=1),
            ],
        ),
        # 5. 0x02b33a1c != 0, vcall 0x16c != 0 -> resets 0xf0 receiver, returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=1),
                TraceCallMock(fn_self_184),
                TraceCallMock(fn_self_16c, ret_r3=1),
                TraceCallMock(0x0378DA14),
                TraceCallMock(fn_sub_reset),
            ],
        ),
        # 6. 0x02b33a1c != 0, vcall 0x16c == 0, mgr != 0, 0x029fc3b4 != 0 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=1),
                TraceCallMock(fn_self_184),
                TraceCallMock(fn_self_16c, ret_r3=0),
                TraceCallMock(0x029FC3B4, ret_r3=1),
            ],
        ),
        # 7. 0x02b33a1c != 0, vcall 0x16c == 0, 0x029fc3b4 == 0, flag164 == 0, flag140 bit1==0 -> returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=0, flag140=0x01, flag1d4=1),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=1),
                TraceCallMock(fn_self_184),
                TraceCallMock(fn_self_16c, ret_r3=0),
                TraceCallMock(0x029FC3B4, ret_r3=0),
                TraceCallMock(0x0378DA14),
                TraceCallMock(fn_sub_reset),
                *mock_rand_and_helper(),
            ],
        ),
        # 8. 0x02b33a1c != 0, vcall 0x16c == 0, mgr == 0, flag164 == 1, flag140 bit1==1 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(mgr_ptr=0, flag164=1, flag140=0x02, flag1d4=1),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=1),
                TraceCallMock(fn_self_184),
                TraceCallMock(fn_self_16c, ret_r3=0),
                TraceCallMock(0x0378DA14),
                TraceCallMock(fn_sub_reset),
            ],
        ),
        # 9. 0x02b33a1c == 0, flag164 == 0, 0x02b36164 != 0, flag10c == 0 -> random timer + returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=0, flag1d4=1),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
                TraceCallMock(0x02B36164, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030C499C, ret_r3=0x60000000)]),
                TraceCallMock(0x0378DA14),
                TraceCallMock(fn_sub_reset),
                *([] if linked else [TraceCallMock(0x025C239C)]),
            ],
        ),
        # 10. 0x02b33a1c == 0, flag164 == 0, 0x02b36164 != 0 sets flag10c = 1 -> skips inner block, returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=0),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
                TraceCallMock(
                    0x02B36164,
                    ret_r3=1,
                    out_writes=[TraceOutWrite(1, 0, self_ptr + 0x10C, b"\x01")],
                ),
            ],
        ),
        # 11. Block 4: buf_size == 3 (selects entry2), entry2+0x120 == 0 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=1, buf_size=3, entry2_flag=0),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
            ],
        ),
        # 12. Block 4: buf_size == 2 (clamps to entry0), flag1d4 == 1 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=0, buf_size=2, entry0_flag=1, flag1d4=1),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
                TraceCallMock(0x02B36164, ret_r3=0),
            ],
        ),
        # 13. Block 4: type1 != 0x080000b3 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=1, type1=0x080000B2),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
            ],
        ),
        # 14. Block 4: type1 == 0x080000b3, data == 0 -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=1, type1=0x080000B3),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
                TraceCallMock(fn_msg_data, ret_r3=0),
            ],
        ),
        # 15. Block 4: type1 == 0x080000b3, data != 0, flag10c == 0 & flag164 == 0 -> random + helper, returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=0, type1=0x080000B3),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
                TraceCallMock(0x02B36164, ret_r3=0),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
                TraceCallMock(fn_msg_data, ret_r3=data_buf),
                TraceCallMock(0x0378DC60),
                TraceCallMock(0x04005140),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
                *mock_rand_and_helper(),
            ],
        ),
        # 16. Block 4: type1 == 0x080000b3, data != 0, flag164 == 1 -> skips random, returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(flag164=1, type1=0x080000B3),
            calls=[
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                TraceCallMock(fn_self_24c, ret_r3=0),
                TraceCallMock(0x02B33A1C, ret_r3=0),
                TraceCallMock(fn_msg_type, ret_r3=type2_buf),
                TraceCallMock(fn_msg_data, ret_r3=data_buf),
                TraceCallMock(0x0378DC60),
                TraceCallMock(0x04005140),
                TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
            ],
        ),
    ]


def _assassin_boss_iron_ball_init_cases(linked: bool) -> list[TraceCase]:
    entry = 0x020EFC48
    base = 0x88470000
    self_ptr = base
    heap_ptr = base + 0x200
    heap_vt = base + 0x240
    actor = base + 0x1000
    actor_vt = base + 0x1C00
    num_ptr = base + 0x1D00
    parts_str = base + 0x1D10
    ss_vt = base + 0x1D40
    slots_buf = base + 0x2000
    flags_buf = base + 0x2400
    existing_entry = base + 0x2500

    fn_heap_alloc = 0x04009800
    fn_actor_rtti = 0x04009804
    fn_ss_term = 0x04009808

    def base_patches(*, num_val: int = 2, rtti_guard: int = 1) -> list[TraceMemPatch]:
        return [
            _mp(self_ptr, actor, 0, 0, 0),
            _mp(self_ptr + 0x10, num_ptr, 0, parts_str, ss_vt),
            _mp(self_ptr + 0x20, 0, 0, 0, 0, 0),
            _mp(heap_ptr + 0x0C, heap_vt),
            _mp(heap_vt + 0x34, fn_heap_alloc),
            _mp(num_ptr, num_val),
            _mp(parts_str, b"Ball\x00\x00\x00\x00"),
            _mp(ss_vt + 0x1C, fn_ss_term),
            _mp(actor + 0xE8, actor_vt),
            _mp(actor_vt + 0x0C, fn_actor_rtti),
            _mp(0x104867BC, rtti_guard),
            _mp(0x104867B8, 0x1001E148),
            _mp(0x10549DD0, 0.0, 0.0, 0.0),
            _mp(existing_entry + 0x1C, 0),
        ]

    def mock_add_named() -> list[TraceCallMock]:
        if linked:
            return [TraceCallMock(0x03126A74, ret_r3=existing_entry)]
        return [TraceCallMock(0x03126AF4, ret_r3=1)]

    def mock_slot_init(count: int) -> list[TraceCallMock]:
        if linked:
            return []
        return [TraceCallMock(0x0378DCA0) for _ in range(count * 2)]

    return [
        # 1. num_val == 0 -> first buffer null -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, heap_ptr],
            mem_patches=base_patches(num_val=0),
            calls=[],
        ),
        # 2. First alloc succeeds, second alloc fails -> returns false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, heap_ptr],
            mem_patches=base_patches(num_val=2),
            calls=[
                TraceCallMock(fn_heap_alloc, ret_r3=slots_buf),
                *mock_slot_init(2),
                TraceCallMock(fn_heap_alloc, ret_r3=0),
            ],
        ),
        # 3. Full success with actor RTTI == 1 -> initializes 2 slots, registers 2 parts, sets actor+0x3d4.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, heap_ptr],
            mem_patches=base_patches(num_val=2, rtti_guard=0),
            calls=[
                TraceCallMock(fn_heap_alloc, ret_r3=slots_buf),
                *mock_slot_init(2),
                TraceCallMock(fn_heap_alloc, ret_r3=flags_buf),
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *([] if linked else [TraceCallMock(0x030B0FBC)]),
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                *mock_add_named(),
                TraceCallMock(fn_ss_term),
                TraceCallMock(0x030B0E10),
                *mock_add_named(),
            ],
        ),
        # 4. Success with actor RTTI == 0 -> skips parts registration, sets actor+0x3d4.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, heap_ptr],
            mem_patches=base_patches(num_val=1),
            calls=[
                TraceCallMock(fn_heap_alloc, ret_r3=slots_buf),
                *mock_slot_init(1),
                TraceCallMock(fn_heap_alloc, ret_r3=flags_buf),
                TraceCallMock(fn_actor_rtti, ret_r3=0),
            ],
        ),
    ]


def _assassin_middle_azito_handle_message_cases(linked: bool) -> list[TraceCase]:
    entry = 0x024FC654
    base = 0x88480000
    self_ptr = base
    actor = base + 0x1000
    actor_vt = base + 0x1C00
    msg_ptr = base + 0x1D00
    msg_vt = base + 0x1D40
    type_buf = base + 0x1D80
    data_buf = base + 0x1DC0
    sender_buf = base + 0x1E00
    self_str = base + 0x1E40
    other_str = base + 0x1E60
    demo_str = base + 0x1E80
    entry_str = base + 0x1EA0
    target_name_ss = base + 0x1EC0
    other_name_ss = base + 0x1EC8
    ss_vt = base + 0x1EE0
    link_mgr = base + 0x1F00
    handle_obj = base + 0x1F40
    target_actor = base + 0x2000
    target_vt = base + 0x2200
    event_mgr = base + 0x2300
    sub_obj = base + 0x2340

    fn_msg_type = 0x04009900
    fn_msg_data = 0x04009904
    fn_msg_sender = 0x04009908
    fn_actor_rtti = 0x0400990C
    fn_target_rtti = 0x04009910
    fn_ss_term = 0x04009914

    def base_patches(
        *,
        msg_type: int = 0x08000044,
        link_id: int = 0xFFFFFFFF,
        enemy_flags_a0c: int = 0,
    ) -> list[TraceMemPatch]:
        return [
            _mp(self_ptr, actor, 0, 0, 0),
            _mp(self_ptr + 0x10C, bytes([1, 0, 0, 0])),
            _mp(self_ptr + 0x2D8, entry_str, ss_vt, demo_str, ss_vt),
            _mp(self_ptr + 0x31C, link_mgr, link_id, bytes([1, 0, 0, 0])),
            _mp(actor + 0x04, self_str, ss_vt),
            _mp(actor + 0xE8, actor_vt),
            _mp(actor + 0xA0C, enemy_flags_a0c),
            _mp(actor_vt + 0x0C, fn_actor_rtti),
            _mp(target_actor + 0xE8, target_vt),
            _mp(target_vt + 0x0C, fn_target_rtti),
            _mp(msg_ptr, msg_vt),
            _mp(msg_vt + 0x14, fn_msg_sender),
            _mp(msg_vt + 0x24, fn_msg_type),
            _mp(msg_vt + 0x2C, fn_msg_data),
            _mp(type_buf, msg_type),
            _mp(data_buf, 0, 0, 0, 0),
            _mp(sender_buf, 1, 2, 3, 4),
            _mp(self_str, b"Azito\x00\x00\x00"),
            _mp(other_str, b"Other\x00\x00\x00"),
            _mp(demo_str, b"DemoA\x00\x00\x00"),
            _mp(entry_str, b"EntryA\x00\x00"),
            _mp(target_name_ss, self_str, ss_vt),
            _mp(other_name_ss, other_str, ss_vt),
            _mp(ss_vt + 0x1C, fn_ss_term),
            _mp(0x10485CD8, 1),
            _mp(0x10485CDC, 0x100D0124),
            _mp(0x104867BC, 1),
            _mp(0x104867B8, 0x100D01E4),
            _mp(0x1046D3AC, event_mgr),
        ]

    def mock_base_false() -> list[TraceCallMock]:
        if linked:
            return [TraceCallMock(fn_msg_type, ret_r3=type_buf)]
        return [TraceCallMock(0x025C6F80, ret_r3=0)]

    def mock_bind_true() -> list[TraceCallMock]:
        if not linked:
            return [TraceCallMock(0x02B3464C, ret_r3=1)]
        return [
            TraceCallMock(fn_msg_type, ret_r3=type_buf),
            TraceCallMock(fn_msg_data, ret_r3=data_buf),
            TraceCallMock(0x0378DE50, ret_r3=0),
            TraceCallMock(0x0378DCE8),
            TraceCallMock(fn_msg_sender, ret_r3=sender_buf),
        ]

    def mock_event_dispatch() -> list[TraceCallMock]:
        if not linked:
            return [
                TraceCallMock(0x031CF5FC),
                TraceCallMock(0x031CE010),
                TraceCallMock(0x031CF8D0),
            ]
        return [
            TraceCallMock(0x031CE7F8, ret_r3=sub_obj),
            TraceCallMock(0x031CE858),
            TraceCallMock(0x031CF3D4),
            TraceCallMock(0x031CF880),
        ]

    def mock_ref_dtor() -> list[TraceCallMock]:
        return [TraceCallMock(0x031F9D20 if linked else 0x031F9D70)]

    return [
        # 1. Base handleMessage_ returns false, msgType == 0x08000040 -> returns true.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(msg_type=0x08000040),
            calls=[
                *mock_base_false(),
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
            ],
        ),
        # 2. Base returns false, msgType != 0x08000040, tryBindPlayerTargetB returns 0 -> false.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(msg_type=0x01000001),
            calls=[
                *mock_base_false(),
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                (
                    TraceCallMock(fn_msg_type, ret_r3=type_buf)
                    if linked
                    else TraceCallMock(0x02B3464C, ret_r3=0)
                ),
            ],
        ),
        # 3. Bind succeeds, link_id == -1, names differ -> returns true without demo.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(msg_type=0x08000044, link_id=0xFFFFFFFF),
            calls=[
                *mock_base_false(),
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                *mock_bind_true(),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030E0578, ret_r3=other_name_ss),
                TraceCallMock(fn_ss_term),
                TraceCallMock(fn_ss_term),
                *mock_ref_dtor(),
            ],
        ),
        # 4. Bind succeeds, link_id == 5, names match, enemy flag clear -> dispatches demo & sets flag.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(msg_type=0x08000044, link_id=5, enemy_flags_a0c=0),
            calls=[
                *mock_base_false(),
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                *mock_bind_true(),
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=1),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030BB69C),
                TraceCallMock(0x030E0578, ret_r3=target_name_ss),
                TraceCallMock(fn_ss_term),
                TraceCallMock(fn_ss_term),
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                TraceCallMock(fn_ss_term),
                TraceCallMock(fn_ss_term),
                *mock_event_dispatch(),
                *mock_ref_dtor(),
            ],
        ),
        # 5. Bind succeeds, names match, enemy flag 0x200 already set -> skips demo.
        TraceCase(
            entry_addr=entry,
            gpr=[self_ptr, msg_ptr],
            mem_patches=base_patches(msg_type=0x08000044, link_id=5, enemy_flags_a0c=0x200),
            calls=[
                *mock_base_false(),
                TraceCallMock(fn_msg_type, ret_r3=type_buf),
                *mock_bind_true(),
                TraceCallMock(0x0378D87C, ret_r3=handle_obj),
                TraceCallMock(0x0378D8DC, ret_r3=target_actor),
                TraceCallMock(fn_target_rtti, ret_r3=1),
                TraceCallMock(0x031F9DC0),
                TraceCallMock(0x030BB69C),
                TraceCallMock(0x030E0578, ret_r3=target_name_ss),
                TraceCallMock(fn_ss_term),
                TraceCallMock(fn_ss_term),
                TraceCallMock(fn_actor_rtti, ret_r3=1),
                *mock_ref_dtor(),
            ],
        ),
    ]


def cases(linked: bool = True) -> list[TraceCase]:
    return [
        *_assassin_boss_root_destroy_cases(linked),
        *_assassin_boss_root_init_cases(linked),
        *_assassin_boss_iron_ball_init_cases(linked),
        *_assassin_boss_iron_ball_enter_cases(),
        *_assassin_boss_iron_ball_calc_cases(linked),
        *_gondola_calc_cases(linked),
        *_gondola_handle_message_cases(linked),
        *_enemy_normal_handle_message_cases(linked),
        *_assassin_middle_azito_handle_message_cases(linked),
    ]
