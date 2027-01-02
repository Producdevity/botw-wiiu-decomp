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
