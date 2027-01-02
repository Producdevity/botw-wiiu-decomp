import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def _be32(*vals):
    return struct.pack(">" + "I" * len(vals), *vals)


def _be_u16(*vals):
    return struct.pack(">" + "H" * len(vals), *vals)


def _container_switch(start, end, name, prop_idx, is_global):
    return struct.pack(">IIIIIhBB", 0, start, end, name, 0, prop_idx, is_global, 0)


def _asset_call(key, asset_id, flag, parent, container, cond):
    return struct.pack(">IhHIIQII", key, asset_id, flag, 0, parent, 0, container, cond)


def _cond(val_str, val_s16, is_solved):
    return struct.pack(">IIIIhBB", 0, 0, 0, val_str, val_s16, is_solved, 1)


def cases(linked=True):
    ubin, pdef, sys_obj, gprop_arr = 0x88001000, 0x88001400, 0x88001500, 0x88001600
    pdef_enum, pdef_other = 0x88001700, 0x88001800
    str_prop, str_miss, str_key, str_enum = 0x88001A00, 0x88001A40, 0x88001A60, 0x88001A80
    cond_u1, cond_u2, cond_s = 0x88001B40, 0x88001B80, 0x88001B00
    event_res = 0x88001C00

    pdef_enum_bytes = b"\x00" * 0x4C + _be32(0) + b"\x00" * 0x14
    pdef_other_bytes = b"\x00" * 0x4C + _be32(1) + b"\x00" * 0x14

    def build_case(
        container_def_type=0,
        prop_def_type=0,
        child_range=(6, 8),
        trig_range=(0, 2),
        from_caller=False,
    ):
        # Header = 0x30 B, sortedIds = 9*2 + 2 pad = 0x14 B -> acts at +0x44
        act_off = 0x44
        cp_base = ubin + act_off + 9 * 0x20
        cp0, cp1, cp2, cp3, cp4, cp5 = (cp_base + i * 0x18 for i in range(6))
        trig_off = 0x200
        prop_tbl = ubin + trig_off
        trig_tbl = prop_tbl + 4 * 0x10

        hdr = _be32(0, 0, 9, 3, 0, 0, 0, 0, 4, 3, 0, trig_off)
        sorted_ids = _be_u16(*range(9), 0)
        acts = (
            _asset_call(str_key, 0, 1, 0xFFFFFFFF, cp0, 0)
            + _asset_call(str_key, 1, 1, 0xFFFFFFFF, cp1, 0)
            + _asset_call(str_key, 2, 1, 0xFFFFFFFF, cp2, 0)
            + _asset_call(str_key, 3, 1, 0xFFFFFFFF, cp3, 0)
            + _asset_call(str_key, 4, 1, 0xFFFFFFFF, cp4, 0)
            + _asset_call(str_key, 5, 1, 0xFFFFFFFF, cp5, 0)
            + _asset_call(str_key, 6, 0, 0, 0, cond_u1)
            + _asset_call(str_key, 7, 0, 0, 0, cond_s)
            + _asset_call(str_key, 8, 0, 0, 0, 0)
        )
        # Containers: match, missing, index already set, non-global, non-switch, empty child range
        cps = (
            _container_switch(child_range[0], child_range[1], str_prop, -1, 1)
            + _container_switch(6, 6, str_miss, -1, 1)
            + _container_switch(6, 6, str_prop, 0, 1)
            + _container_switch(6, 6, str_prop, -1, 0)
            + struct.pack(">IIIIIhBB", 1, 6, 6, str_prop, 0, -1, 1, 0)
            + _container_switch(7, 6, str_prop, -1, 1)
        )
        # Properties: enum match, non-global, missing, non-enum
        props = (
            struct.pack(">IIII", str_prop, 1, trig_range[0], trig_range[1])
            + struct.pack(">IIII", str_prop, 0, 0, 0)
            + struct.pack(">IIII", str_miss, 1, 0, 0)
            + struct.pack(">IIII", str_prop, 1, 0, 0)
        )
        trigs = (
            struct.pack(">IIIHhI", 1, 0, cond_u2, 0, 0, 0)
            + struct.pack(">IIIHhI", 2, 0, cond_s, 0, 0, 0)
            + struct.pack(">IIIHhI", 3, 0, 0, 0, 0, 0)
            + struct.pack(">IIIHhI", 4, 0, cond_u2, 0, 0, 0)
        )
        accessor_bytes = _be32(
            ubin, 0, 0, 0, ubin + act_off, cp_base, 0, 0, 0, prop_tbl, trig_tbl, 0
        )
        init_mock = (
            []
            if linked
            else [
                TraceCallMock(
                    target=0x03BA6598,
                    ret_r3=0,
                    out_writes=[TraceOutWrite(0, 0, 0, accessor_bytes)],
                )
            ]
        )
        # The caller reads the user bin from its first argument; 0x03ba6af4 is linked when present.
        caller_mock = []
        return TraceCase(
            0x03BA7030 if from_caller else 0x03BA6BAC,
            [event_res if from_caller else ubin, pdef, sys_obj],
            mem_patches=[
                TraceMemPatch(event_res + 0x58, _be32(ubin)),
                TraceMemPatch(ubin, hdr + sorted_ids + acts + cps),
                TraceMemPatch(prop_tbl, props + trigs),
                TraceMemPatch(pdef, _be32(0)),
                TraceMemPatch(sys_obj + 0x30, _be32(gprop_arr)),
                TraceMemPatch(gprop_arr, _be32(pdef_enum, pdef_other)),
                TraceMemPatch(
                    pdef_enum, pdef_enum_bytes if container_def_type == 0 else pdef_other_bytes
                ),
                TraceMemPatch(
                    pdef_other, pdef_other_bytes if prop_def_type != 0 else pdef_enum_bytes
                ),
                TraceMemPatch(cond_u1, _cond(str_enum, -1, 0)),
                TraceMemPatch(cond_u2, _cond(str_enum, -1, 0)),
                TraceMemPatch(cond_s, _cond(str_enum, 5, 1)),
                TraceMemPatch(str_prop, b"Mode\x00"),
                TraceMemPatch(str_miss, b"Miss\x00"),
                TraceMemPatch(str_key, b"Key\x00"),
                TraceMemPatch(str_enum, b"Idle\x00"),
            ],
            calls=[
                *caller_mock,
                *init_mock,
                TraceCallMock(target=0x03B9B7F0, ret_r3=0),
                *(
                    [TraceCallMock(target=0x03B94E0C, ret_r3=7)]
                    if container_def_type == 0 and child_range[0] <= child_range[1]
                    else []
                ),
                TraceCallMock(target=0x03B9B7F0, ret_r3=0xFFFFFFFF),
                TraceCallMock(target=0x03B9CB08, ret_r3=0),
                # Without matched children the preset index is the first to reach the condition.
                *(
                    [TraceCallMock(target=0x03B94E0C, ret_r3=5)]
                    if container_def_type == 0 and child_range[0] > child_range[1]
                    else []
                ),
                TraceCallMock(target=0x03B9B7F0, ret_r3=0),
                TraceCallMock(target=0x03B9B7F0, ret_r3=0),
                *(
                    [TraceCallMock(target=0x03B94E0C, ret_r3=9)]
                    if container_def_type == 0 and trig_range[0] <= trig_range[1]
                    else []
                ),
                TraceCallMock(target=0x03B9B7F0, ret_r3=0xFFFFFFFF),
                TraceCallMock(target=0x03B9B7F0, ret_r3=1),
            ],
        )

    yield build_case(container_def_type=0, prop_def_type=1, child_range=(6, 8), trig_range=(0, 2))
    yield build_case(container_def_type=0, prop_def_type=1, child_range=(6, 6), trig_range=(0, 0))
    yield build_case(container_def_type=1, prop_def_type=1, child_range=(6, 8), trig_range=(0, 2))
    yield build_case(container_def_type=0, prop_def_type=1, child_range=(7, 6), trig_range=(0, 2))
    if linked:
        yield build_case(from_caller=True)

    yield from _front_cases(linked)
    yield from _user_bin_cases(linked)
    yield from _rear_cases(linked)
    yield from _solve_common_cases()
    yield from _dump_rom_cases(linked)


