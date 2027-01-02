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


def cases(linked=True):
    yield from _guardian_mini_rolling_cases(linked)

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
