import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def cases(linked=True):
    manager, primary, secondary = 0x88001000, 0x88002000, 0x88002004
    table, other, owner, vt, text = (
        0x88003000,
        0x88004000,
        0x88005000,
        0x88006000,
        0x88007000,
    )
    update = 0x04009000

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    def read(value, integer=False):
        target = 0x0320F9B4 if integer else 0x0320F994
        data = struct.pack(">i" if integer else ">B", value)
        return TraceCallMock(target, 1, out_writes=[TraceOutWrite(0, 1, 0, data)])

    state = [
        patch(0x1046D5B0, manager),
        patch(manager + 0x700, secondary, 0x01000000),
        patch(manager + 0x710, primary, 0),
        patch(manager + 0x740, 0x23),
        patch(primary, table, other),
        patch(table + 0xF4, 1),
    ]
    for integer in (False, True):
        entry = 0x02E146A4 if integer else 0x02E141CC
        value = -41 if integer else 1
        yield TraceCase(entry, [123, 0], mem_patches=[patch(0x1046D5B0, 0)])
        for alt in (0, 1):
            for handle, flags, version, valid in [
                (0x12345678, 0, 0x23, True),
                (0x23456789, 0x8000, 0x23, True),
                (0x23333333, 0x8000, 0x10, False),
                (0xFFFFFFFF, 0, 0x23, False),
                (0xFFFFFFFF, 0, 0xFF, True),
                (0, 0x8000, 0, True),
            ]:
                yield TraceCase(
                    entry,
                    [handle, alt],
                    mem_patches=state
                    + [patch(manager + 0x730, flags), patch(manager + 0x740, version)],
                    calls=[read(value, integer)] if valid else [],
                )

    def flag(value, integer=False):
        if linked:
            return read(value, integer)
        return TraceCallMock(0x02E146A4 if integer else 0x02E141CC, value)

    masks = [patch(owner + 0x58, 1, 2, 3, 4)]
    for initial in (0, 0xFFFFFFFF):
        for result in (0, 1):
            for entry, n in [(0x02E9498C, 3), (0x02E961D0, 2)]:
                calls = [TraceCallMock(0x02E930EC)] + [flag(result) for _ in range(n)]
                yield TraceCase(
                    entry,
                    [owner],
                    mem_patches=state + masks + [patch(owner + 0x2C, initial)],
                    calls=calls,
                )
    for entry in (0x02E9908C, 0x02E98F98):
        for mode in (0, 1):
            for enable, disable in [(1, 0), (1, 1), (0, 1)]:
                yield TraceCase(
                    entry,
                    [owner],
                    mem_patches=state
                    + [
                        patch(owner + 0x3C, vt, 1, mode, 2, mode),
                        patch(vt + 0xCC, update),
                    ],
                    calls=[
                        flag(enable, mode),
                        flag(disable, mode),
                        TraceCallMock(update),
                    ],
                )
    for first, second in [(0, 0), (1, 0), (0, 1)]:
        calls = [TraceCallMock(0x02B2E698, 0), flag(first)]
        if not first:
            calls.append(flag(second))
            if not second:
                calls.append(TraceCallMock(0x0378DA88, 0))
        yield TraceCase(
            0x02B2E6BC,
            [owner],
            mem_patches=state
            + [
                patch(owner + 0x5C, text, 0, text, 0, text),
                patch(owner + 0x188, 1, 2),
                TraceMemPatch(text, b"Prompt\0"),
            ],
            calls=calls,
        )
    yield from _placement_area_cases(linked)
    yield from _music_definition_cases(linked)
    yield from _trigger_param_cases(linked)
    yield from _wave8_player_action_cases(linked)


def _build_byaml_hash(entries):
    """Build a minimal big-endian BYAML v2 buffer with a single Hash root node.

    entries: list of (key_str, data_type, value), where data_type is one of:
      0xa0 (String -> value is str), 0xd0 (Bool -> bool), 0xd1 (Int -> int),
      0xd2 (Float -> float), 0xd3 (UInt -> int).
    """
    entries = sorted(entries, key=lambda e: e[0].encode("ascii"))
    keys = [e[0].encode("ascii") + b"\x00" for e in entries]
    strs = []
    str_idx = {}
    for _, dtype, val in entries:
        if dtype == 0xA0 and val not in str_idx:
            str_idx[val] = len(strs)
            strs.append(val.encode("ascii") + b"\x00")

    def build_str_table(items):
        count = len(items)
        hdr = struct.pack(">I", (0xC2 << 24) | count)
        off = 4 + (count + 1) * 4
        offsets = []
        body = bytearray()
        for item in items:
            offsets.append(off)
            body.extend(item)
            off += len(item)
        offsets.append(off)
        table = bytearray(hdr)
        for o in offsets:
            table.extend(struct.pack(">I", o))
        table.extend(body)
        while len(table) % 4:
            table.append(0)
        return bytes(table)

    key_table = build_str_table(keys)
    str_table = build_str_table(strs)
    key_table_off = 0x10
    str_table_off = key_table_off + len(key_table)
    root_off = str_table_off + len(str_table)

    root = bytearray(struct.pack(">I", (0xC1 << 24) | len(entries)))
    for i, (_, dtype, val) in enumerate(entries):
        if dtype == 0xA0:
            raw_val = str_idx[val]
        elif dtype == 0xD0:
            raw_val = 1 if val else 0
        elif dtype == 0xD1:
            raw_val = val & 0xFFFFFFFF
        elif dtype == 0xD2:
            raw_val = struct.unpack(">I", struct.pack(">f", val))[0]
        else:
            raw_val = val & 0xFFFFFFFF
        root.extend(struct.pack(">II", (i << 8) | dtype, raw_val))

    header = struct.pack(">HHIII", 0x4259, 2, key_table_off, str_table_off, root_off)
    return header + key_table + str_table + bytes(root), root_off