def _dump_mocks(count, linked):
    target = 0x030B0DF8 if linked else 0x03BA4950
    return [TraceCallMock(target=target, ret_r3=0) for _ in range(count)]


def _front_cases(linked):
    common = 0x88002000
    accessor = 0x88002100
    rom_hdr = 0x88002140
    bin_hdr = 0x880021A0
    asset_tbl = 0x88002200
    ow_tbl = 0x88002300
    lprop_tbl = 0x88002400
    enum_tbl = 0x88002420
    direct_tbl = 0x88002440
    rand_tbl = 0x88002460
    curve_tbl = 0x88002500
    curve_pt_tbl = 0x88002600
    ex_region = 0x88002700
    name_tbl = 0x88002800
    cond_tbl = 0x88002780

    def build_front(dump_flag, use_rom_hdr, empty=False):
        if empty:
            n_asset, n_ow, n_lp, n_enum, n_dir, n_rnd, n_crv, n_cpt = (0,) * 8
            n_ap_bits, n_ow_bits = 0, 0
            line_count = 20
        else:
            # Unlinked mutate.py mocks 0x03ba4950 directly; iteration 1 leaves stale bit index in
            # the unused r6 padding register before the aligned u64 mask argument.
            n_asset = 2 if (linked or not dump_flag) else 1
            n_ow, n_lp, n_enum, n_dir, n_rnd, n_crv, n_cpt = (
                2,
                2,
                2,
                2,
                2,
                2,
                2,
            )
            n_ap_bits, n_ow_bits = 35, 4
            if dump_flag:
                line_count = 123 if n_asset == 2 else 87
            else:
                line_count = 28

        common_bytes = _be32(
            0,
            n_asset,
            n_ow,
            n_lp,
            n_enum,
            n_dir,
            n_rnd,
            n_crv,
            n_cpt,
            asset_tbl,
            ow_tbl,
            lprop_tbl,
            enum_tbl,
            direct_tbl,
            rand_tbl,
            curve_tbl,
            curve_pt_tbl,
            cond_tbl,
            ex_region,
            name_tbl,
        )
        acc_bytes = _be32(rom_hdr if use_rom_hdr else 0, bin_hdr, 0, 0, n_ap_bits, n_ow_bits)
        # Entry 0: mask = (0x5 << 32) | 0x5 -> bits 0, 2, 32, 34 set (4 values)
        # Entry 1: mask = 0x2 -> bit 1 set (1 value)
        asset_bytes = _be32(0x00000005, 0x00000005, 0x01000001, 0x02000002, 0x03000003, 0x04000004)
        asset_bytes += _be32(0x00000000, 0x00000002, 0x05000005)
        ow_bytes = _be32(0x00000005, 0x01000010, 0x02000020, 0x00000008, 0x03000030)
        lp_bytes = _be32(10, 20)
        enum_bytes = _be32(30, 40)
        dir_bytes = _be32(100, 0xFFFFFFFC)
        rnd_bytes = struct.pack(">ffff", 1.25, 2.5, -0.5, 3.75)
        crv_bytes = struct.pack(">HHHHIihH", 0, 2, 1, 1, 0x88002900, 5, -1, 0)
        crv_bytes += struct.pack(">HHHHIihH", 2, 3, 2, 0, 0x88002920, 6, 4, 0)
        cpt_bytes = struct.pack(">ffff", 0.0, 1.0, 0.5, 0.25)

        return TraceCase(
            0x03BA4A6C,
            [common, accessor, dump_flag, 0],
            mem_patches=[
                TraceMemPatch(common, common_bytes),
                TraceMemPatch(accessor, acc_bytes),
                TraceMemPatch(rom_hdr + 0x18, _be32(0x1111)),
                TraceMemPatch(bin_hdr + 0x10, _be32(0x2222)),
                TraceMemPatch(asset_tbl, asset_bytes),
                TraceMemPatch(ow_tbl, ow_bytes),
                TraceMemPatch(lprop_tbl, lp_bytes),
                TraceMemPatch(enum_tbl, enum_bytes),
                TraceMemPatch(direct_tbl, dir_bytes),
                TraceMemPatch(rand_tbl, rnd_bytes),
                TraceMemPatch(curve_tbl, crv_bytes),
                TraceMemPatch(curve_pt_tbl, cpt_bytes),
            ],
            calls=_dump_mocks(line_count, linked),
        )

    yield build_front(dump_flag=1, use_rom_hdr=True, empty=False)
    yield build_front(dump_flag=0, use_rom_hdr=False, empty=False)
    yield build_front(dump_flag=1, use_rom_hdr=True, empty=True)

    # The curve table is looked up again for every line: the first curve line moves the table.
    other_curve_tbl = 0x88002A00
    lines = _dump_mocks(28, linked)
    lines[15].out_writes = [TraceOutWrite(1, 0, common + 0x3C, _be32(other_curve_tbl))]
    yield TraceCase(
        0x03BA4A6C,
        [common, accessor, 1, 0],
        mem_patches=[
            TraceMemPatch(common, bytes(0x1C) + _be32(1) + bytes(0x1C) + _be32(curve_tbl) + bytes(0x10)),
            TraceMemPatch(accessor, _be32(rom_hdr, bin_hdr, 0, 0, 0, 0)),
            TraceMemPatch(rom_hdr + 0x18, _be32(0x1111)),
            TraceMemPatch(curve_tbl, struct.pack(">HHHHIihH", 1, 2, 3, 4, 0x88002900, 5, 6, 0)),
            TraceMemPatch(
                other_curve_tbl, struct.pack(">HHHHIihH", 11, 12, 13, 14, 0x88002920, 15, 16, 0)
            ),
        ],
        calls=lines,
    )


