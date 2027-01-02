import math
import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def cases(linked=True):
    self, actor, target, speed = 0x88000100, 0x88001000, 0x88003000, 0x88004000
    vt, weapon_vt, table, params, entry = (
        0x88005000,
        0x88006000,
        0x88007000,
        0x88008000,
        0x88009000,
    )
    query_mgr, weapon_kind, squat, kind = 0x4009000, 0x4009004, 0x4009008, 0x400900C

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    state = [
        patch(self, actor),
        patch(self + 0x18, speed, speed),
        patch(speed, 0x3F800000),
        patch(actor + 0xE8, vt),
        patch(vt + 0x314, query_mgr),
        patch(vt + 0x63C, squat),
        patch(vt + 0xC, kind),
        patch(target + 0xE8, weapon_vt),
        patch(weapon_vt + 0xC, weapon_kind),
        patch(actor + 0x1C18, 0x3F800000, 0x40000000, 0x40400000),
        patch(actor + 0x1C68, 0x3F800000),
        patch(actor + 0x39C, params),
        patch(params + 0x78, table),
        patch(table + 0x240, 22, entry),
        patch(entry, params),
        patch(entry + 0x54, params),
        patch(params + 0x8DC, 0x40400000),
        patch(actor + 0x91C, 0x8800A000, 0, 20),
        patch(0x10523770, 0x8800B000, 0x10263910),
        TraceMemPatch(0x8800B000, b"Weapon\0"),
        patch(0x10470628, 0x8800C000),
    ]
    for first, second, hit in [(0, 0, 0), (0, 1, 0), (1, 0, 0), (1, 1, 1)]:
        calls = []
        if not linked:
            calls.append(TraceCallMock(0x02D82148, 0))
        calls.extend([TraceCallMock(0x02D6B514), TraceCallMock(0x0370F4FC, 1)])
        if not linked:
            calls.append(TraceCallMock(0x02DA588C, 0))
        calls.extend(
            [
                TraceCallMock(query_mgr, params),
                TraceCallMock(0x033BCCD8, target),
                TraceCallMock(weapon_kind, 1),
                TraceCallMock(squat, second),
                TraceCallMock(0x0249FF68, hit),
            ]
        )
        if not hit:
            if not linked:
                calls.append(TraceCallMock(0x0378DCA0))
            calls.append(TraceCallMock(0x02D71FE8, first))
            if not first:
                calls.append(TraceCallMock(0x03292A28, second))
            if linked:
                calls.extend([TraceCallMock(kind, 0), TraceCallMock(kind, 0)])
            else:
                calls.extend([TraceCallMock(0x02DA588C, 0), TraceCallMock(0x0294CAA0)])
            calls.append(TraceCallMock(0x0378DA14))
        else:
            calls.append(TraceCallMock(0x02DA3758))
            if linked:
                calls.extend([TraceCallMock(kind, 0), TraceCallMock(kind, 0)])
            else:
                calls.extend(
                    [
                        TraceCallMock(0x02DA588C, 0),
                        TraceCallMock(0x0294D96C),
                        TraceCallMock(0x02D331B4, 0x10523770),
                        TraceCallMock(0x030B0C38),
                        TraceCallMock(0x030B0C38),
                    ]
                )
            calls.extend(
                [
                    TraceCallMock(0x04004FD0),
                    TraceCallMock(0x02D97750),
                    TraceCallMock(0x03584EC8 if linked else 0x03572CD4),
                ]
            )
        yield TraceCase(0x02CFA6C0, [self], mem_patches=state, calls=calls)

    for finished in (0, 1):
        calls = [] if linked else [TraceCallMock(0x02D82148)]
        calls.extend([TraceCallMock(0x02D6B514), TraceCallMock(0x0370F4FC)])
        for _ in range(3):
            calls.append(TraceCallMock(0x0370E458, 0x10523770))
            if not linked:
                calls.extend(TraceCallMock() for _ in range(3))
        calls.extend(
            [TraceCallMock(0x03712D8C, 1), TraceCallMock(0x0370E3BC, finished)]
        )
        yield TraceCase(0x02CFA6C0, [self], mem_patches=state, calls=calls)

    yield from _korok_stone_lift_cases(linked)
    yield from _player_play_as_adapt_cases(linked)
    yield from _player_squat_wait_cases(linked)