def _placement_area_cases(linked):
    entry = 0x030F2ED4
    mgr = 0x88010000
    name_ss = 0x88001000
    name_buf = 0x88001100
    obj_iter = 0x88001200
    byaml_base = 0x88040000
    links_arr_node = 0x88048000
    elem_byaml_base = 0x88049000
    vec_pool = 0x88002000
    str_pool = 0x88002200
    ss_vt = 0x10263910

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_u16(addr, val):
        return TraceMemPatch(addr, struct.pack(">H", val & 0xFFFF))

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    def pack_vec3(v):
        return struct.pack(">fff", v[0], v[1], v[2])

    def pack_srt(scale, rot, trans):
        return pack_vec3(scale) + pack_vec3(rot) + pack_vec3(trans)

    # Constant guest vectors and identity 3x4 matrix in BSS + pool for Vector3f::ctor mocks.
    vec_defs = [
        (1.0, 0.0, 0.0),
        (-1.0, 0.0, 0.0),
        (0.0, 1.0, 0.0),
        (0.0, -1.0, 0.0),
        (0.0, 0.0, 1.0),
        (0.0, 0.0, -1.0),
        (20.0, 0.0, 20.0),
    ]
    vec_addrs = [vec_pool + i * 12 for i in range(len(vec_defs))]
    ident_mtx = struct.pack(
        ">12f", 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0
    )
    ss_unique_name = str_pool + 0x00
    ss_load_opt = str_pool + 0x10
    ss_far_model = str_pool + 0x20
    cstr_load_opt = str_pool + 0x40
    cstr_other = str_pool + 0x50
    base_state = [
        TraceMemPatch(0x10549DD0, pack_vec3((0.0, 0.0, 0.0))),
        TraceMemPatch(0x10549E00, pack_vec3((1.0, 1.0, 1.0))),
        TraceMemPatch(0x10549864, ident_mtx),
        *[TraceMemPatch(a, pack_vec3(v)) for a, v in zip(vec_addrs, vec_defs)],
        p_u32(ss_unique_name, 0x1027E83C, ss_vt),
        p_u32(ss_load_opt, 0x1027E644, ss_vt),
        p_u32(ss_far_model, 0x1027E6DC, ss_vt),
        TraceMemPatch(cstr_load_opt, b"LoadOpt\x00"),
        TraceMemPatch(cstr_other, b"Other\x00"),
    ]

    def name_patches(text, direct_addr=None):
        if direct_addr is not None:
            return [p_u32(name_ss, direct_addr, ss_vt)]
        return [
            p_u32(name_ss, name_buf, ss_vt),
            TraceMemPatch(name_buf, text.encode("ascii") + b"\x00"),
        ]

    def assures(n):
        return [] if linked else [TraceCallMock(0x030B0C38) for _ in range(n)]

    def include_assures(text, sub):
        if linked:
            return []
        max_idx = len(text) - len(sub)
        if max_idx < 0:
            return assures(2)
        pos = text.find(sub)
        iters = (pos + 1) if pos >= 0 else (max_idx + 1)
        return assures(2 + 3 * iters)

    def mubin_bool(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420E1C, 0)]
        return [
            TraceCallMock(
                0x03420E1C, 1, out_writes=[TraceOutWrite(0, 1, 0, bytes([1 if val else 0]))]
            )
        ]

    def mubin_int(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420B1C, 0)]
        return [
            TraceCallMock(
                0x03420B1C, 1, out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">i", val))]
            )
        ]

    def mubin_u8(val):
        if linked:
            if val is None:
                return [TraceCallMock(0x03420900, 1), TraceCallMock(0x0342099C, 0)]
            return [
                TraceCallMock(0x03420900, 1),
                TraceCallMock(
                    0x0342099C, 1, out_writes=[TraceOutWrite(0, 1, 0, bytes([val & 0xFF]))]
                ),
            ]
        if val is None:
            return [TraceCallMock(0x03420A3C, 0)]
        return [
            TraceCallMock(
                0x03420A3C, 1, out_writes=[TraceOutWrite(0, 1, 0, bytes([val & 0xFF]))]
            )
        ]

    def mubin_float(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420D1C, 0)]
        return [
            TraceCallMock(
                0x03420D1C, 1, out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">f", val))]
            )
        ]

    def mubin_uint(val):
        if linked:
            return [TraceCallMock(0x03420900, 1)]
        if val is None:
            return [TraceCallMock(0x03420C1C, 0)]
        return [
            TraceCallMock(
                0x03420C1C, 1, out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", val))]
            )
        ]

    # 1. AreaCulling_InnerHide: all 13 CullingOption cases + out-of-range, special area, margins, clamps.
    inner_configs = [
        # (culling_opt, hide, connect, room, count, init_params, scale, trans, margins, direct)
        (0, True, False, 5, 0, 0xFFFF, (12.0, 4.0, 6.0), (1.0, 2.0, 3.0), None, True),
        (1, False, True, None, 1, 0xFFFF, (4.0, 14.0, 6.0), (-440.0, 2.0, -1034.0), None, False),
        (2, True, None, 7, 512, 0xFFFF, (4.0, 6.0, 16.0), (-436.0, 2.0, -1034.0), None, False),
        (3, False, False, 2, 0, 0x0000, (2.0, 3.0, 1.0), (-438.0, 2.0, -1036.0), None, False),
        (4, True, True, 3, 0, 0xFFFF, (10.0, 5.0, 2.0), (-438.0, 2.0, -1032.0), None, False),
        (5, False, True, 4, 0, 0xFFFF, (3.0, 2.0, 1.0), (-438.0, 5.0, -1034.0), None, False),
        (
            6,
            True,
            False,
            6,
            0,
            0xFFFF,
            (8.0, 12.0, 10.0),
            (-438.0, 5.0, -1034.0),
            (1.5, 2.5, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5, 10.5, 11.5, 12.5),
            False,
        ),
        (
            7,
            True,
            True,
            8,
            0,
            0x0000,
            (5.0, 2.0, 9.0),
            (10.0, 20.0, 30.0),
            (0.0, -2.0, 1.0, -3.0, 2.0, -4.0, 0.0, -5.0, 3.0, -6.0, 4.0, -7.0),
            False,
        ),
        (8, False, False, 9, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (9, True, False, 10, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (10, False, True, 11, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (11, True, True, 12, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (12, False, False, 13, 0, 0xFFFF, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (13, True, False, 14, 0, 0xABCD, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
        (-1, False, True, 15, 0, 0x5678, (6.0, 6.0, 6.0), (0.0, 0.0, 0.0), None, False),
    ]
    margin_keys = [
        "CalcMarginXPlus",
        "CalcMarginXMinus",
        "CalcMarginYPlus",
        "CalcMarginYMinus",
        "CalcMarginZPlus",
        "CalcMarginZMinus",
        "LoadMarginXPlus",
        "LoadMarginXMinus",
        "LoadMarginYPlus",
        "LoadMarginYMinus",
        "LoadMarginZPlus",
        "LoadMarginZMinus",
    ]
    for (
        copt,
        hide,
        conn,
        room,
        cnt,
        init_p,
        scale,
        trans,
        margins,
        direct,
    ) in inner_configs:
        b_entries = []
        if hide is not None:
            b_entries.append(("HideOutSide", 0xD0, hide))
        if copt is not None:
            b_entries.append(("CullingOption", 0xD1, copt))
        if conn is not None:
            b_entries.append(("IsConnectNeighborArea", 0xD0, conn))
        m_vals = margins if margins is not None else [None] * 12
        for k, v in zip(margin_keys, m_vals):
            if v is not None:
                b_entries.append((k, 0xD2, v))
        b_data, root_off = _build_byaml_hash(b_entries)
        area_idx = cnt if cnt < 512 else 0
        area_addr = mgr + 0x08 + area_idx * 0x14C
        patches = (
            base_state
            + name_patches("AreaCulling_InnerHide", 0x1027E6F0 if direct else None)
            + [
                p_u32(mgr + 0x29808, cnt),
                p_u16(area_addr + 0x148, init_p),
                p_u32(obj_iter, byaml_base, byaml_base + root_off),
                TraceMemPatch(byaml_base, b_data),
            ]
        )
        calls = (
            assures(3)
            + [
                TraceCallMock(
                    0x03421628,
                    out_writes=[TraceOutWrite(0, 1, 0, pack_srt(scale, (0.1, 0.2, 0.3), trans))],
                )
            ]
            + mubin_bool(hide)
            + mubin_int(copt)
            + mubin_bool(conn)
            + mubin_u8(room)
        )
        for v in m_vals:
            calls.extend(mubin_float(v))
        calls.append(TraceCallMock(0x020225B4))
        calls.extend(TraceCallMock(0x03C6FE08) for _ in range(24))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 2. AreaCulling_OuterNPCMementary: count <= 25, boundary 25, > 25, negative clamp.
    for npc_cnt in (0, 25, 26, -1):
        patches = (
            base_state
            + name_patches("AreaCulling_OuterNPCMementary")
            + [p_u32(0x1046CA60, npc_cnt)]
        )
        calls = assures(6)
        if npc_cnt <= 25:
            calls.append(
                TraceCallMock(
                    0x03421628,
                    out_writes=[
                        TraceOutWrite(
                            0, 1, 0, pack_srt((7.5, 8.0, 9.0), (0.0, 0.0, 0.0), (1.0, 2.0, 3.0))
                        )
                    ],
                )
            )
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 3. AreaCulling_TwinsHide: Alpha, Omega, neither.
    for suffix, area_off in (
        ("AreaCulling_TwinsHide_Alpha", 0x2980C),
        ("AreaCulling_TwinsHide_Omega", 0x29958),
        ("AreaCulling_TwinsHide_Other", None),
    ):
        patches = base_state + name_patches(suffix) + [p_u8(0x1054B028, 0x05)]
        calls = (
            assures(6)
            + include_assures(suffix, "AreaCulling_TwinsHide")
            + include_assures(suffix, "Alpha")
        )
        if area_off != 0x2980C:
            calls += include_assures(suffix, "Omega")
            if not linked:
                calls.append(TraceCallMock(0x030FE29C))
        if area_off is not None:
            area_addr = mgr + area_off
            calls.append(TraceCallMock(0x030FF3E4))
            calls.append(
                TraceCallMock(
                    0x03421628,
                    out_writes=[
                        TraceOutWrite(
                            0, 1, 0, pack_srt((3.0, 4.0, 5.0), (0.1, 0.2, 0.3), (10.0, 20.0, 30.0))
                        )
                    ],
                )
            )
            calls.append(TraceCallMock(0x030FE80C))
            for i in range(6):
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + i * 12))
                calls.append(TraceCallMock(0x030FE80C))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + i * 12))
                calls.append(TraceCallMock(0x030FE80C))
                calls.append(TraceCallMock(0x030FE80C))
            if not linked:
                calls.append(TraceCallMock(0x030FF468, area_addr + 5 * 12))
                calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + 1 * 12))
                calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + 3 * 12))
            for ax_off in (0x90, 0xD8):
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[0]))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[1]))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + ax_off + 1 * 12))
                calls.append(TraceCallMock(0x030FE80C))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[2]))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[3]))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + ax_off + 5 * 12))
                calls.append(TraceCallMock(0x030FE80C))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[4]))
                calls.append(TraceCallMock(0x030FE6DC, vec_addrs[5]))
                calls.append(TraceCallMock(0x030FE80C))
            calls.append(TraceCallMock(0x020225B4))
            for i in range(6):
                calls.append(TraceCallMock(0x03C6FE08))
                calls.append(TraceCallMock(0x030FE920))
                calls.append(TraceCallMock(0x030FE888))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + 0x48 + i * 12))
                calls.append(TraceCallMock(0x030FE920))
                calls.append(TraceCallMock(0x03C6FE08))
                if not linked:
                    calls.append(TraceCallMock(0x030FF468, area_addr + 0xD8 + i * 12))
                calls.append(TraceCallMock(0x030FE888))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 4. AreaCulling_JudgeArea: no LinksToObj, mixed entries, and 9 entries (clamping parent_ids).
    for j_cnt, link_entries in (
        (0, None),
        (1, [(True, 0x11223344), (True, None), (False, None)]),
        (16, [(True, 0xA000 + i) for i in range(9)]),
    ):
        j_name = "AreaCulling_JudgeArea"
        patches = (
            base_state
            + name_patches(j_name)
            + [p_u32(mgr + 0x2A21C, j_cnt)]
        )
        calls = assures(6) + include_assures(j_name, "AreaCulling_TwinsHide")
        if not linked:
            calls.append(TraceCallMock(0x030FE4BC, 1))
        calls.append(TraceCallMock(0x030FF3E4))
        calls.append(
            TraceCallMock(
                0x03421628,
                out_writes=[
                    TraceOutWrite(
                        0, 1, 0, pack_srt((2.0, 3.0, 4.0), (0.0, 0.0, 0.0), (10.0, 20.0, 30.0))
                    )
                ],
            )
        )
        calls.append(
            TraceCallMock(
                0x030FE898,
                out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((12.0, 23.0, 34.0)))],
            )
        )
        if not linked:
            calls.append(TraceCallMock(0x03420860))
        if link_entries is None:
            if linked:
                calls.extend([TraceCallMock(0x03420900, 1), TraceCallMock(0x0396C2BC, 0)])
            else:
                calls.append(TraceCallMock(0x03421020, 0))
        else:
            patches.append(p_u32(links_arr_node, (0xC0 << 24) | len(link_entries)))
            if linked:
                calls.extend(
                    [
                        TraceCallMock(0x03420900, 1),
                        TraceCallMock(
                            0x0396C2BC,
                            1,
                            out_writes=[
                                TraceOutWrite(
                                    0, 1, 0, struct.pack(">II", byaml_base, links_arr_node)
                                )
                            ],
                        ),
                    ]
                )
            else:
                calls.append(TraceCallMock(0x03421020, 1))
            for idx, (iter_ok, hash_val) in enumerate(link_entries):
                if not linked:
                    calls.append(TraceCallMock(0x03421120, len(link_entries)))
                    calls.append(TraceCallMock(0x03420860))
                if iter_ok:
                    e_addr = elem_byaml_base + idx * 0x100
                    e_entries = (
                        [("DestUnitHashId", 0xD3, hash_val)] if hash_val is not None else []
                    )
                    e_data, e_root = _build_byaml_hash(e_entries)
                    patches.append(TraceMemPatch(e_addr, e_data))
                    if linked:
                        calls.append(
                            TraceCallMock(
                                0x0396C904,
                                1,
                                out_writes=[
                                    TraceOutWrite(0, 1, 0, struct.pack(">II", e_addr, e_root + e_addr))
                                ],
                            )
                        )
                    else:
                        calls.append(TraceCallMock(0x0342101C, 1))
                    calls.extend(mubin_uint(hash_val))
                else:
                    calls.append(TraceCallMock(0x0396C904 if linked else 0x0342101C, 0))
            if not linked:
                calls.append(TraceCallMock(0x03421120, len(link_entries)))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 5. AreaCulling_ (GeneralArea): LoadOpt (normal + opt clamp), non-LoadOpt, missing UniqueName + gen clamp.
    for g_cnt, opt_cnt, j_cnt, uname, hash_id in (
        (0, 1, 0, "LoadOpt", 0x12345678),
        (2, 4, 0, "LoadOpt", 0x22334455),
        (3, 0, 2, "Other", 0x33445566),
        (64, 0, 16, None, 0x44556677),
    ):
        g_name = "AreaCulling_InnerOn"
        b_entries = [("HashId", 0xD3, hash_id)]
        if uname is not None:
            b_entries.append(("UniqueName", 0xA0, uname))
        b_data, root_off = _build_byaml_hash(b_entries)
        patches = (
            base_state
            + name_patches(g_name)
            + [
                p_u32(mgr + 0x2AA64, g_cnt),
                p_u32(mgr + 0x2AAE8, opt_cnt),
                p_u32(mgr + 0x2A21C, j_cnt),
                p_u32(obj_iter, byaml_base, byaml_base + root_off),
                TraceMemPatch(byaml_base, b_data),
            ]
        )
        calls = assures(6) + include_assures(g_name, "AreaCulling_TwinsHide")
        if not linked:
            calls.append(TraceCallMock(0x030FE4BC, 0))
        calls.append(TraceCallMock(0x030FE300, 1))
        calls.append(
            TraceCallMock(
                0x03421628,
                out_writes=[
                    TraceOutWrite(
                        0, 1, 0, pack_srt((2.0, 3.0, 4.0), (0.0, 0.0, 0.0), (10.0, 20.0, 30.0))
                    )
                ],
            )
        )
        calls.append(
            TraceCallMock(
                0x030FE8DC,
                out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((8.0, 17.0, 26.0)))],
            )
        )
        calls.append(TraceCallMock(0x030FEA58))
        calls.extend(mubin_uint(hash_id))
        if not linked:
            calls.append(TraceCallMock(0x030FE2B0, ss_unique_name))
        if linked:
            calls.append(TraceCallMock(0x03420900, 1))
        else:
            if uname is None:
                calls.append(TraceCallMock(0x03420F1C, 0))
            else:
                str_addr = cstr_load_opt if uname == "LoadOpt" else cstr_other
                calls.append(
                    TraceCallMock(
                        0x03420F1C,
                        1,
                        out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", str_addr))],
                    )
                )
        if uname is not None and not linked:
            calls.append(TraceCallMock(0x030FE2B0, ss_load_opt))
            calls.append(TraceCallMock(0x030FE4BC, 1 if uname == "LoadOpt" else 0))
        if uname == "LoadOpt":
            calls.append(TraceCallMock(0x030FE5A4))
        else:
            if not linked:
                j_slot = mgr + 0x29C5C + (j_cnt * 92 if j_cnt < 16 else 0)
                calls.append(TraceCallMock(0x030FF3D0, j_slot))
            calls.append(TraceCallMock(0x030FE6DC, vec_addrs[6]))
            calls.append(
                TraceCallMock(
                    0x030FE8DC,
                    out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((-12.0, 17.0, 6.0)))],
                )
            )
            calls.append(TraceCallMock(0x030FE6DC, vec_addrs[6]))
            calls.append(
                TraceCallMock(
                    0x030FE898,
                    out_writes=[TraceOutWrite(0, 0, 0, pack_vec3((32.0, 23.0, 54.0)))],
                )
            )
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)

    # 6. FarModelCullingArea (normal + clamp) and default return false.
    for f_name, f_cnt, matched in (
        ("FarModelCullingArea", 0, True),
        ("FarModelCullingArea", 3, True),
        ("FarModelCullingArea", 128, True),
        ("UnrelatedArea", 0, False),
    ):
        patches = base_state + name_patches(f_name) + [p_u32(mgr + 0x2CAF0, f_cnt)]
        calls = assures(6) + include_assures(f_name, "AreaCulling_TwinsHide")
        if not linked:
            calls.append(TraceCallMock(0x030FE4BC, 0))
        calls.append(TraceCallMock(0x030FE300, 0))
        if not linked:
            calls.append(TraceCallMock(0x030FE2B0, ss_far_model))
            calls.append(TraceCallMock(0x030FE4BC, 1 if matched else 0))
        if matched:
            calls.append(TraceCallMock(0x030FF3E4))
            calls.append(
                TraceCallMock(
                    0x03421628,
                    out_writes=[
                        TraceOutWrite(
                            0, 1, 0, pack_srt((2.0, 3.0, 4.0), (0.5, 0.6, 0.7), (10.0, 20.0, 30.0))
                        )
                    ],
                )
            )
            calls.append(TraceCallMock(0x030B0E10))
        yield TraceCase(entry, [mgr, name_ss, obj_iter], mem_patches=patches, calls=calls)


