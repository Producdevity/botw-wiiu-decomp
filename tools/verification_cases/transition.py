"""State transitions with working factory and state callbacks."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

from verification_cases.resource_callers import words


def _pack(value):
    return (
        struct.pack(">f", value)
        if isinstance(value, float)
        else struct.pack(">I", value & 0xFFFFFFFF)
    )


def _guardian_mini_rolling_cases(linked):
    base = 0x88020000
    self_ptr = base
    actor = base + 0x1000
    model = base + 0x2000
    as_list = base + 0x2100
    as_arr = base + 0x2200
    child = base + 0x3000
    sub_child = base + 0x3100
    self_vt = base + 0x4000
    child_vt = base + 0x4200
    actor_vt = base + 0x4400
    target_obj = base + 0x4800
    target_vt = base + 0x4900
    sub1a0_vt = base + 0x4A00
    params = base + 0x5000
    rot_obj = base + 0x5200
    world_mgr = base + 0x5400
    dt_val = base + 0x54E0
    dt_val2 = base + 0x54E4
    rng_obj = base + 0x5500
    vec_buf = base + 0x5600
    cur_ss = base + 0x5700
    str_buf = base + 0x5800
    cond_obj = base + 0x5900
    msg_ptr = base + 0x5A00

    fn_get_cur = 0x04009100
    fn_is_failed = 0x04009104
    fn_is_fin = 0x04009108
    fn_is_chg = 0x0400910C
    fn_num_ch = 0x04009110
    fn_cur_ch2 = 0x04009114
    fn_get_ch = 0x04009118
    fn_act_126 = 0x0400911C
    fn_tgt_11 = 0x04009120
    fn_leave_keep = 0x04009124
    fn_sub1a0 = 0x04009128

    ss_vt = 0x10263910
    fn_ss_assure = 0x030B0C38

    def fbytes(*vals):
        return b"".join(_pack(v) for v in vals)

    def mp(addr, *vals):
        return TraceMemPatch(addr, b"".join(v if isinstance(v, bytes) else _pack(v) for v in vals))

    def base_patches(
        *,
        atk_type=0,
        interval=30,
        valid_chance=1,
        has_chance=0,
        flag_1cc=0,
        flag_1cd=0,
        flag_218=0,
        wait_t=0.0,
        bw_start_t=0.0,
        roll_t=0.0,
        wpn_t=0.0,
        rush_t=0.0,
        child_flags=0x00,
        as_size=2,
        front=(3.0, 0.0, 4.0),
        pos=(1.0, 2.0, 3.0),
        rush_tgt=(1.0, 2.0, 4.0),
        slot_idx=1,
    ):
        return [
            mp(self_ptr, actor, 0, 0, self_vt),
            mp(self_vt + 0xD4, fn_get_cur),
            mp(self_vt + 0x114, fn_leave_keep),
            mp(self_ptr + 0x74, 0.0, 0, 0),
            mp(self_ptr + 0xA4, str_buf + 0x40, ss_vt, str_buf + 0x50, ss_vt, str_buf + 0x60, ss_vt),
            mp(self_ptr + 0xBC, params + 0x00, params + 0x04, params + 0x24, params + 0x08),
            mp(self_ptr + 0xCC, params + 0x28),
            mp(self_ptr + 0xDC, params + 0x0C, params + 0x10, params + 0x14, params + 0x18),
            mp(self_ptr + 0xF8, params + 0x24, params + 0x1C, params + 0x20),
            mp(self_ptr + 0x10C, wait_t, wait_t, -1.0),
            mp(self_ptr + 0x124, bw_start_t, bw_start_t, -1.0),
            mp(self_ptr + 0x130, roll_t, roll_t, -1.0),
            mp(self_ptr + 0x13C, wpn_t, wpn_t, -1.0),
            mp(self_ptr + 0x148, rush_t, rush_t, -1.0),
            mp(self_ptr + 0x154, bytes([3, 1, has_chance, 0])),
            mp(self_ptr + 0x164, rush_tgt[0], rush_tgt[1], rush_tgt[2]),
            mp(self_ptr + 0x170, 0.25, 0.5, 1.0, rot_obj),
            mp(self_ptr + 0x1A0, sub1a0_vt),
            mp(self_ptr + 0x1B4, bytes([1, 0, 0, 0])),
            mp(self_ptr + 0x1CC, bytes([flag_1cc, flag_1cd, 0, 0])),
            mp(self_ptr + 0x208, 1),
            mp(self_ptr + 0x218, bytes([flag_218, 0, 0, 0])),
            mp(sub1a0_vt + 0x1C, fn_sub1a0),
            mp(params + 0x00, 2, 5, interval, 2.5, 0.8, 1.5, atk_type, 15),
            mp(params + 0x20, bytes([valid_chance, 0, 0, 0])),
            mp(params + 0x24, 10, 2),
            mp(actor + 0xE8, actor_vt),
            mp(actor + 0x200, front[0], pos[0]),
            mp(actor + 0x210, front[1], pos[1]),
            mp(actor + 0x220, front[2], pos[2]),
            mp(actor + 0x330, model),
            mp(actor + 0x394, as_list),
            mp(actor + 0x3D8, actor + 0x400),
            mp(actor_vt + 0x3FC, fn_act_126),
            mp(target_obj + 0x1C, target_vt),
            mp(target_vt + 0x64, fn_tgt_11),
            mp(as_list + 0x94, as_size, as_arr),
            mp(child + 0x08, bytes([0, 0, 0, child_flags]), child_vt),
            mp(sub_child + 0x08, bytes([0, 0, 0, 0]), child_vt),
            mp(child_vt + 0x24, fn_is_failed),
            mp(child_vt + 0x2C, fn_is_fin),
            mp(child_vt + 0x34, fn_is_chg),
            mp(child_vt + 0xC4, fn_num_ch),
            mp(child_vt + 0xD4, fn_cur_ch2),
            mp(child_vt + 0xF4, fn_get_ch),
            mp(rot_obj + 0x24, 0),
            mp(0x1047C258, world_mgr),
            mp(world_mgr + 0xC0, dt_val, dt_val2, dt_val),
            mp(dt_val, 0.05, 0.25),
            mp(0x1054ABA0 - 4, 0, 0, slot_idx, 2),
            mp(0x1046C948, rng_obj),
            mp(rng_obj, 1, 2, 3, 4),
            mp(vec_buf, 4.0, 2.0, 7.0),
            mp(str_buf + 0x00, b"LargeDamage\0"),
            mp(str_buf + 0x10, b"OtherAnim\0\0\0"),
            mp(str_buf + 0x20, b"EndSpin\0"),
            mp(str_buf + 0x40, b"Root\0\0\0\0"),
            mp(str_buf + 0x50, b"Attack\0\0"),
            mp(str_buf + 0x60, b"SpinAS\0\0"),
            mp(cond_obj + 0x18, 0),
        ]

    def ss_mocks(n):
        return []

    def mock_02693e50():
        if not linked:
            return [TraceCallMock(0x02693E50)]
        return [
            TraceCallMock(0x03985F28, ret_r3=0xFFFFFFFF),
            TraceCallMock(0x03985F28, ret_r3=0xFFFFFFFF),
        ]

    def mock_02694068():
        if not linked:
            return [TraceCallMock(0x02694068)]
        return [
            TraceCallMock(0x0294F720),
            TraceCallMock(fn_act_126, ret_r3=0),
            *mock_02693e50(),
            TraceCallMock(0x0420CBD8),
            TraceCallMock(0x0294E940, ret_r3=vec_buf),
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            TraceCallMock(0x0420CD64),
        ]

    def mock_02694ee4(result):
        if not linked:
            return [TraceCallMock(0x02694EE4, ret_r3=result)]
        if result == 0:
            return [TraceCallMock(0x02C19940, ret_r3=0)]
        return [
            TraceCallMock(0x02C19940, ret_r3=1),
            TraceCallMock(0x02C19904, ret_r3=cond_obj),
            TraceCallMock(0x03396390, ret_r3=1),
        ]

    def mock_02694664():
        if not linked:
            return [TraceCallMock(0x02694664)]
        return [TraceCallMock(0x0294D048) for _ in range(3)]

    def mock_02695230():
        if not linked:
            return [TraceCallMock(0x02695230)]
        return [TraceCallMock(0x0294D048) for _ in range(3)]

    def mock_02695460():
        if not linked:
            return [TraceCallMock(0x02695460)]
        return [TraceCallMock(0x0294D048) for _ in range(3)]

    def mock_02693d1c():
        if not linked:
            return [TraceCallMock(0x02693D1C)]
        return [TraceCallMock(0x0294D13C) for _ in range(3)]

    def mock_02694928():
        if not linked:
            return [TraceCallMock(0x02694928)]
        return [
            TraceCallMock(0x0294F720),
            TraceCallMock(0x0420CBD8),
            TraceCallMock(0x0294E940, ret_r3=vec_buf),
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            TraceCallMock(0x0420CD64),
        ]

    def mock_02694be0():
        if not linked:
            return [TraceCallMock(0x02694BE0)]
        return [
            TraceCallMock(0x0420CBD8),
            TraceCallMock(0x0294E940, ret_r3=vec_buf),
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            TraceCallMock(0x0420CD64),
        ]

    def mock_025d8e80():
        if not linked:
            return [TraceCallMock(0x025D8E80)]
        return [
            TraceCallMock(0x0420CBD8),
            TraceCallMock(0x0294E940, ret_r3=vec_buf),
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            TraceCallMock(0x0420CD64),
        ]

    def mock_025d940c():
        if not linked:
            return [TraceCallMock(0x025D940C)]
        return [
            TraceCallMock(0x0420CBD8),
            TraceCallMock(0x0294E940, ret_r3=vec_buf),
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            TraceCallMock(0x0420CD64),
        ]

    def mock_set_dyn_param(child_flags):
        if child_flags == 0x80:
            if not linked:
                return [
                    TraceCallMock(fn_num_ch, ret_r3=1),
                    TraceCallMock(fn_get_ch, ret_r3=sub_child),
                    TraceCallMock(0x02699970, ret_r3=0),
                ]
            return [
                TraceCallMock(fn_num_ch, ret_r3=1),
                TraceCallMock(fn_get_ch, ret_r3=sub_child),
            ]
        # The linked helper looks up the variable, which is a call of its own.
        set_variable = TraceCallMock(0x030EB970 if linked else 0x026997B8, ret_r3=0)
        if child_flags == 0x10:
            return [set_variable, TraceCallMock(fn_cur_ch2, ret_r3=sub_child), set_variable]
        return [set_variable]

    def mock_skip_fin_checks(count):
        out = []
        for _ in range(count):
            out.extend(
                [
                    TraceCallMock(fn_get_cur, ret_r3=child),
                    TraceCallMock(fn_is_fin, ret_r3=0),
                    TraceCallMock(fn_is_failed, ret_r3=0),
                ]
            )
        return out

    def mock_hit_fin(use_failed=False):
        if use_failed:
            return [
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(fn_is_fin, ret_r3=0),
                TraceCallMock(fn_is_failed, ret_r3=1),
                TraceCallMock(0x037B82E8, ret_r3=1),
            ]
        return [
            TraceCallMock(fn_get_cur, ret_r3=child),
            TraceCallMock(fn_is_fin, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=1),
        ]

    def mock_skip_chg(count):
        out = []
        for _ in range(count):
            out.extend(
                [
                    TraceCallMock(fn_get_cur, ret_r3=child),
                    TraceCallMock(fn_is_chg, ret_r3=0),
                ]
            )
        return out

    def mock_hit_chg():
        return [
            TraceCallMock(fn_get_cur, ret_r3=child),
            TraceCallMock(fn_is_chg, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=1),
        ]

    def mock_0370dcf8():
        return [TraceCallMock(0x0370DBDC)] if linked else [TraceCallMock(0x0370DCF8)]

    def mock_03718858():
        return [] if linked else [TraceCallMock(0x03718858)]

    def mock_0383f67c():
        if not linked:
            return [TraceCallMock(0x0383F67C)]
        return [TraceCallMock(0x032A6064)]

    # --- 0x02695530: GuardianMiniRollingAttackMove::calc_ ---
    CALC = 0x02695530

    # 1. Section 1: "回転予兆" null actor / model / as_list early exits.
    for patch in (mp(self_ptr, 0), mp(actor + 0x330, 0), mp(actor + 0x394, 0)):
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=[*base_patches(), patch],
            calls=[TraceCallMock(0x037B82E8, ret_r3=1)],
        )

    # 2. Section 1: "回転予兆" with LargeDamage finished (atk_type=1, and atk_type=0 interval>0 / ==0).
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=[*base_patches(atk_type=1), mp(cur_ss, str_buf + 0x00, ss_vt)],
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x0370E458, ret_r3=cur_ss),
            *ss_mocks(3),
            TraceCallMock(0x0370E3BC, ret_r3=1),
            *mock_02694068(),
        ],
    )
    for interval in (30, 0):
        extra = [TraceCallMock(0x02694738)] if interval > 0 else [
            TraceCallMock(0x02694450),
            TraceCallMock(0x02694738),
        ]
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=[*base_patches(atk_type=0, interval=interval), mp(cur_ss, 0x1010B60C, ss_vt)],
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x0370E458, ret_r3=cur_ss),
                *ss_mocks(3),
                TraceCallMock(0x0370E3BC, ret_r3=1),
                *mock_02693e50(),
                *extra,
                *mock_hit_fin(),
                TraceCallMock(0x0370E458, ret_r3=cur_ss),
                *ss_mocks(3),
                *mock_02693e50(),
                *mock_0370dcf8(),
            ],
        )

    # 3. Section 1: "回転予兆" with OtherAnim + mFlag218=1 (invalid bones, then valid bones as_size=1 & 2).
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=[*base_patches(flag_218=1), mp(cur_ss, str_buf + 0x10, ss_vt)],
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x0370E458, ret_r3=cur_ss),
            *ss_mocks(4),
            TraceCallMock(0x03985F28, ret_r3=0x0001FFFF),
            *ss_mocks(1),
            TraceCallMock(0x03985F28, ret_r3=0x00020003),
        ],
    )
    for as_size in (1, 2):
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=[
                *base_patches(flag_218=1, as_size=as_size, atk_type=1),
                mp(cur_ss, str_buf + 0x10, ss_vt),
            ],
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x0370E458, ret_r3=cur_ss),
                *ss_mocks(4),
                TraceCallMock(0x03985F28, ret_r3=0x00010002),
                *ss_mocks(1),
                TraceCallMock(0x03985F28, ret_r3=0x00030004),
                TraceCallMock(0x037114D0),
                *mock_03718858(),
                *mock_03718858(),
                TraceCallMock(0x03717E4C),
                TraceCallMock(0x037114D0),
                *mock_03718858(),
                *mock_03718858(),
                TraceCallMock(0x03717E4C),
                *mock_0370dcf8(),
                *ss_mocks(1),
                *mock_0370dcf8(),
                *mock_hit_fin(use_failed=True),
                *mock_02694068(),
            ],
        )

    # 4. Section 1b: "回転予兆" finished with EndSpin (running vs finished) and non-EndSpin.
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=[*base_patches(atk_type=0), mp(cur_ss, str_buf + 0x10, ss_vt)],
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_hit_fin(),
            TraceCallMock(0x0370E458, ret_r3=cur_ss),
            *mock_02693e50(),
            *mock_0370dcf8(),
        ],
    )
    for es_fin, interval in ((0, 30), (1, 30), (1, 0)):
        tail = []
        if es_fin:
            tail = [TraceCallMock(0x02694738)] if interval > 0 else [
                TraceCallMock(0x02694450),
                TraceCallMock(0x02694738),
            ]
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=[*base_patches(atk_type=0, interval=interval), mp(cur_ss, str_buf + 0x20, ss_vt)],
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=0),
                *mock_hit_fin(),
                TraceCallMock(0x0370E458, ret_r3=cur_ss),
                *ss_mocks(3),
                TraceCallMock(0x0370E458, ret_r3=cur_ss),
                *ss_mocks(3),
                TraceCallMock(0x0370E3BC, ret_r3=es_fin),
                *tail,
            ],
        )

    # 5. Section 2: "バックステップ", "回転終了", "回転後退" (failed=0/1), "回転後退終了".
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(1),
            *mock_hit_fin(),
            *mock_02693e50(),
            *mock_02694928(),
        ],
    )
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(2),
            *mock_hit_fin(),
        ],
    )
    for is_fail in (0, 1):
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=0),
                *mock_skip_fin_checks(3),
                *mock_hit_fin(),
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(fn_is_failed, ret_r3=is_fail),
                *([TraceCallMock(0x02694AA8)] if is_fail else []),
            ],
        )
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(4),
            *mock_hit_fin(),
            *mock_02694be0(),
        ],
    )

    # 6. Section 2: "突進前ターン" finished (atk_type=1 sq_len>0/==0, hit=0/1, child_flags=0x80/0x10; atk_type=0).
    for atk_type, pos_v, hit_ok, cflags in (
        (1, (1.0, 2.0, 3.0), 0, 0x80),
        (1, (1.0, 2.0, 3.0), 1, 0x10),
        (1, (4.0, 2.0, 7.0), 0, 0x00),
        (0, (1.0, 2.0, 3.0), 1, 0x00),
    ):
        ray_calls = []
        if atk_type == 1:
            ray_calls = [
                TraceCallMock(0x0294E940, ret_r3=vec_buf),
                TraceCallMock(
                    0x02B67E64,
                    ret_r3=hit_ok,
                    out_writes=[TraceOutWrite(0, 3, 0, fbytes(5.0, 2.0, 8.0))],
                ),
            ]
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(atk_type=atk_type, pos=pos_v, child_flags=cflags),
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=0),
                *mock_skip_fin_checks(5),
                *mock_hit_fin(),
                *ray_calls,
                TraceCallMock(0x02694450),
                TraceCallMock(0x0383E968),
                *mock_02693e50(),
                *mock_025d8e80(),
                TraceCallMock(fn_get_cur, ret_r3=child),
                *mock_set_dyn_param(cflags),
            ],
        )

    # 7. Section 2: "追加攻撃" / "チャンス" finished -> setFinished().
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(6),
            TraceCallMock(fn_get_cur, ret_r3=child),
            TraceCallMock(fn_is_fin, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
        ],
    )

    # 8. Section 3: isChangeable && "回転待機".
    # 8a: cond=1, has_chance=0 -> set chance.
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(has_chance=0),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(7),
            *mock_hit_chg(),
            TraceCallMock(0x02694C90),
            *mock_02694ee4(1),
            TraceCallMock(0x02694F84),
        ],
    )
    # 8b: atk_type=0, interval>0, roll_t ticks to 0.
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(atk_type=0, interval=30, roll_t=1.0),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(7),
            *mock_hit_chg(),
            TraceCallMock(0x02694C90),
            *mock_02694ee4(0),
            TraceCallMock(0x037924B4, out_writes=[TraceOutWrite(0, 0, 0, fbytes(0.0))]),
            TraceCallMock(0x0269513C),
            *mock_02694664(),
        ],
    )
    # 8c: atk_type=0, interval=0 -> 0x0370f324=1, wpn_t=0 -> vcalls, wait_t ticks to 0 -> 0x025d940c.
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(atk_type=0, interval=0, wpn_t=0.0, wait_t=1.0),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(7),
            *mock_hit_chg(),
            TraceCallMock(0x02694C90),
            *mock_02694ee4(0),
            TraceCallMock(0x0370F324, ret_r3=1),
            *mock_02694664(),
            TraceCallMock(0x0294F828),
            TraceCallMock(fn_act_126, ret_r3=target_obj),
            TraceCallMock(fn_tgt_11),
            TraceCallMock(0x037924B4, out_writes=[TraceOutWrite(0, 0, 0, fbytes(0.0))]),
            *mock_025d940c(),
        ],
    )
    # 8d: atk_type=1, wait_t ticks to 0 -> spinlock write + 0x02b38984 + mFlag1CD=1.
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(atk_type=1, wait_t=1.0),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(7),
            *mock_hit_chg(),
            TraceCallMock(0x02694C90),
            *mock_02694ee4(0),
            TraceCallMock(0x037924B4, out_writes=[TraceOutWrite(0, 0, 0, fbytes(0.0))]),
            TraceCallMock(0x04005140),
            TraceCallMock(0x02B38984),
        ],
    )
    # 8e-f: atk_type=1, wait_t stays > eps, bw_start_t ticks to 0 (and bw_start_t==0), slot_idx=1 & 3.
    for bw_t, slot_i in ((1.0, 1), (0.0, 3)):
        bw_calls = []
        if bw_t > 0.0:
            bw_calls = [
                TraceCallMock(0x037924B4, out_writes=[TraceOutWrite(0, 0, 0, fbytes(0.0))]),
                *mock_02695230(),
            ]
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(atk_type=1, wait_t=2.0, bw_start_t=bw_t, slot_idx=slot_i),
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=0),
                *mock_skip_fin_checks(7),
                *mock_hit_chg(),
                TraceCallMock(0x02694C90),
                *mock_02694ee4(0),
                TraceCallMock(0x037924B4),
                *bw_calls,
                TraceCallMock(0x04005070, ret_r3=1),
                TraceCallMock(0x02034490),
                TraceCallMock(0x02694450),
            ],
        )

    # 9. Section 4: isChangeable && "回転後退".
    for bw_t, bw_out, cflags, r52e0 in ((1.0, 0.0, 0x80, 1), (0.0, 0.0, 0x10, 0), (2.0, 2.0, 0x00, 0)):
        bw_calls = []
        if bw_t > 0.0:
            bw_calls.append(
                TraceCallMock(0x037924B4, out_writes=[TraceOutWrite(0, 0, 0, fbytes(bw_out))])
            )
            if bw_out == 0.0:
                bw_calls.extend([
                    *mock_02695230(),
                    TraceCallMock(0x04005070, ret_r3=1),
                    TraceCallMock(0x02034490),
                    TraceCallMock(0x02694450),
                ])
        else:
            bw_calls.extend([
                TraceCallMock(0x04005070, ret_r3=1),
                TraceCallMock(0x02034490),
                TraceCallMock(0x02694450),
            ])
        end_calls = []
        if not linked:
            end_calls.append(TraceCallMock(0x026952E0, ret_r3=r52e0))
        else:
            end_calls.extend([
                TraceCallMock(0x037924B4) if False else None,
            ])
            end_calls = [c for c in end_calls if c is not None]
        # Set mBackWalkMinTimerCur=0 and mBackWalkDist_s=0.5 so linked 0x026952e0 returns r52e0 cleanly.
        bw_patches = base_patches(
            bw_start_t=bw_t,
            child_flags=cflags,
            pos=(10.0, 2.0, 3.0) if r52e0 else (0.0, 2.0, 0.0),
        )
        bw_patches.append(mp(self_ptr + 0xF4, params + 0x30))
        bw_patches.append(mp(params + 0x30, 1.0))
        bw_patches.append(mp(self_ptr + 0x158, 0.0, 0.0, 0.0))
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=bw_patches,
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=0),
                *mock_skip_fin_checks(7),
                *mock_skip_chg(1),
                *mock_hit_chg(),
                *bw_calls,
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(0x0294E940, ret_r3=vec_buf),
                *mock_set_dyn_param(cflags),
                TraceCallMock(0x02694C90),
                *end_calls,
                *([TraceCallMock(0x02694AA8)] if r52e0 else []),
            ],
        )

    # 10. Section 5: "回転後退終了" (mFlag1CC=1, cond=1 -> spinlock + chance + 0x02694738).
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(flag_1cc=1, has_chance=0),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(7),
            *mock_skip_chg(2),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x04005140),
            TraceCallMock(0x02B38984),
            TraceCallMock(0x02694C90),
            *mock_02694ee4(1),
            TraceCallMock(0x02694F84),
            TraceCallMock(0x02694738),
        ],
    )

    # 11. Section 6: "回転終了" (mFlag1CC=1 -> 0x02b32b50, 0x02694180, spinlock, 0x02b38984).
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(flag_1cc=1),
        calls=[
            TraceCallMock(0x037B82E8, ret_r3=0),
            *mock_skip_fin_checks(7),
            *mock_skip_chg(2),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02B32B50),
            TraceCallMock(0x02694180, out_writes=[TraceOutWrite(0, 1, 0, fbytes(1.5))]),
            TraceCallMock(0x04005140),
            TraceCallMock(0x02B38984),
        ],
    )

    # 12. Section 7: "チャンス" / "突進前ターン" -> setDynamicParam (0x80 and 0x10).
    for cflags in (0x80, 0x10):
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(child_flags=cflags),
            calls=[
                TraceCallMock(0x037B82E8, ret_r3=0),
                *mock_skip_fin_checks(7),
                *mock_skip_chg(2),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(0x0294E940, ret_r3=vec_buf),
                *mock_set_dyn_param(cflags),
            ],
        )

    # Prefix mocks to pass Sections 1..7 (reaching Section 8 at 0x02697024).
    skip_to_sec8 = [
        TraceCallMock(0x037B82E8, ret_r3=0),
        *mock_skip_fin_checks(7),
        *mock_skip_chg(2),
        TraceCallMock(0x037B82E8, ret_r3=0),  # 回転後退終了
        TraceCallMock(0x037B82E8, ret_r3=0),  # 回転終了
        TraceCallMock(0x037B82E8, ret_r3=0),  # チャンス
        TraceCallMock(0x037B82E8, ret_r3=0),  # 突進前ターン
    ]

    # 13. Section 8: !"回転予兆" && !"追加攻撃" -> cond=1 sets chance; and roll_t ticks to 0.
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(has_chance=0),
        calls=[
            *skip_to_sec8,
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x02694C90),
            *mock_02694ee4(1),
            TraceCallMock(0x02694F84),
        ],
    )
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(atk_type=0, roll_t=1.0),
        calls=[
            *skip_to_sec8,
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x037924B4, out_writes=[TraceOutWrite(0, 0, 0, fbytes(0.0))]),
            TraceCallMock(0x0269513C),
            *mock_02694664(),
        ],
    )

    # 14. Section 9: 0x026953f0 == 1 (rush active: dist<=3 valid_chance=1/0, dist>3, front=0, cflags=0x80/0x10).
    for front_v, rush_tgt, valid_ch, cflags in (
        ((3.0, 0.0, 4.0), (4.0, 2.0, 3.0), 1, 0x80),
        ((0.0, 0.0, 0.0), (1.0, 2.0, 3.0), 0, 0x10),
        ((3.0, 0.0, 4.0), (20.0, 2.0, 20.0), 1, 0x00),
    ):
        close = rush_tgt[0] < 10.0
        tail = []
        if close:
            tail = [
                TraceCallMock(0x02695520),
                *mock_0383f67c(),
                *([TraceCallMock(0x0370DCFC)] if valid_ch else []),
                *mock_02693d1c(),
            ]
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(
                atk_type=1,
                rush_t=1.0,
                front=front_v,
                rush_tgt=rush_tgt,
                valid_chance=valid_ch,
                child_flags=cflags,
            ),
            calls=[
                *skip_to_sec8,
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x026953F0, ret_r3=1),
                TraceCallMock(0x037924B4, out_writes=[TraceOutWrite(0, 0, 0, fbytes(0.0))]),
                *mock_02695460(),
                TraceCallMock(fn_get_cur, ret_r3=child),
                *mock_set_dyn_param(cflags),
                TraceCallMock(0x029505E4),
                *tail,
            ],
        )

    # 15. Section 10: atk_type==1 && "突進停止" (reached=1, reached=0 + child finished, has_chance=1 + child failed).
    for has_ch, reached, ch_fin, ch_fail in (
        (0, 1, 0, 0),
        (0, 0, 1, 0),
        (1, 0, 0, 1),
    ):
        mid = []
        if has_ch == 0:
            if not linked:
                mid.append(TraceCallMock(0x0269957C, ret_f1=2.0))
            mid.append(TraceCallMock(0x029505E4))
            mid.append(TraceCallMock(0x02699CFC, ret_r3=reached))
            if reached:
                mid.extend([TraceCallMock(0x02699B24), TraceCallMock(0x02B38984)])
            else:
                mid.extend([
                    TraceCallMock(0x02694450),
                    TraceCallMock(fn_get_cur, ret_r3=child),
                    TraceCallMock(fn_is_fin, ret_r3=ch_fin),
                    *mock_025d940c(),
                ])
        else:
            if not linked:
                mid.append(TraceCallMock(0x0269957C, ret_f1=2.0))
            mid.extend([
                TraceCallMock(0x029505E4),
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(fn_is_fin, ret_r3=ch_fin),
                TraceCallMock(fn_is_failed, ret_r3=ch_fail),
                *mock_025d940c(),
            ])
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(atk_type=1, has_chance=has_ch),
            calls=[
                *skip_to_sec8,
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x026953F0, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=1),
                *mid,
            ],
        )

    # 16. Section 11: atk_type==1 && "戦闘待機" (front nonzero/zero, reached=1, reached=0, has_chance=1).
    for front_v, has_ch, reached in (
        ((3.0, 0.0, 4.0), 0, 1),
        ((0.0, 0.0, 0.0), 0, 0),
        ((3.0, 0.0, 4.0), 1, 0),
    ):
        tail = []
        if has_ch == 0:
            tail = [
                TraceCallMock(0x04005070, ret_r3=1),
                TraceCallMock(0x02034490, ret_r3=reached),
                *(
                    [TraceCallMock(0x02699B24), TraceCallMock(0x02B38984)]
                    if reached
                    else [TraceCallMock(0x02694450)]
                ),
            ]
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(atk_type=1, front=front_v, has_chance=has_ch),
            calls=[
                *skip_to_sec8,
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x026953F0, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x029505E4),
                *tail,
            ],
        )

    # 17. Section 12: "戦闘歩行" -> 0x025db280==1 -> 0x025d940c, and fallthrough to EnemyRangeKeepMove::calc_.
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(atk_type=0),
        calls=[
            *skip_to_sec8,
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x026953F0, ret_r3=0),
            *mock_hit_chg(),
            *(
                [TraceCallMock(0x025DB280, ret_r3=1)]
                if not linked
                else [TraceCallMock(0x0294E940, ret_r3=vec_buf)]
            ),
            *mock_025d940c(),
        ],
    )
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(atk_type=0),
        calls=[
            *skip_to_sec8,
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x026953F0, ret_r3=0),
            *mock_skip_chg(1),
            TraceCallMock(fn_get_cur, ret_r3=child),
            TraceCallMock(fn_leave_keep, ret_r3=0),
        ],
    )

    # --- 0x0269847c: GuardianMiniRollingAttackMove::handleMessage_ ---
    HANDLE_MSG = 0x0269847C

    def mock_02698290():
        if not linked:
            return [TraceCallMock(0x02698290)]
        return [
            TraceCallMock(0x0370DCFC),
            TraceCallMock(0x0370DCFC),
            TraceCallMock(0x02698260),
            *mock_02693d1c(),
            TraceCallMock(0x037B8284),
        ]

    def mock_0269830c():
        if not linked:
            return [TraceCallMock(0x0269830C)]
        return [
            TraceCallMock(0x0294F828),
            TraceCallMock(0x0370DCFC),
            TraceCallMock(0x0370DCFC),
            *mock_02693d1c(),
            *mock_0383f67c(),
            TraceCallMock(0x0420CBD8),
            TraceCallMock(0x0294E940, ret_r3=vec_buf),
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            TraceCallMock(0x0420CD64),
        ]

    def mock_026983e8():
        if not linked:
            return [TraceCallMock(0x026983E8)]
        return [
            TraceCallMock(fn_act_126, ret_r3=0),
            *mock_02694664(),
            TraceCallMock(0x0294F828),
            TraceCallMock(0x037B8284),
        ]

    for ch_match, atk_t, has_ch, valid_ch, f1cd, r_cnt, r_tgt in (
        (1, 0, 0, 0, 0, 3, 1),  # matches 回転終了 -> return true
        (0, 1, 1, 0, 0, 3, 1),  # 戦闘待機, atk=1, has_chance=1 -> 0x02698290
        (0, 1, 0, 1, 0, 3, 1),  # 戦闘待機, atk=1, has_chance=0, valid_chance=1 -> 0x0269830c
        (0, 1, 0, 0, 0, 3, 1),  # 戦闘待機, atk=1, has_chance=0, valid_chance=0 -> 0x02698290
        (2, 0, 0, 0, 1, 3, 1),  # mFlag1CD=1 -> 0x026983e8
        (2, 0, 0, 0, 0, 3, 1),  # mRollTarget < mRollCount -> 0x02693d1c
        (2, 0, 0, 0, 0, 1, 3),  # mRollTarget >= mRollCount -> 0x02698290
    ):
        patches = base_patches(atk_type=atk_t, has_chance=has_ch, valid_chance=valid_ch, flag_1cd=f1cd)
        patches.append(mp(self_ptr + 0x154, bytes([r_cnt, r_tgt, has_ch, 0])))
        hm_calls = [
            TraceCallMock(0x02B333E8, ret_r3=1),
            TraceCallMock(0x0378DA14),
            TraceCallMock(fn_sub1a0),
        ]
        if ch_match == 1:
            hm_calls.append(TraceCallMock(0x037B82E8, ret_r3=1))
        elif ch_match == 0:
            hm_calls.extend([
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=1),
            ])
            if has_ch:
                hm_calls.extend(mock_02698290())
            elif valid_ch:
                hm_calls.extend(mock_0269830c())
            else:
                hm_calls.extend(mock_02698290())
        else:
            hm_calls.extend([
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
            ])
            if f1cd:
                hm_calls.extend(mock_026983e8())
            elif r_tgt < r_cnt:
                hm_calls.extend(mock_02693d1c())
            else:
                hm_calls.extend(mock_02698290())
        yield TraceCase(HANDLE_MSG, [self_ptr, msg_ptr], mem_patches=patches, calls=hm_calls)


def _unarmed_enemy_noise_target_cases(linked):
    CALC = 0x02948224
    base = 0x88040000
    self_ptr = base
    actor = base + 0x1000
    actor_vt = base + 0x1800
    self_vt = base + 0x2000
    child = base + 0x2400
    child2 = base + 0x2500
    sub0 = base + 0x2600
    sub1 = base + 0x2700
    child_vt = base + 0x2800
    params = base + 0x3000
    noise_vec = base + 0x3200
    target_vec = base + 0x3240
    proc_obj = base + 0x3400
    proc_vt = base + 0x3600
    lock_obj = base + 0x3800
    mgr_obj = base + 0x3900
    empty_link = base + 0x3A00
    fallback_mtx = 0x10549864

    fn_get_cur = 0x04009200
    fn_is_failed = 0x04009204
    fn_is_fin = 0x04009208
    fn_is_chg = 0x0400920C
    fn_num_ch = 0x04009210
    fn_cur_ch2 = 0x04009214
    fn_get_ch = 0x04009218
    fn_proc_rtti = 0x0400921C
    fn_actor_rtti = 0x04009220

    def mp(addr, *vals):
        return TraceMemPatch(addr, b"".join(v if isinstance(v, bytes) else _pack(v) for v in vals))

    def base_patches(
        *,
        lost_time=10,
        lost_timer=1.5,
        sub74_id=5,
        sub8c_id=6,
        rtti_init=0,
        child_flags=0,
        child2_flags=0,
    ):
        return [
            # Patch non-ASCII rodata child names to distinct ASCII so diff_runner verifies them.
            mp(0x1016CB80, b"Retr\0"),
            mp(0x1016CB88, b"Srch\0"),
            mp(0x1016CB90, b"Angr\0"),
            mp(0x1016CB98, b"Wait\0"),
            mp(0x1016CBA0, b"Fuss\0"),
            mp(0x1016CBB4, b"WpnFound\0"),
            mp(0x10485CD8, rtti_init, 0x1016CAC8 if rtti_init else 0),
            mp(0x104867BC, 1),
            mp(0x104867B8, 0x1016CB18),
            mp(fallback_mtx + 0x0C, 11.0),
            mp(fallback_mtx + 0x1C, 22.0),
            mp(fallback_mtx + 0x2C, 33.0),
            mp(self_ptr, actor, 0, 0, self_vt),
            mp(self_vt + 0xD4, fn_get_cur),
            mp(self_ptr + 0x3C, params + 0x00, params + 0x04),
            mp(self_ptr + 0x5C, params + 0x08),
            mp(self_ptr + 0x68, target_vec, lost_timer),
            mp(self_ptr + 0x74, mgr_obj, sub74_id, bytes([3, 0, 0, 0])),
            mp(self_ptr + 0x80, 1.0, 2.0, 3.0),
            mp(self_ptr + 0x8C, mgr_obj, sub8c_id, bytes([4, 0, 0, 0])),
            mp(params + 0x00, lost_time, 1, 5.0),
            mp(noise_vec, 10.0, 20.0, 30.0),
            mp(target_vec, 4.0, 5.0, 6.0),
            mp(actor + 0xE8, actor_vt),
            mp(actor + 0x204, 10.0),
            mp(actor + 0x214, 20.0),
            mp(actor + 0x224, 30.0),
            mp(actor_vt + 0x0C, fn_actor_rtti),
            mp(proc_obj + 0xE8, proc_vt),
            mp(proc_vt + 0x0C, fn_proc_rtti),
            mp(child + 0x08, bytes([0, 0, 0, child_flags]), child_vt),
            mp(child2 + 0x08, bytes([0, 0, 0, child2_flags]), child_vt),
            mp(sub0 + 0x08, bytes([0, 0, 0, 0]), child_vt),
            mp(sub1 + 0x08, bytes([0, 0, 0, 0]), child_vt),
            mp(child_vt + 0x24, fn_is_failed),
            mp(child_vt + 0x2C, fn_is_fin),
            mp(child_vt + 0x34, fn_is_chg),
            mp(child_vt + 0xC4, fn_num_ch),
            mp(child_vt + 0xD4, fn_cur_ch2),
            mp(child_vt + 0xF4, fn_get_ch),
            mp(empty_link, 0, 0xFFFFFFFF, 0),
        ]

    def mock_029468a4(ret):
        if not linked:
            return [TraceCallMock(0x029468A4, ret_r3=ret)]
        if ret:
            return [
                TraceCallMock(0x0294EE18, ret_r3=0),
                TraceCallMock(0x0294E318, ret_r3=0),
            ]
        return [
            TraceCallMock(0x0294EE18, ret_r3=2),
            TraceCallMock(0x0294E318, ret_r3=1),
        ]

    def mock_030e3a9c():
        if not linked:
            return [TraceCallMock(0x030E3A9C, ret_r3=fallback_mtx)]
        return []

    def mock_031f9d70():
        if not linked:
            return [TraceCallMock(0x031F9D70)]
        return [TraceCallMock(0x031F9D20)]

    def mock_02947de0(ret):
        if not linked:
            return [TraceCallMock(0x02947DE0, ret_r3=ret)]
        return [
            TraceCallMock(0x0294E940, ret_r3=noise_vec),
            TraceCallMock(0x02B6BCE4, ret_f1=1.0 if ret else -5.0),
        ]

    def mock_02947ed8():
        if not linked:
            return [TraceCallMock(0x02947ED8)]
        return [
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            *[TraceCallMock(0x0378DA14) for _ in range(0x20)],
        ]

    def mock_02946940():
        if not linked:
            return [TraceCallMock(0x02946940)]
        return [
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x037B8284),
            *[TraceCallMock(0x0378DA14) for _ in range(0x20)],
        ]

    def mock_02947f80():
        if not linked:
            return [TraceCallMock(0x02947F80)]
        return [
            TraceCallMock(fn_actor_rtti, ret_r3=0),
            TraceCallMock(0x0378DA88, ret_r3=0),
            TraceCallMock(0x02B62BA8, ret_r3=empty_link),
            TraceCallMock(0x0378DA88, ret_r3=0),
            TraceCallMock(0x030EC7DC),
            TraceCallMock(0x02B62BA8, ret_r3=empty_link),
            TraceCallMock(0x0378DC60),
            TraceCallMock(0x037B8284),
            *[TraceCallMock(0x0378DA14) for _ in range(0x20)],
        ]

    def mock_set_failed():
        if not linked:
            return [TraceCallMock(0x030EA2E0)]
        return []

    def mock_set_dyn_param(flags, count=2):
        if flags & 0x80:
            c = [TraceCallMock(fn_num_ch, ret_r3=count)]
            for i in range(max(count, 0)):
                c.append(TraceCallMock(fn_get_ch, ret_r3=sub0 if i == 0 else sub1))
                if not linked:
                    c.append(TraceCallMock(0x0294A720, ret_r3=0))
                else:
                    c.append(TraceCallMock(0x030EB970, ret_r3=0))
            return c
        if flags & 0x10:
            c = [TraceCallMock(0x0294A3D0 if not linked else 0x030EB970, ret_r3=0)]
            c.append(TraceCallMock(fn_cur_ch2, ret_r3=child2))
            c.append(TraceCallMock(0x0294A3D0 if not linked else 0x030EB970, ret_r3=0))
            return c
        return [TraceCallMock(0x0294A3D0 if not linked else 0x030EB970, ret_r3=0)]

    def mock_acquire(link_id, proc, rtti_ok, lock):
        if link_id == 0xFFFFFFFF:
            return [TraceCallMock(0x031F9DC0)]
        c = [
            TraceCallMock(0x0378D87C, ret_r3=lock),
            TraceCallMock(0x0378D8DC, ret_r3=proc),
        ]
        if proc:
            c.append(TraceCallMock(fn_proc_rtti, ret_r3=rtti_ok))
            c.append(TraceCallMock(0x031F9DC0))
        if lock:
            c.append(TraceCallMock(0x030BB69C))
        return c

    def preamble(tick_down, has_target, sub74_valid, sub74_id, proc, rtti_ok, lock):
        c = [*mock_029468a4(tick_down)]
        if tick_down:
            c.append(TraceCallMock(0x0379241C))
        else:
            c.append(TraceCallMock(0x0294E940, ret_r3=noise_vec))
        c.append(TraceCallMock(0x0277E9D4))
        c.append(TraceCallMock(0x0277F32C, ret_r3=has_target))
        if has_target:
            c.append(TraceCallMock(0x0378DA88, ret_r3=sub74_valid))
            if sub74_valid:
                c.extend(mock_acquire(sub74_id, proc, rtti_ok, lock))
                c.extend(mock_030e3a9c())
            else:
                c.append(TraceCallMock(0x0294E940, ret_r3=noise_vec))
            c.append(TraceCallMock(0x029505E4))
            c.extend(mock_031f9d70())
        else:
            c.append(TraceCallMock(0x02950880))
        return c

    # 1) Preamble variants (all exit cleanly via !is_fin && !is_failed && !is_chg).
    for tick_down, has_tgt, s74_v, s74_id, proc, rtti_ok, lock, rtti_init in (
        (1, 0, 0, 5, 0, 0, 0, 0),
        (0, 1, 0, 5, 0, 0, 0, 0),
        (1, 1, 1, 0xFFFFFFFF, 0, 0, 0, 0),
        (1, 1, 1, 5, 0, 0, 0, 0),
        (1, 1, 1, 5, proc_obj, 0, lock_obj, 0),
        (0, 1, 1, 5, proc_obj, 1, lock_obj, 1),
    ):
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(sub74_id=s74_id, rtti_init=rtti_init),
            calls=[
                *preamble(tick_down, has_tgt, s74_v, s74_id, proc, rtti_ok, lock),
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(fn_is_fin, ret_r3=0),
                TraceCallMock(fn_is_failed, ret_r3=0),
                TraceCallMock(fn_is_chg, ret_r3=0),
            ],
        )

    # 2) Finished/failed branch variants.
    def fin_case(lost_timer, is_fin, is_fail, extra_calls):
        return TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(lost_timer=lost_timer),
            calls=[
                *preamble(1, 0, 0, 5, 0, 0, 0),
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(fn_is_fin, ret_r3=is_fin),
                *([] if is_fin else [TraceCallMock(fn_is_failed, ret_r3=is_fail)]),
                *extra_calls,
            ],
        )

    # lostTimer <= 0.0 -> setFailed (0.0 and -0.5)
    yield fin_case(0.0, 1, 0, mock_set_failed())
    yield fin_case(-0.5, 0, 1, mock_set_failed())
    # "後退" -> 0x02946940
    yield fin_case(1.0, 1, 0, [TraceCallMock(0x037B82E8, ret_r3=1), *mock_02946940()])
    # "探す": 0x02947274 == 1 -> return
    yield fin_case(
        1.0,
        1,
        0,
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=1),
        ],
    )
    # "探す": 0x02947274 == 0, 0x02947de0 == 1 -> 0x02947ed8
    yield fin_case(
        1.0,
        1,
        0,
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=0),
            *mock_02947de0(1),
            *mock_02947ed8(),
        ],
    )
    # "怒り": 0x02947274 == 0, 0x02947de0 == 0 -> 0x02946940
    yield fin_case(
        1.0,
        1,
        0,
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=0),
            *mock_02947de0(0),
            *mock_02946940(),
        ],
    )
    # "武器発見": child finished -> changeChild("待機"), child not finished -> 0x02947f80
    yield fin_case(
        1.0,
        1,
        0,
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(fn_is_fin, ret_r3=1),
            TraceCallMock(0x037B8284),
        ],
    )
    yield fin_case(
        1.0,
        0,
        1,
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(fn_is_fin, ret_r3=0),
            *mock_02947f80(),
        ],
    )
    # Other child: 0x0277f32c == 1 -> return; == 0 -> cur finished/not, 0x02947274 0/1
    no_match_4 = [TraceCallMock(0x037B82E8, ret_r3=0) for _ in range(4)]
    yield fin_case(1.0, 1, 0, [*no_match_4, TraceCallMock(0x0277F32C, ret_r3=1)])
    yield fin_case(
        1.0,
        1,
        0,
        [
            *no_match_4,
            TraceCallMock(0x0277F32C, ret_r3=0),
            TraceCallMock(fn_get_cur, ret_r3=child),
            TraceCallMock(fn_is_fin, ret_r3=0),
            *mock_set_failed(),
        ],
    )
    yield fin_case(
        1.0,
        1,
        0,
        [
            *no_match_4,
            TraceCallMock(0x0277F32C, ret_r3=0),
            TraceCallMock(fn_get_cur, ret_r3=child),
            TraceCallMock(fn_is_fin, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=1),
        ],
    )
    yield fin_case(
        1.0,
        1,
        0,
        [
            *no_match_4,
            TraceCallMock(0x0277F32C, ret_r3=0),
            TraceCallMock(fn_get_cur, ret_r3=child),
            TraceCallMock(fn_is_fin, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=0),
            TraceCallMock(0x02948214),
        ],
    )

    # 3) Active & changeable branch variants.
    def chg_case(extra_calls, *, lost_timer=1.0, child_flags=0, sub8c_id=6, rtti_init=0):
        return TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(
                lost_timer=lost_timer,
                child_flags=child_flags,
                sub8c_id=sub8c_id,
                rtti_init=rtti_init,
            ),
            calls=[
                *preamble(1, 0, 0, 5, 0, 0, 0),
                TraceCallMock(fn_get_cur, ret_r3=child),
                TraceCallMock(fn_is_fin, ret_r3=0),
                TraceCallMock(fn_is_failed, ret_r3=0),
                TraceCallMock(fn_is_chg, ret_r3=1),
                *extra_calls,
            ],
        )

    # "探す": Flag_80 (count=2, count=0), Flag_DynamicParamChild (chain), plain (flags=0)
    for cf, cnt in ((0x80, 2), (0x80, 0), (0x10, 0), (0x00, 0)):
        yield chg_case(
            [
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x02947274, ret_r3=0),
                TraceCallMock(fn_get_cur, ret_r3=child),
                *mock_set_dyn_param(cf, cnt),
            ],
            child_flags=cf,
        )

    # "騒ぐ": 0x02947274 == 1; == 0 & lost<=0; == 0 & lost>0 & de0==1; == 0 & lost>0 & de0==0
    yield chg_case(
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=1),
            TraceCallMock(fn_get_cur, ret_r3=child),
            *mock_set_dyn_param(0x80, 2),
        ],
        child_flags=0x80,
    )
    yield chg_case(
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=0),
            *mock_set_failed(),
            TraceCallMock(fn_get_cur, ret_r3=child),
            *mock_set_dyn_param(0x10),
        ],
        lost_timer=0.0,
        child_flags=0x10,
    )
    yield chg_case(
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=0),
            *mock_02947de0(1),
            *mock_02947ed8(),
            TraceCallMock(fn_get_cur, ret_r3=child),
            *mock_set_dyn_param(0x00),
        ],
        lost_timer=1.0,
        child_flags=0x00,
    )
    yield chg_case(
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02947274, ret_r3=0),
            *mock_02947de0(0),
            TraceCallMock(fn_get_cur, ret_r3=child),
            *mock_set_dyn_param(0x80, 0),
        ],
        lost_timer=1.0,
        child_flags=0x80,
    )

    # "後退": 0x02947274 == 1; == 0 & lost>0; == 0 & lost<=0
    for r7274, lt in ((1, 0.0), (0, 1.0), (0, 0.0)):
        yield chg_case(
            [
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x02947274, ret_r3=r7274),
                *(mock_set_failed() if (r7274 == 0 and lt <= 0.0) else []),
            ],
            lost_timer=lt,
        )

    # "怒り": sub8c invalid, valid with mId=-1, mId!=1 (proc/rtti/lock), Flag_80/10/0
    yield chg_case(
        [
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x0378DA88, ret_r3=0),
        ]
    )
    for s8c_id, proc, rtti_ok, lock, rtti_init, cf, cnt in (
        (0xFFFFFFFF, 0, 0, 0, 0, 0x00, 0),
        (6, proc_obj, 1, lock_obj, 0, 0x80, 2),
        (6, proc_obj, 0, 0, 1, 0x10, 0),
        (6, 0, 0, lock_obj, 1, 0x80, 0),
    ):
        yield chg_case(
            [
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=0),
                TraceCallMock(0x037B82E8, ret_r3=1),
                TraceCallMock(0x0378DA88, ret_r3=1),
                *mock_acquire(s8c_id, proc, rtti_ok, lock),
                *mock_030e3a9c(),
                TraceCallMock(fn_get_cur, ret_r3=child),
                *mock_set_dyn_param(cf, cnt),
                *mock_031f9d70(),
            ],
            child_flags=cf,
            sub8c_id=s8c_id,
            rtti_init=rtti_init,
        )

    # None of the 4 child names match
    yield chg_case([TraceCallMock(0x037B82E8, ret_r3=0) for _ in range(4)])

    # 4) enter_ (0x029467c8) and leave_ (0x02948d98): pool list traversal requires cyclic head.
    ENTER = 0x029467C8
    LEAVE = 0x02948D98
    head_addr = self_ptr + 0x98
    elem0 = self_ptr + 0xB0
    node0 = elem0 + 0xA0
    fn_act_44 = 0x04009224
    fn_self_33 = 0x04009228
    fn_self_36 = 0x0400922C
    slot_ptr = base + 0x3B00

    def pool_patches(has_node):
        p = [
            *base_patches(),
            mp(actor_vt + 0x16C, fn_act_44),
            mp(self_vt + 0x114, fn_self_33),
            mp(self_vt + 0x12C, fn_self_36),
            mp(elem0, 0),
        ]
        if has_node:
            p.extend([
                mp(head_addr, node0, node0, 1, 0),
                mp(node0, head_addr, head_addr),
            ])
        else:
            p.append(mp(head_addr, head_addr, head_addr, 0, 0))
        return p

    def clear_calls(has_node):
        if not has_node:
            return []
        return [
            *([] if linked else [TraceCallMock(0x0308E808)]),
            TraceCallMock(0x03176280),
        ]

    def enter_tail_calls():
        if not linked:
            return [TraceCallMock(0x0277E918)]
        return [
            TraceCallMock(0x0295AAC0, ret_r3=0),
            TraceCallMock(fn_act_44),
            TraceCallMock(fn_self_33, ret_r3=1),
            TraceCallMock(fn_self_36),
        ]

    for has_node in (False, True):
        yield TraceCase(
            ENTER,
            [self_ptr, 0],
            mem_patches=pool_patches(has_node),
            calls=[
                TraceCallMock(0x0294E940, ret_r3=noise_vec),
                *clear_calls(has_node),
                *enter_tail_calls(),
            ],
        )
        for is_enemy in (0, 1):
            leave_calls = [
                TraceCallMock(0x0277EED0),
                TraceCallMock(0x02950880),
                TraceCallMock(fn_actor_rtti, ret_r3=is_enemy),
            ]
            if is_enemy:
                leave_calls.extend([
                    TraceCallMock(0x0294D734, ret_r3=slot_ptr),
                    TraceCallMock(0x020196D0),
                    TraceCallMock(0x0201975C),
                ])
            leave_calls.extend(clear_calls(has_node))
            yield TraceCase(
                LEAVE,
                [self_ptr],
                mem_patches=pool_patches(has_node),
                calls=leave_calls,
            )


def _lumberjack_fallen_tree_cases(linked):
    CALC = 0x027330B4
    base = 0x88050000
    self_ptr = base
    actor = base + 0x1000
    actor_vt = base + 0x1800
    rigid_body = base + 0x2000
    ground_obj = base + 0x2200
    ground_vt = base + 0x2300
    sub_450 = base + 0x2400
    terror_obj = base + 0x2600
    terror_vt = base + 0x2700
    bone_obj = base + 0x2800
    life_obj = base + 0x2900
    sub_43c = base + 0x2A00
    world_mgr = base + 0x2B00
    dt_arr = base + 0x2C00
    params = base + 0x3000
    hit0 = base + 0x3200
    hit1 = base + 0x3300
    proc_obj = base + 0x3400
    proc_vt = base + 0x3600
    lock_obj = base + 0x3800
    mgr_obj = base + 0x3900
    fallback_mtx = 0x10549864

    fn_ground_mat = 0x04009300
    fn_proc_rtti = 0x04009304
    fn_terror_s5 = 0x04009308
    fn_actor_rtti = 0x0400930C
    fn_actor_184 = 0x04009310
    fn_actor_86 = 0x04009314
    fn_actor_134 = 0x04009318

    def mp(addr, *vals):
        return TraceMemPatch(addr, b"".join(v if isinstance(v, bytes) else _pack(v) for v in vals))

    def base_patches(
        *,
        has_rb=True,
        actor_flag_437=0,
        actor_up=(0.0, 1.0, 0.0),
        base_up=(0.0, 1.0, 0.0),
        max_check_ang=1.0,
        to_log_ang_vel=2.0,
        check_dis=5.0,
        is_check_height=0,
        terror_limit=3.0,
        has_sub450=True,
        has_terror=True,
        has_landed=0,
        is_terror_reg=0,
        has_bone_pair=0,
        bone_ptr=None,
        bone_token=0x1234,
        bone_obj_token=0x1234,
        stop_count=0,
        check_height=2.0,
        life_val=10,
        hit0_link_id=5,
        hit0_mat=7,
        hit1_link_id=0xFFFFFFFF,
        hit1_mat=6,
        rtti_init=0,
        sub_rtti_init=0,
        dt_slot=1,
    ):
        bptr = bone_obj if bone_ptr is None else bone_ptr
        return [
            mp(0x10120414, b"ToLog\0"),
            mp(0x10549DD0, 0.0, 0.0, 0.0),
            mp(fallback_mtx + 0x0C, 12.0),
            mp(fallback_mtx + 0x1C, 24.0),
            mp(fallback_mtx + 0x2C, 36.0),
            mp(0x10485CD8, rtti_init, 0x10120300 if rtti_init else 0),
            mp(0x10486348, sub_rtti_init, 0x10120340 if sub_rtti_init else 0),
            mp(0x1047C258, world_mgr),
            mp(world_mgr + 0xC0, dt_arr + 0x00, dt_arr + 0x04, dt_arr + 0x08),
            mp(dt_arr + 0x00, 0.1, 0.2, 0.3),
            mp(0x1054ABA0, 0, dt_slot, 2),
            mp(self_ptr + 0x00, actor),
            mp(self_ptr + 0x50, params + 0x00, params + 0x04, params + 0x08),
            mp(self_ptr + 0x64, params + 0x0C),
            mp(self_ptr + 0x6C, params + 0x10),
            mp(self_ptr + 0x78, params + 0x14),
            mp(self_ptr + 0x80, terror_obj if has_terror else 0),
            mp(self_ptr + 0x198, 1.0, 2.0, 3.0),
            mp(self_ptr + 0x1A4, base_up[0], base_up[1], base_up[2]),
            mp(self_ptr + 0x1B0, check_height, 0.5),
            mp(self_ptr + 0x1B8, bytes([has_landed, is_terror_reg, has_bone_pair, 0])),
            mp(self_ptr + 0x1BC, bptr, bone_token, stop_count),
            mp(params + 0x00, to_log_ang_vel, max_check_ang, check_dis, terror_limit),
            mp(params + 0x10, bytes([is_check_height, 0, 0, 0])),
            mp(params + 0x14, 7.0, 8.0, 9.0),
            mp(actor + 0xE8, actor_vt),
            mp(actor + 0xF4, rigid_body if has_rb else 0),
            mp(actor + 0x1FC, actor_up[0]),
            mp(actor + 0x204, 1.0),
            mp(actor + 0x20C, actor_up[1]),
            mp(actor + 0x214, 2.0),
            mp(actor + 0x21C, actor_up[2]),
            mp(actor + 0x224, 3.0),
            mp(actor + 0x388, 0),
            mp(actor + 0x398, 0),
            mp(actor + 0x437, bytes([actor_flag_437])),
            mp(actor + 0x450, sub_450 if has_sub450 else 0),
            mp(actor_vt + 0x0C, fn_actor_rtti),
            mp(actor_vt + 0x2BC, fn_actor_86),
            mp(actor_vt + 0x43C, fn_actor_134),
            mp(actor_vt + 0x5CC, fn_actor_184),
            mp(ground_obj + 0x1C, ground_vt),
            mp(ground_vt + 0x44, fn_ground_mat),
            mp(terror_obj + 0x10, terror_vt),
            mp(terror_vt + 0x34, fn_terror_s5),
            mp(bone_obj + 0x0C, bone_obj_token),
            mp(life_obj, life_val),
            mp(sub_43c, 0, 0),
            mp(sub_450 + 0x63, bytes([9])),
            mp(hit0 + 0x00, 4.0, 10.0, 6.0),
            mp(hit0 + 0x18, mgr_obj, hit0_link_id, bytes([2, 0, 0, 0])),
            mp(hit0 + 0x30, 0x40 | hit0_mat),
            mp(hit1 + 0x00, 5.0, 11.0, 7.0),
            mp(hit1 + 0x18, mgr_obj, hit1_link_id, bytes([3, 0, 0, 0])),
            mp(hit1 + 0x30, 0x40 | hit1_mat),
            mp(proc_obj + 0xE8, proc_vt),
            mp(proc_vt + 0x0C, fn_proc_rtti),
        ]

    def mock_cos(val):
        return [] if linked else [TraceCallMock(0x04210D48, ret_f1=val)]

    def mock_02732c60():
        return [] if linked else [TraceCallMock(0x02732C60)]

    def mock_030e3a9c():
        return [] if linked else [TraceCallMock(0x030E3A9C, ret_r3=fallback_mtx)]

    def mock_031f9d70():
        return [TraceCallMock(0x031F9D20)] if linked else [TraceCallMock(0x031F9D70)]

    def mock_02732934(has_terror):
        if not linked:
            return [TraceCallMock(0x02732934)]
        if not has_terror:
            return []
        return [
            TraceCallMock(0x02AFC640),
            TraceCallMock(0x02AFC668),
            TraceCallMock(0x03394870, ret_r3=0),
            TraceCallMock(0x02AFC04C),
        ]

    def mock_02732fe4():
        return [] if linked else [TraceCallMock(0x02732FE4)]

    def mock_0273305c():
        return [] if linked else [TraceCallMock(0x0273305C)]

    def mock_acquire(link_id, proc, rtti_ok, lock):
        if link_id == 0xFFFFFFFF:
            return [TraceCallMock(0x031F9DC0)]
        c = [
            TraceCallMock(0x0378D87C, ret_r3=lock),
            TraceCallMock(0x0378D8DC, ret_r3=proc),
        ]
        if proc:
            c.append(TraceCallMock(fn_proc_rtti, ret_r3=rtti_ok))
            c.append(TraceCallMock(0x031F9DC0))
        if lock:
            c.append(TraceCallMock(0x030BB69C))
        return c

    # OutWrite helper for 0x037985e0 / 0x03488a84 / 0x03c6fe08 (mode=0: gpr[arg_idx] + offset)
    out_self_mtx = TraceOutWrite(0, 1, 0x0C, _pack(1.0))
    out_body_mtx_low = TraceOutWrite(0, 0, 0x14, _pack(0.85))
    out_body_mtx_high = TraceOutWrite(0, 0, 0x14, _pack(0.9))
    out_hit_y_high = TraceOutWrite(0, 2, 0x04, _pack(5.0))
    out_hit_y_low = TraceOutWrite(0, 2, 0x04, _pack(2.5))
    out_actor_y = TraceOutWrite(0, 2, 0x04, _pack(1.0))

    # 1) ToLog == 1 paths: terror timer, ground mat boundaries, life_ptr/sub_43c
    for (
        g_obj,
        g_mat,
        landed,
        t_reg,
        t_timer_ret,
        dt_slot,
        has_terror,
        l_ptr,
        l_val,
        s43c,
    ) in (
        (0, -1, 1, 1, 1, 1, True, life_obj, 0, sub_43c),  # life<=0, timer fires, slot=1
        (ground_obj, 28, 1, 1, 0, 3, True, life_obj, 5, 0),  # mat=28 (not special), timer=0, slot=3->0
        (ground_obj, 29, 1, 0, 0, 1, False, 0, 5, sub_43c),  # mat=29 (special), life=null, no terror
        (ground_obj, 31, 1, 0, 0, 1, True, life_obj, 5, 0),  # mat=31 (special), life>0, s43c=null
        (ground_obj, 32, 1, 0, 0, 1, True, life_obj, 5, 0),  # mat=32 (not special), returns early
        (ground_obj, 30, 0, 1, 0, 1, True, 0, 5, 0),  # not landed -> skips special & terror timer
    ):
        calls = [TraceCallMock(0x02B62BC8, ret_r3=g_obj)]
        if g_obj:
            calls.append(TraceCallMock(fn_ground_mat, ret_r3=g_mat))
        # cos_dot = 1.0 > approxCos(1.0) (~0.54) -> 1 call
        calls.extend(mock_cos(0.54))
        # First ToLog check -> 1 (skips rigid_body block)
        calls.append(TraceCallMock(0x037B82E8, ret_r3=1))
        # Second ToLog check -> 1 (enters terror timer if t_reg && landed)
        calls.append(TraceCallMock(0x037B82E8, ret_r3=1))
        if t_reg and landed:
            calls.append(TraceCallMock(0x04005070, ret_r3=1))
            calls.append(TraceCallMock(0x02034490, ret_r3=t_timer_ret))
            if t_timer_ret:
                calls.extend(mock_02732934(has_terror))
        if has_terror:
            calls.append(TraceCallMock(fn_terror_s5))
        calls.extend(mock_0273305c())
        # Third ToLog check -> 1 (enters life/drop block)
        calls.append(TraceCallMock(0x037B82E8, ret_r3=1))
        calls.append(TraceCallMock(fn_actor_86, ret_r3=l_ptr))
        is_special = landed and (29 <= g_mat <= 31)
        is_dead = (l_ptr != 0) and (l_val <= 0)
        if is_dead or is_special:
            calls.append(TraceCallMock(0x03C6FDB4))
            calls.append(TraceCallMock(0x02B70518))
            calls.append(TraceCallMock(fn_actor_134, ret_r3=s43c))
            calls.append(TraceCallMock(0x0294BA9C))
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(
                has_landed=landed,
                is_terror_reg=t_reg,
                has_terror=has_terror,
                life_val=l_val,
                dt_slot=dt_slot,
            ),
            calls=calls,
        )

    # 2) Not-ToLog with rigid_body == nullptr, cos_dot <= max_cos (2 calls to cos), rtti/184 combos
    for rtti_ok, s184_ok, sub_rtti_init, g_mat, actor_up in (
        (0, 0, 0, 28, (1.0, 0.0, 0.0)),
        (1, 0, 1, 28, (0.0, 1.0, 0.0)),  # exact boundary cos_dot == 1.0 == max_cos -> 2 cos calls
        (1, 1, 1, 28, (1.0, 0.0, 0.0)),
        (0, 0, 1, 29, (1.0, 0.0, 0.0)),  # special ground sets should_to_log -> calls 0x02732c08
    ):
        calls = [
            TraceCallMock(0x02B62BC8, ret_r3=ground_obj),
            TraceCallMock(fn_ground_mat, ret_r3=g_mat),
            *mock_cos(1.0),
            *mock_cos(1.0),  # cos_dot <= max_cos(1.0) -> second call
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(fn_terror_s5),
            *mock_02732fe4(),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(fn_actor_rtti, ret_r3=rtti_ok),
        ]
        if rtti_ok:
            calls.append(TraceCallMock(fn_actor_184, ret_r3=s184_ok))
        if (rtti_ok and s184_ok) or (29 <= g_mat <= 31):
            calls.append(TraceCallMock(0x02732C08))
        yield TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(
                has_rb=False,
                actor_up=actor_up,
                base_up=(0.0, 1.0, 0.0),
                max_check_ang=0.0,
                has_landed=1,
                sub_rtti_init=sub_rtti_init,
            ),
            calls=calls,
        )

    # 3) Not-ToLog with rigid_body != nullptr: bone pair, stopCount, loop1, loop2, height, vel
    def body_case(
        *,
        ang_speed=0.5,
        has_bone_pair=0,
        bone_ptr=None,
        bone_obj_token=0x1234,
        stop_count=0,
        loop1_calls=(),
        loop2_calls=(),
        is_hit_after_loop1=False,
        is_hit_after_loop2=False,
        is_check_height=0,
        height_clear=False,
        actor_flag_437=0,
        body_y_low=True,
        lin_speed=0.05,
        has_sub450=True,
        rtti_init=0,
        hit0_link_id=5,
        hit0_mat=7,
        hit1_link_id=0xFFFFFFFF,
        hit1_mat=6,
    ):
        calls = [
            TraceCallMock(0x02B62BC8, ret_r3=0),
            *mock_cos(0.54),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x03488BE0),
            TraceCallMock(0x03C6FCF0, ret_f1=ang_speed),
        ]
        if has_bone_pair:
            if bone_ptr == 0 or bone_obj_token != 0x1234:
                calls.extend(mock_02732c60())
            if ang_speed < 0.001:
                if stop_count > 3:
                    calls.append(TraceCallMock(0x02732F34))
        calls.extend(loop1_calls)
        if not is_hit_after_loop1:
            calls.extend(loop2_calls)
        is_hit = is_hit_after_loop1 or is_hit_after_loop2
        if is_hit and is_check_height:
            calls.append(TraceCallMock(0x03C6FF74))
            calls.append(
                TraceCallMock(
                    0x03C6FE08, out_writes=[out_hit_y_low if height_clear else out_hit_y_high]
                )
            )
            calls.append(TraceCallMock(0x03C6FE08, out_writes=[out_actor_y]))
            if height_clear:
                is_hit = False
        should_to_log = False
        if is_hit or actor_flag_437:
            # cos_dot = 1.0, to_log_ang_vel = 2.0 -> threshold = 2.0
            if not (ang_speed < 2.0):
                should_to_log = True
            calls.append(TraceCallMock(0x02732F34))
        check_lin = is_hit
        if not is_hit:
            calls.append(
                TraceCallMock(
                    0x03488A84,
                    out_writes=[out_body_mtx_low if body_y_low else out_body_mtx_high],
                )
            )
            check_lin = body_y_low
        if check_lin:
            calls.append(TraceCallMock(0x03488B40))
            calls.append(TraceCallMock(0x03C6FCF0, ret_f1=lin_speed))
            if lin_speed < 0.01:
                should_to_log = True
        calls.append(TraceCallMock(0x037B82E8, ret_r3=0))
        calls.append(TraceCallMock(fn_terror_s5))
        calls.extend(mock_02732fe4())
        calls.append(TraceCallMock(0x037B82E8, ret_r3=0))
        calls.append(TraceCallMock(fn_actor_rtti, ret_r3=0))
        if should_to_log:
            calls.append(TraceCallMock(0x02732C08))
        return TraceCase(
            CALC,
            [self_ptr],
            mem_patches=base_patches(
                has_rb=True,
                actor_flag_437=actor_flag_437,
                has_bone_pair=has_bone_pair,
                bone_ptr=bone_ptr,
                bone_obj_token=bone_obj_token,
                stop_count=stop_count,
                is_check_height=is_check_height,
                has_sub450=has_sub450,
                rtti_init=rtti_init,
                hit0_link_id=hit0_link_id,
                hit0_mat=hit0_mat,
                hit1_link_id=hit1_link_id,
                hit1_mat=hit1_mat,
            ),
            calls=calls,
        )

    no_loop1 = [TraceCallMock(0x02C1B6C0, ret_r3=0)]
    no_loop2 = [TraceCallMock(0x02C1B5C4, ret_r3=0)]

    # Bone pair + stopCount boundary cases + body_mtx/lin_vel/flag_437/sub_450
    yield body_case(
        ang_speed=0.0005,
        has_bone_pair=1,
        bone_ptr=0,
        stop_count=3,
        loop1_calls=no_loop1,
        loop2_calls=no_loop2,
        body_y_low=False,
        has_sub450=False,
    )
    yield body_case(
        ang_speed=0.0005,
        has_bone_pair=1,
        bone_obj_token=0x9999,
        stop_count=4,
        loop1_calls=no_loop1,
        loop2_calls=no_loop2,
        body_y_low=True,
        lin_speed=0.005,
    )
    yield body_case(
        ang_speed=struct.unpack(">f", struct.pack(">f", 0.001))[0],
        has_bone_pair=1,
        bone_obj_token=0x1234,
        stop_count=4,
        loop1_calls=no_loop1,
        loop2_calls=no_loop2,
        body_y_low=False,
    )
    yield body_case(
        ang_speed=2.0,
        has_bone_pair=1,
        bone_obj_token=0x1234,
        stop_count=4,
        loop1_calls=no_loop1,
        loop2_calls=no_loop2,
        actor_flag_437=1,
        body_y_low=True,
        lin_speed=0.01,
    )

    # Loop 1: null hit + mat==7 (not hit) + link valid (mId!=1, proc/rtti/lock, dist<=5) -> falls to Loop 2
    # Loop 2: null hit + mat==7 + link valid (mId=-1, dist>5 -> IS hit!)
    l1_no_hit = [
        TraceCallMock(0x02C1B6C0, ret_r3=1),
        TraceCallMock(0x02C1B788, ret_r3=3),
        TraceCallMock(0x02C1B74C, ret_r3=0),
        TraceCallMock(0x02C1B74C, ret_r3=hit0),
        TraceCallMock(0x0378DA88, ret_r3=0),  # hit0_mat = 7 -> not hit
        TraceCallMock(0x02C1B74C, ret_r3=hit0),
        TraceCallMock(0x0378DA88, ret_r3=1),
        *mock_acquire(5, proc_obj, 1, lock_obj),
        *mock_030e3a9c(),
        TraceCallMock(0x037985E0, out_writes=[out_self_mtx]),
        TraceCallMock(0x03C6FD44, ret_f1=5.0),  # dist <= 5.0 -> not hit
        *mock_031f9d70(),
    ]
    l2_hit = [
        TraceCallMock(0x02C1B5C4, ret_r3=1),
        TraceCallMock(0x02C1B68C, ret_r3=3),
        TraceCallMock(0x02C1B650, ret_r3=0),
        TraceCallMock(0x02C1B650, ret_r3=hit0),
        TraceCallMock(0x0378DA88, ret_r3=0),  # mat == 7
        TraceCallMock(0x02C1B650, ret_r3=hit1),
        TraceCallMock(0x0378DA88, ret_r3=1),
        *mock_acquire(0xFFFFFFFF, 0, 0, 0),
        *mock_030e3a9c(),
        TraceCallMock(0x037985E0, out_writes=[out_self_mtx]),
        TraceCallMock(0x03C6FD44, ret_f1=6.0),  # dist > 5.0 -> hit!
        *mock_031f9d70(),
    ]
    yield body_case(
        ang_speed=1.5,
        loop1_calls=l1_no_hit,
        loop2_calls=l2_hit,
        is_hit_after_loop1=False,
        is_hit_after_loop2=True,
        is_check_height=1,
        height_clear=True,
        rtti_init=0,
    )

    # Loop 1 sets is_hit via link (mId=-1, dist>5) -> skips Loop 2, height check keeps hit!
    l1_link_hit = [
        TraceCallMock(0x02C1B6C0, ret_r3=1),
        TraceCallMock(0x02C1B788, ret_r3=2),
        TraceCallMock(0x02C1B74C, ret_r3=hit0),
        TraceCallMock(0x0378DA88, ret_r3=1),
        *mock_acquire(5, 0, 0, 0),  # proc==0, lock==0
        *mock_030e3a9c(),
        TraceCallMock(0x037985E0, out_writes=[out_self_mtx]),
        TraceCallMock(0x03C6FD44, ret_f1=6.0),  # dist > 5.0 -> hit!
        *mock_031f9d70(),
        TraceCallMock(0x02C1B74C, ret_r3=hit1),
        TraceCallMock(0x0378DA88, ret_r3=1),
        *mock_acquire(0xFFFFFFFF, 0, 0, 0),
        *mock_030e3a9c(),
        TraceCallMock(0x037985E0, out_writes=[out_self_mtx]),
        TraceCallMock(0x03C6FD44, ret_f1=4.0),
        *mock_031f9d70(),
    ]
    yield body_case(
        ang_speed=2.5,
        loop1_calls=l1_link_hit,
        is_hit_after_loop1=True,
        is_check_height=1,
        height_clear=False,
    )

    # Loop 1 sets is_hit via mat != 7, height check clears hit!
    l1_mat_hit = [
        TraceCallMock(0x02C1B6C0, ret_r3=1),
        TraceCallMock(0x02C1B788, ret_r3=1),
        TraceCallMock(0x02C1B74C, ret_r3=hit1),
        TraceCallMock(0x0378DA88, ret_r3=0),  # hit1_mat = 6 != 7 -> hit!
    ]
    yield body_case(
        ang_speed=1.0,
        loop1_calls=l1_mat_hit,
        is_hit_after_loop1=True,
        is_check_height=1,
        height_clear=True,
        body_y_low=False,
    )

    # Loop 1 empty (count=0), Loop 2 sets is_hit via mat != 7 + link proc!=0/rtti==0/lock!=0
    l1_zero = [
        TraceCallMock(0x02C1B6C0, ret_r3=1),
        TraceCallMock(0x02C1B788, ret_r3=0),
    ]
    l2_mat_and_link = [
        TraceCallMock(0x02C1B5C4, ret_r3=1),
        TraceCallMock(0x02C1B68C, ret_r3=2),
        TraceCallMock(0x02C1B650, ret_r3=hit0),
        TraceCallMock(0x0378DA88, ret_r3=1),
        *mock_acquire(5, proc_obj, 0, lock_obj),
        *mock_030e3a9c(),
        TraceCallMock(0x037985E0, out_writes=[out_self_mtx]),
        TraceCallMock(0x03C6FD44, ret_f1=5.0),
        *mock_031f9d70(),
        TraceCallMock(0x02C1B650, ret_r3=hit1),
        TraceCallMock(0x0378DA88, ret_r3=0),  # mat == 6 != 7 -> hit!
    ]
    # Note: loop2 sets is_hit = True at runtime; pass is_hit_after_loops=False so loop2 runs,
    # Wait: construct directly so post-loop mocks expect is_hit=True!
    yield TraceCase(
        CALC,
        [self_ptr],
        mem_patches=base_patches(has_rb=True, is_check_height=0, rtti_init=0),
        calls=[
            TraceCallMock(0x02B62BC8, ret_r3=0),
            *mock_cos(0.54),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x03488BE0),
            TraceCallMock(0x03C6FCF0, ret_f1=1.0),
            *l1_zero,
            *l2_mat_and_link,
            TraceCallMock(0x02732F34),
            TraceCallMock(0x03488B40),
            TraceCallMock(0x03C6FCF0, ret_f1=0.05),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(fn_terror_s5),
            *mock_02732fe4(),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(fn_actor_rtti, ret_r3=0),
        ],
    )


def cases(linked=True):
    yield from _guardian_mini_rolling_cases(linked)
    yield from _unarmed_enemy_noise_target_cases(linked)
    yield from _lumberjack_fallen_tree_cases(linked)

    screen, factory, state, old = 0x88000100, 0x88011000, 0x88011100, 0x88011200
    factory_vt, state_vt, new_id = 0x88011300, 0x88011400, 0x88011500
    create, get_id, enter, leave = 0x04009010, 0x04009014, 0x04009018, 0x0400901C
    objects = [
        words(factory, factory_vt),
        words(factory_vt + 0x14, create),
        words(state, state_vt),
        words(old, state_vt),
        words(state_vt + 0x14, get_id, 0, enter, 0, 0, 0, leave),
    ]
    start = [TraceCallMock(create, state), TraceCallMock(enter)]
    stop = [TraceCallMock(get_id, new_id + 0x10), TraceCallMock(leave)]
    for current in (0, old):
        for target in (0, new_id):
            yield TraceCase(
                0x03625E5C,
                [screen, target],
                mem_patches=[*objects, words(screen, factory, 0, current)],
                calls=((stop if current else []) + start) if target else [],
            )

    # Leaving a state can redirect or cancel the pending transition.
    for replacement in (0, new_id + 0x20):
        redirect = TraceOutWrite(1, 0, screen + 4, replacement.to_bytes(4, "big"))
        yield TraceCase(
            0x03625E5C,
            [screen, new_id],
            mem_patches=[*objects, words(screen, factory, 0, old)],
            calls=[stop[0], TraceCallMock(leave, out_writes=[redirect])]
            + (start if replacement else []),
        )

    if not linked:
        return

    manager, slots, pane = 0x88012000, 0x88012100, 0x88012300
    common = [
        *objects,
        words(0x1047E650, manager),
        words(manager + 0x14, 0, slots),
        words(slots, 0),
        words(screen + 0x40, factory, 0, 0),
        words(screen + 0xD0, factory, 0, 0),
    ]

    def transition(entry, patches, results):
        return TraceCase(
            entry,
            [screen],
            mem_patches=common + patches,
            calls=[TraceCallMock(ret_r3=value) for value in results] + start,
        )

    for mode in (0, 1):
        yield transition(0x02F16E54, [words(screen + 0xEC, mode)], [])
    yield transition(0x02F17840, [], [])
    yield transition(0x02F1715C, [words(screen + 0xEC, 0)], [])
    yield transition(
        0x02F1715C,
        [words(screen + 0xEC, 1), words(screen + 0x264, 0), words(0x1046D3AC, 0)],
        [1, 0, pane, 0, 0],
    )
    yield transition(0x02F58F80, [], [])
    yield transition(
        0x02F59670,
        [words(0x1046BDD8, 0), words(0x10469878, pane), words(0x1046A05C, 0x01000000)],
        [0, 0, 0],
    )
    yield transition(
        0x02FA0BE0,
        [words(screen + 0x1B70, pane), words(pane + 0x30, 0), words(screen + 0x1C30, 0x90)],
        [],
    )
    yield transition(
        0x0300341C,
        [words(screen + 0x1B70, pane), words(pane + 0x30, 2)],
        [0, 0, 1],
    )
