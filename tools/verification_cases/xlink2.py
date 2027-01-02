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
        # The caller reads the user bin from its first argument.
        caller_mock = [TraceCallMock(target=0x03BA6AF4)] if from_caller else []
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