def _music_definition_cases(linked):
    entry = 0x03539E28
    self_obj = 0x88000000
    param_io_vtbl = 0x88000400
    arc_base = 0x88001000
    arc_ptr_holder = 0x88001080
    root_addr = arc_base + 0x70
    sub_lists_base = root_addr + 0x80
    heap = 0x88002000
    heap_vtbl = 0x88002100
    heap_mgr = 0x88002200
    thread_mgr = 0x88002300
    data_ptr = 0x88002400
    music_buf = 0x88004000
    cat_buf = 0x88005000
    fmt_ss = 0x88006000
    fmt_txt = 0x88006020
    event_bgm_txt = 0x88006100
    event_bgm_copy = 0x88006120
    other_txt = 0x88006140
    apply_fn = 0x50000100
    alloc_fn = 0x50000200
    ss_vt = 0x10263910

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_u16(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "H", *[v & 0xFFFF for v in vals])
        )

    def calc_hash_mocks():
        return [] if linked else [TraceCallMock(0x030B0C38), TraceCallMock(0x030C5D30, 0x12345678)]

    def param_ctor_mocks(n=1):
        if linked:
            return []
        return calc_hash_mocks() * n

    def init_node_mocks(n=1):
        if linked:
            return []
        return (calc_hash_mocks() + [TraceCallMock(0x03AD4F2C)]) * n

    def fmt_add_obj_mocks():
        if linked:
            return [TraceCallMock(0x030B0DF8)]
        return [TraceCallMock(0x0353B010, fmt_ss)] + calc_hash_mocks()

    def base_patches(num_music=2, num_cats=2, pre_music=0, pre_cats=0):
        patches = [
            TraceMemPatch(self_obj, b"\x00" * 0x1FC),
            p_u32(self_obj + 0x34, param_io_vtbl),
            p_u32(param_io_vtbl + 0x54, apply_fn),
            p_u32(heap + 0x0C, heap_vtbl),
            p_u32(heap_vtbl + 0x34, alloc_fn),
            p_u32(0x1046C8B0, heap_mgr),
            p_u32(heap_mgr + 0x04, heap),
            p_u32(0x1046C920, thread_mgr),
            p_u32(thread_mgr + 0x60, 3),
            p_u32(arc_base + 0x14, 0x40),
            p_u32(arc_ptr_holder, arc_base),
            p_u16(root_addr + 0x06, (sub_lists_base - root_addr) >> 2),
            p_u32(sub_lists_base + 0x00, 0x11111111, 0, (num_music & 0xFFFF) << 16),
            p_u32(sub_lists_base + 0x0C, 0x22222222, 0, (num_cats & 0xFFFF) << 16),
            p_u32(fmt_ss, fmt_txt, ss_vt),
            TraceMemPatch(fmt_txt, b"MusicDefine_0\x00"),
            p_u32(0x105560C0, event_bgm_txt, ss_vt),
            TraceMemPatch(event_bgm_txt, b"EventBgm\x00"),
            TraceMemPatch(event_bgm_copy, b"EventBgm\x00"),
            TraceMemPatch(other_txt, b"EventX\x00"),
        ]
        if pre_music > 0:
            patches.append(p_u32(self_obj + 0x1A0, pre_music, music_buf))
        if pre_cats > 0:
            patches.append(p_u32(self_obj + 0x1D0, pre_cats, cat_buf))
        return patches

    def arc_ctor_first():
        return TraceCallMock(
            0x03ADF318,
            ret_r3=0,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", arc_base))],
        )

    def arc_ctor_second():
        return TraceCallMock(
            0x03ADF318,
            ret_r3=arc_ptr_holder,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", arc_base))],
        )

    # 1. Both MusicDefines (2) and CategoryDefines (2), explicit heap, data != 0.
    calls = (
        [arc_ctor_first()]
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 0)]
        + [TraceCallMock(alloc_fn, music_buf)]
        + param_ctor_mocks(5 * 2)
        + (init_node_mocks(5) + fmt_add_obj_mocks()) * 2
        + calc_hash_mocks()
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 1)]
        + [TraceCallMock(alloc_fn, cat_buf)]
        + param_ctor_mocks(2 * 2)
        + (init_node_mocks(2) + fmt_add_obj_mocks()) * 2
        + calc_hash_mocks()
        + [arc_ctor_second(), TraceCallMock(apply_fn)]
        + ([] if linked else [TraceCallMock(0x030B0C38)] * (3 * 2))
    )
    yield TraceCase(
        entry, [self_obj, data_ptr, 0x100, heap], mem_patches=base_patches(2, 2), calls=calls
    )

    # 2. heap == 0 (getCurrentHeap path) + alloc returns 0 for both lists, data == 0.
    get_heap_mock = (
        [TraceCallMock(0x040050C0, 0)] if linked else [TraceCallMock(0x030AA1AC, heap)]
    )
    calls = (
        [arc_ctor_first()]
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 0)]
        + get_heap_mock
        + [TraceCallMock(alloc_fn, 0)]
        + calc_hash_mocks()
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 1)]
        + get_heap_mock
        + [TraceCallMock(alloc_fn, 0)]
        + calc_hash_mocks()
    )
    yield TraceCase(
        entry, [self_obj, 0, 0, 0], mem_patches=base_patches(1, 1), calls=calls
    )

    # 3. MusicDefines missing, CategoryDefines missing, pre-populated mMusicDefines to test
    #    EventBgm pointer-eq, byte-eq, and mismatch paths + data != 0.
    patches = base_patches(0, 0, pre_music=3) + [
        p_u32(music_buf + 0 * 0x78 + 0x20, event_bgm_txt, ss_vt),
        p_u32(music_buf + 1 * 0x78 + 0x20, event_bgm_copy, ss_vt),
        p_u32(music_buf + 2 * 0x78 + 0x20, other_txt, ss_vt),
    ]
    calls = (
        [arc_ctor_first()]
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 0xFFFFFFFF)]
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 0xFFFFFFFF)]
        + [arc_ctor_second(), TraceCallMock(apply_fn)]
        + ([] if linked else [TraceCallMock(0x030B0C38)] * (3 * 3))
    )
    yield TraceCase(entry, [self_obj, data_ptr, 0x100, heap], mem_patches=patches, calls=calls)

    # 4. Early return when MusicDefines has 0 objects.
    calls = [arc_ctor_first()] + calc_hash_mocks() + [TraceCallMock(0x03ADF278, 0)]
    yield TraceCase(
        entry, [self_obj, data_ptr, 0x100, heap], mem_patches=base_patches(0, 1), calls=calls
    )

    # 5. Early return when MusicDefines is missing and CategoryDefines has 0 objects.
    calls = (
        [arc_ctor_first()]
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 0xFFFFFFFF)]
        + calc_hash_mocks()
        + [TraceCallMock(0x03ADF278, 1)]
    )
    yield TraceCase(
        entry, [self_obj, data_ptr, 0x100, heap], mem_patches=base_patches(1, 0), calls=calls
    )


def _build_byaml_sold_out(uint_vals):
    """Build a minimal big-endian BYAML v2 with root Hash {"SoldOutFlags": [uint_vals...]}."""
    key_table = bytearray(struct.pack(">III", (0xC2 << 24) | 1, 12, 25))
    key_table.extend(b"SoldOutFlags\x00")
    while len(key_table) % 4:
        key_table.append(0)
    str_table = struct.pack(">II", (0xC2 << 24) | 0, 8)
    key_off = 0x10
    str_off = key_off + len(key_table)
    root_off = str_off + len(str_table)
    arr_off = root_off + 4 + 8
    root = struct.pack(">III", (0xC1 << 24) | 1, (0 << 8) | 0xC0, arr_off)
    n = len(uint_vals)
    arr = bytearray(struct.pack(">I", (0xC0 << 24) | n))
    arr.extend(bytes([0xD3] * n))
    while len(arr) % 4:
        arr.append(0)
    for v in uint_vals:
        arr.extend(struct.pack(">I", v & 0xFFFFFFFF))
    header = struct.pack(">HHIII", 0x4259, 2, key_off, str_off, root_off)
    return header + bytes(key_table) + str_table + root + bytes(arr), root_off, arr_off