def _user_bin_cases(linked):
    ubin = 0x88003000
    pdef = 0x88003500
    name_str = 0x88003540
    fake_vtbl = 0x88003560
    fake_cstr = 0x88003590
    vtbl_fn = 0x030B0FBC

    def build_ubin(odd_calls):
        if odd_calls:
            n_lp, n_up, n_call, n_asset = 2, 2, 3, 1
            n_slot, n_act, n_atrig, n_prop, n_ptrig, n_always = 2, 2, 2, 2, 2, 2
            sorted_bytes = _be_u16(0, 1, 2, 0)
            calls_bytes = (
                struct.pack(">IhHiiiiii", 10, 0, 1, 0, 0, -1, 0, 0, 0x100)
                + struct.pack(">IhHiiiiii", 20, -1, 0, 0, 0, 0, 0, 0x20, 0x120)
                + struct.pack(">IhHiiiiii", 30, 1, 2, 0, 0, 1, 0, 0x40, 0x140)
            )
            cont_bytes = struct.pack(">IIIIIhBB", 0, 1, 2, 50, 7, -1, 1, 0) + struct.pack(
                ">III", 1, 1, 1
            )
            line_count = 97
        else:
            n_lp, n_up, n_call, n_asset = 0, 0, 2, 2
            n_slot, n_act, n_atrig, n_prop, n_ptrig, n_always = 0, 0, 0, 0, 0, 0
            sorted_bytes = _be_u16(0, 1)
            calls_bytes = struct.pack(">IhHiiiiii", 10, 0, 0, 0, 0, -1, 0, 0, 0) + struct.pack(
                ">IhHiiiiii", 20, 1, 0, 0, 0, 0, 0, 0, 0
            )
            cont_bytes = b""
            line_count = 47

        trig_off = 0x200
        hdr = _be32(
            1,
            n_lp,
            n_call,
            n_asset,
            1,
            n_slot,
            n_act,
            n_atrig,
            n_prop,
            n_ptrig,
            n_always,
            trig_off,
        )
        lp_bytes = _be32(1, 2) if n_lp else b""
        up_bytes = _be32(0x01000005, 0x02000006) if n_up else b""
        slots = struct.pack(">Ihh", 1, 0, 1) + struct.pack(">Ihh", 2, -1, 2) if n_slot else b""
        acts = struct.pack(">III", 3, 0, 1) + struct.pack(">III", 4, 1, 2) if n_act else b""
        atrigs = (
            struct.pack(">iIiiHhI", 10, 0x10, -1, 5, 1, -2, 0x100)
            + struct.pack(">iIiiHhI", 11, 0x20, 0, 10, 2, 3, 0x200)
            if n_atrig
            else b""
        )
        props = struct.pack(">IIII", 5, 1, 0, 1) + struct.pack(">IIII", 6, 0, 1, 2) if n_prop else b""
        ptrigs = (
            struct.pack(">IIIHhI", 20, 0x30, 0x40, 1, -3, 0x300)
            + struct.pack(">IIIHhI", 21, 0x34, 0x44, 2, 4, 0x304)
            if n_ptrig
            else b""
        )
        always = (
            struct.pack(">IIHhI", 30, 0x50, 1, -4, 0x400)
            + struct.pack(">IIHhI", 31, 0x54, 2, 5, 0x404)
            if n_always
            else b""
        )
        vtbl_mocks = [] if linked else [TraceCallMock(target=vtbl_fn, ret_r3=0)]
        return TraceCase(
            0x03BA5404,
            [2, name_str, ubin, pdef, 0],
            mem_patches=[
                TraceMemPatch(name_str, _be32(fake_cstr, fake_vtbl)),
                TraceMemPatch(fake_vtbl + 28, _be32(vtbl_fn)),
                TraceMemPatch(fake_cstr, b"UserA\x00"),
                TraceMemPatch(pdef, _be32(n_up)),
                TraceMemPatch(ubin, hdr + lp_bytes + up_bytes + sorted_bytes + calls_bytes + cont_bytes),
                TraceMemPatch(ubin + trig_off, slots + acts + atrigs + props + ptrigs + always),
            ],
            calls=vtbl_mocks + _dump_mocks(line_count, linked),
        )

    yield build_ubin(odd_calls=True)
    yield build_ubin(odd_calls=False)