def _korok_stone_lift_cases(linked=True):
    self_addr = 0x88000100
    actor = 0x88001000
    rigid_body = 0x88002000
    actor_vt = 0x88003000
    sub_ctrl = 0x88004000
    sub_vt = 0x88004400
    vfr_mgr = 0x88005000
    dt_slot0 = 0x88005200
    dt_slot1 = 0x88005210
    grab_client = 0x88006000
    attn_mgr = 0x88006400
    get_sub_ctrl, sub_fn = 0x04009100, 0x04009104

    def p_u32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "I", *vals))

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "f", *vals))

    def p_u8(addr, *vals):
        return TraceMemPatch(addr, bytes(vals))

    base_state = [
        p_u32(self_addr, actor),
        p_u32(actor + 0xE8, actor_vt),
        p_u32(actor_vt + 0x404, get_sub_ctrl),
        p_u32(actor + 0xF4, rigid_body),
        p_u32(actor + 0x364, 0),
        p_u32(actor + 0x3D0, attn_mgr),
        p_f32(actor + 0x274, 0.5, 0.5, 0.5),
        # Actor 3x4 transform: X=(0.6,0.2,0), Y=(-0.2,0.9,0), Z=(0,0,1), pos=(1,2,3)
        p_f32(actor + 0x1F8, 0.6, -0.2, 0.0, 1.0),
        p_f32(actor + 0x208, 0.2, 0.9, 0.0, 2.0),
        p_f32(actor + 0x218, 0.0, 0.0, 1.0, 3.0),
        p_u32(sub_ctrl, sub_vt),
        p_u32(sub_vt + 0x24, sub_fn),
        p_u32(rigid_body + 0x50, 0),
        p_u32(0x1047C258, vfr_mgr),
        p_u32(0x1054AB9C, 0),
        p_u32(0x1054ABA0, 0, 1),
        p_u32(vfr_mgr + 0xC0, dt_slot0, dt_slot1),
        p_f32(dt_slot0, 1.0),
        p_f32(dt_slot1, 0.5),
        p_f32(0x104DF6EC, 0.2),  # step
        p_f32(0x104DF6F0, 2.0),  # placed threshold
        p_f32(self_addr + 0x80, 1.5, 2.5, 3.5),  # mOffsetPos
        p_f32(self_addr + 0x8C, 2.0, 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 0.0, 2.0),  # mAxes
    ]

    # Case 1: Section 1a grab enable, Section 2 placed (> threshold), Section 3 snap init
    # at exact boundary dist == 1.0 (not > 1.0 -> snap), tie on best_angle (k=0 and k=5 -> neg),
    # Section 4 slerp + exact boundary progress == 1 - 2*step (0.5 -> grow scale branch).
    state1 = base_state + [
        p_f32(0x104DF6EC, 0.25),  # step = 0.25 -> after += 0.25, progress = 0.5 == 1 - 2*0.25
        p_u32(self_addr + 0xE0, 0),  # mPrimaryAxisIdx
        p_f32(self_addr + 0xE4, 10.0, 2.0, 0.25),  # mRotAngle, mRotSpeed, mFieldEc
        p_u8(self_addr + 0xF0, 1),  # mFieldF0
        p_f32(self_addr + 0xF4, 0.0),  # mFieldF4 == 0.0
        p_u8(self_addr + 0xF8, 0, 0, 0),  # mFieldF8, mFieldF9, mFieldFa
    ]
    calls1 = [TraceCallMock(0x03171CD8, grab_client)]
    if not linked:
        calls1.append(TraceCallMock(0x031707E4))
    calls1.extend(
        [
            TraceCallMock(0x037B82E8, 0),
            TraceCallMock(0x037B83F0, 1),
            TraceCallMock(0x03C6FCF0, ret_f1=5.0),
            TraceCallMock(0x0339A0D0, 1),
            TraceCallMock(0x03C6FCF0, ret_f1=1.0),
            TraceCallMock(get_sub_ctrl, sub_ctrl),
            TraceCallMock(sub_fn),
            TraceCallMock(0x034878B0),
            TraceCallMock(0x03489294),
            TraceCallMock(0x0348CFA4),
        ]
    )
    for k in range(6):
        calls1.extend(
            [
                TraceCallMock(0x03C6FC8C),
                TraceCallMock(0x03C6FCF0, ret_f1=0.5),
                TraceCallMock(0x04210E90, ret_f1=0.25 if k in (0, 5) else 2.0),
            ]
        )
    calls1.extend(
        [
            TraceCallMock(0x04005070, 0),
            TraceCallMock(0x0421067C, ret_f1=0.5),
            TraceCallMock(0x04005070, 0),
            TraceCallMock(0x0421067C, ret_f1=0.5),
            TraceCallMock(0x037CE150),
        ]
    )
    if linked:
        calls1.extend([TraceCallMock(0x03C6FC8C), TraceCallMock(0x02017754)])
    else:
        calls1.append(TraceCallMock(0x02435580))
    calls1.extend(
        [
            TraceCallMock(0x03C6FE08),
            TraceCallMock(0x03C6FE08),
            TraceCallMock(0x04005070, 0),
            TraceCallMock(0x0421067C, ret_f1=0.5),
            TraceCallMock(0x020225B4),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03486CD4),
            TraceCallMock(0x03171CD8, grab_client),
        ]
    )
    if not linked:
        calls1.append(TraceCallMock(0x031707E4))
    yield TraceCase(0x026F0734, [self_addr], mem_patches=state1, calls=calls1)

    # Case 2: Section 1 timer > 0 & held, Section 2 sets mFieldF8=1, Section 4 directly with
    # core=1 (nonzero slot offset), target_axis == (0,0,0) and non-zero cur_axis (linear axis lerp
    # + normalize mSavedVecs[3]), mRotAngle > 30 clamp, completion branch, and grow scale branch.
    state2 = base_state + [
        p_f32(self_addr + 0xA4, 0.0, 0.0, 0.0),  # mAxes[2] == 0 -> linear lerp
        p_f32(self_addr + 0xB0, 1.0, 2.0, 3.0),  # mSavedVecs[0]
        p_f32(self_addr + 0xBC, 1.0, 0.0, 0.0),  # mSavedVecs[1]
        p_f32(self_addr + 0xC8, 0.0, 1.0, 0.0),  # mSavedVecs[2]
        p_f32(self_addr + 0xD4, 1.0, 2.0, 3.0),  # mSavedVecs[3] non-zero
        p_u32(self_addr + 0xE0, 2),  # mPrimaryAxisIdx = 2
        p_f32(self_addr + 0xE4, 40.0, 5.0, 0.9),  # mRotAngle > 30, mRotSpeed, mFieldEc >= 0.8
        p_u8(self_addr + 0xF0, 1),  # mFieldF0
        p_f32(self_addr + 0xF4, 3.0),  # mFieldF4 > 0
        p_u8(self_addr + 0xF8, 0, 1, 0),  # mFieldF8=0, mFieldF9=1, mFieldFa=0
    ]
    calls2 = [
        TraceCallMock(0x037B82E8, 1),
        TraceCallMock(0x037B83F0, 1),
        TraceCallMock(0x03C6FCF0, ret_f1=1.0),
        TraceCallMock(0x0339A0D0, 0),
        TraceCallMock(0x04005070, 1),
        TraceCallMock(0x0421067C, ret_f1=0.5),
        TraceCallMock(0x04005070, 1),
        TraceCallMock(0x0421067C, ret_f1=2.0),
    ]
    if linked:
        calls2.extend([TraceCallMock(0x03C6FC8C), TraceCallMock(0x02017754)])
    else:
        calls2.append(TraceCallMock(0x02435580))
    calls2.extend([TraceCallMock(0x03C6FE08), TraceCallMock(0x03C6FE08)])
    if not linked:
        calls2.append(TraceCallMock(0x03487920))
    calls2.extend(
        [
            TraceCallMock(0x03489868),
            TraceCallMock(0x03489708),
            TraceCallMock(0x0339A250),
            TraceCallMock(0x04005070, 1),
            TraceCallMock(0x0421067C, ret_f1=0.5),
            TraceCallMock(0x020225B4),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03486CD4),
            TraceCallMock(0x03171CD8, 0),
        ]
    )
    yield TraceCase(0x026F0734, [self_addr], mem_patches=state2, calls=calls2)

    # Case 3: Boundary out-of-bounds mPrimaryAxisIdx (== 3) clamp fallback in Sections 3 & 4,
    # tie on positive best_angle (k=0 and k=4 -> pos), mFieldF8=1, and shrink scale branch.
    state3 = base_state + [
        # Actor basis where |X.y| >= |Y.y| and |X.y| >= |Z.y| so mPrimaryAxisIdx stays 3
        p_f32(actor + 0x1F8, 0.2, 0.9, 0.0, 1.0),
        p_f32(actor + 0x208, 0.9, 0.2, 0.1, 2.0),
        p_f32(actor + 0x218, 0.0, 0.0, 1.0, 3.0),
        p_u32(self_addr + 0xE0, 3),
        p_f32(self_addr + 0xE4, 5.0, 1.0, 0.2),
        p_u8(self_addr + 0xF0, 0),
        p_f32(self_addr + 0xF4, -1.0),
        p_u8(self_addr + 0xF8, 1, 0, 0),
    ]
    calls3 = [
        TraceCallMock(0x037B82E8, 0),
        TraceCallMock(0x037B83F0, 0),
        TraceCallMock(0x0339A0D0, 0),
        TraceCallMock(get_sub_ctrl, sub_ctrl),
        TraceCallMock(sub_fn),
        TraceCallMock(0x034878B0),
        TraceCallMock(0x03489294),
        TraceCallMock(0x0348CFA4),
    ]
    for k in range(6):
        calls3.extend(
            [
                TraceCallMock(0x03C6FC8C),
                TraceCallMock(0x03C6FCF0, ret_f1=0.5),
                TraceCallMock(0x04210E90, ret_f1=0.25 if k in (0, 4) else 2.0),
            ]
        )
    calls3.extend(
        [
            TraceCallMock(0x04005070, 0),
            TraceCallMock(0x0421067C, ret_f1=0.5),
            TraceCallMock(0x04005070, 0),
            TraceCallMock(0x0421067C, ret_f1=0.5),
            TraceCallMock(0x037CE150),
        ]
    )
    if linked:
        calls3.extend([TraceCallMock(0x03C6FC8C), TraceCallMock(0x02017754)])
    else:
        calls3.append(TraceCallMock(0x02435580))
    calls3.extend(
        [
            TraceCallMock(0x03C6FE08),
            TraceCallMock(0x03C6FE08),
            TraceCallMock(0x03C6FE08),
            TraceCallMock(0x020225B4),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C7006C),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03C6FE90),
            TraceCallMock(0x03486CD4),
            TraceCallMock(0x03171CD8, 0),
        ]
    )
    yield TraceCase(0x026F0734, [self_addr], mem_patches=state3, calls=calls3)


