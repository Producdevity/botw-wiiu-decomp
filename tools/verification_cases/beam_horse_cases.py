"""Synthetic differential cases for PriestBossEyeBeamFourth, BeamMove, HorseRiddenAI, and AssassinBossIronMagicChargeShot calc_."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def _pack(*vals):
    return b"".join(
        struct.pack(">f", v) if isinstance(v, float) else struct.pack(">I", v & 0xFFFFFFFF)
        for v in vals
    )


def _mp(addr, *vals):
    return TraceMemPatch(
        addr, b"".join(v if isinstance(v, bytes) else _pack(v) for v in vals)
    )


# The oracle only compares strings that are printable ASCII. The Japanese child names are replaced
# with short tags (they have to fit in the original string), so that a check for the wrong child is
# found.
PRIEST_NAME_TAGS = {
    0x1013D6C8: b"Search",
    0x1013D6D0: b"Aim",
    0x1013D6D8: b"Fire",
    0x1013D6E0: b"Wait",
    0x1013D6F4: b"FastAim",
    0x1013D704: b"Charge",
}
HORSE_NAME_TAGS = {
    0x102AA554: b"Obey",
    0x102AA55C: b"Throw",
    0x102AA56C: b"Buck",
}

# Vectors on the stack are only compared if their bytes are a printable string, too.
VEC3_TEXT = b"ABCDEFGHIJK\0"


def _name_tags(tags):
    return [TraceMemPatch(addr, tag + b"\0") for addr, tag in tags.items()]


def _vec3_params(nodes, hashes):
    """Vec3 parameters of an action, so that the values that are set are compared."""
    return [
        _mp(
            nodes + 0x40 * i,
            nodes + 0x40 * (i + 1) if i + 1 < len(hashes) else 0,
            name_hash,
            0,
            nodes + 0x40 * i + 0x20,
            0x00030000,
        )
        for i, name_hash in enumerate(hashes)
    ]


def _set_word(addr, *vals):
    """A change that a mocked call makes, to compare what is read again after the call."""
    return TraceOutWrite(1, 0, addr, _pack(*vals))


def _priest_boss_eye_beam_fourth_cases(linked):
    entry = 0x02817BB8
    base = 0x88100000
    self_ptr = base
    actor = base + 0x1000
    dest_pos = base + 0x1400
    meta_unit = base + 0x1500
    meta_obj = base + 0x1600
    meta_vt = base + 0x1700
    child = base + 0x2000
    sub_child = base + 0x2100
    child2 = base + 0x2200
    self_vt = base + 0x3000
    child_vt = base + 0x3200
    sub_child_vt = base + 0x3400
    aim_world_pos = base + 0x3600
    actor2 = base + 0x4000
    params = base + 0x4400
    hash_target_pos = 0x1000
    hash_aim_target_pos = 0x1001

    fn_v34 = 0x0400A100
    fn_v35 = 0x0400A104
    fn_v37 = 0x0400A108
    fn_v40 = 0x0400A10C
    fn_v41 = 0x0400A110
    fn_v42 = 0x0400A114
    fn_v43 = 0x0400A118
    fn_v44 = 0x0400A11C
    fn_get_cur = 0x0400A120
    fn_child_fail = 0x0400A124
    fn_child_fin = 0x0400A128
    fn_child_num = 0x0400A12C
    fn_child_get = 0x0400A130
    fn_child_cur = 0x0400A134
    fn_meta_rtti = 0x0400A138

    def base_patches(flag_a0=0, flag_a1=0, child_flags=0, dest=dest_pos):
        return [
            *_name_tags(PRIEST_NAME_TAGS),
            *_vec3_params(params, [hash_target_pos, hash_aim_target_pos]),
            _mp(self_ptr, actor, 0, 0, self_vt),
            _mp(self_ptr + 0x94, dest),
            _mp(self_ptr + 0x9C, meta_unit),
            TraceMemPatch(self_ptr + 0xA0, bytes([flag_a0, flag_a1, 0, 0])),
            _mp(actor + 0x204, 0x3F800000),
            _mp(actor + 0x214, 0x7F800001),  # signalling NaN bit-pattern check
            _mp(actor + 0x224, 0x40400000),
            _mp(meta_unit, meta_obj),
            _mp(meta_obj, meta_vt),
            _mp(meta_vt + 0x0C, fn_meta_rtti),
            _mp(self_vt + 0xD4, fn_get_cur),
            _mp(self_vt + 0x11C, fn_v34),
            _mp(self_vt + 0x124, fn_v35),
            _mp(self_vt + 0x134, fn_v37),
            _mp(self_vt + 0x14C, fn_v40),
            _mp(self_vt + 0x154, fn_v41),
            _mp(self_vt + 0x15C, fn_v42),
            _mp(self_vt + 0x164, fn_v43),
            _mp(self_vt + 0x16C, fn_v44),
            _mp(actor2 + 0x204, 5.0),
            _mp(actor2 + 0x214, 6.0),
            _mp(actor2 + 0x224, 7.0),
            _mp(child + 0x04, params, child_flags, child_vt),
            _mp(child_vt + 0x24, fn_child_fail),
            _mp(child_vt + 0x2C, fn_child_fin),
            _mp(child_vt + 0xC4, fn_child_num),
            _mp(child_vt + 0xD4, fn_child_cur),
            _mp(child_vt + 0xF4, fn_child_get),
            _mp(sub_child + 0x04, params, 0, sub_child_vt),
            _mp(sub_child_vt + 0xC4, fn_child_num),
            _mp(sub_child_vt + 0xD4, fn_child_cur),
            _mp(sub_child_vt + 0xF4, fn_child_get),
            _mp(child2 + 0x04, params, 0, sub_child_vt),
            _mp(aim_world_pos, 10.0, 20.0, 30.0),
            _mp(0x10549DD0, 10.0, 20.0, 30.0),
            _mp(0x10486FBC, 1),
            _mp(0x1048712C, 0x1013D680),
            _mp(0x10463F38, 0),
        ]

    def mock_clear_beam(res=0, out_writes=()):
        if not linked:
            return [TraceCallMock(0x02817770, out_writes=list(out_writes))]
        out = [TraceCallMock(0x037966A8, res, out_writes=list(out_writes))]
        if res:
            out.extend([TraceCallMock(0x0344AE90), TraceCallMock(0x0344AFC8)])
        return out

    def mock_mark_meta(res=1):
        if not linked:
            return [TraceCallMock(0x0281780C)]
        return [TraceCallMock(fn_meta_rtti, res)]

    def mock_update_flags(has_as=0):
        if not linked:
            return [TraceCallMock(0x02817B40)]
        out = [TraceCallMock(0x0281797C, has_as)]
        if has_as:
            out.append(TraceCallMock(0x031F9D20))
        return out

    def mock_set_param(flags, *, name_hash=hash_target_pos, recurse_count=1, with_parent=False):
        set_param = TraceCallMock(0x030EB970, name_hash) if linked else TraceCallMock(0x0281885C, 1)
        out = []
        if flags & 0x80:
            out.append(TraceCallMock(fn_child_num, recurse_count))
            for _ in range(recurse_count):
                out.append(TraceCallMock(fn_child_get, sub_child))
                out.append(set_param if linked else TraceCallMock(0x02818A1C, 1))
        else:
            out.append(set_param)
            if flags & 0x10:
                out.append(TraceCallMock(fn_child_cur, child2 if with_parent else 0))
                if with_parent:
                    out.append(set_param)
        return out

    def mock_aim_world():
        # Without an object to aim at, the position is Vector3f::zero.
        return [] if linked else [TraceCallMock(0x02B62A40, aim_world_pos)]

    def mock_target_pos(out_writes=()):
        return TraceCallMock(fn_v35, out_writes=[TraceOutWrite(0, 1, 0, VEC3_TEXT), *out_writes])

    def mock_set_failed():
        return [] if linked else [TraceCallMock(0x030EA2E0)]

    def mock_set_finished():
        return [] if linked else [TraceCallMock(0x030EA2CC)]

    # 1. Early return when v34 returns 1.
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[TraceCallMock(fn_v34, 1)],
    )

    # 2. Target info missing -> setFailed. The actor is read again after each call, and the whole
    # position is read before it is written.
    for dest, v34_writes, v35_writes in (
        (dest_pos, [], []),
        (dest_pos, [_set_word(self_ptr, actor2)], []),
        (dest_pos, [], [_set_word(self_ptr, actor2)]),
        (actor + 0x214, [], []),
        (actor + 0x220, [], []),
    ):
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(dest=dest),
            calls=[
                TraceCallMock(fn_v34, 0, out_writes=v34_writes),
                mock_target_pos(v35_writes),
                TraceCallMock(0x037966A8, 0),
            ]
            + mock_set_failed(),
        )

    def make_prefix(is_fin, is_fail):
        calls = [
            TraceCallMock(fn_v34, 0),
            mock_target_pos(),
            TraceCallMock(0x037966A8, 1),
            TraceCallMock(fn_get_cur, child),
            TraceCallMock(fn_child_fin, is_fin),
        ]
        if not is_fin:
            calls.append(TraceCallMock(fn_child_fail, is_fail))
        return calls

    # 3. Finished/failed child branches.
    for is_fin, is_fail in ((1, 0), (0, 1)):
        # "索敵" with flag_a0=0, req=1 (v41) and req=0 (setFinished).
        for req in (0, 1):
            c = make_prefix(is_fin, is_fail) + [TraceCallMock(0x037B82E8, 1)]
            c.extend(mock_clear_beam(res=1 if req == 0 else 0))
            c.append(TraceCallMock(0x02817898, req))
            if req:
                c.append(TraceCallMock(fn_v41))
            else:
                c.extend(mock_set_finished())
            yield TraceCase(entry, [self_ptr], mem_patches=base_patches(), calls=c)

        # "索敵" with flag_a0=1, flag_a1=0 (calls mark_meta) / flag_a1=1 (skips mark_meta).
        for flag_a1 in (0, 1):
            c = make_prefix(is_fin, is_fail) + [TraceCallMock(0x037B82E8, 1)]
            c.extend(mock_clear_beam(res=0))
            if not flag_a1:
                c.extend(mock_mark_meta(res=1))
            c.extend(mock_set_finished())
            yield TraceCase(
                entry,
                [self_ptr],
                mem_patches=base_patches(flag_a0=1, flag_a1=flag_a1),
                calls=c,
            )

    # "索敵" finished: flag_a0 is read after the beam is cleared.
    c = make_prefix(1, 0) + [TraceCallMock(0x037B82E8, 1)]
    c.extend(mock_clear_beam(out_writes=[_set_word(self_ptr + 0xA0, 0x01010000)]))
    c.extend(mock_set_finished())
    yield TraceCase(entry, [self_ptr], mem_patches=base_patches(), calls=c)

    # "照準" finished: flag_a0=0, flag_a0=1 (a1=0/1).
    c = make_prefix(1, 0) + [
        TraceCallMock(0x037B82E8, 0),
        TraceCallMock(0x037B82E8, 1),
        TraceCallMock(fn_v42),
    ]
    yield TraceCase(entry, [self_ptr], mem_patches=base_patches(flag_a0=0), calls=c)
    for flag_a1 in (0, 1):
        c = make_prefix(1, 0) + [TraceCallMock(0x037B82E8, 0), TraceCallMock(0x037B82E8, 1)]
        if not flag_a1:
            c.extend(mock_mark_meta(res=0))
        c.extend(mock_set_finished())
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(flag_a0=1, flag_a1=flag_a1),
            calls=c,
        )

    # "速攻照準", "チャージ", "発射", "待機", and unmatched child.
    for match_idx, extra in (
        (2, [TraceCallMock(fn_v43)]),
        (3, [TraceCallMock(fn_v43)]),
        (4, [TraceCallMock(fn_v37), TraceCallMock(fn_v44)]),
        (5, [TraceCallMock(fn_v40)] + mock_set_finished()),
        (6, []),
    ):
        c = make_prefix(1, 0)
        for idx in range(min(match_idx + 1, 6)):
            c.append(TraceCallMock(0x037B82E8, 1 if idx == match_idx else 0))
        c.extend(extra)
        yield TraceCase(entry, [self_ptr], mem_patches=base_patches(), calls=c)

    # 4. Running child branches: "索敵" with req=1/has_as=0, req=1/has_as=1, req=0.
    for req, has_as in ((1, 0), (1, 1), (0, 0)):
        c = make_prefix(0, 0) + [TraceCallMock(0x037B82E8, 1)]
        c.extend(mock_update_flags(has_as=has_as))
        c.append(TraceCallMock(0x02817898, req))
        if req:
            c.append(TraceCallMock(0x0281797C, has_as))
            if not has_as:
                c.extend(mock_clear_beam(res=0))
                c.append(TraceCallMock(fn_v41))
        c.append(TraceCallMock(0x037B82E8, 1))  # is_search -> 1 -> AimTargetPos + TargetPos
        c.append(TraceCallMock(fn_get_cur, child))
        c.extend(mock_set_param(0, name_hash=hash_aim_target_pos))
        c.append(TraceCallMock(fn_get_cur, child))
        c.extend(mock_aim_world())
        c.extend(mock_set_param(0))
        yield TraceCase(entry, [self_ptr], mem_patches=base_patches(child_flags=0), calls=c)

    # Running "照準": Flag_80 recursion and the Flag_DynamicParamChild loop for both parameters.
    for child_flags, aim_count, pos_count, aim_parent, pos_parent in (
        (0x80, 2, 0, False, False),
        (0x80, 0, 2, False, False),
        (0x10, 0, 0, True, False),
        (0x10, 0, 0, False, True),
    ):
        c = make_prefix(0, 0) + [TraceCallMock(0x037B82E8, 0), TraceCallMock(0x037B82E8, 1)]
        c.extend(mock_update_flags(has_as=0))
        c.append(TraceCallMock(0x037B82E8, 0))  # is_search -> 0
        c.append(TraceCallMock(0x037B82E8, 1))  # is_aim -> 1 -> AimTargetPos + TargetPos
        c.append(TraceCallMock(fn_get_cur, child))
        c.extend(
            mock_set_param(
                child_flags,
                name_hash=hash_aim_target_pos,
                recurse_count=aim_count,
                with_parent=aim_parent,
            )
        )
        c.append(TraceCallMock(fn_get_cur, child))
        c.extend(mock_aim_world())
        c.extend(mock_set_param(child_flags, recurse_count=pos_count, with_parent=pos_parent))
        yield TraceCase(
            entry, [self_ptr], mem_patches=base_patches(child_flags=child_flags), calls=c
        )

    # Running other child + Flag_DynamicParamChild loop (with parent) + TargetPos branch.
    c = make_prefix(0, 0) + [
        TraceCallMock(0x037B82E8, 0),
        TraceCallMock(0x037B82E8, 0),
        TraceCallMock(0x037B82E8, 0),  # is_search -> 0
        TraceCallMock(0x037B82E8, 0),  # is_aim -> 0 -> TargetPos
        TraceCallMock(fn_get_cur, child),
    ]
    c.extend(mock_set_param(0x10, with_parent=True))
    yield TraceCase(entry, [self_ptr], mem_patches=base_patches(child_flags=0x10), calls=c)

    # Running other child + TargetPos branch with Flag_80.
    c = make_prefix(0, 0) + [
        TraceCallMock(0x037B82E8, 0),
        TraceCallMock(0x037B82E8, 0),
        TraceCallMock(0x037B82E8, 0),  # is_search -> 0
        TraceCallMock(0x037B82E8, 0),  # is_aim -> 0 -> TargetPos
        TraceCallMock(fn_get_cur, child),
    ]
    c.extend(mock_set_param(0x80, recurse_count=1))
    yield TraceCase(entry, [self_ptr], mem_patches=base_patches(child_flags=0x80), calls=c)


def _beam_move_cases(linked):
    entry = 0x02110EB8
    base = 0x88200000
    self_ptr = base
    actor = base + 0x1000
    body30 = base + 0x1400
    body34 = base + 0x1500
    body38 = base + 0x1600
    sub64 = base + 0x1800
    list08 = base + 0x1900
    hit_obj = base + 0x1A00
    self_vt = base + 0x2000
    rng_obj = base + 0x2200
    actor2 = base + 0x2300
    bodies2 = [base + 0x2400 + 0x100 * i for i in range(3)]
    body38_3 = base + 0x2700
    body30_3 = base + 0x2800
    sub64_2 = base + 0x2900
    sub64_3 = base + 0x2A00
    list08_2 = base + 0x2B00
    list08_3 = base + 0x2B40

    fn_v104 = 0x0400A200
    fn_v10c = 0x0400A204
    fn_v114 = 0x0400A208
    fn_v124 = 0x0400A20C

    def base_patches(
        b30=body30,
        b34=body34,
        b38=body38,
        s64=sub64,
        lst=list08,
        dx=1.0,
        dy=0.5,
        dz=2.0,
        spd=10.0,
        mask0=0xFFFFFFFF,
        mask1=0xFFFFFFFF,
    ):
        return [
            _mp(self_ptr, actor, 0, 0, self_vt),
            _mp(self_ptr + 0x20, dx, dy, dz, spd),
            _mp(self_ptr + 0x30, b30, b34, b38),
            TraceMemPatch(self_ptr + 0x3C, bytes([0, 0, 1, 0])),
            _mp(self_vt + 0x104, fn_v104),
            _mp(self_vt + 0x10C, fn_v10c),
            _mp(self_vt + 0x114, fn_v114),
            _mp(self_vt + 0x124, fn_v124),
            _mp(body30 + 0x64, s64),
            _mp(sub64 + 0x08, lst, mask0, mask1, 0, 0),
            _mp(bodies2[0] + 0x64, sub64_2),
            _mp(body30_3 + 0x64, sub64_3),
            _mp(sub64_2 + 0x08, list08_2, mask0, mask1, 0, 0),
            _mp(sub64_3 + 0x08, list08_3, mask0, mask1, 0, 0),
            _mp(0x1046C948, rng_obj),
            _mp(rng_obj, 0x12345678, 0x9ABCDEF0, 0x0F0F0F0F, 0xF0F0F0F0),
            _mp(0x10549DD0, 0.0, 0.0, 0.0),
            _mp(0x10549DE8, 0.0, 1.0, 0.0),
        ]

    def mock_set_failed_bm():
        return [] if linked else [TraceCallMock(0x030EA2E0)]

    def mock_set_finished_bm():
        return [] if linked else [TraceCallMock(0x030EA2CC)]

    # 1. Missing body30 / body34 -> setFailed.
    yield TraceCase(entry, [self_ptr], mem_patches=base_patches(b30=0), calls=mock_set_failed_bm())
    yield TraceCase(entry, [self_ptr], mem_patches=base_patches(b34=0), calls=mock_set_failed_bm())

    # 2. Has hit: v104=1 -> v10c, mFlag3e=0.
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x02C19940, 1),
            TraceCallMock(0x02C19904, hit_obj),
            TraceCallMock(fn_v104, 1),
            TraceCallMock(fn_v10c),
        ],
    )

    # 3. Has hit: v104=0, v114=0 -> v124.
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x02C19940, 1),
            TraceCallMock(0x02C19904, hit_obj),
            TraceCallMock(fn_v104, 0),
            TraceCallMock(fn_v114, 0),
            TraceCallMock(fn_v124),
        ],
    )

    # 4. Has hit: v104=0, v114=1 -> bounce math (various dir/body38/sub64/idx combos).
    id_mtx = _pack(1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)
    zero_mtx = _pack(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0)
    rot_mtx = _pack(0.5, 3.0, -0.25, 1.5, -7.0, 0.75, -2.0, 11.0, 0.125)
    nan = float("nan")
    for b38, s64, dx, dz, rot_bytes, idx4, idx3, bit4, bit3 in (
        (body38, sub64, 3.0, 4.0, id_mtx, 0, 1, 5, 7),
        (0, sub64, 0.0, 0.0, id_mtx, 2, 0, 5, 7),
        (0, 0, 1.0, 0.0, zero_mtx, 0, 0, 5, 7),
        # All elements of the matrix; only 6 bits of the shift count are used.
        (body38, sub64, 3.0, -4.0, rot_mtx, 1, 0, 32, 69),
        (body38, sub64, -0.3, 0.7, rot_mtx, 0, 1, 31, 63),
        (0, sub64, nan, 2.0, rot_mtx, 0xFFFFFFFF, 1, 64, 127),
        (0, 0, float("inf"), 2.0, rot_mtx, 0, 0, 0, 0),
    ):
        calls = [
            TraceCallMock(0x02C19940, 1),
            TraceCallMock(0x02C19904, hit_obj),
            TraceCallMock(fn_v104, 0),
            TraceCallMock(fn_v114, 1),
        ]
        if not linked:
            calls.extend([TraceCallMock(0x030C499C, 0x40000000), TraceCallMock(0x030C499C, 2)])
        calls.extend(
            [
                TraceCallMock(0x020344EC, 0, out_writes=[TraceOutWrite(0, 0, 0, rot_bytes)]),
                TraceCallMock(0x037D045C),
                TraceCallMock(0x03486CD4),
                TraceCallMock(0x03486CD4),
                TraceCallMock(0x03489708),
                TraceCallMock(0x03489708),
            ]
        )
        if b38:
            calls.extend([TraceCallMock(0x03486CD4), TraceCallMock(0x03489708)])
        if s64:
            calls.extend(
                [
                    TraceCallMock(0x0332EBE4, idx4),
                    TraceCallMock(0x0332EC60, bit4),
                    TraceCallMock(0x0332EBE4, idx3),
                    TraceCallMock(0x0332EC60, bit3),
                ]
            )
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(b38=b38, s64=s64, dx=dx, dz=dz),
            calls=calls,
        )

    # Values that are read again after calls: the bodies, the direction and the speed. The matrix and
    # the velocity are printable strings, so that they are compared.
    mtx_text = bytes(range(0x30, 0x5F)) + b"\0"
    x, y, z = struct.unpack(">3f", VEC3_TEXT)
    calls = [
        TraceCallMock(0x02C19940, 1, out_writes=[_set_word(self_ptr, actor2)]),
        TraceCallMock(0x02C19904, hit_obj),
        TraceCallMock(fn_v104, 0),
        TraceCallMock(fn_v114, 1),
    ]
    if not linked:
        calls.extend([TraceCallMock(0x030C499C, 0x40000000), TraceCallMock(0x030C499C, 0)])
    calls.extend(
        [
            TraceCallMock(0x020344EC, out_writes=[TraceOutWrite(0, 0, 0, rot_mtx)]),
            TraceCallMock(
                0x037D045C,
                out_writes=[TraceOutWrite(0, 0, 0, mtx_text), _set_word(self_ptr + 0x30, *bodies2)],
            ),
            TraceCallMock(0x03486CD4),
            TraceCallMock(
                0x03486CD4, out_writes=[_set_word(self_ptr + 0x20, x / 2, y / 2, z / 2, 2.0)]
            ),
            TraceCallMock(0x03489708),
            TraceCallMock(0x03489708),
            TraceCallMock(0x03486CD4, out_writes=[_set_word(self_ptr + 0x38, body38_3)]),
            TraceCallMock(0x03489708),
            TraceCallMock(0x0332EBE4, 0),
            TraceCallMock(0x0332EC60, 5, out_writes=[_set_word(self_ptr + 0x30, body30_3)]),
            TraceCallMock(0x0332EBE4, 1),
            TraceCallMock(0x0332EC60, 7),
        ]
    )
    # Vector3f::zero and Vector3f::ey, which are only told apart by their contents.
    vector_texts = [
        TraceMemPatch(0x10549DD0, b"ZeroVector.\0"),
        TraceMemPatch(0x10549DE8, b"UnitVectorY\0"),
    ]
    yield TraceCase(
        entry, [self_ptr], mem_patches=base_patches(dx=3.0, dz=4.0) + vector_texts, calls=calls
    )

    # 5. No hit: sub64=0, list08=0, iter_check mismatch -> action_helper_02110e1c.
    def helper_mocks():
        if not linked:
            return [TraceCallMock(0x02110E1C)]
        return [TraceCallMock(0x03489708), TraceCallMock(0x03489708)]

    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(s64=0),
        calls=[TraceCallMock(0x02C19940, 0)] + helper_mocks(),
    )
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(lst=0),
        calls=[TraceCallMock(0x02C19940, 0)] + helper_mocks(),
    )
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x02C19940, 0),
            TraceCallMock(
                0x034CEFAC, 0, out_writes=[TraceOutWrite(0, 0, 0, _pack(7, 0, 7, 0, 0))]
            ),
        ]
        + helper_mocks(),
    )

    # 6. No hit: non-empty list stop path (recheck != / ==, begin!=end / begin==end, body38 on/off).
    for b38, recheck_neq, has_contact in (
        (body38, True, True),
        (0, True, False),
        (0, False, False),
    ):
        calls = [
            TraceCallMock(0x02C19940, 0),
            TraceCallMock(
                0x034CEFAC, 0, out_writes=[TraceOutWrite(0, 0, 0, _pack(1, 0, 2, 0, 0))]
            ),
            TraceCallMock(
                0x034CEFAC,
                0,
                out_writes=[
                    TraceOutWrite(0, 0, 0, _pack(1, 0, 2 if recheck_neq else 1, 0, 0))
                ],
            ),
        ]
        if recheck_neq:
            calls.extend(
                [
                    TraceCallMock(
                        0x034CEFAC, 0, out_writes=[TraceOutWrite(0, 0, 0, _pack(10, 0, 20, 0, 0))]
                    ),
                    TraceCallMock(
                        0x034CF0B4,
                        0,
                        out_writes=[
                            TraceOutWrite(0, 0, 0, _pack(11 if has_contact else 10, 0, 20, 0, 0))
                        ],
                    ),
                ]
            )
            if has_contact:
                calls.append(
                    TraceCallMock(
                        0x034CF17C, 0, out_writes=[TraceOutWrite(0, 1, 0, _pack(2.0, 3.0, 4.0))]
                    )
                )
        calls.extend(
            [
                TraceCallMock(0x03488A30),
                TraceCallMock(0x03486CD4),
                TraceCallMock(0x03486CD4),
                TraceCallMock(0x03489708),
                TraceCallMock(0x03489708),
            ]
        )
        if b38:
            calls.extend([TraceCallMock(0x03486CD4), TraceCallMock(0x03489708)])
        calls.extend(mock_set_finished_bm())
        yield TraceCase(entry, [self_ptr], mem_patches=base_patches(b38=b38), calls=calls)

    # The stop path again: the bodies and the list are read again after calls. The iterators, the
    # matrix and the position are printable strings, so that they are compared.
    def mock_iter(target, data, *writes):
        return TraceCallMock(target, out_writes=[TraceOutWrite(0, 0, 0, data), *writes])

    calls = [
        TraceCallMock(0x02C19940, 0),
        mock_iter(0x034CEFAC, _pack(1, 0, 2, 0, 0), _set_word(self_ptr + 0x30, *bodies2)),
        mock_iter(0x034CEFAC, _pack(1, 0, 2, 0, 0), _set_word(sub64_2 + 0x08, list08_3)),
        mock_iter(0x034CEFAC, b"IteratorBegin......\0", _set_word(sub64_2 + 0x08, list08_2)),
        mock_iter(0x034CF0B4, b"PastTheLastOne.....\0"),
        TraceCallMock(0x034CF17C, out_writes=[TraceOutWrite(0, 1, 0, VEC3_TEXT)]),
        TraceCallMock(0x03488A30, out_writes=[TraceOutWrite(0, 1, 0, mtx_text)]),
        TraceCallMock(0x03486CD4, out_writes=[_set_word(self_ptr + 0x34, body34)]),
        TraceCallMock(0x03486CD4, out_writes=[_set_word(self_ptr + 0x30, body30_3)]),
        TraceCallMock(0x03489708),
        TraceCallMock(0x03489708),
        TraceCallMock(0x03486CD4, out_writes=[_set_word(self_ptr + 0x38, body38_3)]),
        TraceCallMock(0x03489708),
        *mock_set_finished_bm(),
    ]
    yield TraceCase(
        entry, [self_ptr], mem_patches=base_patches() + vector_texts, calls=calls
    )

    # 7. BeamMove::enter_ case with mCount240 == 8 to cover boundary mutant on idx2.
    enter_entry = 0x02110B50
    sub39c = base + 0x3000
    holder = base + 0x3200
    arr = base + 0x3600
    e0 = base + 0x3800
    e8 = base + 0x3900
    min_dmg_p = base + 0x3A00
    shield_dmg_p = base + 0x3A04
    atk_obj = base + 0x3B00
    fn_e144 = 0x0400A210
    fn_e14c = 0x0400A214
    fn_e154 = 0x0400A218
    fn_e15c = 0x0400A21C
    enter_patches = base_patches() + [
        _mp(self_ptr + 0x10, min_dmg_p, shield_dmg_p),
        _mp(min_dmg_p, 3),
        _mp(shield_dmg_p, 5),
        _mp(self_vt + 0x144, fn_e144),
        _mp(self_vt + 0x14C, fn_e14c),
        _mp(self_vt + 0x154, fn_e154),
        _mp(self_vt + 0x15C, fn_e15c),
        _mp(actor + 0x39C, sub39c),
        _mp(sub39c + 0x78, holder),
        _mp(holder + 0x240, 8, arr),
        _mp(arr, e0, 0, 0, 0, 0, 0, 0, 0, e8),
        _mp(e0 + 0x4C, 0x11),
        _mp(e0 + 0x6C, 0x22),
        _mp(e8 + 0x4C, 0x33),
        _mp(e8 + 0x6C, 0x44),
    ]
    enter_calls = [
        TraceCallMock(fn_e144),
        TraceCallMock(0x03486CD4),
        TraceCallMock(0x03486CD4),
        TraceCallMock(0x03489708),
        TraceCallMock(0x0348CFA4),
        TraceCallMock(0x03489708),
        TraceCallMock(0x03486CD4),
        TraceCallMock(0x03489708),
        TraceCallMock(0x02C199C0, atk_obj),
        TraceCallMock(0x02C199C0, atk_obj),
        TraceCallMock(fn_e15c, 1),
        TraceCallMock(fn_e14c, 2),
        TraceCallMock(fn_e154, 4),
        TraceCallMock(0x02C14F90),
        TraceCallMock(0x0332EC0C, 0x80),
        TraceCallMock(0x0332EBE4, 0),
    ]
    yield TraceCase(enter_entry, [self_ptr, 0], mem_patches=enter_patches, calls=enter_calls)


def _horse_ridden_ai_cases(linked):
    entry = 0x032D9AB4
    base = 0x88300000
    self_ptr = base
    actor = base + 0x1000
    ctrl = base + 0x1800
    mgr = base + 0x1C00
    reg = base + 0x1E00
    child = base + 0x2000
    self_vt = base + 0x3000
    actor_vt = base + 0x3200
    ctrl_vt = base + 0x3400
    sub_vt = base + 0x3600
    child_vt = base + 0x3800
    flag_4fc = base + 0x3A00
    name_buf = base + 0x3C00
    actor_param = base + 0x4000
    ai_program = base + 0x4200
    ai_def = base + 0x4600
    actor2 = base + 0x5000

    fn_get_ctrl = 0x0400A300
    fn_ctrl_21 = 0x0400A304
    fn_ctrl_23 = 0x0400A308
    fn_ctrl_28 = 0x0400A30C
    fn_sub_15 = 0x0400A310
    fn_get_cur = 0x0400A314
    fn_child_fail = 0x0400A318
    fn_child_fin = 0x0400A31C
    fn_child_chg = 0x0400A320
    fn_child_type = 0x0400A324

    def base_patches(
        ai_flags=0,
        actor_fc=0,
        p4fc=0,
        val4fc=0,
        ctrl_f00=0,
        f0d=5,
        f0f=0,
        sub100=1,
        flags108=0,
        child_name=b"Other\0",
        reg_val=reg,
    ):
        return [
            *_name_tags(HORSE_NAME_TAGS),
            _mp(actor2 + 0xE8, actor_vt),
            _mp(self_ptr, actor, 0, 0, self_vt),
            TraceMemPatch(self_ptr + 0x20, bytes([ai_flags, 0, 0, 0])),
            _mp(self_vt + 0xD4, fn_get_cur),
            _mp(actor + 0xE8, actor_vt),
            _mp(actor + 0xFC, actor_fc),
            _mp(actor + 0x39C, actor_param),
            _mp(actor + 0x4FC, p4fc),
            _mp(actor_param + 0x74, ai_program),
            _mp(ai_program + 0x24C, 1, ai_def),
            _mp(ai_def + 0x28, name_buf),
            _mp(flag_4fc, val4fc),
            _mp(actor_vt + 0x41C, fn_get_ctrl),
            _mp(ctrl + 0x00, ctrl_f00),
            TraceMemPatch(ctrl + 0x0C, bytes([0, f0d, 0, f0f])),
            _mp(ctrl + 0xFC, ctrl_vt, sub100, 1, flags108),
            _mp(ctrl + 0x124, sub_vt),
            _mp(ctrl_vt + 0xB4, fn_ctrl_21),
            _mp(ctrl_vt + 0xC4, fn_ctrl_23),
            _mp(ctrl_vt + 0xEC, fn_ctrl_28),
            _mp(sub_vt + 0x84, fn_sub_15),
            _mp(child + 0x00, actor, 0, 0, child_vt),
            _mp(child_vt + 0x24, fn_child_fail),
            _mp(child_vt + 0x2C, fn_child_fin),
            _mp(child_vt + 0x34, fn_child_chg),
            _mp(child_vt + 0xDC, fn_child_type),
            TraceMemPatch(name_buf, child_name),
            _mp(0x1046D780, reg_val),
        ]

    # setFailed, setFinished and getName are never mocked: enter_ uses ActionBase::setFailed, so that
    # ActionBase is a part of the library for the mutation tests, too.

    # 1. Null ctrl / zero state -> setFailed.
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[TraceCallMock(fn_get_ctrl, 0)],
    )
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(sub100=0),
        calls=[TraceCallMock(fn_get_ctrl, ctrl)],
    )

    # 2. Current child "落馬させる" with state=1 mgr updates.
    for mgr_val, f0f, actor_fc, p4fc, val4fc, flags108, ai_flags in (
        (mgr, 7, 1, 0, 0, 0, 0),
        (mgr, 0, 0, flag_4fc, 0x20000, 0, 1),
        (0, 0, 0, flag_4fc, 0, 0x08, 0),
        (0, 0, 0, 0, 0, 0x20, 0),
        (0, 0, 0, flag_4fc, 0xFFFDFFFF, 0x28, 1),
    ):
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(
                ai_flags=ai_flags,
                actor_fc=actor_fc,
                p4fc=p4fc,
                val4fc=val4fc,
                f0f=f0f,
                flags108=flags108,
            ),
            calls=[
                TraceCallMock(fn_get_ctrl, ctrl),
                TraceCallMock(0x03519AA8, mgr_val),
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0330BEAC),
            ],
        )

    # "落馬させる": the actor and the flags are read after the check.
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(actor_fc=0) + [_mp(actor2 + 0xFC, 1)],
        calls=[
            TraceCallMock(fn_get_ctrl, ctrl),
            TraceCallMock(0x03519AA8, mgr),
            TraceCallMock(
                0x037B82E8,
                1,
                out_writes=[_set_word(self_ptr, actor2), _set_word(ctrl + 0x108, 0x20)],
            ),
            TraceCallMock(0x0330BEAC, out_writes=[_set_word(self_ptr + 0x20, 0x40000000)]),
        ],
    )

    # "落馬させる" with none of the override bits set, ai_flags=1 and ai_flags=0.
    for ai_flags, p4fc in ((0, 0), (1, flag_4fc)):
        calls = [
            TraceCallMock(fn_get_ctrl, ctrl),
            TraceCallMock(0x03519AA8, mgr),
            TraceCallMock(0x037B82E8, 1),
        ]
        if ai_flags:
            calls.append(TraceCallMock(0x037B8284))
        calls.extend(
            [
                TraceCallMock(fn_get_cur, child),
                TraceCallMock(fn_child_fin, 0),
                TraceCallMock(fn_child_fail, 0),
                TraceCallMock(fn_child_chg, 0),
            ]
        )
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(ai_flags=ai_flags, p4fc=p4fc, val4fc=0xFFFDFFFF),
            calls=calls,
        )

    def mock_get_name():
        return [TraceCallMock(fn_child_type, 0)]

    # 3. Finished child: "暴れる" (flags00/ret9/reg combos), "落馬させる", other.
    name_obey, name_throw, name_buck = (tag + b"\0" for tag in HORSE_NAME_TAGS.values())
    for ctrl_f00, ret9, reg_val in ((0x800, 9, reg), (0, 1, 0)):
        calls = [
            TraceCallMock(fn_get_ctrl, ctrl),
            TraceCallMock(0x037B82E8, 0),
            TraceCallMock(fn_get_cur, child),
            TraceCallMock(fn_child_fin, 1),
        ]
        calls.extend(mock_get_name())
        calls.append(TraceCallMock(fn_ctrl_23))
        if ctrl_f00 & 0x800:
            calls.append(TraceCallMock(0x03308924))
        calls.append(TraceCallMock(0x0331E3D0, ret9))
        # The last call before the actor is registered replaces the actor.
        if ret9 == 9:
            calls.append(TraceCallMock(fn_ctrl_28, out_writes=[_set_word(self_ptr, actor2)]))
        if reg_val:
            calls.append(TraceCallMock(fn_get_ctrl, 0) if linked else TraceCallMock(0x03317400))
        calls.append(TraceCallMock(0x037B8284))
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(
                sub100=0x402, ctrl_f00=ctrl_f00, child_name=name_buck, reg_val=reg_val
            ),
            calls=calls,
        )

    for nm, extra in (
        (name_throw, [TraceCallMock(fn_ctrl_21)]),
        (
            b"Other\0",
            mock_get_name() + [TraceCallMock(0x037B8284)],
        ),
    ):
        calls = [
            TraceCallMock(fn_get_ctrl, ctrl),
            TraceCallMock(0x037B82E8, 0),
            TraceCallMock(fn_get_cur, child),
            TraceCallMock(fn_child_fin, 1),
        ]
        calls.extend(mock_get_name())
        calls.extend(extra)
        yield TraceCase(
            entry, [self_ptr], mem_patches=base_patches(sub100=2, child_name=nm), calls=calls
        )

    # 4. Failed child: "暴れる" (flag2 off/on), "従う" (sub100 0x400 on/off), other.
    for nm, ai_flags, sub100, extra in (
        (name_buck, 0, 2, [TraceCallMock(fn_sub_15), TraceCallMock(0x037B8284)]),
        (name_buck, 2, 2, [TraceCallMock(0x037B8284)]),
        (name_obey, 0, 0x402, [TraceCallMock(0x037B8284)]),
        (name_obey, 0, 2, [TraceCallMock(0x037B8284)]),
        (b"Other\0", 0, 2, [TraceCallMock(fn_ctrl_21)]),
    ):
        calls = [
            TraceCallMock(fn_get_ctrl, ctrl),
            TraceCallMock(0x037B82E8, 0),
            TraceCallMock(fn_get_cur, child),
            TraceCallMock(fn_child_fin, 0),
            TraceCallMock(fn_child_fail, 1),
        ]
        calls.extend(mock_get_name())
        calls.extend(extra)
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(ai_flags=ai_flags, sub100=sub100, child_name=nm),
            calls=calls,
        )

    # 5. Changeable child with flags108 & 1: "暴れる" (flag2 off/on), non-"暴れる", flags108=0.
    for chg, flags108, is_buck, ai_flags in (
        (1, 1, 1, 0),
        (1, 1, 1, 2),
        (1, 1, 0, 0),
        (1, 0, 0, 0),
    ):
        calls = [
            TraceCallMock(fn_get_ctrl, ctrl),
            TraceCallMock(0x037B82E8, 0),
            TraceCallMock(fn_get_cur, child),
            TraceCallMock(fn_child_fin, 0),
            TraceCallMock(fn_child_fail, 0),
            TraceCallMock(fn_child_chg, chg),
        ]
        if chg and (flags108 & 1):
            calls.append(TraceCallMock(0x037B82E8, is_buck))
            if is_buck and (ai_flags & 2) == 0:
                calls.append(TraceCallMock(fn_sub_15))
            calls.append(TraceCallMock(0x037B8284))
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(ai_flags=ai_flags, sub100=2, flags108=flags108),
            calls=calls,
        )

    # 6. HorseRiddenAI::enter_ cases covering flags108/flags00 branches.
    enter_entry = 0x032D9714
    fn_ctrl_43 = 0x0400A330
    owner_stub = base + 0x4A00
    for ctrl_f00, sub100, flags108, reg_val in (
        (0, 0x401, 1, 0),
        (0x800, 0x401, 0, reg),
        (0, 0x401, 0, reg),
    ):
        ep = base_patches(ctrl_f00=ctrl_f00, sub100=sub100, flags108=flags108, reg_val=reg_val) + [
            _mp(ctrl_vt + 0x164, fn_ctrl_43),
            _mp(ctrl + 0x10C, owner_stub),
            _mp(owner_stub + 0x3D0, 0),
        ]
        ec = [
            TraceCallMock(fn_get_ctrl, ctrl),
            TraceCallMock(fn_ctrl_43, 0),
        ]
        if not linked:
            ec.append(TraceCallMock(0x0331E314))
        if flags108 & 1:
            ec.append(TraceCallMock(fn_sub_15))
        elif (ctrl_f00 & 0x800) == 0 and reg_val:
            if not linked:
                ec.append(TraceCallMock(0x03317400))
            else:
                ec.extend([TraceCallMock(fn_get_ctrl, ctrl), TraceCallMock(0x0378DA58, 1)])
        ec.extend([TraceCallMock(0x037B8284), TraceCallMock(0x03519AA8, mgr)])
        yield TraceCase(enter_entry, [self_ptr, 0], mem_patches=ep, calls=ec)

    # 7. HorseRiddenAI::leave_ case with mFlags=2 and mState104=1 covering mgr != nullptr branch.
    leave_entry = 0x032DA18C
    lp = base_patches(ai_flags=2) + [_mp(mgr + 0x13C, 0x01000000, 0x12345678)]
    lc = [
        TraceCallMock(fn_get_ctrl, ctrl),
        TraceCallMock(0x03519AA8, mgr),
        TraceCallMock(fn_ctrl_21),
        TraceCallMock(0x0331E264),
    ]
    yield TraceCase(leave_entry, [self_ptr], mem_patches=lp, calls=lc)


def _assassin_boss_iron_magic_charge_shot_cases(linked):
    entry = 0x020F12EC
    base = 0x88400000
    self_ptr = base
    actor = base + 0x1000
    actor_vt = base + 0x2000
    as_ctrl = base + 0x2400
    num_param = base + 0x2600
    atk_param = base + 0x2604
    ratio_param = base + 0x2608
    parts_str = base + 0x2700
    parts_vt = base + 0x2800
    balls = base + 0x3000
    flags = base + 0x3400
    life_val = base + 0x3500
    actor_link = base + 0x3600
    balls2 = base + 0x3800
    actor2 = base + 0x4000
    actor2_vt = base + 0x4800
    as_ctrl2 = base + 0x4C00
    atk_param2 = base + 0x4D00

    fn_cur_life = 0x0400A400
    fn_max_life = 0x0400A404
    fn_is_boss = 0x0400A408
    fn_assure_parts = 0x0400A40C
    fn_max_life2 = 0x0400A410

    def base_patches(
        num=2,
        atk=12,
        ratio=0.5,
        ball_size=2,
        flag_size=2,
        flag0=1,
        flag1=0,
        boss_init=1,
        life=50,
    ):
        return [
            _mp(self_ptr, actor),
            _mp(self_ptr + 0x10, num_param, atk_param, ratio_param),
            _mp(self_ptr + 0x1C, parts_str, parts_vt),
            _mp(self_ptr + 0x24, ball_size, balls),
            _mp(self_ptr + 0x2C, flag_size, flags),
            _mp(num_param, num),
            _mp(atk_param, atk),
            _mp(ratio_param, ratio),
            _mp(life_val, life),
            _mp(actor_link, 0, 0xFFFFFFFF, 0),
            TraceMemPatch(parts_str, b"IronBall\0"),
            _mp(parts_vt + 0x1C, fn_assure_parts),
            _mp(actor + 0xE8, actor_vt),
            _mp(actor + 0x204, 1.5),
            _mp(actor + 0x214, 2.5),
            _mp(actor + 0x224, 3.5),
            _mp(actor + 0x394, as_ctrl),
            _mp(actor2 + 0xE8, actor2_vt),
            _mp(actor2 + 0x204, 4.5),
            _mp(actor2 + 0x214, 5.5),
            _mp(actor2 + 0x224, 6.5),
            _mp(actor2 + 0x394, as_ctrl2),
            _mp(actor2_vt + 0x0C, fn_is_boss),
            _mp(actor2_vt + 0xF4, fn_max_life2),
            _mp(atk_param2, 34),
            _mp(actor_vt + 0x0C, fn_is_boss),
            _mp(actor_vt + 0xF4, fn_max_life),
            _mp(actor_vt + 0x2BC, fn_cur_life),
            TraceMemPatch(flags, bytes([flag0, flag1, 0, 0])),
            _mp(balls + 0x58, 0),
            _mp(balls + 0x5C + 0x58, 0),
            _mp(0x104867BC, boss_init),
            _mp(0x104867B8, 0x1001E3C0),
            _mp(0x10549DD0, 0.0, 0.0, 0.0),
            TraceMemPatch(0x1001E2C0, b"PmfText\0"),
        ]

    def mock_dispatch_ball(link_writes=(), reset_writes=(), fence_writes=()):
        out = [
            TraceCallMock(fn_assure_parts),
            TraceCallMock(0x030B0E10, out_writes=[TraceOutWrite(0, 0, 0x0C, b"IronBall1\0")]),
            TraceCallMock(0x031271F0, actor_link, out_writes=list(link_writes)),
            TraceCallMock(0x0378DCE8, out_writes=list(reset_writes)),
            TraceCallMock(0x0378DC60),
            TraceCallMock(0x02022594, out_writes=list(fence_writes)),
        ]
        if not linked:
            out.append(TraceCallMock(0x02B38A6C, 1))
        else:
            out.extend(
                [
                    TraceCallMock(0x031F9DC0),
                    TraceCallMock(0x02B38A20, 1),
                    TraceCallMock(0x031F9D20),
                ]
            )
        return out

    # 1. Neither event fired; test null cur_life, negative life (signed conversion!), NaN ratio.
    for cur_ptr, max_l, ratio in (
        (0, 100, 0.5),
        (life_val, -100, 0.5),
        (life_val, 100, float("nan")),
    ):
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(ratio=ratio, life=-50),
            calls=[
                TraceCallMock(fn_cur_life, cur_ptr),
                TraceCallMock(fn_max_life, max_l & 0xFFFFFFFF),
                TraceCallMock(0x0370F324, 0),
                TraceCallMock(0x0370F324, 0),
            ],
        )

    # The same with a ball, which gets the result: null life, signed life and equal values.
    for cur_ptr, life, max_l, ratio in (
        (0, 50, 1, 0.5),
        (life_val, -50, 100, 0.5),
        (life_val, -50, -100, 0.5),
        (life_val, 50, -100, 0.5),
        (life_val, 51, 100, 0.5),
        (life_val, 51, 100, float("nan")),
    ):
        calls = [
            TraceCallMock(fn_cur_life, cur_ptr),
            TraceCallMock(fn_max_life, max_l & 0xFFFFFFFF),
            TraceCallMock(0x0370F324, 1),
            TraceCallMock(fn_is_boss, 1),
        ]
        if not linked:
            calls.append(TraceCallMock(0x030B0FBC))
        calls.extend(mock_dispatch_ball())
        calls.append(TraceCallMock(0x0370F324, 0))
        yield TraceCase(
            entry, [self_ptr], mem_patches=base_patches(num=1, ratio=ratio, life=life), calls=calls
        )

    # Values that are read again after calls: the actor, the attack type and the buffers.
    # Vector3f::zero is read once for all balls of the charge, but after the calls for the shot.
    link_writes = [_set_word(self_ptr, actor2), _set_word(self_ptr + 0x14, atk_param2)]
    reset_writes = [_set_word(0x10549DD0, 7.0, 8.0, 9.0)]
    fence_writes = [_set_word(self_ptr + 0x24, 2, balls2)]
    for charge in (1, 0):
        calls = [
            TraceCallMock(fn_cur_life, life_val),
            TraceCallMock(fn_max_life, 100),
            TraceCallMock(0x0370F324, charge),
        ]
        if not charge:
            calls.append(TraceCallMock(0x0370F324, 1))
        calls.append(TraceCallMock(fn_is_boss, 1))
        if not linked:
            calls.append(TraceCallMock(0x030B0FBC))
        calls.extend(mock_dispatch_ball(link_writes, reset_writes, fence_writes))
        if charge:
            calls.extend(mock_dispatch_ball())
            calls.append(TraceCallMock(0x0370F324, 0))
        yield TraceCase(entry, [self_ptr], mem_patches=base_patches(flag0=0), calls=calls)
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(fn_cur_life, life_val, out_writes=[_set_word(self_ptr, actor2)]),
            TraceCallMock(fn_max_life2, 100, out_writes=[_set_word(self_ptr, actor)]),
            TraceCallMock(0x0370F324, 0),
            TraceCallMock(0x0370F324, 0),
        ],
    )

    # 2. Charge fired with boss_init=0, is_boss=1 (2 balls, also out-of-range ball_size=1).
    for ball_size, boss_init in ((2, 0), (1, 1)):
        calls = [
            TraceCallMock(fn_cur_life, life_val),
            TraceCallMock(fn_max_life, 100),
            TraceCallMock(0x0370F324, 1),
            TraceCallMock(fn_is_boss, 1),
        ]
        if not linked:
            calls.append(TraceCallMock(0x030B0FBC))
        calls.extend(mock_dispatch_ball())
        calls.extend(mock_dispatch_ball())
        calls.append(TraceCallMock(0x0370F324, 0))
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(ball_size=ball_size, boss_init=boss_init, life=100),
            calls=calls,
        )

    # 3. Shot fired: flag0=1, flag1=0 -> dispatches index 1 and returns.
    for flag0, flag1, flag_size, ball_size, boss_init in (
        (1, 0, 2, 2, 0),
        (0, 0, 0, 0, 1),
        (1, 1, 2, 2, 1),
    ):
        calls = [
            TraceCallMock(fn_cur_life, life_val),
            TraceCallMock(fn_max_life, 100),
            TraceCallMock(0x0370F324, 0),
            TraceCallMock(0x0370F324, 1),
            TraceCallMock(fn_is_boss, 1),
        ]
        if not linked:
            calls.append(TraceCallMock(0x030B0FBC))
        if (flag_size == 0 and flag0 == 0) or (flag_size > 0 and (flag0 == 0 or flag1 == 0)):
            calls.extend(mock_dispatch_ball())
        yield TraceCase(
            entry,
            [self_ptr],
            mem_patches=base_patches(
                flag0=flag0,
                flag1=flag1,
                flag_size=flag_size,
                ball_size=ball_size,
                boss_init=boss_init,
                life=20,
            ),
            calls=calls,
        )

    # 4. Charge and Shot fired with is_boss=0.
    yield TraceCase(
        entry,
        [self_ptr],
        mem_patches=base_patches(life=20),
        calls=[
            TraceCallMock(fn_cur_life, life_val),
            TraceCallMock(fn_max_life, 100),
            TraceCallMock(0x0370F324, 1),
            TraceCallMock(fn_is_boss, 0),
            TraceCallMock(0x0370F324, 1),
            TraceCallMock(fn_is_boss, 0),
        ],
    )


def cases(linked=True):
    yield from _priest_boss_eye_beam_fourth_cases(linked)
    yield from _beam_move_cases(linked)
    yield from _horse_ridden_ai_cases(linked)
    yield from _assassin_boss_iron_magic_charge_shot_cases(linked)