def _build_byaml_shop_areas(areas, item_name=None):
    """Build a minimal big-endian BYAML v2 with {"Areas": [[x,z], ...], optional "Item": str}."""
    keys = ["Areas"] + (["Item"] if item_name is not None else [])
    strs = [item_name] if item_name is not None else []

    def build_str_tbl(items):
        cnt = len(items)
        hdr = struct.pack(">I", (0xC2 << 24) | cnt)
        off = 4 + (cnt + 1) * 4
        offs = []
        body = bytearray()
        for it in items:
            raw = it.encode("ascii") + b"\x00"
            offs.append(off)
            body.extend(raw)
            off += len(raw)
        offs.append(off)
        out = bytearray(hdr)
        for o in offs:
            out.extend(struct.pack(">I", o))
        out.extend(body)
        while len(out) % 4:
            out.append(0)
        return bytes(out)

    key_tbl = build_str_tbl(keys)
    str_tbl = build_str_tbl(strs)
    key_off = 0x10
    str_off = key_off + len(key_tbl)
    root_off = str_off + len(str_tbl)
    root_size = 4 + len(keys) * 8
    areas_arr_off = root_off + root_size
    n = len(areas)
    areas_hdr_pad = ((n + 3) // 4) * 4
    first_pair_off = areas_arr_off + 4 + areas_hdr_pad + n * 4

    root = bytearray(struct.pack(">I", (0xC1 << 24) | len(keys)))
    root.extend(struct.pack(">II", (0 << 8) | 0xC0, areas_arr_off))
    if item_name is not None:
        root.extend(struct.pack(">II", (1 << 8) | 0xA0, 0))

    areas_arr = bytearray(struct.pack(">I", (0xC0 << 24) | n))
    areas_arr.extend(bytes([0xC0] * n))
    while len(areas_arr) % 4:
        areas_arr.append(0)
    pair_nodes = bytearray()
    for i, (ax, az) in enumerate(areas):
        areas_arr.extend(struct.pack(">I", first_pair_off + i * 16))
        pair_nodes.extend(struct.pack(">I", (0xC0 << 24) | 2))
        pair_nodes.extend(bytes([0xD1, 0xD1, 0, 0]))
        pair_nodes.extend(struct.pack(">ii", ax, az))

    header = struct.pack(">HHIII", 0x4259, 2, key_off, str_off, root_off)
    pair_offs = [first_pair_off + i * 16 for i in range(len(areas))]
    return (
        header + key_tbl + str_tbl + bytes(root) + bytes(areas_arr) + bytes(pair_nodes),
        root_off,
        areas_arr_off,
        pair_offs,
    )


def _trigger_param_cases(linked):
    reset_entry = 0x0322D638
    shop_entry = 0x0322D294
    param_obj = 0x88000000
    policy_ptr = 0x88000400
    entries_buf = 0x88001000
    world_mgr = 0x88006000
    gdt_mgr = 0x88006400
    info_data = 0x88006C00
    flag_vtbl = 0x88007000
    flag_obj = 0x88007100
    sold_flag_1 = 0x88007140
    sold_flag_2 = 0x88007180
    arrow_str = 0x88007200
    is_shop_out = 0x88007240
    counts_buf_obj = 0x88007260
    counts_arr = 0x88007280
    byaml_item = 0x88010000
    byaml_dealer = 0x88011000
    byaml_sold_out = 0x88012000
    byaml_empty = 0x88013000
    byaml_areas_match = 0x88014000
    byaml_areas_miss = 0x88015000

    fn_get_hash = 0x50000300
    fn_is_init = 0x50000304

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    def pack_entry(ftype, rtype, idx):
        return struct.pack(">bbhi", ftype, rtype, 0, idx)

    def iter_write(base, root_off, arg_idx=1):
        return TraceOutWrite(0, arg_idx, 0, struct.pack(">II", base, base + root_off))

    item_data, item_root = _build_byaml_hash([("Item", 0xA0, "Obj_Arrow")])
    dealer_data, dealer_root = _build_byaml_hash([("Dealer", 0xA0, "ShopNPC")])
    sold_data, sold_root, sold_arr_off = _build_byaml_sold_out([0x11111111, 0x22222222, 0x33333333])
    empty_data, empty_root = _build_byaml_hash([])
    areas_match_data, areas_match_root, areas_match_arr, areas_match_pairs = (
        _build_byaml_shop_areas([(0, 0), (3, 0)])
    )
    areas_miss_data, areas_miss_root, areas_miss_arr, areas_miss_pairs = _build_byaml_shop_areas(
        [(0, 5)], item_name="Arrow"
    )

    def block_move_iter(base, node_off):
        return TraceCallMock(
            0x04004FD0,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">II", base, base + node_off))],
        )

    def block_move_noop():
        return TraceCallMock(0x04004FD0)

    common_patches = [
        p_u32(0x1046D5B0, gdt_mgr),
        p_u32(0x1046CD00, world_mgr),
        p_u32(0x1046CA84, info_data),
        p_u32(flag_vtbl + 0x14, fn_get_hash),
        p_u32(flag_vtbl + 0x4C, fn_is_init),
        p_u32(flag_obj, flag_vtbl),
        p_u32(sold_flag_1, flag_vtbl),
        p_u32(sold_flag_2, flag_vtbl),
        TraceMemPatch(arrow_str, b"Arrow\x00"),
        TraceMemPatch(byaml_item, item_data),
        TraceMemPatch(byaml_dealer, dealer_data),
        TraceMemPatch(byaml_sold_out, sold_data),
        TraceMemPatch(byaml_empty, empty_data),
        TraceMemPatch(byaml_areas_match, areas_match_data),
        TraceMemPatch(byaml_areas_miss, areas_miss_data),
        p_u32(counts_buf_obj, 6, counts_arr),
        p_u32(counts_arr, 5, 20, 10, 0, 0, 0),
    ]

    # --- resetFlagsAccordingToPolicy (0x0322D638) ---
    # 1. All 18 flag types (0..17), skip=1, policy without bit 3, plus skipped bits & invalid types.
    raw_entries = bytearray()
    raw_entries.extend(pack_entry(0, 0, 0))  # skipped by skip=1
    raw_entries.extend(pack_entry(0, 1, 1))  # bit 1 off -> continue
    for ft in range(9):
        raw_entries.extend(pack_entry(ft, 0, 10 + ft))
    for ft in range(9, 18):
        raw_entries.extend(pack_entry(ft, 2, 20 + ft))
    raw_entries.extend(pack_entry(18, 0, 99))  # > 17 -> default
    raw_entries.extend(pack_entry(-1, 0, 98))  # < 0 -> default
    raw_entries.extend(pack_entry(0, 32, 97))  # shift >= 32 -> continue
    raw_entries.extend(pack_entry(0, -1, 96))  # negative shift -> continue
    num_e = len(raw_entries) // 8

    scalar_resets = [
        0x0321C5B0,
        0x0321C674,
        0x0321D4E0,
        0x0321E34C,
        0x0321F1B8,
        0x03220024,
        0x03220E90,
        0x03221CFC,
        0x03222B68,
    ]
    array_pairs = [
        (0x032100A8, 0x03223B14),
        (0x032100EC, 0x03223BD8),
        (0x03210130, 0x03224AE4),
        (0x03210174, 0x032259F0),
        (0x032101B8, 0x032268FC),
        (0x032101FC, 0x03227808),
        (0x03210240, 0x03228714),
        (0x03210284, 0x03229620),
        (0x032102C8, 0x0322A52C),
    ]
    calls = [TraceCallMock(0x040050A8), TraceCallMock(0x040050A8)]
    for fn in scalar_resets:
        calls.append(TraceCallMock(fn, 1))
    for get_sz, rst_el in array_pairs:
        calls.append(
            TraceCallMock(get_sz, 1, out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">i", 2))])
        )
        calls.append(TraceCallMock(rst_el, 1))
        calls.append(TraceCallMock(rst_el, 1))
    yield TraceCase(
        reset_entry,
        [param_obj, policy_ptr, 1],
        mem_patches=common_patches
        + [
            p_u32(policy_ptr, 0x00000005),
            p_u8(0x1046E10C, 0),
            p_u32(param_obj + 0x1A8, num_e, entries_buf),
            TraceMemPatch(entries_buf, bytes(raw_entries)),
        ],
        calls=calls,
    )

    # 2. ResetAtMidnight (bit 3): Bool & S32 shop revival, SoldOutFlags loop, skip/non-skip/null/init.
    midnight_entries = b"".join(
        [
            pack_entry(0, 3, 1),  # Bool: shop item, NOT skipped, SoldOutFlags has 3 hashes
            pack_entry(0, 3, 2),  # Bool: shop item, SKIPPED (dealer in area)
            pack_entry(0, 3, 3),  # Bool: not a shop item
            pack_entry(0, 3, 4),  # Bool: flag == nullptr
            pack_entry(0, 3, 5),  # Bool: flag->isInitialValue() == true
            pack_entry(0, 3, 6),  # Bool: shop item, SoldOutInfo found but no SoldOutFlags key
            pack_entry(1, 3, 11),  # S32: shop item, SKIPPED
            pack_entry(1, 3, 12),  # S32: not skipped
            pack_entry(1, 3, 13),  # S32: flag == nullptr
            pack_entry(1, 3, 14),  # S32: flag->isInitialValue() == true
        ]
    )
    m_calls = [
        TraceCallMock(0x040050A8),
        TraceCallMock(0x040050A8),
        TraceCallMock(
            0x0339A888,
            out_writes=[
                TraceOutWrite(0, 1, 0, struct.pack(">i", 2)),
                TraceOutWrite(0, 2, 0, struct.pack(">i", 2)),
                TraceOutWrite(0, 3, 0, struct.pack(">i", 4)),
                TraceOutWrite(0, 4, 0, struct.pack(">i", 4)),
            ],
        ),
    ]
    for i in range(6):
        m_calls.append(TraceCallMock(0x03396084, arrow_str))
        m_calls.append(TraceCallMock(0x03392314, 10 + i))

    # Bool #1: shop item, not skipped -> SoldOutFlags (3 entries) -> resetBool(1)
    m_calls.extend(
        [
            TraceCallMock(0x0322D23C, flag_obj),
            TraceCallMock(fn_is_init, 0),
            TraceCallMock(fn_get_hash, 0xAAAA0001),
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_item, item_root)]),
            block_move_noop(),  # tryGetIterByKey("Areas") -> not found
            TraceCallMock(fn_get_hash, 0xAAAA0001),
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_sold_out, sold_root)]),
            block_move_iter(byaml_sold_out, sold_arr_off),  # tryGetIterByKey("SoldOutFlags")
            # k=0: found, not initial -> resetBool(77)
            TraceCallMock(
                0x0322D260,
                sold_flag_1,
                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">i", 77))],
            ),
            TraceCallMock(fn_is_init, 0),
            TraceCallMock(0x0321C5B0, 1),
            # k=1: found, initial -> skip resetBool
            TraceCallMock(
                0x0322D260,
                sold_flag_2,
                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">i", 88))],
            ),
            TraceCallMock(fn_is_init, 1),
            # k=2: null -> skip
            TraceCallMock(0x0322D260, 0),
            # final resetBool(1)
            TraceCallMock(0x0321C5B0, 1),
        ]
    )
    # Bool #2: shop item, SKIPPED (dealer at (-2000, 0, -1000) -> (3, 3) in [2..4, 2..4])
    m_calls.extend(
        [
            TraceCallMock(0x0322D23C, flag_obj),
            TraceCallMock(fn_is_init, 0),
            TraceCallMock(fn_get_hash, 0xAAAA0002),
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_dealer, dealer_root)]),
            block_move_noop(),  # tryGetIterByKey("Areas") -> not found
            TraceCallMock(
                0x03150DDC,
                1,
                out_writes=[TraceOutWrite(0, 2, 0, struct.pack(">fff", -2000.0, 0.0, -1000.0))],
            ),
        ]
    )
    # Bool #3: not shop item -> resetBool(3)
    m_calls.extend(
        [
            TraceCallMock(0x0322D23C, flag_obj),
            TraceCallMock(fn_is_init, 0),
            TraceCallMock(fn_get_hash, 0xAAAA0003),
            TraceCallMock(0x03204F74, 0),
            TraceCallMock(0x0321C5B0, 1),
        ]
    )
    # Bool #4: null -> resetBool(4)
    m_calls.extend([TraceCallMock(0x0322D23C, 0), TraceCallMock(0x0321C5B0, 1)])
    # Bool #5: initial -> resetBool(5)
    m_calls.extend(
        [TraceCallMock(0x0322D23C, flag_obj), TraceCallMock(fn_is_init, 1), TraceCallMock(0x0321C5B0, 1)]
    )
    # Bool #6: shop item, SoldOutInfo found with empty hash -> resetBool(6)
    m_calls.extend(
        [
            TraceCallMock(0x0322D23C, flag_obj),
            TraceCallMock(fn_is_init, 0),
            TraceCallMock(fn_get_hash, 0xAAAA0006),
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_item, item_root)]),
            block_move_noop(),  # tryGetIterByKey("Areas") -> not found
            TraceCallMock(fn_get_hash, 0xAAAA0006),
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_empty, empty_root)]),
            block_move_noop(),  # tryGetIterByKey("SoldOutFlags") -> not found
            TraceCallMock(0x0321C5B0, 1),
        ]
    )
    # S32 #1: skipped
    m_calls.extend(
        [
            TraceCallMock(0x0322D270, flag_obj),
            TraceCallMock(fn_is_init, 0),
            TraceCallMock(fn_get_hash, 0xBBBB0001),
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_dealer, dealer_root)]),
            block_move_noop(),  # tryGetIterByKey("Areas") -> not found
            TraceCallMock(
                0x03150DDC,
                1,
                out_writes=[TraceOutWrite(0, 2, 0, struct.pack(">fff", -2000.0, 0.0, -1000.0))],
            ),
        ]
    )
    # S32 #2: not skipped -> resetS32(12)
    m_calls.extend(
        [
            TraceCallMock(0x0322D270, flag_obj),
            TraceCallMock(fn_is_init, 0),
            TraceCallMock(fn_get_hash, 0xBBBB0002),
            TraceCallMock(0x03204F74, 0),
            TraceCallMock(0x0321C674, 1),
        ]
    )
    # S32 #3: null -> resetS32(13)
    m_calls.extend([TraceCallMock(0x0322D270, 0), TraceCallMock(0x0321C674, 1)])
    # S32 #4: initial -> resetS32(14)
    m_calls.extend(
        [TraceCallMock(0x0322D270, flag_obj), TraceCallMock(fn_is_init, 1), TraceCallMock(0x0321C674, 1)]
    )

    yield TraceCase(
        reset_entry,
        [param_obj, policy_ptr, 0],
        mem_patches=common_patches
        + [
            p_u32(policy_ptr, 0x00000008),
            p_u8(0x1046E10C, 1),
            p_u32(param_obj + 0x1A8, 10, entries_buf),
            TraceMemPatch(entries_buf, midnight_entries),
        ],
        calls=m_calls,
    )

    # 3. processed > 1024 early return (returns 1026 when skip=2 and 1030 no-op entries).
    many_entries = pack_entry(18, 0, 0) * 1030
    yield TraceCase(
        reset_entry,
        [param_obj, policy_ptr, 2],
        mem_patches=common_patches
        + [
            p_u32(policy_ptr, 0x00000001),
            p_u8(0x1046E10C, 0),
            p_u32(param_obj + 0x1A8, 1030, entries_buf),
            TraceMemPatch(entries_buf, many_entries),
        ],
        calls=[TraceCallMock(0x040050A8), TraceCallMock(0x040050A8)],
    )

    # 4. skip > num_entries clamp -> 0 iterations, returns 0.
    yield TraceCase(
        reset_entry,
        [param_obj, policy_ptr, 10],
        mem_patches=common_patches
        + [
            p_u32(policy_ptr, 0x00000001),
            p_u8(0x1046E10C, 0),
            p_u32(param_obj + 0x1A8, 3, entries_buf),
            TraceMemPatch(entries_buf, pack_entry(0, 0, 0) * 3),
        ],
        calls=[TraceCallMock(0x040050A8), TraceCallMock(0x040050A8)],
    )

    # --- shouldSkipRevivingShopItem (0x0322D294) ---
    # Note: 9th arg (max_z) is read from stack (0 by default), so use z=0 for in-range checks.
    # A. Areas present: skips area[0]=(0,0), matches area[1]=(3,0) in [2..4, 0..0] -> returns true.
    yield TraceCase(
        shop_entry,
        [param_obj, is_shop_out, 0x1234, 1, counts_buf_obj, 2, 0, 4],
        mem_patches=common_patches,
        calls=[
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_areas_match, areas_match_root)]),
            block_move_iter(byaml_areas_match, areas_match_arr),
            block_move_iter(byaml_areas_match, areas_match_pairs[0]),
            block_move_iter(byaml_areas_match, areas_match_pairs[1]),
        ],
    )
    # B. Areas miss (area=(0,5), range x=[2..4], z=[0..0]), Item Arrow tag matched:
    #    test max_num=15 (20>=15 -> true), max_num=25 (20<25 -> false), max_num=0 (<=0 -> false),
    #    type_idx=0xFFFFFFFF (invalid -> false), hasTag=0 (false).
    for has_tag, type_idx, max_num in (
        (1, 1, 15),
        (1, 1, 25),
        (1, 1, 0),
        (1, 0xFFFFFFFF, None),
        (0, None, None),
    ):
        s_calls = [
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_areas_miss, areas_miss_root)]),
            block_move_iter(byaml_areas_miss, areas_miss_arr),
            block_move_iter(byaml_areas_miss, areas_miss_pairs[0]),
            TraceCallMock(0x0310E844, has_tag),
        ]
        if has_tag:
            if not linked:
                s_calls.append(TraceCallMock(0x030B0FBC))
            s_calls.append(TraceCallMock(0x0339C5C4))
            s_calls.append(TraceCallMock(0x033960A8, type_idx))
            if max_num is not None:
                s_calls.append(TraceCallMock(0x0310D9D4, max_num))
        yield TraceCase(
            shop_entry,
            [param_obj, is_shop_out, 0x1234, 1, counts_buf_obj, 2, 0, 4],
            mem_patches=common_patches,
            calls=s_calls,
        )
    # C. Dealer clamping & failure:
    #    (-10000, 0, 10000) -> (0, 7) outside [2..4, 0..0] -> false
    #    (10000, 0, -10000) -> (9, 0) inside [8..9, 0..0] -> true
    #    getDealerPos returns 0 -> false
    for dealer_ret, pos, bounds in (
        (1, (-10000.0, 0.0, 10000.0), (2, 0, 4)),
        (1, (10000.0, 0.0, -10000.0), (8, 0, 9)),
        (0, (0.0, 0.0, 0.0), (0, 0, 9)),
    ):
        yield TraceCase(
            shop_entry,
            [param_obj, is_shop_out, 0x1234, 1, counts_buf_obj, *bounds],
            mem_patches=common_patches,
            calls=[
                TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_dealer, dealer_root)]),
                block_move_noop(),
                TraceCallMock(
                    0x03150DDC,
                    dealer_ret,
                    out_writes=[TraceOutWrite(0, 2, 0, struct.pack(">fff", *pos))],
                ),
            ],
        )
    # D. No Areas and no Dealer -> false; check_area=0 with Item & info_data=0 -> false.
    yield TraceCase(
        shop_entry,
        [param_obj, is_shop_out, 0x1234, 1, counts_buf_obj, 0, 0, 9],
        mem_patches=common_patches,
        calls=[
            TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_empty, empty_root)]),
            block_move_noop(),
        ],
    )
    yield TraceCase(
        shop_entry,
        [param_obj, is_shop_out, 0x1234, 0, counts_buf_obj, 0, 0, 9],
        mem_patches=common_patches + [p_u32(0x1046CA84, 0)],
        calls=[TraceCallMock(0x03204F74, 1, out_writes=[iter_write(byaml_item, item_root)])],
    )