def _rear_cases(linked):
    common = 0x88004000
    accessor = 0x88004100
    rom_hdr = 0x88004140
    bin_hdr = 0x880041A0
    cond_tbl = 0x88004200
    name_tbl = 0x88004224
    heap = 0x88004300
    alloc_buf = 0x88004400

    def build_rear(use_rom_hdr, cond_bytes, name_bytes, name_size, data_size):
        name_pos = data_size - name_size
        cond_end = cond_tbl + len(cond_bytes)
        common_bytes = b"\x00" * 0x44 + _be32(cond_tbl, 0, cond_end)
        acc_bytes = _be32(rom_hdr if use_rom_hdr else 0, bin_hdr, 0)

        # Count dump lines: header, cond fields, blank, name header, {buf}?, blank
        line_count = 4 + (1 if name_size != 0 else 0)
        off = 0
        while off < len(cond_bytes):
            ctype = struct.unpack_from(">I", cond_bytes, off)[0]
            if ctype == 0:
                line_count += 7
                off += 20
            elif ctype <= 2:
                line_count += 2
                off += 8
            else:
                break

        calls = _dump_mocks(line_count - (2 if name_size != 0 else 0), linked)
        if name_size != 0:
            calls.extend(
                [
                    TraceCallMock(target=0x0308E5B4, ret_r3=alloc_buf),
                    TraceCallMock(
                        target=0x04004FD0,
                        ret_r3=0,
                        out_writes=[TraceOutWrite(0, 0, 0, name_bytes)],
                    ),
                ]
            )
            calls.extend(_dump_mocks(1, linked))
            calls.append(TraceCallMock(target=0x0308E6D4, ret_r3=0))
            calls.extend(_dump_mocks(1, linked))

        return TraceCase(
            0x03BA5DF4,
            [common, accessor, data_size, heap, 1, 0],
            mem_patches=[
                TraceMemPatch(common, common_bytes),
                TraceMemPatch(accessor, acc_bytes),
                TraceMemPatch(rom_hdr + 0x44, _be32(name_pos)),
                TraceMemPatch(bin_hdr + 0x40, _be32(name_pos)),
                TraceMemPatch(cond_tbl, cond_bytes),
                TraceMemPatch(cond_end, name_bytes),
            ],
            calls=calls,
        )

    conds = (
        struct.pack(">IIIIhBB", 0, 1, 2, 3, -5, 1, 0)
        + struct.pack(">If", 1, 0.5)
        + struct.pack(">If", 2, 1.25)
    )
    yield build_rear(True, conds, b"aa\x00bb\x00cc\x00", 9, 0x109)
    yield build_rear(False, b"", b"z", 1, 0x101)
    yield build_rear(True, b"", b"", 0, 0x100)