def _player_play_as_adapt_cases(linked=True):
    self_addr = 0x88000100
    self_vt = 0x88000400
    is_keep_ptr = 0x88000500
    cur_name_ss = 0x88000600
    active_as_ss = 0x88000620
    swim_as_ss = 0x88000640
    actor = 0x88001000
    actor_vt = 0x88003000
    as_ctrl = 0x88004000
    as_slots = 0x88004200
    eq_arr = 0x88005000
    cam_mgr = 0x88006000
    str_base = 0x88007000

    fn_self_24 = 0x04009200
    fn_self_114 = 0x04009204
    fn_self_124 = 0x04009208
    fn_rtti = 0x04009210
    fn_eq_arr = 0x04009214
    fn_58c = 0x04009218
    fn_5e4 = 0x0400921C

    def p_u32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(f">{len(vals)}I", *vals))

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(f">{len(vals)}f", *vals))

    def p_u8(addr, *vals):
        return TraceMemPatch(addr, bytes(vals))

    str_cur = str_base
    str_cur_copy = str_base + 0x20
    str_other = str_base + 0x40
    str_bow = str_base + 0x60
    str_shield = str_base + 0x80
    str_sword = str_base + 0xA0
    str_swim = str_base + 0xC0
    str_restore = str_base + 0xE0

    base_mem = [
        p_u32(self_addr, actor),
        p_u32(self_addr + 0x0C, self_vt),
        p_u32(self_addr + 0x78, is_keep_ptr),
        p_u32(self_addr + 0x80, str_restore, 0x10263910),
        p_u32(self_vt + 0x24, fn_self_24),
        p_u32(self_vt + 0x114, fn_self_114),
        p_u32(self_vt + 0x124, fn_self_124),
        p_u32(cur_name_ss, str_cur, 0x10263910),
        p_u32(actor + 0xE8, actor_vt),
        p_u32(actor + 0x394, as_ctrl),
        p_u32(actor + 0x83C, 0x80),
        p_u32(actor + 0x840, 0x00018000),
        p_f32(actor + 0x1238, 1.5, 2.5, 3.5),
        p_u32(actor_vt + 0x0C, fn_rtti),
        p_u32(actor_vt + 0x314, fn_eq_arr),
        p_u32(actor_vt + 0x58C, fn_58c),
        p_u32(actor_vt + 0x5E4, fn_5e4),
        p_u32(as_ctrl + 0x94, 4, as_slots),
        p_u32(0x1046407C, cam_mgr),
        p_f32(0x10549DD0, 4.0, 5.0, 6.0),
        p_f32(0x1058039C, 0.001),
        TraceMemPatch(str_cur, b"DemoAnim\0"),
        TraceMemPatch(str_cur_copy, b"DemoAnim\0"),
        TraceMemPatch(str_other, b"OtherAnim\0"),
        TraceMemPatch(str_bow, b"Bow\0"),
        TraceMemPatch(str_shield, b"Shield\0"),
        TraceMemPatch(str_sword, b"Sword\0"),
        TraceMemPatch(str_swim, b"SwimWait\0"),
        TraceMemPatch(str_restore, b"RestoreAS\0"),
    ]

    def assure_mock(calls, count=1):
        if not linked:
            for _ in range(count):
                calls.append(TraceCallMock(0x030B0C38))

    def set_finished_mock(calls):
        if not linked:
            calls.append(TraceCallMock(0x030EA2CC))

    def eq_mocks(calls, eq_str_addr, rtti_ok, slot_override=None):
        calls.append(TraceCallMock(fn_rtti, 1 if rtti_ok else 0))
        if not rtti_ok:
            return
        assure_mock(calls, 3)  # eq_name vs "Bow"
        if eq_str_addr == str_bow:
            if not linked:
                calls.append(
                    TraceCallMock(0x02D8D0E4, 2 if slot_override is None else slot_override)
                )
        else:
            assure_mock(calls, 3)  # eq_name vs "Shield"
            if eq_str_addr == str_shield:
                if not linked:
                    calls.append(
                        TraceCallMock(
                            0x02D95B74, 1 if slot_override is None else slot_override
                        )
                    )
            else:
                if not linked:
                    calls.append(
                        TraceCallMock(
                            0x02DA588C, 0 if slot_override is None else slot_override
                        )
                    )
        calls.append(TraceCallMock(fn_eq_arr, eq_arr))

    def build_case(
        *,
        hold51=0x37,
        flag12a8=0,
        abort_95cc8=0,
        flag83c=0x80,
        flag840=0x18000,
        layer_ret=0,
        finished_d8c=0,
        ended_e3bc=0,
        is_keep=0,
        active_str_addr=str_cur_copy,
        found_d7d8=0,
        event2=0,
        flag_events=(0, 0, 0, 0),
        eq83=None,
        eq84=None,
        rtti_init=1,
        rtti83=1,
        rtti84=1,
        slot_override=None,
        swim_str_addr=str_other,
        vcall_5e4=0,
        cam_ok=0,
        vcall_58c=0,
    ):
        mem = list(base_mem)
        mem.append(p_u8(actor + 0x12A8, flag12a8))
        mem.append(p_u32(actor + 0x83C, flag83c))
        mem.append(p_u32(actor + 0x840, flag840))
        mem.append(p_u8(is_keep_ptr, is_keep))
        mem.append(p_u32(active_as_ss, active_str_addr, 0x10263910))
        mem.append(p_u32(swim_as_ss, swim_str_addr, 0x10263910))
        mem.append(p_u32(0x10486330, rtti_init, 0x101D5538 if rtti_init else 0))

        calls = [TraceCallMock(0x0370F324, hold51)]
        if flag12a8:
            calls.append(TraceCallMock(0x02D6B514))
            calls.append(TraceCallMock(0x02D95CC8, abort_95cc8))
            if abort_95cc8:
                return TraceCase(0x02CBA51C, [self_addr], mem_patches=mem, calls=calls)
            if flag83c & 0x80:
                if linked:
                    calls.extend(
                        [
                            TraceCallMock(0x037114D0),
                            TraceCallMock(0x03717E4C),
                            TraceCallMock(0x037114D0),
                            TraceCallMock(0x03717E4C),
                        ]
                    )
                else:
                    calls.append(TraceCallMock(0x02D4A7E4))
            calls.append(TraceCallMock(fn_self_124))

        if linked:
            calls.append(TraceCallMock(0x02357CDC, 1))
            calls.append(TraceCallMock(fn_self_24, 1))
        else:
            calls.append(TraceCallMock(0x023587F4))

        calls.append(TraceCallMock(0x03712D8C, layer_ret))
        layer = 1 if (layer_ret & 0xFF) == 1 else 0

        calls.append(TraceCallMock(0x03712D8C, finished_d8c))
        if finished_d8c:
            set_finished_mock(calls)

        calls.append(TraceCallMock(0x0370E3BC, ended_e3bc))
        if ended_e3bc:
            if not is_keep:
                calls.append(TraceCallMock(fn_self_114, cur_name_ss))
                assure_mock(calls, 1)
                calls.append(TraceCallMock(0x0370E458, active_as_ss))
                assure_mock(calls, 3)
                if active_str_addr in (str_cur, str_cur_copy):
                    if layer == 1:
                        calls.append(TraceCallMock(0x0370D7D8, found_d7d8))
                        assure_mock(calls, 1)
                        calls.append(TraceCallMock(0x02359518, ret_f1=0.25))
                        calls.append(TraceCallMock(0x02D4B14C))
                        if found_d7d8:
                            assure_mock(calls, 1)
                            if linked:
                                calls.append(TraceCallMock(0x0370DBDC))
                                calls.append(TraceCallMock(0x03712D8C, 1))
                            else:
                                calls.append(TraceCallMock(0x02D4B8BC))
                    else:
                        assure_mock(calls, 1)
                        calls.append(TraceCallMock(0x0370D7D8, found_d7d8))
                        if found_d7d8:
                            assure_mock(calls, 1)
                            calls.append(TraceCallMock(0x02359518, ret_f1=0.25))
                            calls.append(TraceCallMock(0x0370E148, 3))
                        else:
                            assure_mock(calls, 1)
                            calls.append(TraceCallMock(0x02359518, ret_f1=0.25))
                            calls.append(TraceCallMock(0x02D4AD40))
            set_finished_mock(calls)

        calls.append(TraceCallMock(0x0370F324, event2))
        if event2:
            set_finished_mock(calls)

        for ev in flag_events:
            calls.append(TraceCallMock(0x0370F324, ev))

        if eq83 is not None:
            calls.append(
                TraceCallMock(
                    0x0370F324,
                    1,
                    out_writes=[TraceOutWrite(0, 2, 0, struct.pack(">I", eq83))],
                )
            )
            eq_mocks(calls, eq83, rtti83, slot_override)
        else:
            calls.append(TraceCallMock(0x0370F324, 0))

        if eq84 is not None:
            calls.append(
                TraceCallMock(
                    0x0370F324,
                    1,
                    out_writes=[TraceOutWrite(0, 2, 0, struct.pack(">I", eq84))],
                )
            )
            eq_mocks(calls, eq84, rtti84, slot_override)
        else:
            calls.append(TraceCallMock(0x0370F324, 0))

        calls.append(TraceCallMock(0x0370E458, swim_as_ss))
        assure_mock(calls, 3)
        if swim_str_addr == str_swim:
            calls.append(TraceCallMock(fn_5E4 := fn_5e4, vcall_5e4))
            if vcall_5e4 == 0:
                calls.append(TraceCallMock(0x02D4AD40))

        if cam_ok:
            calls.append(
                TraceCallMock(
                    0x032BD65C,
                    1,
                    out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">3f", 4.5, 5.5, 7.5))],
                )
            )
            calls.append(TraceCallMock(0x04210E90, ret_f1=0.5))
            # The difference to the current yaw reads "Yaw", so the runner compares its value
            calls.append(TraceCallMock(0x0421184C, ret_r3=0, ret_r4=0x69617700))
            if not linked:
                calls.append(
                    TraceCallMock(
                        0x02D5A5D8,
                        out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", 0x10000000))],
                    )
                )
            calls.append(TraceCallMock(0x037CD5AC, 0xF0000000))
            calls.append(TraceCallMock(0x03713060))
        else:
            calls.append(TraceCallMock(0x032BD65C, 0))

        calls.append(TraceCallMock(fn_58c, vcall_58c))
        if vcall_58c:
            calls.append(TraceCallMock(0x02D7A668))

        return TraceCase(0x02CBA51C, [self_addr], mem_patches=mem, calls=calls)

    # 1. Early abort when 12a8 != 0 and 0x02d95cc8 != 0
    yield build_case(hold51=0x37, flag12a8=1, abort_95cc8=1)
    # 2. Layer 0 full path: 12a8=1 (with 0x80 clear), found != 0, all flag events, Bow/Shield,
    #    lazy RTTI init, SwimWait->DemoWait, camera look-at, final vcall 58c.
    yield build_case(
        hold51=0x5A,
        flag12a8=1,
        abort_95cc8=0,
        flag83c=0x80,
        layer_ret=0,
        finished_d8c=1,
        ended_e3bc=1,
        is_keep=0,
        active_str_addr=str_cur_copy,
        found_d7d8=1,
        event2=1,
        flag_events=(1, 1, 1, 1),
        eq83=str_bow,
        eq84=str_shield,
        rtti_init=0,
        swim_str_addr=str_swim,
        vcall_5e4=0,
        cam_ok=1,
        vcall_58c=1,
    )
    # 3. Layer 0: 12a8=1 without 0x80, layer_ret=0x100 (low byte 0), found==0, Sword/Bow
    yield build_case(
        flag12a8=1,
        abort_95cc8=0,
        flag83c=0,
        layer_ret=0x100,
        finished_d8c=0,
        ended_e3bc=1,
        is_keep=0,
        active_str_addr=str_cur,
        found_d7d8=0,
        event2=0,
        flag_events=(0, 0, 0, 0),
        eq83=str_sword,
        eq84=str_bow,
        swim_str_addr=str_other,
        cam_ok=0,
        vcall_58c=0,
    )
    # 4. Layer 0: ended==0, event2==1, rtti83=0, eq84=Sword
    yield build_case(
        layer_ret=0,
        ended_e3bc=0,
        event2=1,
        eq83=str_bow,
        rtti83=0,
        eq84=str_sword,
        rtti84=1,
    )
    # 5. Layer 0: is_keep=1, active mismatch check in next case, eq83=Shield, rtti84=0
    yield build_case(
        layer_ret=0,
        ended_e3bc=1,
        is_keep=1,
        eq83=str_shield,
        eq84=str_bow,
        rtti84=0,
    )
    # 6. Layer 0: active != expected
    yield build_case(
        layer_ret=0,
        ended_e3bc=1,
        is_keep=0,
        active_str_addr=str_other,
    )
    # 7. Layer 1 full path: layer_ret=0x101 (low byte 1), found!=0, all flag events, Shield/Sword,
    #    SwimWait with vcall_5e4 != 0
    yield build_case(
        layer_ret=0x101,
        finished_d8c=1,
        ended_e3bc=1,
        is_keep=0,
        active_str_addr=str_cur_copy,
        found_d7d8=1,
        event2=1,
        flag_events=(1, 1, 1, 1),
        eq83=str_shield,
        eq84=str_sword,
        rtti_init=0,
        swim_str_addr=str_swim,
        vcall_5e4=1,
        cam_ok=0,
        vcall_58c=0,
    )
    # 8. Layer 1: found==0, Bow/Shield
    yield build_case(
        layer_ret=1,
        finished_d8c=0,
        ended_e3bc=1,
        is_keep=0,
        active_str_addr=str_cur,
        found_d7d8=0,
        event2=0,
        eq83=str_bow,
        eq84=str_shield,
    )
    # 9. Layer 1: ended==0, Sword/Bow, rtti84=0
    yield build_case(
        layer_ret=1,
        ended_e3bc=0,
        event2=1,
        eq83=str_sword,
        eq84=str_bow,
        rtti84=0,
    )
    # 10. Layer 1: is_keep=1, rtti83=0, slot_override=6 (isolated boundary)
    yield build_case(
        layer_ret=1,
        ended_e3bc=1,
        is_keep=1,
        eq83=str_bow,
        rtti83=0,
        eq84=str_shield,
        rtti84=1,
        slot_override=6,
    )
    # 11. Layer 1: active != expected
    yield build_case(
        layer_ret=1,
        ended_e3bc=1,
        is_keep=0,
        active_str_addr=str_other,
    )

    # 12. Layer 1: eq83 stays unset, eq84=Bow with RTTI ok
    yield build_case(layer_ret=1, eq84=str_bow)
    # 13-16. Each flag event changes its own bit of the player flags, and none does without events
    for layer_ret, flag840, flag_events in (
        (0, 0, (1, 0, 1, 0)),
        (1, 0x18000, (0, 1, 0, 1)),
        (0, 0, (0, 0, 0, 0)),
        (1, 0, (1, 0, 0, 0)),
    ):
        yield build_case(layer_ret=layer_ret, flag840=flag840, flag_events=flag_events)

    # PlayerPlayASAdapt::leave_ (0x02cbbacc) cases (supports both linked and isolated mutate builds)
    fn_self_11c = 0x04009220
    leave_base = base_mem + [
        p_u32(self_addr + 0x14, is_keep_ptr),
        p_u32(self_vt + 0x11C, fn_self_11c),
        p_u32(actor + 0x3A0, 0),
        p_u8(self_addr + 0x3D, 0),
    ]
    other_actor = 0x8800A000
    other_as_ctrl = 0x88004100
    # changes_actor: the action gets another actor during the vcall 58c, which the rest then uses
    for check58c, layer_ret, found_d7d8, is_keep, changes_actor in [
        (1, 1, 1, 0, False),
        (0, 1, 0, 0, False),
        (0, 0, 1, 0, False),
        (0, 0, 0, 0, False),
        (1, 0, 0, 0, True),
        (0, 1, 1, 0, True),
        (0, 1, 0, 1, False),
        (0, 0, 0, 1, False),
    ]:
        mem = list(leave_base)
        new_actor = []
        if changes_actor:
            mem += [
                TraceMemPatch(mp.addr + other_actor - actor, mp.data)
                for mp in leave_base
                if actor <= mp.addr < actor + 0x2000
            ]
            mem.append(p_u32(other_actor + 0x394, other_as_ctrl))
            mem.append(p_u32(other_as_ctrl + 0x94, 4, as_slots))
            new_actor.append(TraceOutWrite(1, 0, self_addr, struct.pack(">I", other_actor)))
        mem.append(p_u8(is_keep_ptr, is_keep))
        mem.append(p_u32(active_as_ss, str_cur_copy, 0x10263910))
        calls = []
        if linked:
            calls.append(TraceCallMock(0x02357CDC, 0))
        else:
            calls.append(TraceCallMock(0x02358B30))
        calls.append(TraceCallMock(fn_58c, check58c, out_writes=new_actor))
        if check58c:
            calls.append(TraceCallMock(0x02D7A66C))
        else:
            calls.append(TraceCallMock(0x0370E458, active_as_ss))
            assure_mock(calls, 3)
            if linked:
                calls.append(TraceCallMock(0x03712D8C, 0))  # inside 0x02d4b3d4
            else:
                calls.append(TraceCallMock(0x02D4B3D4))
        calls.append(TraceCallMock(0x03712D8C, layer_ret))
        calls.append(TraceCallMock(0x03712D8C, 0))
        if not is_keep:
            calls.append(TraceCallMock(fn_self_11c, cur_name_ss))
            assure_mock(calls, 1)
            calls.append(TraceCallMock(0x0370E458, active_as_ss))
            assure_mock(calls, 3)
            if layer_ret == 1:
                calls.append(TraceCallMock(0x0370D7D8, found_d7d8))
                assure_mock(calls, 1)
                calls.append(TraceCallMock(0x02359518, ret_f1=0.25))
                calls.append(TraceCallMock(0x02D4B14C))
                if found_d7d8:
                    assure_mock(calls, 1)
                    if linked:
                        calls.append(TraceCallMock(0x0370DBDC))
                        calls.append(TraceCallMock(0x03712D8C, 1))
                    else:
                        calls.append(TraceCallMock(0x02D4B8BC))
            else:
                assure_mock(calls, 1)
                calls.append(TraceCallMock(0x0370D7D8, found_d7d8))
                assure_mock(calls, 1)
                calls.append(TraceCallMock(0x02359518, ret_f1=0.25))
                if found_d7d8:
                    calls.append(TraceCallMock(0x0370E148, 2))
                else:
                    calls.append(TraceCallMock(0x02D4AD40))
        yield TraceCase(0x02CBBACC, [self_addr], mem_patches=mem, calls=calls)