def _wave8_player_action_cases(linked):
    yield from _player_self_camera_calc_cases(linked)
    yield from _player_talk_enter_cases(linked)
    yield from _player_talk_calc_cases(linked)
    yield from _player_action_climb_enter_cases(linked)
    yield from _player_action_climb_calc_cases(linked)
    yield from _player_action_climb_leave_cases(linked)


def _player_self_camera_calc_cases(linked):
    entry = 0x02CCA0E0
    action = 0x88001000
    actor = 0x88002000
    as_list = 0x88004000
    input_ctrl = 0x88004400
    equip_mgr = 0x88004800
    weapon = 0x88005000
    weapon_name = 0x88005400
    str_pool = 0x88006000
    actor_vtbl = 0x88008000
    weapon_vtbl = 0x88009000
    ss_vt = 0x10263910
    mode_names = 0x10523770
    deg_per_unit = 360.0 / (2**32)

    fn_equip_mgr = 0x04F20314
    fn_check_70c = 0x04F2070C
    fn_weapon_rtti = 0x04F3000C

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "f", *vals))

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    def assures(n):
        return [] if linked else [TraceCallMock(0x030B0C38) for _ in range(n)]

    def make_case(
        *,
        stick_len=0.5,
        prev_stick_len=0.0,
        raw_angle=0x40000000,
        wrapped_angle=0x40000000,
        cur_as_text="SelfCameraPause",
        cur_as_direct=False,
        pose_angle=90.0,
        pose_angle_b=270.0,
        btn13=1,
        has_right=1,
        has_bow=1,
        weapon_ptr=weapon,
        weapon_rtti=1,
        rtti_guard=1,
        check_70c=0,
        flag_12a8=0,
        flag_901=0,
        should_end=0,
        cur_mode="Swim",
        swim_mode="Swim",
        same_mode_ptr=False,
        flag_19b4=0,
        as_finished=0,
        as_state_ok=1,
    ):
        cur_as_ss = str_pool + 0x00
        cur_as_txt = str_pool + 0x20
        cur_mode_txt = str_pool + 0x60
        swim_mode_txt = str_pool + 0x80

        cur_as_ptr = 0x101D6FE8 if cur_as_direct else cur_as_txt
        swim_txt_ptr = cur_mode_txt if same_mode_ptr else swim_mode_txt

        patches = [
            p_u32(0x1058039C, struct.unpack(">I", struct.pack(">f", deg_per_unit))[0]),
            p_u32(0x10486440, rtti_guard),
            p_u32(0x104864A4, 0x101D6F80 if rtti_guard else 0),
            p_u32(action, actor),
            p_u32(actor + 0xE8, actor_vtbl),
            p_u32(actor + 0x394, as_list),
            p_u32(actor + 0x1298, input_ctrl),
            p_u32(actor + 0x169C, raw_angle),
            p_u32(actor + 0x19B4, flag_19b4),
            p_f32(actor + 0x1AC4, stick_len, prev_stick_len),
            p_u8(actor + 0x901, flag_901),
            p_u8(actor + 0x12A8, flag_12a8),
            p_u32(actor + 0x91C, cur_mode_txt, ss_vt),
            p_u32(mode_names + 24, swim_txt_ptr, ss_vt),
            p_u32(actor_vtbl + 0x314, fn_equip_mgr),
            p_u32(actor_vtbl + 0x70C, fn_check_70c),
            p_u32(weapon + 0xE8, weapon_vtbl),
            p_u32(weapon_vtbl + 0x0C, fn_weapon_rtti),
            p_u32(cur_as_ss, cur_as_ptr, ss_vt),
            TraceMemPatch(cur_as_txt, cur_as_text.encode("ascii") + b"\x00"),
            TraceMemPatch(cur_mode_txt, cur_mode.encode("ascii") + b"\x00"),
            TraceMemPatch(swim_mode_txt, swim_mode.encode("ascii") + b"\x00"),
        ]

        calls = [TraceCallMock(0x02D4DB2C)]

        def append_clear():
            calls.append(TraceCallMock(0x02D97C40))
            calls.append(TraceCallMock(0x0370EE34))

        def append_right_weapon(clear_if_unheld):
            calls.append(TraceCallMock(0x02DE4280, btn13))
            if btn13:
                calls.append(TraceCallMock(0x02DA2328, has_right))
            if btn13 and has_right:
                calls.append(TraceCallMock(0x02D9B938))
                if not linked:
                    calls.append(TraceCallMock(0x02DA588C, 0))
                calls.append(TraceCallMock(fn_equip_mgr, equip_mgr))
                calls.append(TraceCallMock(0x033BCCD8, weapon_ptr))
                if weapon_ptr != 0:
                    calls.append(TraceCallMock(fn_weapon_rtti, weapon_rtti))
                    if weapon_rtti:
                        calls.append(TraceCallMock(0x03798BF0, weapon_name))
                        calls.append(TraceCallMock(0x0370EE34))
            elif clear_if_unheld:
                append_clear()

        def append_bow(clear_if_unheld):
            calls.append(TraceCallMock(0x02DE4280, btn13))
            if btn13:
                calls.append(TraceCallMock(0x02D89C14, has_bow))
            if btn13 and has_bow:
                calls.append(TraceCallMock(0x02D9B938))
                calls.append(TraceCallMock(0x0370EE34))
            elif clear_if_unheld:
                append_clear()

        def append_directional(clear_if_unheld):
            calls.append(TraceCallMock(0x037CD5AC, wrapped_angle & 0xFFFFFFFF))
            signed_w = wrapped_angle - (1 << 32) if wrapped_angle >= (1 << 31) else wrapped_angle
            abs_deg = abs(float(signed_w) * deg_per_unit)
            calls.append(TraceCallMock(0x03713060))
            if abs_deg < 45.0 or abs_deg > 135.0:
                if clear_if_unheld:
                    append_clear()
            elif (raw_angle & 0xFFFFFFFF) < 0x80000000:
                append_right_weapon(clear_if_unheld)
            else:
                append_bow(clear_if_unheld)

        if stick_len > 0.05:
            append_directional(True)
        else:
            calls.append(TraceCallMock(0x0370E458, cur_as_ss))
            calls.extend(assures(3))
            if cur_as_direct or cur_as_text == "SelfCameraPause":
                calls.append(TraceCallMock(0x03712F44, ret_f1=pose_angle))
                if pose_angle == 90.0:
                    append_right_weapon(True)
                else:
                    calls.append(TraceCallMock(0x03712F44, ret_f1=pose_angle_b))
                    if pose_angle_b == 270.0:
                        append_bow(True)

        calls.append(TraceCallMock(fn_check_70c, check_70c))
        if check_70c == 0 and flag_12a8 != 0 and stick_len > 0.05 and not (prev_stick_len > 0.05):
            if flag_901 != 0:
                calls.append(TraceCallMock(0x02CCA05C))
            append_clear()
            if stick_len > 0.05:
                append_directional(False)
            calls.append(TraceCallMock(0x02D4AD40))

        calls.append(TraceCallMock(0x02D96720))
        calls.append(TraceCallMock(0x02D97270))
        calls.append(TraceCallMock(0x02D95CC8, should_end))
        if should_end and not linked:
            calls.append(TraceCallMock(0x030EA2CC))

        if not linked:
            calls.append(TraceCallMock(0x02D331B4, mode_names + 24))
        calls.extend(assures(3))
        if same_mode_ptr or cur_mode == swim_mode:
            calls.append(TraceCallMock(0x02D8BA7C))
            if flag_19b4 != 0 and not linked:
                calls.append(TraceCallMock(0x030EA2CC))

        calls.append(TraceCallMock(0x0370E3BC, as_finished))
        if as_finished == 0:
            calls.append(TraceCallMock(0x03712D8C, as_state_ok))
        calls.append(TraceCallMock(0x02D6B514))

        return TraceCase(entry, [action], mem_patches=patches, calls=calls)

    # Stick active: 0 deg, 180 deg, 90 deg (all weapon subpaths), 270 deg (all bow subpaths),
    # plus middle pause transition with flag_901=0/1 and tail variations.
    yield make_case(
        stick_len=0.5, raw_angle=0, wrapped_angle=0, check_70c=1, should_end=1, cur_mode="Normal"
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x70000000,
        wrapped_angle=0x70000000,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.5,
        same_mode_ptr=True,
        flag_19b4=1,
        as_finished=0,
        as_state_ok=0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x70000000,
        wrapped_angle=0x70000000,
        check_70c=0,
        flag_12a8=0,
        as_finished=1,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x40000000,
        wrapped_angle=0x40000000,
        btn13=0,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
        flag_901=1,
        as_state_ok=0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x40000000,
        wrapped_angle=0x40000000,
        btn13=1,
        has_right=0,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
        flag_901=0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x40000000,
        wrapped_angle=0x40000000,
        btn13=1,
        has_right=1,
        weapon_ptr=0,
        rtti_guard=0,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x40000000,
        wrapped_angle=0x40000000,
        btn13=1,
        has_right=1,
        weapon_ptr=weapon,
        weapon_rtti=0,
        rtti_guard=1,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x40000000,
        wrapped_angle=0x40000000,
        btn13=1,
        has_right=1,
        weapon_ptr=weapon,
        weapon_rtti=1,
        rtti_guard=0,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
        flag_901=1,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0xC0000000,
        wrapped_angle=-0x40000000,
        btn13=0,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0xC0000000,
        wrapped_angle=-0x40000000,
        btn13=1,
        has_bow=0,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0xC0000000,
        wrapped_angle=-0x40000000,
        btn13=1,
        has_bow=1,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0,
        wrapped_angle=0,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
    )
    yield make_case(
        stick_len=0.5,
        raw_angle=0x70000000,
        wrapped_angle=0x70000000,
        check_70c=0,
        flag_12a8=1,
        prev_stick_len=0.0,
    )

    yield make_case(
        stick_len=0.5,
        raw_angle=0x80000000,
        wrapped_angle=0x40000000,
        btn13=1,
        has_bow=1,
        check_70c=1,
        cur_mode="Swam",
    )
    # Stick inactive: SelfCameraPause check and pose_angle branches (90, 270, other).
    yield make_case(stick_len=0.0, cur_as_text="SelfCameraOther", check_70c=0, flag_12a8=1)
    yield make_case(
        stick_len=0.0, cur_as_direct=True, pose_angle=90.0, btn13=0, check_70c=0, flag_12a8=0
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=90.0,
        btn13=1,
        has_right=0,
        check_70c=1,
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=90.0,
        btn13=1,
        has_right=1,
        weapon_ptr=0,
        rtti_guard=0,
        check_70c=1,
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=90.0,
        btn13=1,
        has_right=1,
        weapon_ptr=weapon,
        weapon_rtti=0,
        rtti_guard=1,
        check_70c=1,
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=90.0,
        btn13=1,
        has_right=1,
        weapon_ptr=weapon,
        weapon_rtti=1,
        rtti_guard=0,
        check_70c=1,
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=0.0,
        pose_angle_b=270.0,
        btn13=0,
        check_70c=1,
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=0.0,
        pose_angle_b=270.0,
        btn13=1,
        has_bow=0,
        check_70c=1,
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=0.0,
        pose_angle_b=270.0,
        btn13=1,
        has_bow=1,
        check_70c=1,
    )
    yield make_case(
        stick_len=0.0,
        cur_as_text="SelfCameraPause",
        pose_angle=0.0,
        pose_angle_b=180.0,
        check_70c=1,
    )
    # Exactly at the limits: 45 and 135 degrees count as sideways, a stick at 0.05 as released.
    yield make_case(raw_angle=0x20000000, wrapped_angle=0x20000000)
    yield make_case(raw_angle=0x60000000, wrapped_angle=0x60000000)
    yield make_case(stick_len=0.05, cur_as_text="SelfCameraOther", flag_12a8=1)
    yield make_case(stick_len=0.5, prev_stick_len=0.05, flag_12a8=1)


