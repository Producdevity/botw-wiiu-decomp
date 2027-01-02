import re
import struct
from pathlib import Path

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def ui_cases(linked=True):
    screen, layout, heap, vt = 0x88000100, 0x88000200, 0x88000300, 0x88000400
    controller, panes, slots = 0x88000500, 0x88000600, 0x88000700
    name, formatted, names = 0x88000800, 0x88000900, 0x88000A00
    lock, group, user = 0x88000B00, 0x88000C00, 0x88000D00
    alloc, enter, leave = 0x04009000, 0x04009004, 0x04009008

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    state = [
        patch(screen + 0x18, layout),
        patch(screen + 0x78, name, 0x10263910),
        patch(heap + 0xC, vt),
        patch(vt + 0x34, alloc),
        TraceMemPatch(name, b"Test\0"),
        patch(0x1047F018, 0x88001000, lock),
        patch(lock, vt),
        patch(vt + 0x14, enter, 0, leave),
        patch(group + 0x10, group + 0x10, group + 0x10, 0, 0),
        TraceMemPatch(controller, b"\xff" * 32),
        TraceMemPatch(panes, b"\xff" * 24),
        TraceMemPatch(slots, b"\xff" * 24),
        TraceMemPatch(names, b"\xff" * 8),
    ]
    root, child, parts, tag = 0x88000E00, 0x88001100, 0x88001200, 0x88001300
    visitor, full_name, anim, pane_vt = 0x88001400, 0x88001500, 0x88001600, 0x88001800
    kind = 0x0400900C
    state.extend(
        [
            patch(pane_vt + 0x14, kind),
            patch(root + 8, pane_vt),
            patch(root + 0x14, child),
            patch(root + 0xAC, parts),
            patch(layout + 0xC, root),
            patch(parts + 0xC, root),
            patch(parts + 0x50, layout),
            TraceMemPatch(root + 0x80, b"Root\0"),
            TraceMemPatch(child + 0x80, b"Button\0"),
            patch(child, root + 0x14),
            patch(child + 8, pane_vt),
            patch(child + 0x14, child + 0x14),
            patch(tag + 4, 0x10),
            TraceMemPatch(tag + 0x10, b"Idle,Run\0"),
        ]
    )
    helper_state = state + [
        patch(
            visitor,
            layout,
            parts,
            parts,
            parts,
            parts,
            parts,
            0,
            heap,
            controller + 0xC,
        ),
        patch(controller + 0xC, 1, panes, 2, slots),
        patch(panes, child, parts, full_name),
        TraceMemPatch(full_name, b"Root_Button\0"),
    ]

    def find_tag(result):
        return TraceCallMock(0x03C49D3C, result)

    def copy(data):
        return TraceCallMock(0x04004FD0, out_writes=[TraceOutWrite(0, 0, 0, data)])

    def format_name(data):
        return TraceCallMock(0x030B0E10, out_writes=[TraceOutWrite(0, 0, 12, data)])

    parts_type = TraceCallMock(kind, 0x10491790)
    leaf_type = TraceCallMock(kind, 0)
    visit_leaf = [
        format_name(b"Root_Button\0"),
        TraceCallMock(alloc, full_name),
        copy(b"Root_Button"),
        leaf_type,
    ]
    visit = [find_tag(tag), copy(b"Root"), *visit_leaf]

    def traversal(pane, depth, calls, *patches):
        return TraceCase(
            0x03A3CF7C,
            [pane, depth, visitor],
            mem_patches=helper_state + list(patches),
            calls=calls,
        )

    yield traversal(child, 0, [find_tag(tag), leaf_type])
    yield traversal(
        child, 0, [find_tag(tag), leaf_type], TraceMemPatch(tag + 0x10, b",A,,B,C,,\0")
    )
    yield traversal(child, 0, [find_tag(tag), leaf_type], patch(visitor + 0x18, 1))
    yield traversal(child, 1, visit)
    for depth in (2, 3, 4):
        yield traversal(
            child, depth, [find_tag(tag), format_name(b"Root\0"), *visit_leaf]
        )
    yield traversal(child, 5, [find_tag(tag), *visit_leaf])
    yield traversal(child, 6, [find_tag(tag), *visit_leaf])
    for depth in (0, 4):
        yield traversal(
            root, depth, [find_tag(0), parts_type, TraceCallMock(0x03A3CF7C, 2)]
        )
    yield traversal(root, 5, [find_tag(0), parts_type])

    def resolve(index, action, nested=True):
        return [
            TraceCallMock(0x03A307E4, anim + index * 0x80),
            TraceCallMock(alloc, 0x88002000 + index * 0x100),
            *([copy(b"Root_")] if nested else []),
            copy(action),
        ]

    def animations(calls, *patches):
        return TraceCase(
            0x03A3D564,
            [controller + 0x14, controller + 0xC, heap],
            mem_patches=helper_state + list(patches),
            calls=calls,
        )

    gather = [find_tag(tag), *resolve(0, b"Idle"), *resolve(1, b"Run")]
    yield animations(gather)
    yield animations(gather, patch(slots, anim), patch(slots + 12, anim + 0x80))
    yield animations(gather, patch(controller + 0x14, 1))
    yield animations(
        [
            find_tag(tag),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(alloc, 0x88002000),
            TraceCallMock(0x04004FD0),
            copy(b"Idle"),
        ],
        TraceMemPatch(tag + 0x10, b"Idle\0"),
        TraceMemPatch(full_name, b"Button\0"),
    )
    longest_name = b"B" * 63
    yield animations(
        [find_tag(tag), *resolve(0, longest_name)],
        TraceMemPatch(tag + 0x10, longest_name + b"\0"),
    )
    yield animations(
        [
            *gather,
            find_tag(tag),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(0x03A307E4, anim + 0x80),
        ],
        patch(controller + 0xC, 2),
        patch(panes + 12, child, parts, full_name),
    )
    yield animations(
        [
            find_tag(tag),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(alloc, 0x88002000),
            copy(b"But"),
        ],
        TraceMemPatch(tag + 0x10, b"Idle\0"),
        TraceMemPatch(full_name, b"Butto\0"),
    )
    yield animations(
        [find_tag(tag), *resolve(0, b"Idle", False), *resolve(1, b"Run", False)],
        patch(parts + 0x50, 0),
    )
    yield animations(
        [
            find_tag(tag),
            *resolve(0, b"Idle"),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(0x03A307E4, 0),
        ],
        TraceMemPatch(tag + 0x10, b",Idle,,Idle,Run,\0"),
    )
    yield animations([find_tag(tag)], TraceMemPatch(tag + 0x10, b"\0"))

    source = (
        Path(__file__).resolve().parents[2]
        / "src/Game/UI/uiScreenXLinkInitialization.cpp"
    ).read_text()
    for entry in re.findall(r"BOTW_EXPORT\(\s*(0x[0-9a-f]+)", source):
        for tagged in (True, False):
            calls = [TraceCallMock(0x0308E5A0, controller), TraceCallMock(alloc, panes)]
            if not linked:
                fields = struct.pack(
                    ">9I", layout, 0, 0, 0, 0, 0, 0, heap, controller + 0xC
                )
                calls.append(
                    TraceCallMock(
                        0x03A3CF10, out_writes=[TraceOutWrite(0, 0, 0, fields)]
                    )
                )
            calls.extend([find_tag(0), parts_type])
            if tagged:
                calls.extend([*visit, TraceCallMock(alloc, slots), *gather])
            else:
                calls.extend([find_tag(0), leaf_type, find_tag(0)])
            calls.extend([TraceCallMock(alloc, formatted), TraceCallMock(0x030B0E10)])
            if not linked:
                calls.append(TraceCallMock(0x03BA0C50))
            calls.append(TraceCallMock(0x0308E5B4, names))
            if linked:
                calls.extend(
                    [
                        TraceCallMock(enter),
                        TraceCallMock(0x03B9BE40, group),
                        TraceCallMock(0x0308E5A0, user),
                        TraceCallMock(0x03B9CBC8),
                        TraceCallMock(leave),
                    ]
                )
            else:
                calls.append(TraceCallMock(0x03B877C4, user))
            calls.extend(
                [
                    TraceCallMock(0x03B9F1C8),
                    TraceCallMock(0x03A3DD94, 1),
                    TraceCallMock(0x03B9F6BC),
                ]
            )
            yield TraceCase(
                int(entry, 16), [screen, heap, 1], mem_patches=state, calls=calls
            )

    def pack_f(*vals):
        return struct.pack(">" + str(len(vals)) + "f", *vals)

    # --- AssassinBossIronBallAppear::destroy (0x020edbc4) & calc_ (0x020ee1dc) ---
    ib_self = 0x88010000
    ib_actor = 0x88010200
    ib_actor_vt = 0x88010F00
    ib_num = 0x88011000
    ib_create_dist = 0x88011004
    ib_back_dist = 0x88011008
    ib_top_off = 0x8801100C
    ib_base_off = 0x88011010
    ib_ud_limit = 0x88011014
    ib_parts_name = 0x88011020
    ib_parts_vt = 0x88011040
    ib_balls = 0x88011100
    ib_elem_vt = 0x88011500
    ib_flags = 0x88011600
    ib_self_vt = 0x88012000
    ib_heap_mgr = 0x88011800
    ib_tls = 0x88011840
    ib_thread = 0x88012200
    ib_heap = 0x88011900
    ib_heap_vt = 0x88011980
    ib_link_info = 0x88011A00
    ib_target = 0x88011B00
    ib_target_vt = 0x88011B80
    ib_target_pos = 0x88011C00
    ib_lock = 0x88011C40
    ib_as_ctrl = 0x88011D00
    ib_link_mgr = 0x88011D40
    ib_other_actor = 0x88013000
    ib_part = 0x88013100
    ib_str_vt = 0x10263910
    ib_fn_rtti = 0x04009100
    ib_fn_term = 0x04009104
    ib_fn_elem_dtor = 0x04009108
    ib_fn_heap_inc = 0x0400910C
    ib_fn_heap_free = 0x04009110
    ib_fn_self_cb = 0x04009114
    ib_fn_tgt_rtti = 0x04009118
    ib_fn_get_thread = 0x0400911C

    ib_base_state = [
        patch(ib_self, ib_actor, 0, 0, ib_self_vt),
        patch(
            ib_self + 0x10,
            ib_num,
            ib_create_dist,
            ib_back_dist,
            ib_top_off,
            ib_base_off,
            ib_ud_limit,
            ib_parts_name,
            ib_parts_vt,
            2,
            ib_balls,
            2,
            ib_flags,
            0,
        ),
        patch(ib_self_vt + 0x104, ib_fn_self_cb),
        patch(ib_actor + 0xE8, ib_actor_vt),
        patch(ib_actor_vt + 0x0C, ib_fn_rtti),
        patch(ib_actor + 0x394, ib_as_ctrl),
        TraceMemPatch(ib_actor + 0x1F8, pack_f(1, 0, 0, 10, 0, 1, 0, 20, 0, 0, 1, 30)),
        patch(ib_num, 2),
        TraceMemPatch(ib_create_dist, pack_f(5.0)),
        TraceMemPatch(ib_back_dist, pack_f(2.0)),
        TraceMemPatch(ib_top_off, pack_f(3.0)),
        TraceMemPatch(ib_base_off, pack_f(1.5)),
        TraceMemPatch(ib_ud_limit, pack_f(0.5)),
        TraceMemPatch(ib_parts_name, b"IronBall\0"),
        patch(ib_parts_vt + 0x1C, ib_fn_term),
        patch(ib_balls + 0x0C, ib_elem_vt),
        patch(ib_balls + 0x5C + 0x0C, ib_elem_vt),
        patch(ib_balls + 0x58, 0),
        patch(ib_balls + 0x5C + 0x58, 0),
        patch(ib_elem_vt + 0x0C, ib_fn_elem_dtor),
        patch(0x1046C8B0, ib_heap_mgr),
        patch(0x1046C920, ib_tls),
        patch(ib_tls + 0x60, 3),
        patch(ib_thread + 0x70, ib_heap, ib_heap),
        patch(ib_heap + 0x0C, ib_heap_vt),
        patch(ib_heap_vt + 0x3C, ib_fn_heap_free),
        patch(ib_heap_vt + 0x8C, ib_fn_heap_inc),
        patch(ib_heap_mgr + 0x04, ib_heap),
        patch(ib_link_info, ib_link_mgr, 7),
        patch(ib_part + 0x1C, 0),
        TraceMemPatch(ib_link_info + 8, b"\x01"),
        patch(ib_target + 0xE8, ib_target_vt),
        patch(ib_target_vt + 0x0C, ib_fn_tgt_rtti),
        TraceMemPatch(ib_target_pos, pack_f(10.0, 10.0, 40.0)),
        TraceMemPatch(0x1049EC5C, pack_f(0.2, 0.4, 0.6)),
        TraceMemPatch(0x10549DE8, pack_f(0.0, 1.0, 0.0)),
        TraceMemPatch(0x10549DD0, pack_f(1.0, 0.0, 0.0)),
        patch(0x104867BC, 0, 0),
        patch(0x10485CD8, 0, 0),
    ]

    # destroy: null self
    yield TraceCase(0x020EDBC4, [0, 1], mem_patches=ib_base_state)
    # init_: full path with explicit heap, RTTI init, 2 iron balls and 2 parts
    ib_fn_heap_alloc = 0x04009120
    ib_init_state = ib_base_state + [
        patch(ib_heap_vt + 0x34, ib_fn_heap_alloc),
        patch(ib_self + 0x30, 0, 0, 0, 0),
    ]

    def ib_link_ctors(balls):
        # Linked runs follow the constructor of the two links in every ball.
        return [] if linked else [TraceCallMock(0x0378DCA0)] * (balls * 2)

    def ib_init_parts_calls(rtti_writes=()):
        calls = [
            TraceCallMock(ib_fn_heap_alloc, ib_balls),
            *ib_link_ctors(2),
            TraceCallMock(ib_fn_heap_alloc, ib_flags),
            TraceCallMock(ib_fn_rtti, 1, out_writes=list(rtti_writes)),
        ]
        for _ in range(2):
            calls.extend([TraceCallMock(ib_fn_term), TraceCallMock(0x030B0E10)])
            # Linked runs follow the registration and find an existing part with the name.
            calls.append(
                TraceCallMock(0x03126A74, ib_part) if linked else TraceCallMock(0x03126AF4)
            )
        return calls

    yield TraceCase(
        0x020EDDD0, [ib_self, ib_heap], mem_patches=ib_init_state, calls=ib_init_parts_calls()
    )
    # init_: the actor pointer is read again for the balls after the callbacks
    yield TraceCase(
        0x020EDDD0,
        [ib_self, ib_heap],
        mem_patches=ib_init_state,
        calls=ib_init_parts_calls([TraceOutWrite(1, 0, ib_self, struct.pack(">I", ib_other_actor))]),
    )
    # init_: null second alloc returns false
    yield TraceCase(
        0x020EDDD0,
        [ib_self, ib_heap],
        mem_patches=ib_init_state,
        calls=[
            TraceCallMock(ib_fn_heap_alloc, ib_balls),
            *ib_link_ctors(2),
            TraceCallMock(ib_fn_heap_alloc, 0),
        ],
    )
    # init_: null heap resolves current heap via HeapMgr, then first alloc fails
    ib_init_null_heap_calls = []
    if linked:
        ib_init_null_heap_calls.append(TraceCallMock(ret_r3=ib_thread))
    else:
        ib_init_null_heap_calls.append(TraceCallMock(0x030AA1AC, ib_heap))
    ib_init_null_heap_calls.append(TraceCallMock(ib_fn_heap_alloc, 0))
    yield TraceCase(
        0x020EDDD0,
        [ib_self, 0],
        mem_patches=ib_init_state,
        calls=ib_init_null_heap_calls,
    )
    # init_: null actor skips RTTI/parts loop and writes 0x3d4 to iron ball slot
    yield TraceCase(
        0x020EDDD0,
        [ib_self, ib_heap],
        mem_patches=ib_init_state + [patch(ib_self, 0), patch(ib_num, 1)],
        calls=[
            TraceCallMock(ib_fn_heap_alloc, ib_balls),
            *ib_link_ctors(1),
            TraceCallMock(ib_fn_heap_alloc, ib_flags),
        ],
    )
    # init_: num=0 allocates nothing and fails without a flag buffer
    yield TraceCase(
        0x020EDDD0,
        [ib_self, 0],
        mem_patches=ib_init_state + [patch(ib_num, 0), patch(ib_self + 0x34, ib_balls)],
    )
    # init_: the first alloc fails, and the balls from before are fewer or more than the count
    for ib_old_balls in (1, 3):
        yield TraceCase(
            0x020EDDD0,
            [ib_self, ib_heap],
            mem_patches=ib_init_state
            + [patch(ib_self, 0), patch(ib_self + 0x30, ib_old_balls, ib_balls)],
            calls=[TraceCallMock(ib_fn_heap_alloc, 0), TraceCallMock(ib_fn_heap_alloc, ib_flags)],
        )
    # init_: second alloc succeeds when heap==0
    ib_init_ok0_calls = []
    if linked:
        ib_init_ok0_calls.append(TraceCallMock(ret_r3=ib_thread))
    else:
        ib_init_ok0_calls.append(TraceCallMock(0x030AA1AC, ib_heap))
    ib_init_ok0_calls.extend(
        [
            TraceCallMock(ib_fn_heap_alloc, ib_balls),
            *ib_link_ctors(1),
        ]
    )
    if linked:
        ib_init_ok0_calls.append(TraceCallMock(ret_r3=ib_thread))
    else:
        ib_init_ok0_calls.append(TraceCallMock(0x030AA1AC, ib_heap))
    ib_init_ok0_calls.extend(
        [
            TraceCallMock(ib_fn_heap_alloc, ib_flags),
            TraceCallMock(ib_fn_rtti, 0),
        ]
    )
    yield TraceCase(
        0x020EDDD0,
        [ib_self, 0],
        mem_patches=ib_init_state + [patch(ib_num, 1)],
        calls=ib_init_ok0_calls,
    )
    # destroy: full path with RTTI init, 2 parts, 2 elems, flags free, operator delete
    ib_d_patches = list(ib_base_state)
    if linked:
        # The real HeapMgr::findContainHeap asks the heap cached for the thread.
        ib_d_patches.extend(
            [
                patch(ib_heap + 0x28, ib_heap + 0x28, ib_heap + 0x28, 0, 0x18),
                patch(0x10549724, 0, 0, 0),
                patch(0x1054977C, 0, 0, 0),
            ]
        )
        ib_free_calls = [
            TraceCallMock(ret_r3=ib_thread),
            TraceCallMock(ib_fn_heap_inc, 1),
            TraceCallMock(ib_fn_heap_free),
        ]
    else:
        ib_free_calls = [TraceCallMock(0x030A9EB8, ib_heap), TraceCallMock(ib_fn_heap_free)]
    ib_d_end_calls = [
        *ib_free_calls,
        *ib_free_calls,
        TraceCallMock(0x030EB73C),
        TraceCallMock(0x0308E6D0),
    ]
    ib_d_full_calls = [TraceCallMock(ib_fn_rtti, 1)]
    if not linked:
        ib_d_full_calls.append(TraceCallMock(0x030B0FBC))
    for _ in range(2):
        ib_d_full_calls.extend(
            [
                TraceCallMock(ib_fn_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x03126CB0),
            ]
        )
    ib_d_full_calls.extend([TraceCallMock(ib_fn_elem_dtor)] * 2)
    ib_d_full_calls.extend(ib_d_end_calls)
    yield TraceCase(
        0x020EDBC4, [ib_self, 1], mem_patches=ib_d_patches, calls=ib_d_full_calls
    )
    # destroy: RTTI fails, null buffers, flags=0 (no delete)
    yield TraceCase(
        0x020EDBC4,
        [ib_self, 0],
        mem_patches=ib_base_state
        + [
            patch(0x104867BC, 1, 0x1001DD08),
            patch(ib_self + 0x34, 0),
            patch(ib_self + 0x3C, 0),
        ],
        calls=[TraceCallMock(ib_fn_rtti, 0), TraceCallMock(0x030EB73C)],
    )
    # destroy: null actor, count=0 buffers, non-null buffers
    yield TraceCase(
        0x020EDBC4,
        [ib_self, 1],
        mem_patches=ib_d_patches
        + [patch(ib_self, 0), patch(ib_self + 0x30, 0), patch(ib_self + 0x38, 0)],
        calls=ib_d_end_calls,
    )

    # calc_: early return when 0x0370f324 returns 0
    yield TraceCase(
        0x020EE1DC,
        [ib_self],
        mem_patches=ib_base_state,
        calls=[TraceCallMock(0x0370F324, 0)],
    )
    # calc_: RTTI fails
    yield TraceCase(
        0x020EE1DC,
        [ib_self],
        mem_patches=ib_base_state,
        calls=[TraceCallMock(0x0370F324, 1), TraceCallMock(ib_fn_rtti, 0)],
    )
    # calc_: mSpawnCount >= mIronBallNum_s -> setFailed
    ib_fail_calls = [TraceCallMock(0x0370F324, 1), TraceCallMock(ib_fn_rtti, 1)]
    if not linked:
        ib_fail_calls.append(TraceCallMock(0x030EA2E0))
    yield TraceCase(
        0x020EE1DC,
        [ib_self],
        mem_patches=ib_base_state + [patch(ib_self + 0x40, 2)],
        calls=ib_fail_calls,
    )

    def ib_calc_case(
        spawn_idx,
        ball_num,
        cos_vals,
        link_id,
        target_ptr,
        target_rtti,
        lock_ptr,
        has_actor,
        tgt_pos,
        pitch_val,
        ud_limit=0.5,
        guard_init=0,
        inner_guard=0,
        flags_size=2,
        balls_size=2,
        front=(0.0, 0.0, 1.0),
        direction=None,
        callback_writes=(),
        limit_sin=0.47942555,
    ):
        limit_sin = struct.unpack(">f", struct.pack(">f", limit_sin))[0]
        patches = ib_base_state + [
            patch(ib_self + 0x40, spawn_idx),
            patch(ib_num, ball_num),
            patch(ib_link_info + 4, link_id & 0xFFFFFFFF),
            TraceMemPatch(ib_target_pos, pack_f(*tgt_pos)),
            TraceMemPatch(ib_ud_limit, pack_f(ud_limit)),
            patch(0x104867BC, guard_init, 0x1001DD08 if guard_init else 0),
            patch(0x10485CD8, inner_guard, 0x1001DC98 if inner_guard else 0),
            patch(ib_self + 0x38, flags_size),
            patch(ib_self + 0x30, balls_size),
            *(
                TraceMemPatch(ib_actor + 0x200 + row * 0x10, pack_f(value))
                for row, value in enumerate(front)
            ),
        ]
        rotate = TraceCallMock(0x03C6FE08)
        if direction is not None:
            rotate.out_writes.append(TraceOutWrite(0, 2, 0, pack_f(*direction)))
        calls = [TraceCallMock(0x0370F324, 1), TraceCallMock(ib_fn_rtti, 1)]
        for cv in cos_vals:
            calls.append(TraceCallMock(0x0205495C, ret_f1=cv))
        calls.append(TraceCallMock(ib_fn_self_cb, out_writes=list(callback_writes)))
        if spawn_idx < 2:
            calls.extend([TraceCallMock(0x02017804), rotate])
        else:
            calls.extend([TraceCallMock(0x020225B4), rotate])
        calls.extend(
            [
                TraceCallMock(ib_fn_term),
                TraceCallMock(0x030B0E10),
                TraceCallMock(0x031271F0, ib_link_info),
            ]
        )
        if link_id == -1:
            calls.append(TraceCallMock(0x031F9DC0))
        else:
            calls.append(TraceCallMock(0x0378D87C, lock_ptr))
            calls.append(TraceCallMock(0x0378D8DC, target_ptr))
            if target_ptr != 0:
                calls.append(TraceCallMock(ib_fn_tgt_rtti, target_rtti))
                calls.append(TraceCallMock(0x031F9DC0))
            if lock_ptr != 0:
                calls.append(TraceCallMock(0x030BB69C))
        calls.append(TraceCallMock(0x030E0F04, 1 if has_actor else 0))
        if has_actor:
            calls.append(TraceCallMock(0x0294E940, ib_target_pos))
            calls.append(TraceCallMock(0x02022574, ret_f1=pitch_val))
            if abs(pitch_val) > ud_limit:
                calls.append(TraceCallMock(0x020EF178, ret_f1=limit_sin))
            calls.append(TraceCallMock(0x037D045C))
            # Linked runs follow the accessor, which holds no actor because its setter is a mock.
            if not linked:
                calls.append(TraceCallMock(0x030E0E24, 1))
            calls.append(TraceCallMock(0x030E895C))
            calls.append(TraceCallMock(0x031F9D20 if linked else 0x031F9D70))
        else:
            calls.extend(
                [
                    TraceCallMock(0x0378DCE8),
                    TraceCallMock(0x0378DC60),
                    TraceCallMock(0x02022594),
                ]
            )
            if linked:
                # The followed request looks the actor up again.
                if link_id == -1:
                    calls.append(TraceCallMock(0x031F9DC0))
                else:
                    calls.append(TraceCallMock(0x0378D87C, lock_ptr))
                    calls.append(TraceCallMock(0x0378D8DC, 0))
                    if lock_ptr != 0:
                        calls.append(TraceCallMock(0x030BB69C))
                calls.append(TraceCallMock(0x02B38A20, 1))
                calls.extend([TraceCallMock(0x031F9D20)] * 2)
            else:
                calls.append(TraceCallMock(0x02B38A6C, 1))
                calls.append(TraceCallMock(0x031F9D70))
        return TraceCase(0x020EE1DC, [ib_self], mem_patches=patches, calls=calls)

    # Branch A: spawn_idx=0, min_cos<0, inner RTTI init=0 -> 1, lock!=0, pitch > ud_limit, dy < 0
    yield ib_calc_case(
        0, 2, [-0.5, 0.2], 7, ib_target, 1, ib_lock, True, (10.0, 5.0, 40.0), 0.9
    )
    # Branch A: spawn_idx=2 (>=2 euler), inner RTTI fails, lock=0, pitch > ud_limit, dy > 0
    yield ib_calc_case(
        2, 3, [0.1, 0.2, 0.3], 7, ib_target, 0, 0, True, (10.0, 40.0, 40.0), 0.9, 0.5, 1, 1,
        flags_size=3,
    )
    # Branch A: spawn_idx=3, link_id=-1, xz_sq=0 (target below spawn_pos), |pitch|<=ud_limit
    yield ib_calc_case(
        3, 4, [0.0, 0.0, 0.0, 0.0], -1, 0, 0, 0, True, (10.0, 21.5, 28.0), 0.2, 0.5, 1, 1,
        flags_size=4,
    )
    # Branch A: spawn_idx=4, dy=-0.0, |pitch|>ud_limit
    yield ib_calc_case(
        4, 5, [0.0] * 5, -1, 0, 0, 0, True, (10.0, 21.5, 40.0), -0.8, 0.5, 1, 1, flags_size=5
    )
    # Branch A: len_sq=0 (target == spawn_pos)
    yield ib_calc_case(
        3, 4, [0.0] * 4, -1, 0, 0, 0, True, (10.0, 26.5, 28.0), 0.2, 0.5, 1, 1, flags_size=4
    )
    ib_front = (0.6, 0.48, 0.64)
    ib_dir = (0.36, 0.8, -0.48)
    # Branch A: no component of the front and of the rotated direction is 0 or 1
    yield ib_calc_case(
        0, 2, [-0.5, 0.2], 7, ib_target, 1, ib_lock, True, (11.0, 5.0, 40.0), 0.9,
        front=ib_front, direction=ib_dir,
    )
    # Branch A: the limited direction is only passed on the stack. These inputs give it printable
    # bytes, which the runner compares. Level targets (-0.0 and 0.0) use the negative sign.
    for ib_target_y, ib_sin in ((30.5, 1.2082), (26.5, 1.1925)):
        yield ib_calc_case(
            3, 4, [0.0] * 4, -1, 0, 0, 0, True, (14.0, ib_target_y, 28.0), 0.9, 0.5, 1, 1,
            flags_size=4, limit_sin=ib_sin,
        )
    # Branch A: |pitch| == ud_limit is not clamped
    yield ib_calc_case(
        1, 2, [-0.5, 0.2], -1, 0, 0, 0, True, (11.0, 5.0, 40.0), -0.5,
        front=ib_front, direction=ib_dir,
    )
    # The callback replaces the actor, the count and the size of the flags. The index and the actor
    # from before are used for the part; the new actor is the one that gets aimed and linked.
    ib_cb_writes = [
        TraceOutWrite(1, 0, ib_self, struct.pack(">I", ib_other_actor)),
        TraceOutWrite(1, 0, ib_self + 0x38, struct.pack(">I", 1)),
        TraceOutWrite(1, 0, ib_self + 0x40, struct.pack(">I", 5)),
    ]
    for ib_has_actor in (True, False):
        yield ib_calc_case(
            1, 2, [0.3, -0.2], -1, 0, 0, 0, ib_has_actor, (11.0, 5.0, 40.0), 0.9,
            front=ib_front, direction=ib_dir, callback_writes=ib_cb_writes,
        )
    # Branch B: spawn_idx=1, target==0, lock!=0, spinlock path
    yield ib_calc_case(
        1, 2, [0.3, -0.2], 7, 0, 0, ib_lock, False, (10.0, 20.0, 40.0), 0.0, 0.5, 1, 1
    )
    # Branch B: spawn_idx=2 out-of-bounds mIronBalls
    yield ib_calc_case(
        2, 3, [0.0, 0.0, 0.0], -1, 0, 0, 0, False, (10.0, 20.0, 40.0), 0.0, 0.5, 1, 1,
        flags_size=3, balls_size=2,
    )

    # --- StopCliffTongueAttack::calc_ (0x023fee48) ---
    ct_self = 0x88020000
    ct_actor = 0x88020200
    ct_target_pos = 0x88020500
    ct_world = 0x88020600
    ct_dt_box = 0x88020680
    ct_actor_sub = 0x88020700
    ct_sub78 = 0x88020780
    ct_arr = 0x88020800
    ct_elem = 0x88020900
    ct_atk = 0x88020980
    ct_as_ctrl = 0x88020A00
    ct_other_actor = 0x88021000
    ct_other_elem = 0x88021400

    def ct_case(
        state_val,
        yaw,
        pitch,
        actor_pos,
        tgt_pos,
        dt_val,
        core_id=0,
        slot_id=0,
        anim_ret=0,
        finish_ret=0,
        atan_yaw=0.5,
        atan_pitch=0.3,
        pow_ret=0.9,
        raw_power=5,
        elem_cnt=9,
        late_angles=(None, None),
        other_actor_pos=None,
    ):
        pow_ret = struct.unpack(">f", struct.pack(">f", pow_ret))[0]
        atan_yaw = struct.unpack(">f", struct.pack(">f", atan_yaw))[0]
        atan_pitch = struct.unpack(">f", struct.pack(">f", atan_pitch))[0]
        patches = [
            patch(ct_self, ct_actor),
            patch(ct_self + 0x24, 0x10263A00, ib_str_vt, ct_target_pos),
            patch(ct_self + 0x34, state_val),
            TraceMemPatch(ct_self + 0x38, pack_f(yaw, pitch)),
            TraceMemPatch(ct_actor + 0x1F8, pack_f(1, 0, 0, actor_pos[0], 0, 1, 0, actor_pos[1], 0, 0, 1, actor_pos[2])),
            patch(ct_actor + 0xF4, 0),
            patch(ct_actor + 0x394, ct_as_ctrl),
            patch(ct_actor + 0x39C, ct_actor_sub),
            patch(ct_actor_sub + 0x78, ct_sub78),
            patch(ct_sub78 + 0x240, elem_cnt),
            patch(ct_sub78 + 0x244, ct_arr),
            patch(ct_arr, ct_elem),
            patch(ct_arr + 0x20, ct_other_elem),
            patch(ct_elem + 0x3C, 123),
            patch(ct_elem + 0x6C, 456),
            patch(ct_other_elem + 0x3C, 789),
            patch(ct_other_elem + 0x6C, 1011),
            TraceMemPatch(ct_target_pos, pack_f(*tgt_pos)),
            patch(0x1047C258, ct_world),
            patch(0x1054ABA0, slot_id, slot_id, slot_id, slot_id),
            patch(ct_world + 0xC0 + (slot_id * 4 if slot_id < 3 else 0), ct_dt_box),
            TraceMemPatch(ct_dt_box, pack_f(dt_val)),
        ]
        base_writes = []
        if other_actor_pos is not None:
            # The base class replaces the actor.
            x, y, z = other_actor_pos
            patches.extend(
                [
                    TraceMemPatch(
                        ct_other_actor + 0x1F8, pack_f(1, 0, 0, x, 0, 1, 0, y, 0, 0, 1, z)
                    ),
                    patch(ct_other_actor + 0xF4, 0),
                    patch(ct_other_actor + 0x394, ct_as_ctrl),
                    patch(ct_other_actor + 0x39C, ct_actor_sub),
                ]
            )
            base_writes.append(TraceOutWrite(1, 0, ct_self, struct.pack(">I", ct_other_actor)))
        calls = [TraceCallMock(0x037966A8 if linked else 0x02341698, out_writes=base_writes)]

        def step_calls():
            for index, late in enumerate(late_angles):
                # The angle is only read after the frame time was looked up for the third time.
                writes = []
                if late is not None:
                    writes.append(TraceOutWrite(1, 0, ct_self + 0x38 + index * 4, pack_f(late)))
                yield TraceCallMock(0x04005070, core_id)
                yield TraceCallMock(0x0421067C, ret_f1=pow_ret)
                yield TraceCallMock(0x04005070, core_id)
                yield TraceCallMock(0x04005070, core_id, out_writes=writes)

        if state_val == 0:
            if linked:
                calls.append(TraceCallMock(0x0370F324, anim_ret))
                if not anim_ret:
                    calls.extend(
                        [TraceCallMock(0x03712D8C, 0)]
                    )
            else:
                calls.append(TraceCallMock(0x02953354, anim_ret))
        elif state_val == 1:
            calls.extend(
                [
                    TraceCallMock(0x03C6FF74),
                    TraceCallMock(0x03C6FE08),
                    TraceCallMock(0x04210E90, ret_f1=atan_yaw),
                ]
            )
            if not linked:
                calls.append(TraceCallMock(0x037CD910, ret_f1=-atan_yaw))
            calls.append(TraceCallMock(0x04210E90, ret_f1=atan_pitch))
            if not linked:
                calls.append(TraceCallMock(0x037CD910, ret_f1=atan_pitch))
            calls.extend(step_calls())
            if linked:
                calls.append(TraceCallMock(0x0370F324, anim_ret))
                if not anim_ret:
                    calls.append(TraceCallMock(0x03712D8C, 0))
            else:
                calls.append(TraceCallMock(0x02953354, anim_ret))
            if anim_ret:
                calls.extend(
                    [
                        TraceCallMock(0x02C199C0, ct_atk),
                        TraceCallMock(0x02B71800, raw_power),
                        TraceCallMock(0x02C14F90),
                        TraceCallMock(0x02C19AC4),
                    ]
                )
        elif state_val == 2:
            calls.append(TraceCallMock(0x02953444, anim_ret))
            if anim_ret:
                calls.append(TraceCallMock(0x02C19C50))
        elif state_val == 3:
            calls.extend(step_calls())
        calls.extend([TraceCallMock(0x02950958), TraceCallMock(0x03794838, finish_ret)])
        if finish_ret and not linked:
            calls.append(TraceCallMock(0x030EA2CC))
        return TraceCase(0x023FEE48, [ct_self], mem_patches=patches, calls=calls)

    # state 0: no anim, anim -> state 1 & finish
    yield ct_case(0, 0.1, -0.1, (1, 2, 3), (4, 5, 6), 1.0, anim_ret=0, finish_ret=0)
    yield ct_case(0, 0.1, -0.1, (1, 2, 3), (4, 5, 6), 1.0, anim_ret=1, finish_ret=1)
    # state 1: clamp > max_step (diff>0 & diff<0), anim=1, raw_power=5, cnt=9 (>8)
    yield ct_case(
        1, 0.0, 2.0, (1, 2, 3), (4, 5, 6), 1.0, slot_id=0, anim_ret=1, finish_ret=0,
        atan_yaw=-2.0, atan_pitch=0.0, pow_ret=0.5, raw_power=5, elem_cnt=9,
    )
    # state 1: len_sq=0/xz_sq=0, slot_id=3 (>=3), clamp < min_step (diff>0 & diff<0), raw_power=0, cnt=2
    yield ct_case(
        1, 0.0, 0.2, (1, 2, 3), (1, 2, 3), 1.0, slot_id=3, anim_ret=1, finish_ret=1,
        atan_yaw=-0.1, atan_pitch=0.1, pow_ret=0.95, raw_power=0, elem_cnt=2,
    )
    # state 1: abs_diff <= min_step, anim=0
    yield ct_case(
        1, 0.0, 0.0, (1, 2, 3), (4, 5, 6), 1.0, anim_ret=0, finish_ret=0,
        atan_yaw=0.0, atan_pitch=0.0, pow_ret=0.5,
    )
    # state 1: unclamped fmaf branch (min_step <= raw_step <= max_step)
    yield ct_case(
        1, 0.0, 0.0, (1, 2, 3), (4, 5, 6), 1.0, anim_ret=0, finish_ret=0,
        atan_yaw=-0.5, atan_pitch=0.5, pow_ret=0.8,
    )
    # state 1: clamp > max_step and < min_step with the directions of yaw and pitch swapped
    yield ct_case(
        1, 2.0, 0.0, (1, 2, 3), (4, 5, 6), 1.0, atan_yaw=0.0, atan_pitch=2.0, pow_ret=0.5
    )
    yield ct_case(
        1, 0.2, 0.0, (1, 2, 3), (4, 5, 6), 1.0, atan_yaw=-0.1, atan_pitch=0.1, pow_ret=0.95
    )
    # state 1: 8 elements still use the first one
    yield ct_case(1, 0.1, 0.1, (1, 2, 3), (4, 5, 6), 1.0, anim_ret=1, elem_cnt=8)
    # state 2: no anim & anim -> state 3
    yield ct_case(2, 0.2, -0.2, (1, 2, 3), (4, 5, 6), 1.0, anim_ret=0, finish_ret=0)
    yield ct_case(2, 0.2, -0.2, (1, 2, 3), (4, 5, 6), 1.0, anim_ret=1, finish_ret=0)
    # state 3: snap to zero, exact boundary (abs_diff == min_step), >max_step, <min_step, unclamped
    yield ct_case(3, 0.001, -0.001, (1, 2, 3), (4, 5, 6), 1.0, finish_ret=1)
    yield ct_case(3, 0.01745329238474369, -0.01745329238474369, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=-1.0)
    yield ct_case(3, 2.0, -2.0, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=0.5)
    yield ct_case(3, 0.1, -0.1, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=0.95)
    yield ct_case(3, 0.5, -0.5, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=0.8)
    yield ct_case(3, -2.0, 2.0, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=0.5)
    yield ct_case(3, -0.1, 0.1, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=0.95)
    # state 3: a step of exactly max_step or min_step is rounded like an unclamped one
    for ct_angle, ct_pow in (
        (0.3170047104358673, 0.33931732177734375),
        (0.0320604145526886, 0.4556124210357666),
    ):
        yield ct_case(3, ct_angle, -ct_angle, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=ct_pow)
    # state 3: an angle of 0 with a negative frame time
    yield ct_case(3, 0.0, 0.0, (1, 2, 3), (4, 5, 6), -1.0, pow_ret=0.8)
    # states 1 and 3: an invalid angle or frame time snaps to the target
    nan = float("nan")
    for ct_state in (1, 3):
        for ct_yaw, ct_pitch, ct_dt in ((nan, 0.5, 1.0), (0.5, nan, 1.0), (0.5, -0.5, nan)):
            yield ct_case(ct_state, ct_yaw, ct_pitch, (1, 2, 3), (4, 5, 6), ct_dt, pow_ret=0.8)
        # states 1 and 3: the angles change while the frame time is looked up
        yield ct_case(
            ct_state, 0.1, -0.1, (1, 2, 3), (4, 5, 6), 1.0, pow_ret=0.8, late_angles=(0.9, -0.7)
        )
    # the actor changes in the base class: only state 1 uses the new one, but not for the angles
    for ct_state in (0, 1, 2):
        yield ct_case(
            ct_state, 0.1, -0.1, (1, 2, 3), (4, 5, 7), 1.0, anim_ret=1, other_actor_pos=(2, 7, -3)
        )
    # default state (>=4)
    yield ct_case(4, 0.3, -0.3, (1, 2, 3), (4, 5, 6), 1.0, finish_ret=0)