def _player_squat_wait_cases(linked=True):
    self_addr = 0x88000100
    atn_turn_ptr = 0x88000200
    actor = 0x88001000
    actor_vt = 0x88003000
    sub388 = 0x88003400
    sub388_vt = 0x88003600
    ctrl = 0x88003800
    ctrl_vt = 0x88003A00
    other_actor = 0x8800A000
    as_ctrl = 0x88004000
    other_as_ctrl = 0x88004100
    sub1298 = 0x88004400
    as_ss0 = 0x88005000
    as_ss1 = 0x88005020
    str_base = 0x88006000

    fn_654 = 0x04009300
    fn_594 = 0x04009304
    fn_59c = 0x04009308
    fn_b3c = 0x0400930C
    fn_388_44 = 0x04009310
    fn_ctrl_54 = 0x04009314

    def p_u32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(f">{len(vals)}I", *vals))

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(f">{len(vals)}f", *vals))

    def p_u8(addr, *vals):
        return TraceMemPatch(addr, bytes(vals))

    str_squat_wait = str_base
    str_squat_bow = str_base + 0x20
    str_squat_upper = str_base + 0x40
    str_horse_call = str_base + 0x60
    str_comeon = str_base + 0x80
    str_stay = str_base + 0xA0
    str_other = str_base + 0xC0
    str_rune1 = str_base + 0xE0
    str_rune3 = str_base + 0x100
    str_rune_copy = str_base + 0x120

    base_mem = [
        p_u32(self_addr, actor),
        p_u32(self_addr + 0x18, atn_turn_ptr),
        p_f32(atn_turn_ptr, 0.5),
        p_u32(actor + 0xE8, actor_vt),
        p_u32(actor + 0x388, sub388),
        p_u32(actor + 0x394, as_ctrl),
        p_u32(actor + 0x1298, sub1298),
        p_u32(actor_vt + 0x594, fn_594),
        p_u32(actor_vt + 0x59C, fn_59c),
        p_u32(actor_vt + 0x654, fn_654),
        p_u32(actor_vt + 0xB3C, fn_b3c),
        p_u32(sub388 + 0x04, sub388_vt),
        p_u32(sub388_vt + 0x44, fn_388_44),
        p_u32(ctrl, ctrl_vt),
        p_u32(ctrl_vt + 0x54, fn_ctrl_54),
        p_u32(0x10467E08, 0),
        p_u32(0x10580390, 0x12345678),
        p_u32(0x10463798, 0x88007000),
        p_u32(0x10523770 + 8 * 1, str_rune1, 0x10263910),
        p_u32(0x10523770 + 8 * 3, str_rune3, 0x10263910),
        TraceMemPatch(str_squat_wait, b"SquatWait\0"),
        TraceMemPatch(str_squat_bow, b"SquatBowWait\0"),
        TraceMemPatch(str_squat_upper, b"SquatWaitUpper\0"),
        TraceMemPatch(str_horse_call, b"HorseCall\0"),
        TraceMemPatch(str_comeon, b"CallComeon\0"),
        TraceMemPatch(str_stay, b"CallStay\0"),
        TraceMemPatch(str_other, b"OtherAS\0"),
        TraceMemPatch(str_rune1, b"RuneOne\0"),
        TraceMemPatch(str_rune3, b"RuneThree\0"),
        TraceMemPatch(str_rune_copy, b"RuneOne\0"),
    ]

    def assure_mock(calls, count=3):
        if not linked:
            for _ in range(count):
                calls.append(TraceCallMock(0x030B0C38))

    def attn_mocks(calls, mode_d, v654, flags840, v594):
        calls.append(TraceCallMock(0x02DE4280, mode_d))
        if not mode_d:
            return False
        calls.append(TraceCallMock(fn_654, v654))
        if v654:
            return False
        if flags840 & 0x2000:
            return False
        calls.append(TraceCallMock(fn_594, v594))
        return v594 == 0

    def alt_stance_mocks(calls, vb3c, v59c, flags83c):
        calls.append(TraceCallMock(fn_b3c, vb3c))
        if vb3c:
            return True
        calls.append(TraceCallMock(fn_59c, v59c))
        if not v59c:
            return True
        return (flags83c & 0x40000000) != 0

    def build_case(
        *,
        # Block 1
        attn1=(1, 0, 0),  # (mode_d, v654, v594)
        v654_after1=0,
        # Block 2
        changeable=0,
        flag12a8=1,
        wait_timer=0.0,
        v59c_blk2=0,
        # Actor flags
        flags83c=0,
        flags840=0,
        flag900=0,
        flag901=0,
        grounded=0,
        # Block 3
        alt3=(0, 1),  # (vb3c, v59c)
        zora1=0,
        zora2=0,
        as0_str=str_other,
        attn3=(0, 0, 0),
        # Block 4
        alt4=(0, 1),
        f9f648=0,
        rune_sel=str_other,
        as1_str=str_other,
        # Block 5
        f8a680=0,
        flag12aa=0,
        attn5=(0, 0, 0),
        turn_angle=0.0,
        # The action gets another actor while the first upper AS name is looked up
        changes_actor=False,
    ):
        mem = list(base_mem)
        mem.append(p_u8(self_addr + 0x10, changeable))
        mem.append(p_u32(actor + 0x83C, flags83c))
        mem.append(p_u32(actor + 0x840, flags840))
        mem.append(p_u32(actor + 0x8E4, 0x20))
        mem.append(p_u32(actor + 0x8EC, grounded))
        mem.append(p_u8(actor + 0x900, flag900, flag901))
        mem.append(p_u32(actor + 0x91C, rune_sel, 0x10263910))
        mem.append(p_u8(actor + 0x12A8, flag12a8, 0, flag12aa))
        mem.append(p_f32(actor + 0x12FC, wait_timer))
        mem.append(p_f32(actor + 0x1AC4, 0.0))
        mem.append(p_u32(as_ss0, as0_str, 0x10263910))
        mem.append(p_u32(as_ss1, as1_str, 0x10263910))
        new_actor = []
        if changes_actor:
            offset = other_actor - actor
            mem += [
                TraceMemPatch(mp.addr + offset, mp.data)
                for mp in mem
                if actor <= mp.addr < actor + 0x1B00
            ]
            mem.append(p_u32(other_actor + 0x394, other_as_ctrl))
            new_actor.append(TraceOutWrite(1, 0, self_addr, struct.pack(">I", other_actor)))

        calls = []
        # Block 1
        attn_mocks(calls, attn1[0], attn1[1], flags840, attn1[2])
        calls.append(TraceCallMock(fn_654, v654_after1))
        if v654_after1:
            if linked:
                calls.append(TraceCallMock(0x03C6FE5C))
            else:
                calls.append(
                    TraceCallMock(
                        0x02E65D74,
                        out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", 0x12345678))],
                    )
                )
                calls.append(TraceCallMock(0x02D66930))

        # Block 2
        if wait_timer > 1.1920928955078125e-7:
            calls.append(TraceCallMock(0x037924B4))
        calls.append(TraceCallMock(0x02DA383C))
        calls.append(TraceCallMock(fn_59c, v59c_blk2))
        if v59c_blk2:
            calls.append(TraceCallMock(0x02D8BA7C))

        # Block 3
        sub8 = (flags840 & 0x100) != 0 and flag901 == 0
        use_normal = False
        if alt_stance_mocks(calls, alt3[0], alt3[1], flags83c) and not sub8:
            if linked:
                calls.append(TraceCallMock(0x02A2D934, zora1))
            else:
                calls.append(TraceCallMock(0x02D33B84, zora1))
            if not zora1:
                use_normal = True
            else:
                calls.append(TraceCallMock(0x02D35A20, zora2))
                if not zora2:
                    use_normal = True

        if use_normal:
            calls.append(TraceCallMock(0x0370E458, as_ss0))
            assure_mock(calls, 3)
            if as0_str == str_squat_bow:
                calls.append(TraceCallMock(0x02D4AD40))
            if attn_mocks(calls, attn3[0], attn3[1], flags840, attn3[2]):
                if linked:
                    calls.extend(
                        [
                            TraceCallMock(fn_b3c, 0),
                            TraceCallMock(fn_59c, 1),
                            TraceCallMock(0x02D9CFEC),
                        ]
                    )
                else:
                    calls.append(TraceCallMock(0x02D6ADD8))
        else:
            calls.append(TraceCallMock(0x0370E458, as_ss0))
            assure_mock(calls, 3)
            if as0_str == str_squat_wait:
                calls.append(TraceCallMock(0x02D4AD40))
            calls.append(TraceCallMock(0x02D9CFEC))

        # Block 4
        play_upper = False
        if alt_stance_mocks(calls, alt4[0], alt4[1], flags83c) and not sub8:
            calls.append(TraceCallMock(0x02D9F648, f9f648))
            if not f9f648:
                if not linked:
                    calls.append(TraceCallMock(0x02D331B4, 0x10523770 + 8 * 1))
                assure_mock(calls, 3)
                matches_rune = rune_sel in (str_rune1, str_rune_copy)
                if not matches_rune:
                    if flags83c & 0x8:
                        matches_rune = True
                    else:
                        if not linked:
                            calls.append(TraceCallMock(0x02D331B4, 0x10523770 + 8 * 3))
                        assure_mock(calls, 3)
                        matches_rune = rune_sel == str_rune3
                if matches_rune:
                    calls.append(TraceCallMock(0x0370E458, as_ss1, out_writes=new_actor))
                    assure_mock(calls, 3)
                    if as1_str != str_horse_call:
                        calls.append(TraceCallMock(0x0370E458, as_ss1))
                        assure_mock(calls, 3)
                        if as1_str != str_comeon:
                            calls.append(TraceCallMock(0x0370E458, as_ss1))
                            assure_mock(calls, 3)
                            if as1_str != str_stay:
                                play_upper = True

        if play_upper:
            calls.append(TraceCallMock(0x0370E458, as_ss1))
            assure_mock(calls, 3)
            if as1_str != str_squat_upper:
                calls.append(TraceCallMock(0x02D4B14C))
            calls.append(TraceCallMock(0x02D4B468))
        else:
            calls.append(TraceCallMock(0x0370E458, as_ss1))
            assure_mock(calls, 3)
            if as1_str == str_squat_upper:
                if linked:
                    calls.append(TraceCallMock(0x03712D8C, 0))
                else:
                    calls.append(TraceCallMock(0x02D4B3D4))

        if not linked:
            calls.append(TraceCallMock(0x02D82148, grounded))
        if grounded:
            calls.append(TraceCallMock(0x02D7A7D4))

        # Block 5
        calls.append(TraceCallMock(0x02D8A680, f8a680))
        calls.append(TraceCallMock(fn_388_44, ctrl))
        calls.append(TraceCallMock(fn_ctrl_54))

        if flag12aa:
            calls.append(TraceCallMock(0x03712F44, ret_f1=turn_angle))
            if turn_angle == 0.0:
                calls.append(TraceCallMock(0x02D4B63C))
            else:
                calls.append(TraceCallMock(0x02D7EDBC))
        else:
            if attn_mocks(calls, attn5[0], attn5[1], flags840, attn5[2]):
                pass
            calls.append(TraceCallMock(0x03712F44, ret_f1=turn_angle))
            thresh = 0.5 if (attn5 == (1, 0, 0) and (flags840 & 0x2000) == 0 and flag900) else 0.15
            if abs(turn_angle) > thresh:
                calls.append(TraceCallMock(0x02D7EDBC))
            else:
                calls.append(TraceCallMock(0x02D4B63C))

        calls.append(TraceCallMock(0x02D6B514))
        return TraceCase(0x02CD9A30, [self_addr], mem_patches=mem, calls=calls)

    # 1. Attention active (clears 0x20), yaw update, wait_timer > eps, v59c=1, Path B (SquatBowWait->SquatWait + 02d6add8),
    #    Block 4 play_upper (rune1 copy, not upper -> 02d4b14c + 02d4b468), grounded=1, 12aa=1 turn==0.0
    yield build_case(
        attn1=(1, 0, 0),
        v654_after1=1,
        changeable=0,
        flag12a8=1,
        wait_timer=1.0,
        v59c_blk2=1,
        alt3=(1, 1),
        zora1=0,
        as0_str=str_squat_bow,
        attn3=(1, 0, 0),
        alt4=(1, 1),
        f9f648=0,
        rune_sel=str_rune_copy,
        as1_str=str_other,
        grounded=1,
        f8a680=1,
        flag12aa=1,
        turn_angle=0.0,
    )
    # 2. Attention false (sets 0x20), wait_timer == eps boundary (sets changeable=1), Path A (SquatWait->SquatBowWait),
    #    Block 4 play_upper (flags83c & 8, already SquatWaitUpper -> skips 02d4b14c), 12aa=1 turn != 0
    yield build_case(
        attn1=(0, 0, 0),
        v654_after1=1,
        changeable=0,
        flag12a8=0,
        wait_timer=1.1920928955078125e-7,
        v59c_blk2=0,
        flags83c=0x8,
        alt3=(0, 1),
        as0_str=str_squat_wait,
        alt4=(0, 0),
        f9f648=0,
        rune_sel=str_other,
        as1_str=str_squat_upper,
        grounded=0,
        f8a680=0,
        flag12aa=1,
        turn_angle=0.25,
    )
    # 3. Block 3 Path B via zora1=1,zora2=0 + mismatch as0; Block 4 rune3 match + HorseCall -> else (SquatWaitUpper? no);
    #    Block 5 12aa=0, attention+flag900 -> threshold=0.5, turn_angle=-0.4 (<= 0.5 -> else!)
    yield build_case(
        attn1=(1, 1, 0),
        changeable=1,
        wait_timer=0.0,
        flags83c=0x40000000,
        flags840=0x100,
        flag900=1,
        flag901=1,
        alt3=(0, 1),
        zora1=1,
        zora2=0,
        as0_str=str_other,
        attn3=(0, 0, 0),
        alt4=(0, 1),
        f9f648=0,
        rune_sel=str_rune3,
        as1_str=str_horse_call,
        f8a680=0,
        flag12aa=0,
        attn5=(1, 0, 0),
        turn_angle=-0.4,
    )
    # 4. Block 3 Path A via zora1=1,zora2=1 + mismatch as0; Block 4 CallComeon;
    #    Block 5 12aa=0, attention+flag900 -> threshold=0.5, turn_angle=-0.6 (> 0.5 -> sets 12aa=1!)
    yield build_case(
        attn1=(1, 0, 1),
        flags83c=0x8,
        flag900=1,
        alt3=(1, 1),
        zora1=1,
        zora2=1,
        as0_str=str_other,
        alt4=(1, 1),
        rune_sel=str_rune1,
        as1_str=str_comeon,
        flag12aa=0,
        attn5=(1, 0, 0),
        turn_angle=-0.6,
    )
    # 5. Block 4 CallStay; Block 5 12aa=0, default threshold 0.15, turn_angle=-0.2 (tests fabs!)
    yield build_case(
        attn1=(1, 0, 0),
        flags840=0x2000,
        alt3=(0, 1),
        alt4=(1, 1),
        rune_sel=str_rune1,
        as1_str=str_stay,
        flag12aa=0,
        attn5=(1, 0, 0),
        turn_angle=-0.2,
    )
    # 6. Block 4 else path with as1 == SquatWaitUpper -> calls 0x02d4b3d4! (via f9f648=1)
    #    Block 5 12aa=0, default threshold 0.15, turn_angle=0.15 exact boundary (<= -> 02d4b63c)
    yield build_case(
        attn1=(0, 0, 0),
        alt3=(0, 1),
        alt4=(1, 1),
        f9f648=1,
        as1_str=str_squat_upper,
        grounded=1,
        flag12aa=0,
        attn5=(0, 0, 0),
        turn_angle=0.15,
    )
    # 7. Block 4 else path via no rune match + subFlag8 active in Block 3/4 + attention5 flag900=0
    yield build_case(
        attn1=(0, 0, 0),
        flags840=0x100,
        flag900=0,
        flag901=0,
        alt3=(1, 1),
        alt4=(1, 1),
        as1_str=str_squat_upper,
        flag12aa=0,
        attn5=(1, 0, 0),
        turn_angle=0.2,
    )
    # 8. Block 4 else path via rune mismatch (neither rune1, flags83c&8, nor rune3)
    yield build_case(
        attn1=(0, 0, 0),
        alt3=(0, 1),
        alt4=(1, 1),
        f9f648=0,
        rune_sel=str_other,
        as1_str=str_other,
        flag12aa=0,
        attn5=(1, 0, 1),
        turn_angle=0.05,
    )

    # 9. The three upper AS checks of Block 4 use the same actor, even if the action's actor changes;
    #    wait_timer and turn_angle are NaN (sets changeable=1, 12aa=1 -> 02d7edbc)
    yield build_case(
        changeable=0,
        wait_timer=math.nan,
        alt4=(1, 1),
        rune_sel=str_rune1,
        as1_str=str_other,
        flag12aa=1,
        turn_angle=math.nan,
        changes_actor=True,
    )
    # 10. Block 5 12aa=0, turn_angle is NaN (not above the threshold -> 02d4b63c)
    yield build_case(turn_angle=math.nan)

    # PlayerSquatWait::enter_ (0x02cd9420) cases (kills enter_ mutants & raises coverage)
    wait_time_ptr = 0x88000210
    str_squat_move = str_base + 0x140
    enter_base = base_mem + [
        p_u32(self_addr + 0x14, wait_time_ptr),
        p_f32(wait_time_ptr, 0.75),
        p_u32(actor + 0xFC, 0),
        p_u32(actor + 0x4FC, 0),
        p_u32(actor + 0x854, 0x200),
        p_u32(actor + 0x1704, 5),
        TraceMemPatch(str_squat_move, b"SquatMove\0"),
    ]
    for is_squat_as, flags840, flag901 in [
        (True, 0x0, 0),
        (False, 0x100, 0),
    ]:
        mem = list(enter_base)
        mem.append(p_u32(actor + 0x83C, 0x8))
        mem.append(p_u32(actor + 0x840, flags840))
        mem.append(p_u8(actor + 0x901, flag901))
        mem.append(p_u32(actor + 0x91C, str_other, 0x10263910))
        mem.append(p_u32(as_ss0, str_squat_move if is_squat_as else str_other, 0x10263910))
        calls = [
            TraceCallMock(0x04004FD8),
            TraceCallMock(0x02D5A5A4),
        ]
        # matches_as checks up to 4 strings (short-circuits on first if is_squat_as)
        for _ in range(1 if is_squat_as else 4):
            calls.append(TraceCallMock(0x0370E458, as_ss0))
            assure_mock(calls, 3)
        calls.append(TraceCallMock(fn_b3c, 1))
        calls.append(TraceCallMock(0x02D4AD40))
        if (flags840 & 0x100) == 0 or flag901 != 0:
            calls.append(TraceCallMock(0x02DA2460))
        calls.append(TraceCallMock(0x037966A8, 0x88007800))
        calls.append(TraceCallMock(0x0344A830))
        calls.append(TraceCallMock(fn_388_44, ctrl))
        calls.append(TraceCallMock(fn_ctrl_54))
        calls.append(TraceCallMock(0x030734D8))
        if not linked:
            calls.append(TraceCallMock(0x02D331B4, 0x10523770 + 8 * 1))
        assure_mock(calls, 3)
        calls.append(TraceCallMock(0x02D98F68))
        yield TraceCase(0x02CD9420, [self_addr, 0], mem_patches=mem, calls=calls)
