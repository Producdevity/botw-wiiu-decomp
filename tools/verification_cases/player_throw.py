import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch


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