def _player_talk_calc_cases(linked):
    entry = 0x02CE888C
    action = 0x88001000
    actor = 0x88002000
    other_actor = 0x8800A000
    as_list = 0x88004000
    other_as_list = 0x88004200
    talk_mgr = 0x88004400
    phys = 0x88004800
    rot_vec = 0x88004C00
    str_pool = 0x88006000
    actor_vtbl = 0x88008000
    ss_vt = 0x10263910
    mode_names = 0x10523770
    deg_per_unit = 360.0 / (2**32)

    fn_is_held = 0x04F4058C

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "f", *vals))

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    def assures(n):
        return [] if linked else [TraceCallMock(0x030B0C38) for _ in range(n)]

    def make_case(
        *,
        flag_12a8=0,
        flag_12a9=0,
        held_first=0,
        held_last=0,
        phys_ptr=phys,
        zora_ride=0,
        actor_mode="Ride",
        ride_mode="Ride",
        other_mode=None,
        as_swaps_actor=False,
        as_demo_wait="Other",
        query_ok=0,
        as_swim_or_turn="Other",
        as_turn_done=0,
        as_upper="Other",
        as_upper_done=0,
        as_lower="Other",
        as_lower_done=0,
        as_tail="Other",
    ):
        ss_demo_wait = str_pool + 0x00
        ss_main = str_pool + 0x08
        ss_upper = str_pool + 0x10
        ss_lower = str_pool + 0x18
        ss_tail = str_pool + 0x20

        txt_actor_mode = str_pool + 0x40
        txt_ride_mode = str_pool + 0x60
        txt_demo_wait = str_pool + 0x80
        txt_main = str_pool + 0xA0
        txt_upper = str_pool + 0xC0
        txt_lower = str_pool + 0xE0
        txt_tail = str_pool + 0x100
        txt_other_mode = str_pool + 0x120

        patches = [
            p_u32(0x1046407C, talk_mgr),
            p_u32(0x1031C9F4, 0xFFFFFFFF),
            p_u32(0x1058039C, struct.unpack(">I", struct.pack(">f", deg_per_unit))[0]),
            p_f32(0x10549DD0, 0.0, 0.0, 0.0),
            p_u32(action, actor),
            p_u32(actor + 0xE8, actor_vtbl),
            p_u32(actor + 0x394, as_list),
            p_f32(actor + 0x1238, 1.0, 0.0, 2.0),
            p_u8(actor + 0x12A8, flag_12a8),
            p_u8(actor + 0x12A9, flag_12a9),
            TraceMemPatch(actor + 0x1568, b"\x00" * 0x30),
            p_f32(actor + 0x1B18, 1.0),
            p_u32(actor + 0x91C, txt_actor_mode, ss_vt),
            p_u32(mode_names + 8, txt_ride_mode, ss_vt),
            p_u32(actor_vtbl + 0x58C, fn_is_held),
            p_f32(rot_vec, 0.0, 0.25, 0.0),
            p_u32(ss_demo_wait, txt_demo_wait, ss_vt),
            p_u32(ss_main, txt_main, ss_vt),
            p_u32(ss_upper, txt_upper, ss_vt),
            p_u32(ss_lower, txt_lower, ss_vt),
            p_u32(ss_tail, txt_tail, ss_vt),
            TraceMemPatch(txt_actor_mode, actor_mode.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_ride_mode, ride_mode.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_demo_wait, as_demo_wait.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_main, as_swim_or_turn.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_upper, as_upper.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_lower, as_lower.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_tail, as_tail.encode("ascii") + b"\x00"),
        ]

        # other_mode / as_swaps_actor: the action gets another actor while it asks for the Zora ride
        # or the AS name, and the game reads mActor again afterwards.
        new_actor = TraceOutWrite(1, 0, action, struct.pack(">I", other_actor))
        if other_mode is not None or as_swaps_actor:
            patches += [
                TraceMemPatch(mp.addr + other_actor - actor, mp.data)
                for mp in patches
                if actor <= mp.addr < actor + 0x2000
            ]
            patches.append(p_u32(other_actor + 0x394, other_as_list))
        if other_mode is not None:
            patches.append(p_u32(other_actor + 0x91C, txt_other_mode, ss_vt))
            patches.append(TraceMemPatch(txt_other_mode, other_mode.encode("ascii") + b"\x00"))

        calls = []

        def append_matches_ride():
            swap = [new_actor] if other_mode is not None else []
            calls.append(TraceCallMock(0x02DA2A88, zora_ride, out_writes=swap))
            if zora_ride:
                if not linked:
                    calls.append(TraceCallMock(0x02D331B4, mode_names + 8))
                calls.extend(assures(3))
                return (other_mode or actor_mode) == ride_mode
            return False

        if flag_12a8 != 0:
            calls.append(TraceCallMock(fn_is_held, held_first))
            if held_first == 0:
                calls.append(TraceCallMock(0x037966A8, phys_ptr))
                if phys_ptr != 0:
                    calls.append(TraceCallMock(0x0344A064))
                calls.append(TraceCallMock(0x02D68CEC))
                calls.append(TraceCallMock(0x0370EE34))
                if append_matches_ride():
                    swap = [new_actor] if as_swaps_actor else []
                    calls.append(TraceCallMock(0x0370E458, ss_demo_wait, out_writes=swap))
                    calls.extend(assures(3))
                    if as_demo_wait != "DemoWait":
                        calls.append(TraceCallMock(0x02D4AD40))
                else:
                    if linked:
                        calls.append(TraceCallMock(0x03712D8C, 0))
                    else:
                        calls.append(TraceCallMock(0x02D4B3D4))
                    calls.append(TraceCallMock(0x02D4AD40))

        calls.append(
            TraceCallMock(
                0x032BD65C,
                query_ok,
                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">fff", 5.0, 0.0, 6.0))]
                if query_ok
                else [],
            )
        )
        if query_ok:
            calls.append(TraceCallMock(0x04210E90, ret_f1=0.5))
            calls.append(TraceCallMock(0x0421184C, 0, 0x12345678))
            calls.append(TraceCallMock(0x0370E458, ss_main))
            calls.extend(assures(3))
            if as_swim_or_turn == "SwimWait":
                calls.append(TraceCallMock(0x02D4DB2C))
            else:
                if not linked:
                    calls.append(
                        TraceCallMock(
                            0x02D5A5D8,
                            out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", 0x10000000))],
                        )
                    )
                calls.append(TraceCallMock(0x037CD5AC, 0x12345678))
                calls.append(TraceCallMock(0x03713060))
                calls.append(TraceCallMock(0x0370E458, ss_main))
                calls.extend(assures(3))
                if as_swim_or_turn == "DemoTurn":
                    calls.append(TraceCallMock(0x0370EDEC, rot_vec))
                    if linked:
                        calls.append(TraceCallMock(0x020344EC))
                        calls.append(TraceCallMock(0x03C6FE5C))
                    else:
                        calls.append(TraceCallMock(0x02D68564))
                    if not linked:
                        calls.append(
                            TraceCallMock(
                                0x02D5A5D8,
                                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", 0x23456789))],
                            )
                        )
                    calls.append(TraceCallMock(0x0370E3BC, as_turn_done))
                    if as_turn_done:
                        append_matches_ride()
                        calls.append(TraceCallMock(0x02D4AD40))

        if flag_12a9 != 0:
            calls.append(TraceCallMock(0x0370E458, ss_upper))
            calls.extend(assures(3))
            if as_upper == "TalkHello":
                calls.append(TraceCallMock(0x0370E3BC, as_upper_done))
                if as_upper_done:
                    calls.append(TraceCallMock(0x02D4B14C))
            calls.append(TraceCallMock(0x0370E458, ss_lower))
            calls.extend(assures(3))
            if as_lower == "TalkHello":
                calls.append(TraceCallMock(0x0370E3BC, as_lower_done))
                if as_lower_done:
                    calls.append(TraceCallMock(0x02D4AD40))

        calls.append(TraceCallMock(0x02D6B514))
        calls.append(TraceCallMock(0x0370E458, ss_tail))
        calls.extend(assures(3))
        if as_tail != "DemoTurn" and not linked:
            calls.append(TraceCallMock(0x030EA2CC))
        calls.append(TraceCallMock(fn_is_held, held_last))
        if held_last:
            calls.append(TraceCallMock(0x02D7A668))

        return TraceCase(entry, [action], mem_patches=patches, calls=calls)

    yield make_case(flag_12a8=0, flag_12a9=0, query_ok=0, as_tail="Talk", held_last=0)
    yield make_case(flag_12a8=1, held_first=1, flag_12a9=0, query_ok=0, as_tail="DemoTurn", held_last=1)
    yield make_case(
        flag_12a8=1, held_first=0, phys_ptr=0, zora_ride=0, query_ok=0, flag_12a9=0
    )
    yield make_case(
        flag_12a8=1,
        held_first=0,
        phys_ptr=phys,
        zora_ride=1,
        actor_mode="Normal",
        ride_mode="Ride",
        query_ok=0,
    )
    yield make_case(
        flag_12a8=1,
        held_first=0,
        phys_ptr=phys,
        zora_ride=1,
        actor_mode="Ride",
        ride_mode="Ride",
        as_demo_wait="DemoWait",
        query_ok=0,
    )
    yield make_case(
        flag_12a8=1,
        held_first=0,
        phys_ptr=phys,
        zora_ride=1,
        actor_mode="Ride",
        ride_mode="Ride",
        as_demo_wait="Talk",
        query_ok=1,
        as_swim_or_turn="SwimWait",
    )
    yield make_case(query_ok=1, as_swim_or_turn="Talk", flag_12a9=0)
    yield make_case(query_ok=1, as_swim_or_turn="DemoTurn", as_turn_done=0, as_tail="DemoTurn")
    yield make_case(
        query_ok=1,
        as_swim_or_turn="DemoTurn",
        as_turn_done=1,
        zora_ride=1,
        actor_mode="Ride",
        ride_mode="Ride",
    )
    yield make_case(
        query_ok=1,
        as_swim_or_turn="DemoTurn",
        as_turn_done=1,
        zora_ride=0,
        flag_12a9=1,
        as_upper="TalkHello",
        as_upper_done=1,
        as_lower="TalkHello",
        as_lower_done=1,
    )
    yield make_case(
        query_ok=1,
        as_swim_or_turn="DemoTurn",
        as_turn_done=1,
        zora_ride=1,
        actor_mode="Normal",
        ride_mode="Ride",
        flag_12a9=0,
    )
    yield make_case(
        query_ok=0,
        flag_12a9=1,
        as_upper="TalkHello",
        as_upper_done=0,
        as_lower="TalkHello",
        as_lower_done=0,
    )
    yield make_case(
        query_ok=0,
        flag_12a9=1,
        as_upper="Other",
        as_lower="Other",
        held_last=1,
    )
    yield make_case(
        flag_12a8=1, zora_ride=1, actor_mode="Normal", other_mode="Ride", as_demo_wait="Talk"
    )
    yield make_case(flag_12a8=1, zora_ride=1, actor_mode="Ride", other_mode="Normal")
    yield make_case(flag_12a8=1, zora_ride=1, as_demo_wait="Talk", as_swaps_actor=True)
    yield make_case(
        query_ok=1,
        as_swim_or_turn="DemoTurn",
        as_turn_done=1,
        zora_ride=1,
        actor_mode="Normal",
        other_mode="Ride",
    )