def _solve_common_cases():
    common = 0x88005000
    curves = 0x88005100
    sys_obj = 0x88005200
    s0, s1, s2, s3 = 0x88005300, 0x88005320, 0x88005340, 0x88005360

    crv_bytes = (
        struct.pack(">HHHHIihH", 0, 1, 0, 1, s0, 0, -1, 0)
        + struct.pack(">HHHHIihH", 1, 1, 0, 1, s1, 0, -1, 0)
        + struct.pack(">HHHHIihH", 2, 1, 0, 1, s2, 0, 2, 0)
        + struct.pack(">HHHHIihH", 3, 1, 0, 0, s3, 0, -1, 0)
    )
    yield TraceCase(
        0x03BA6AF4,
        [common, sys_obj],
        mem_patches=[
            TraceMemPatch(common + 0x1C, _be32(4)),
            TraceMemPatch(common + 0x3C, _be32(curves)),
            TraceMemPatch(curves, crv_bytes),
            TraceMemPatch(s0, b"GlobalA\x00"),
            TraceMemPatch(s1, b"MissingB\x00"),
            TraceMemPatch(s2, b"SolvedC\x00"),
            TraceMemPatch(s3, b"LocalD\x00"),
        ],
        calls=[
            TraceCallMock(target=0x03B9B7F0, ret_r3=3),
            TraceCallMock(target=0x03B9B7F0, ret_r3=0xFFFFFFFF),
            TraceCallMock(target=0x03B9CB08, ret_r3=0),
        ],
    )
    yield TraceCase(
        0x03BA6AF4,
        [common, sys_obj],
        mem_patches=[
            TraceMemPatch(common + 0x1C, _be32(0)),
            TraceMemPatch(common + 0x3C, _be32(curves)),
        ],
        calls=[],
    )