def update_cases():
    controller, user, vt, slots = 0x88000100, 0x88000200, 0x88000300, 0x88000400
    animation, config, name = 0x88000500, 0x88000900, 0x88000A00
    get_action = 0x04009000

    def patch(addr, fmt, *values):
        return TraceMemPatch(addr, struct.pack(">" + fmt, *values))

    state = [
        patch(controller, "III", vt, 0, user),
        patch(controller + 0x18, "IH", slots, 7),
        patch(vt + 0x5C, "I", get_action),
        patch(user + 0x18, "I", config),
        TraceMemPatch(name, b"Action\0"),
    ]
    calls = []
    for i, (playing, active, speed) in enumerate(
        [
            (False, 0, 1),
            (False, 1, 1),
            (True, 0, 1),
            (True, 1, 1),
            (True, 0, -1),
            (True, 1, -1),
        ]
    ):
        anim = animation + i * 0x40
        state.extend(
            [
                patch(slots + 12 * i, "IIB", anim, name, active),
                patch(anim + 0xC, "fB", 4.25 + i, playing),
                patch(anim + 0x2C, "f", speed),
            ]
        )
        if playing:
            if speed < 0:
                calls.append(TraceCallMock(0x03C457DC, 30))
            if not active:
                calls.append(TraceCallMock(get_action, name))
            calls.append(TraceCallMock(ret_r3=config))
        elif active:
            calls.append(TraceCallMock(0x03B9FBC4))
    source = (
        Path(__file__).resolve().parents[2] / "src/Game/UI/uiScreenXLinkExtra.cpp"
    ).read_text()
    for entry in re.findall(
        r"BOTW_EXPORT\((0x[0-9a-f]+), &updateScreenXLinkAnims\)", source
    ):
        yield TraceCase(int(entry, 16), [controller], mem_patches=state, calls=calls)


def accessor_cases():
    controller, user, owner = 0x88000100, 0x88000200, 0x88000300
    panes, animations, name = 0x88000400, 0x88000500, 0x88000600

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    state = [
        patch(controller + 8, user, 2, panes, 2, animations),
        patch(panes, 0, 0, name, 0, 0, name + 4),
        patch(animations, 0, name + 8, 0, 0, name + 12, 0),
        patch(owner + 0x8C, controller + 4),
        TraceMemPatch(name, b"hud\0map\0off\0on\0"),
    ]
    source = (
        Path(__file__).resolve().parents[2] / "src/Game/UI/uiScreenXLinkAccessors.cpp"
    ).read_text()
    for entry, method in re.findall(
        r"BOTW_EXPORT\((0x[0-9a-f]+), &\w+::(\w+)\)", source
    ):
        if method == "emitByName":
            yield TraceCase(int(entry, 16), [owner, name], mem_patches=state)
            yield TraceCase(
                int(entry, 16),
                [owner, name],
                mem_patches=[*state, patch(controller + 8, 0)],
            )
        else:
            for index in (1, 2, 0xFFFFFFFF):
                yield TraceCase(int(entry, 16), [controller, index], mem_patches=state)