def _player_action_climb_enter_cases(linked):
    entry = 0x0334149C
    action = 0x88001000
    actor = 0x88002000
    ctrl = 0x88003000
    ctrl_sub14 = 0x88003200
    ctrl_sub74 = 0x88003400
    sub68 = 0x88003600
    sub38 = 0x88003800
    wall_info = 0x88003A00
    phys = 0x88004000
    phys_inner = 0x88004200
    as_list = 0x88004400
    sub398 = 0x88004600
    params_base = 0x88005000
    actor_vtbl = 0x88008000
    ctrl_vtbl = 0x88008800

    fn_actor_40c = 0x04F5040C
    fn_ctrl_14 = 0x04F60014
    fn_ctrl_74 = 0x04F60074
    fn_ctrl_dc = 0x04F600DC

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "f", *vals))

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    def make_case(
        *,
        enable_start=1,
        enable_climb_down=0,
        from_parashawl=0,
        phys_state=1,
        stick_vec=(0.0, 0.0),
        wall_kind=0,
        ctrl_dc=0,
        wall_flags=0,
        target_pos=(3.0, 4.0, 5.0),
        phys_pos=(0.0, 0.0, 0.0),
        wall_normal=(1.0, 0.0, 0.0),
    ):
        p_charge_max = params_base + 0x00
        p_stamina_lv3 = params_base + 0x04
        p_end_wait = params_base + 0x08
        p_enable_start = params_base + 0x0C
        p_climb_down = params_base + 0x10
        p_parashawl = params_base + 0x14

        mtx_bytes = struct.pack(
            ">12f",
            1.0,
            0.0,
            0.0,
            phys_pos[0],
            0.0,
            1.0,
            0.0,
            phys_pos[1],
            0.0,
            0.0,
            1.0,
            phys_pos[2],
        )

        patches = [
            p_f32(0x10549DD0, 0.0, 0.0, 0.0),
            TraceMemPatch(action, b"\x00" * 0x278),
            p_u32(action + 0x00, actor),
            p_u32(action + 0x204, p_charge_max),
            p_u32(action + 0x214, p_stamina_lv3),
            p_u32(action + 0x24C, p_end_wait),
            p_u32(action + 0x26C, p_enable_start),
            p_u32(action + 0x270, p_climb_down),
            p_u32(action + 0x274, p_parashawl),
            p_f32(p_charge_max, 1.5, 2.5, 0.75),
            p_u8(p_enable_start, enable_start),
            p_u8(p_climb_down, enable_climb_down),
            p_u8(p_parashawl, from_parashawl),
            p_u32(actor + 0xE8, actor_vtbl),
            p_u32(actor + 0x394, as_list),
            p_u32(actor + 0x398, sub398),
            p_u32(actor_vtbl + 0x40C, fn_actor_40c),
            p_u32(ctrl + 0x00, ctrl_vtbl),
            p_u32(ctrl_vtbl + 0x14, fn_ctrl_14),
            p_u32(ctrl_vtbl + 0x74, fn_ctrl_74),
            p_u32(ctrl_vtbl + 0xDC, fn_ctrl_dc),
            p_u32(ctrl_sub74 + 0x68, sub68),
            p_u32(ctrl_sub74 + 0x74, wall_info),
            p_u32(sub68 + 0x34, 0),
            p_u32(sub68 + 0x38, sub38),
            p_u32(sub68 + 0x134, wall_kind),
            p_u32(wall_info + 0x1B8, wall_flags),
            p_f32(wall_info + 0x170, *target_pos),
            p_f32(wall_info + 0x17C, *wall_normal),
            p_u32(phys + 0x04, phys_inner),
            p_u32(phys + 0xE8, 0x1F),
        ]

        stick_nonzero = 1 if (stick_vec[0] != 0.0 or stick_vec[1] != 0.0) else 0
        calls = [
            TraceCallMock(0x0334100C, ret_f1=3.25),
            TraceCallMock(fn_actor_40c, ctrl),
            TraceCallMock(fn_ctrl_14, ctrl_sub14),
            TraceCallMock(
                0x03341088,
                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">ff", *stick_vec))],
            ),
            TraceCallMock(0x037966A8, phys),
            TraceCallMock(
                0x03488AEC if linked else 0x0344A890,
                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">fff", 1.0, -6.0, 2.0))],
            ),
        ]

        start_state = 1
        if enable_start:
            calls.append(TraceCallMock(0x0344A464, phys_state))
        if not enable_start or not phys_state:
            if not linked:
                calls.append(TraceCallMock(0x033411F8, stick_nonzero))
            start_state = 2 if stick_nonzero else 3

        calls.append(TraceCallMock(fn_ctrl_74, ctrl_sub74))
        if enable_climb_down:
            start_state = 7
        elif wall_kind == 1 and from_parashawl == 0:
            start_state = 5

        if linked:
            if start_state == 3:
                calls.append(TraceCallMock(0x0370F324, 0))
        else:
            calls.append(TraceCallMock(0x03341228, 1))

        calls.append(TraceCallMock(0x03713060))
        calls.append(TraceCallMock(0x03351800))
        calls.append(TraceCallMock(fn_ctrl_dc, ctrl_dc))
        calls.append(TraceCallMock(0x0344A898))
        if not linked:
            calls.append(TraceCallMock(0x0344BAC4))

        use_wall_query = (ctrl_dc == 0) and (enable_climb_down == 0)
        if use_wall_query:
            calls.append(TraceCallMock(fn_ctrl_74, ctrl_sub74))
            calls.append(TraceCallMock(fn_ctrl_74, ctrl_sub74))
            if (wall_flags >> 4) & 1:
                calls.append(TraceCallMock(0x033503BC))
            else:
                calls.append(TraceCallMock(0x0335044C))
        elif start_state == 7:
            calls.append(TraceCallMock(fn_ctrl_74, ctrl_sub74))
            if (wall_flags >> 1) & 1:
                calls.append(TraceCallMock(fn_ctrl_74, ctrl_sub74))
        calls.append(TraceCallMock(0x03358448))

        if start_state == 7:
            calls.append(TraceCallMock(fn_ctrl_74, ctrl_sub74))
            calls.append(
                TraceCallMock(
                    0x0344E6A0,
                    out_writes=[TraceOutWrite(0, 1, 0, mtx_bytes)],
                )
            )

        calls.append(TraceCallMock(0x03485C18))
        calls.append(TraceCallMock(0x03485E4C))
        calls.append(TraceCallMock(0x0348D0B0 if linked else 0x0344E9D8, ret_f1=0.75))
        calls.append(TraceCallMock(0x0348D05C))
        calls.append(TraceCallMock(0x0348D10C))
        calls.append(TraceCallMock(0x0348D39C if linked else 0x0344EB68, 7))
        calls.append(TraceCallMock(0x0348D300))
        calls.append(TraceCallMock(0x0344E9E0))
        calls.append(TraceCallMock(0x033412D8))
        calls.append(TraceCallMock(fn_ctrl_74, ctrl_sub74))
        calls.append(TraceCallMock(0x0335D4B8))
        calls.append(TraceCallMock(0x03341418))
        calls.append(TraceCallMock(0x0382C71C if linked else 0x03341460))

        return TraceCase(entry, [action, 0], mem_patches=patches, calls=calls)

    yield make_case(enable_start=1, phys_state=1, wall_kind=0, ctrl_dc=0, wall_flags=0x10)
    yield make_case(enable_start=1, phys_state=0, stick_vec=(0.0, 0.0), wall_kind=0, ctrl_dc=0, wall_flags=0x0)
    yield make_case(enable_start=0, stick_vec=(0.5, 0.0), wall_kind=1, from_parashawl=0, ctrl_dc=1)
    yield make_case(enable_start=0, stick_vec=(0.0, 0.5), wall_kind=1, from_parashawl=1, ctrl_dc=0)
    # Climb-down (state == 7) with wall_flags bit 1 clear/set, and all 4 geometry subpaths:
    # 1) len_sq == 0 -> uses wall_normal
    yield make_case(
        enable_climb_down=1,
        wall_flags=0x0,
        target_pos=(2.0, 1.0, 3.0),
        phys_pos=(2.0, 1.0, 3.0),
        wall_normal=(0.0, 0.0, 1.0),
    )
    # 2) len_sq > 0 but len <= FLT_EPSILON -> invSqrt runs, uses wall_normal
    yield make_case(
        enable_climb_down=1,
        wall_flags=0x2,
        target_pos=(1e-8, 0.0, 0.0),
        phys_pos=(0.0, 0.0, 0.0),
        wall_normal=(0.0, 0.0, -1.0),
    )
    # 3) len > FLT_EPSILON and dot < 0 -> uses wall_normal
    yield make_case(
        enable_climb_down=1,
        wall_flags=0x2,
        target_pos=(3.0, 0.0, 4.0),
        phys_pos=(0.0, 0.0, 0.0),
        wall_normal=(-1.0, 0.0, 0.0),
    )
    # 4) len > FLT_EPSILON and dot >= 0 -> keeps normalized horizontal dir
    yield make_case(
        enable_climb_down=1,
        wall_flags=0x2,
        target_pos=(3.0, 1.5, 4.0),
        phys_pos=(0.0, 0.0, 0.0),
        wall_normal=(0.6, 0.0, 0.8),
    )
    # 5) general position and normal, once for each side of the dot product
    for normal in ((0.5, 0.25, 0.75), (-0.5, 0.25, -0.75)):
        yield make_case(
            enable_climb_down=1,
            wall_flags=0x2,
            target_pos=(3.0, 1.5, 4.0),
            phys_pos=(1.0, 2.0, -1.5),
            wall_normal=normal,
        )
    # the runner compares text on the stack, so the three negated values are seen in the call
    yield make_case(
        enable_climb_down=1,
        wall_flags=0x2,
        target_pos=(3.0, 1.5, 4.0),
        wall_normal=[-x for x in struct.unpack(">3f", b"wall normal\x00")],
    )
    # 6) dot == 0 -> keeps normalized horizontal dir
    yield make_case(
        enable_climb_down=1,
        wall_flags=0x2,
        target_pos=(3.0, 0.0, 4.0),
        wall_normal=(0.0, 1.0, 0.0),
    )