def _dump_rom_cases(linked):
    hdr = 0x88006000
    common = 0x88006100
    accessor = 0x88006200
    pdef = 0x88006240
    heap = 0x88006300
    hash_tbl = 0x88006400
    off_tbl = 0x88006420

    def build_rom(dump_flag, num_user):
        hdr_bytes = _be32(
            0x4B4E4C58,
            0x100,
            30,
            1,
            2,
            3,
            4,
            5,
            6,
            7,
            8,
            9,
            10,
            11,
            12,
            num_user,
            14,
            0x100,
        )
        common_bytes = b"\x00" * 0x54 + _be32(hash_tbl, off_tbl)
        # 25 lines before front + front + user bins + rear
        pre_lines = 24 + num_user
        front_calls = (
            _dump_mocks(20 if dump_flag else 28, linked)
            if linked
            else [TraceCallMock(target=0x03BA4A6C, ret_r3=0)]
        )
        user_calls = []
        if dump_flag:
            for _ in range(num_user):
                if linked:
                    user_calls.extend(_dump_mocks(29, linked))
                else:
                    user_calls.append(TraceCallMock(target=0x03BA5404, ret_r3=0))
        rear_calls = _dump_mocks(4, linked) if linked else [TraceCallMock(target=0x03BA5DF4, ret_r3=0)]
        calls = (
            _dump_mocks(2, linked)
            + [TraceCallMock(target=0x030B0E10, ret_r3=0)]
            + _dump_mocks(pre_lines - 2, linked)
            + front_calls
            + user_calls
            + rear_calls
        )
        patches = [
            TraceMemPatch(hdr, hdr_bytes),
            TraceMemPatch(common, common_bytes),
            TraceMemPatch(accessor, _be32(hdr, 0, 0x88006500, 0, 0, 0)),
            TraceMemPatch(pdef, _be32(0) + b"\x00" * 0x28 + _be32(0x40)),
            TraceMemPatch(hash_tbl, _be32(*([0x11111111, 0x22222222][:num_user]))),
            TraceMemPatch(off_tbl, _be32(*([0x0, 0x100][:num_user]))),
        ]
        if linked and dump_flag:
            for i in range(num_user):
                patches.append(TraceMemPatch(0x88006500 + i * 0x100, b"\x00" * 0x30))
        return TraceCase(
            0x03BA60A0,
            [hdr, common, accessor, pdef, heap, dump_flag, 0],
            mem_patches=patches,
            calls=calls,
        )

    yield build_rom(dump_flag=1, num_user=2)
    yield build_rom(dump_flag=0, num_user=1)