def _player_talk_enter_cases(linked):
    entry = 0x02CE7D98
    action = 0x88001000
    actor = 0x88002000
    other_actor = 0x8800A000
    as_list = 0x88004000
    other_as_list = 0x88004200
    talk_mgr = 0x88004400
    str_pool = 0x88006000
    actor_vtbl = 0x88008000
    ss_vt = 0x10263910
    mode_names = 0x10523770
    deg_per_unit = 360.0 / (2**32)

    fn_is_held = 0x04F4058C
    fn_saved_state = 0x04F405E4
    fn_63c = 0x04F4063C
    fn_414 = 0x04F40414

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_u16(addr, val):
        return TraceMemPatch(addr, struct.pack(">H", val & 0xFFFF))

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "f", *vals))

    def assures(n):
        return [] if linked else [TraceCallMock(0x030B0C38) for _ in range(n)]

    def include_assures(text, sub):
        if linked:
            return []
        max_idx = len(text) - len(sub)
        if max_idx < 0:
            return assures(2)
        pos = text.find(sub)
        iters = (pos + 1) if pos >= 0 else (max_idx + 1)
        return assures(2 + 3 * iters)

    def make_case(
        *,
        greeting="FollowAISchedule",
        talk_flag=1,
        flag_8e4=0,
        saved_state=0,
        is_held=0,
        held_special=0,
        zora_ride=0,
        actor_mode="Ride",
        ride_mode="Ride",
        other_mode=None,
        as_swaps_actor=False,
        angle_swaps_actor=False,
        query1=0,
        query2=0,
        turn_wrapped=0x40000000,
        as_name="Other",
    ):
        txt_greeting = str_pool + 0x00
        txt_actor_mode = str_pool + 0x40
        txt_ride_mode = str_pool + 0x60
        ss_as = str_pool + 0x80
        txt_as = str_pool + 0xA0
        txt_other_mode = str_pool + 0xC0

        patches = [
            p_u32(0x1046407C, talk_mgr),
            p_u16(talk_mgr + 0xE8, talk_flag),
            p_u32(0x1031C9F4, 0xFFFFFFFF),
            p_u32(0x1058039C, struct.unpack(">I", struct.pack(">f", deg_per_unit))[0]),
            p_f32(0x10549DD0, 0.0, 0.0, 0.0),
            TraceMemPatch(action, b"\x00" * 0x8C),
            p_u32(action + 0x00, actor),
            p_u32(action + 0x84, txt_greeting, ss_vt),
            TraceMemPatch(txt_greeting, greeting.encode("ascii") + b"\x00"),
            TraceMemPatch(actor, b"\x00" * 0x1B00),
            p_u32(actor + 0xE8, actor_vtbl),
            p_u32(actor + 0x394, as_list),
            p_u32(actor + 0x8E4, flag_8e4),
            p_u32(actor + 0x91C, txt_actor_mode, ss_vt),
            p_f32(actor + 0x1238, 1.0, 0.0, 2.0),
            p_u32(mode_names + 8, txt_ride_mode, ss_vt),
            p_u32(actor_vtbl + 0x414, fn_414),
            p_u32(actor_vtbl + 0x58C, fn_is_held),
            p_u32(actor_vtbl + 0x5E4, fn_saved_state),
            p_u32(actor_vtbl + 0x63C, fn_63c),
            p_u32(ss_as, txt_as, ss_vt),
            TraceMemPatch(txt_actor_mode, actor_mode.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_ride_mode, ride_mode.encode("ascii") + b"\x00"),
            TraceMemPatch(txt_as, as_name.encode("ascii") + b"\x00"),
        ]

        # other_mode / as_swaps_actor / angle_swaps_actor: the action gets another actor while it
        # asks for the Zora ride, the AS name or the target angle, and the game reads mActor again
        # afterwards.
        new_actor = TraceOutWrite(1, 0, action, struct.pack(">I", other_actor))
        if other_mode is not None or as_swaps_actor or angle_swaps_actor:
            patches += [
                TraceMemPatch(mp.addr + other_actor - actor, mp.data)
                for mp in patches
                if actor <= mp.addr < actor + 0x2000
            ]
            patches.append(p_u32(other_actor + 0x394, other_as_list))
        if other_mode is not None:
            patches.append(p_u32(other_actor + 0x91C, txt_other_mode, ss_vt))
            patches.append(TraceMemPatch(txt_other_mode, other_mode.encode("ascii") + b"\x00"))

        as_writes = [new_actor] if as_swaps_actor else []
        angle_writes = [new_actor] if angle_swaps_actor else []

        calls = [
            TraceCallMock(fn_saved_state, saved_state),
            TraceCallMock(0x04004FD8),
            TraceCallMock(0x02D5A5A4),
        ]

        calls.extend(assures(3))
        if greeting != "FollowAISchedule":
            calls.extend(include_assures(greeting, "DoAnd"))

        calls.append(
            TraceCallMock(
                0x032BD65C,
                query1,
                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">fff", 5.0, 0.0, 6.0))]
                if query1
                else [],
            )
        )
        if query1:
            calls.append(TraceCallMock(0x04210E90, ret_f1=0.5))
            calls.append(TraceCallMock(0x0421184C, 0, 0x12345678, out_writes=angle_writes))
            if not linked:
                calls.append(
                    TraceCallMock(
                        0x02D5A5D8,
                        out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", 0x10000000))],
                    )
                )
            calls.append(TraceCallMock(0x037CD5AC, turn_wrapped & 0xFFFFFFFF))
            calls.append(TraceCallMock(0x03713060))

        def append_matches_ride():
            swap = [new_actor] if other_mode is not None else []
            calls.append(TraceCallMock(0x02DA2A88, zora_ride, out_writes=swap))
            if zora_ride:
                if not linked:
                    calls.append(TraceCallMock(0x02D331B4, mode_names + 8))
                calls.extend(assures(3))
                return (other_mode or actor_mode) == ride_mode
            return False

        calls.append(TraceCallMock(fn_is_held, is_held))
        if is_held:
            if linked:
                calls.append(TraceCallMock(fn_414, 0))
            else:
                calls.append(TraceCallMock(0x02D33884, held_special))
            calls.append(TraceCallMock(0x02D4AD40))
            if not append_matches_ride():
                calls.append(TraceCallMock(0x02D4B14C))
        elif (flag_8e4 >> 1) & 1:
            pass
        elif saved_state:
            calls.append(TraceCallMock(0x0370E458, ss_as, out_writes=as_writes))
            calls.extend(assures(3))
            if as_name != "SwimWait":
                calls.append(TraceCallMock(0x02D4AD40))
        else:
            calls.append(
                TraceCallMock(
                    0x032BD65C,
                    query2,
                    out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">fff", 5.0, 0.0, 6.0))]
                    if query2
                    else [],
                )
            )
            if query2:
                calls.append(TraceCallMock(0x04210E90, ret_f1=0.5))
                calls.append(TraceCallMock(0x0421184C, 0, 0x12345678, out_writes=angle_writes))
                if not linked:
                    calls.append(
                        TraceCallMock(
                            0x02D5A5D8,
                            out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", 0x10000000))],
                        )
                    )
                calls.append(TraceCallMock(0x037CD5AC, turn_wrapped & 0xFFFFFFFF))
                signed_w = turn_wrapped - (1 << 32) if turn_wrapped >= (1 << 31) else turn_wrapped
                if abs(float(signed_w) * deg_per_unit) > 1.0:
                    calls.append(TraceCallMock(0x03713060))
                    calls.append(TraceCallMock(0x02D4AD40))
            if append_matches_ride():
                calls.append(TraceCallMock(0x0370E458, ss_as, out_writes=as_writes))
                calls.extend(assures(3))
                if as_name != "DemoWait":
                    calls.append(TraceCallMock(0x02D4AD40))
            else:
                calls.append(TraceCallMock(0x0370E458, ss_as))
                calls.extend(assures(3))
                if as_name != "DemoTurn":
                    calls.append(TraceCallMock(0x0370E458, ss_as, out_writes=as_writes))
                    calls.extend(assures(3))
                    has_greet = (
                        (talk_flag & 1) != 0
                        if greeting == "FollowAISchedule"
                        else ("DoAnd" in greeting)
                    )
                    target_as = "TalkHello" if has_greet else "Talk"
                    if as_name != target_as:
                        calls.append(TraceCallMock(0x02D4AD40))

        return TraceCase(entry, [action, 0], mem_patches=patches, calls=calls)

    yield make_case(greeting="FollowAISchedule", talk_flag=1, is_held=1, held_special=1, zora_ride=0)
    yield make_case(greeting="DoAndTalk", is_held=1, held_special=0, zora_ride=1, actor_mode="Ride")
    yield make_case(greeting="NoMatch", flag_8e4=2)
    yield make_case(greeting="NoMatch", saved_state=1, as_name="Talk")
    yield make_case(greeting="DoAndTalk", query1=1, query2=1, turn_wrapped=0x40000000, as_name="Other")
    yield make_case(
        greeting="NoMatch", query2=1, turn_wrapped=0, zora_ride=1, actor_mode="Ride", as_name="Other"
    )
    yield make_case(greeting="NoMatch", query2=0, as_name="DemoTurn")
    yield make_case(is_held=1, zora_ride=1, actor_mode="Normal", other_mode="Ride")
    yield make_case(greeting="NoMatch", zora_ride=1, actor_mode="Normal", other_mode="Ride")
    yield make_case(greeting="NoMatch", zora_ride=1, actor_mode="Ride", other_mode="Normal")
    yield make_case(greeting="NoMatch", saved_state=1, as_swaps_actor=True)
    yield make_case(greeting="NoMatch", zora_ride=1, as_swaps_actor=True)
    yield make_case(greeting="NoMatch", as_swaps_actor=True)
    yield make_case(greeting="NoMatch", query1=1, angle_swaps_actor=True)
    yield make_case(greeting="NoMatch", query2=1, angle_swaps_actor=True)


def _player_action_climb_calc_cases(linked):
    entry = 0x033478E0
    action = 0x88001000
    actor = 0x88002000
    sub80 = 0x88003000
    as_list = 0x88004000
    state_330 = 0x88004400
    str_pool = 0x88006000
    ss_vt = 0x10263910

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "f", *vals))

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    def assures(n):
        return [] if linked else [TraceCallMock(0x030B0C38) for _ in range(n)]

    def make_case(*, sub80_flags=0, flag_12d=0, timer_130=1.0, as_text="WallOff", as_done=1):
        ss_as = str_pool + 0x00
        txt_as = str_pool + 0x20
        patches = [
            TraceMemPatch(action, b"\x00" * 0x278),
            p_u32(action + 0x00, actor),
            p_u32(action + 0x10, 4),
            p_u32(action + 0x80, sub80),
            p_u8(action + 0x12D, flag_12d),
            p_f32(action + 0x130, timer_130),
            p_u32(actor + 0x330, state_330),
            p_u32(actor + 0x394, as_list),
            p_u32(sub80 + 0x34, sub80_flags),
            p_u32(ss_as, txt_as, ss_vt),
            TraceMemPatch(txt_as, as_text.encode("ascii") + b"\x00"),
        ]
        calls = []
        if (sub80_flags >> 23) & 1:
            if not linked:
                calls.append(TraceCallMock(0x030EA2E0))
        elif flag_12d == 0:
            calls.append(TraceCallMock(0x03343494))
            calls.append(TraceCallMock(0x03344078))
            calls.append(TraceCallMock(0x03344ACC))
            calls.append(TraceCallMock(0x0334271C, 0))
            if linked:
                calls.append(TraceCallMock(0x0334311C, 1))
                calls.append(TraceCallMock(0x03357BC8, 0))
                calls.append(TraceCallMock(0x0334511C))
                calls.append(TraceCallMock(0x03713060))
                calls.append(TraceCallMock(0x03C6FE5C))
            else:
                calls.append(TraceCallMock(0x033431D0, 0))
                calls.append(TraceCallMock(0x03345410))
            calls.append(TraceCallMock(0x033454EC))
            calls.append(TraceCallMock(0x03346064))
            calls.append(TraceCallMock(0x03346204))
            if linked:
                calls.append(TraceCallMock(0x03346418))
            else:
                calls.append(TraceCallMock(0x033477DC))
        else:
            calls.append(TraceCallMock(0x03346418))
            if not (timer_130 < 1.0):
                matched = False
                for target in ("WallOff", "WallOffSquat", "ClimbJumpOffSt"):
                    calls.append(TraceCallMock(0x0370E458, ss_as))
                    calls.extend(assures(3))
                    if as_text == target:
                        matched = True
                        break
                if matched:
                    calls.append(TraceCallMock(0x0370E3BC, as_done))
                    if as_done and not linked:
                        calls.append(TraceCallMock(0x030EA2E0))
        return TraceCase(entry, [action], mem_patches=patches, calls=calls)

    yield make_case(sub80_flags=1 << 23)
    yield make_case(flag_12d=0)
    yield make_case(flag_12d=1, timer_130=0.5)
    yield make_case(flag_12d=1, timer_130=1.0, as_text="WallOff", as_done=1)
    yield make_case(flag_12d=1, timer_130=1.0, as_text="WallOffSquat", as_done=0)
    yield make_case(flag_12d=1, timer_130=1.0, as_text="ClimbJumpOffSt", as_done=1)
    yield make_case(flag_12d=1, timer_130=1.0, as_text="Other", as_done=0)


def _player_action_climb_leave_cases(linked):
    entry = 0x03347CA0
    action = 0x88001000
    actor = 0x88002000
    ctrl = 0x88003000
    ctrl_sub74 = 0x88003400
    sub68 = 0x88003600
    sub38 = 0x88003800
    phys = 0x88004000
    phys_inner = 0x88004200
    action_vtbl = 0x88008000
    actor_vtbl = 0x88008400
    ctrl_vtbl = 0x88008800

    fn_action_24 = 0x04F70024
    fn_action_2c = 0x04F7002C
    fn_actor_40c = 0x04F5040C
    fn_ctrl_74 = 0x04F60074

    def p_u32(addr, *vals):
        return TraceMemPatch(
            addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals])
        )

    def p_u8(addr, val):
        return TraceMemPatch(addr, bytes([val & 0xFF]))

    for changeable, flag_19c, vcall_24 in ((1, 1, 1), (0, 0, 0)):
        patches = [
            TraceMemPatch(action, b"\x00" * 0x278),
            p_u32(action + 0x00, actor),
            p_u32(action + 0x0C, action_vtbl),
            p_u8(action + 0x19C, flag_19c),
            p_u32(action_vtbl + 0x24, fn_action_24),
            p_u32(action_vtbl + 0x2C, fn_action_2c),
            p_u32(actor + 0xE8, actor_vtbl),
            p_u32(actor_vtbl + 0x40C, fn_actor_40c),
            p_u32(ctrl + 0x00, ctrl_vtbl),
            p_u32(ctrl_vtbl + 0x74, fn_ctrl_74),
            p_u32(ctrl_sub74 + 0x68, sub68),
            p_u32(sub68 + 0x38, sub38),
            p_u32(phys + 0x04, phys_inner),
        ]
        calls = [
            TraceCallMock(fn_actor_40c, ctrl),
            TraceCallMock(0x037966A8, phys),
            TraceCallMock(fn_ctrl_74, ctrl_sub74),
            TraceCallMock(0x03488A30),
            TraceCallMock(fn_action_2c, changeable),
            TraceCallMock(fn_ctrl_74, ctrl_sub74),
            TraceCallMock(0x0335D628),
            TraceCallMock(0x03488AEC if linked else 0x0344A890),
            TraceCallMock(0x0344A898),
        ]
        if flag_19c:
            calls.append(TraceCallMock(0x0344AE90))
        calls.extend(
            [
                TraceCallMock(0x033518E8),
                TraceCallMock(0x0348D10C),
                TraceCallMock(0x0344E9E0),
                TraceCallMock(0x0344E6A0),
                TraceCallMock(0x0344A29C),
                TraceCallMock(0x0344BAFC),
                TraceCallMock(0x0348C390 if linked else 0x0344EC48),
                TraceCallMock(fn_action_24, vcall_24),
            ]
        )
        if vcall_24:
            calls.append(TraceCallMock(0x03488AEC if linked else 0x0344A890))
            calls.append(TraceCallMock(0x0344AE90))
        calls.append(TraceCallMock(0x03351794))
        calls.append(TraceCallMock(0x03347C64))
        yield TraceCase(entry, [action], mem_patches=patches, calls=calls)
