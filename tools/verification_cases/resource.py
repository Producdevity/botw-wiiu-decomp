import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def cases():
    handle = 0x88000000
    unit = 0x88000400
    path = 0x88001000
    context = 0x88001200
    status_out = 0x88001400
    manager = 0x88002000
    cases = []

    def word(at, value):
        return TraceMemPatch(at, struct.pack(">I", value))

    def case(
        entry,
        flags=2,
        status=4,
        unit_status=0,
        task=0,
        with_unit=True,
        returns=(),
        args=None,
        with_manager=False,
    ):
        patches = [
            word(handle, flags << 24),
            word(handle + 4, status),
            word(handle + 8, unit if with_unit else 0),
            word(handle + 16, task),
            word(unit + 8, 0x20000),
            word(unit + 12, unit_status),
            word(unit + 32, context),
            word(unit + 0x284, unit + 0x290),
            word(unit + 0x288, 0x10263910),
            word(path, path + 8),
            word(path + 4, 0x10263910),
            TraceMemPatch(path + 8, b"test.bin\0"),
            TraceMemPatch(unit + 0x290, b"previous.bin\0"),
        ]
        if with_manager:
            patches.append(word(0x1047C3C8, manager))
        cases.append(
            TraceCase(
                0x037E0000 + entry,
                [handle, context] if args is None else args,
                mem_patches=patches,
                calls=[TraceCallMock(ret_r3=value) for value in returns],
            )
        )

    for state in range(17):
        case(0x6BB0, unit_status=state, returns=[0, 0, 4, state])
    for status in range(16):
        case(0x6BB0, status=status, returns=[0, 0, status, 14])
    case(0x6BB0, task=3, returns=[0])
    case(0x6BB0, returns=[0, 1])
    case(0x6BB0, with_unit=False, returns=[0, 4])
    case(0x6BB0, flags=4, returns=[0])
    case(0x6BB0, flags=8, returns=[1])
    case(0x6B24, status=7, returns=[7])
    case(0x7144, returns=[0, 0, 1])
    for entry in (0x6128, 0x61A8, 0x72A8, 0x7300):
        case(entry, returns=[0, 0, 1])
        case(entry, returns=[0] * 12)
    for with_unit in (False, True):
        case(0x5F68, with_unit=with_unit, returns=[1, 1], with_manager=True)
        for entry in (0x6210, 0x63A4):
            case(
                entry,
                with_unit=with_unit,
                returns=[1],
                args=[handle, path, 0, status_out],
            )
            for request in (0, context):
                case(
                    entry,
                    flags=0,
                    with_unit=with_unit,
                    returns=[0] * 16,
                    args=[handle, path, request, status_out],
                    with_manager=True,
                )
    arena = 0x88003000
    heap = 0x88004000
    for status in (0, 3, 4, 6, 8, 9):
        for name in (0x1031F1FC, 0x1031F204, path + 8):
            case(0x6568, status=status)
            cases[-1].mem_patches.extend(
                [
                    word(unit + 0x14, arena),
                    word(arena + 8, 0x11000000),
                    word(arena + 12, heap),
                    word(heap + 16, name),
                ]
            )
    case(0x6568, status=3, with_unit=False)
    cases.extend(as_parse_cases())
    cases.extend(att_client_parse_cases())
    return cases


def _word(at, *values):
    return TraceMemPatch(at, struct.pack(f">{len(values)}I", *values))


def _u16(at, *values):
    return TraceMemPatch(at, struct.pack(f">{len(values)}H", *values))


def _cstr(at, text):
    return TraceMemPatch(at, text.encode("utf-8") + b"\x00")


def _safe_str(at, text_addr, vtbl=0x10263910):
    return _word(at, text_addr, vtbl)


def _dummy_vtable(base, count=0x28):
    return _word(base, *(0x50000000 + i * 4 for i in range(count)))


def _arc_mock(arc_base):
    return TraceCallMock(
        target=0x03ADF318,
        ret_r3=0,
        out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", arc_base))],
    )


def as_parse_cases():
    self_obj = 0x88000000
    data_ptr = 0x88000400
    parent_heap = 0x88000800
    new_heap = 0x88000C00
    heap_vtbl = 0x88001000
    res_vtbl = 0x88001400
    arc_base = 0x88002000
    root_addr = arc_base + 0x70
    elem_list_addr = root_addr + 0x40
    sub_lists_addr = elem_list_addr + 0x40
    buf_addr = 0x88003000
    elems_base = 0x88004000
    str_elements = 0x88005000
    str_common = 0x88005020

    def base_patches(guard=1, num_elems=0, elem_types=(62,)):
        import zlib

        params_hash = zlib.crc32(b"Parameters") & 0xFFFFFFFF
        type_idx_hash = zlib.crc32(b"TypeIndex") & 0xFFFFFFFF
        factory_tbl = 0x88007000
        objs_base = 0x88007800
        patches = [
            _dummy_vtable(heap_vtbl),
            _dummy_vtable(res_vtbl),
            _word(self_obj + 0x00, 0, 0, 0, 0, 0, 0, 0, 0),
            _word(self_obj + 0x20, res_vtbl),
            _word(self_obj + 0x240, 0, 0),
            _word(self_obj + 0x248, 0, 0, 0, 0, 0, 0, 0, 0, 0),
            _word(self_obj + 0x26C, 0, 0, 0, 0, 0, 0, 0),
            _word(self_obj + 0x2CC, 0),
            TraceMemPatch(self_obj + 0x2C8, b"\x00\x00\x00\x00"),
            _word(0x104867D8, guard),
            _word(0x104928E0, 0),
            _word(0x1046C8B0, 0x88006000),
            _word(0x10595364, 0x6B),
            _word(0x10595368, factory_tbl),
            _word(parent_heap + 0x0C, heap_vtbl),
            _word(parent_heap + 0xB8, 0x88006100),
            _cstr(parent_heap + 0x10, "ParentHeap"),
            _word(new_heap + 0x0C, heap_vtbl),
            _u16(new_heap + 0x90, 0x000F),
            _word(arc_base + 0x14, 0x40),
            _word(root_addr + 0x00, 0x11111111),
            _u16(root_addr + 0x04, 1, 0x10),
            _u16(root_addr + 0x08, 0, 0),
            _word(elem_list_addr + 0x00, 0x22222222),
            _u16(elem_list_addr + 0x04, num_elems, 0x10),
            _u16(elem_list_addr + 0x08, 0, 0),
            _cstr(str_elements, "Elements"),
            _cstr(str_common, "CommonParams"),
            _safe_str(0x10559598, str_elements),
            _safe_str(0x105595A0, str_common),
        ]
        for i in range(0x6B):
            patches.append(_word(factory_tbl + i * 0x10, 0, 0x50000100, 0, 0))
        for i, tidx in enumerate(elem_types):
            ea = elems_base + i * 0x80
            sla = sub_lists_addr + i * 12
            oa = objs_base + i * 0x20
            pa = oa + 0x08
            va = oa + 0x10
            # Note: dispatchBymlFactory reads obj at sla + (u16(sla+10) << 2)
            # and param at oa + (u16(oa+6) << 2). Put oa relative to sla via big offset?
            # Even simpler: place obj right after sub_lists_addr for single-elem OR use 0x20 stride!
            patches.append(_u16(ea + 0x00, tidx))
            patches.append(_word(ea + 0x04, *([0] * 9)))
            patches.append(_word(ea + 0x54, res_vtbl))
            obj_off_words = (oa - sla) >> 2
            patches.append(_word(sla + 0x00, 0x33330000 + i))
            patches.append(_u16(sla + 0x04, 0, 0, 1, obj_off_words))
            patches.append(_word(oa + 0x00, params_hash))
            patches.append(_u16(oa + 0x04, 1, (pa - oa) >> 2))
            patches.append(_word(pa + 0x00, type_idx_hash, (va - pa) >> 2))
            patches.append(_word(va + 0x00, tidx))
        return patches

    out = []
    # 1. Null parent heap, guard == 0
    out.append(
        TraceCase(0x03775F04, [self_obj, data_ptr, 0, 0], mem_patches=base_patches(guard=0), calls=[])
    )
    # 2. Dual heap, max_size < 168, createDualHeap returns 0
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(ret_r3=1),
                TraceCallMock(target=0x03625228, ret_r3=100),
                TraceCallMock(target=0x03624108, ret_r3=0),
            ],
        )
    )
    # 3. Non-dual heap, max_size < 168, createDualHeap returns 0
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=100),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=0),
            ],
        )
    )
    # 4. Non-dual heap, max_size >= 168, Elements list missing
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=512),
                TraceCallMock(ret_r3=512),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ADF278, ret_r3=0xFFFFFFFF),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 5. Non-dual heap, max_size >= 168, num_elements == 0
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=0),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=512),
                TraceCallMock(ret_r3=512),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 6. alloc fails (returns 0)
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=2),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=100),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 7. makeASResource fails (returns 0)
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=1),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=100),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=buf_addr),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ADF2C8, ret_r3=0),
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 8. Full success with all 6 switch cases + default + m4/m5 clamping >= 255
    elem_types = (6, 39, 62, 63, 64, 83, 99)
    n = len(elem_types)
    full_calls = [
        TraceCallMock(ret_r3=0),
        TraceCallMock(ret_r3=100),
        TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
        TraceCallMock(target=0x03624108, ret_r3=new_heap),
        _arc_mock(arc_base),
        TraceCallMock(target=0x03ADF278, ret_r3=0),
        TraceCallMock(ret_r3=buf_addr),
        TraceCallMock(target=0x04004FD0, ret_r3=0),
    ]
    for i in range(n):
        full_calls.append(TraceCallMock(target=0x03ADF2C8, ret_r3=0))
        full_calls.append(TraceCallMock(ret_r3=elems_base + i * 0x80))
        full_calls.append(TraceCallMock(target=0x030B0F34, ret_r3=0))
    for i in range(n):
        full_calls.append(TraceCallMock(target=0x0392BF64, ret_r3=1))
        full_calls.append(TraceCallMock(ret_r3=0x01 << (i % 3)))
    full_calls.extend(
        [
            TraceCallMock(ret_r3=0),
            TraceCallMock(target=0x03775EE4, ret_r3=elems_base),
            TraceCallMock(ret_r3=300),
            TraceCallMock(ret_r3=42),
            TraceCallMock(ret_r3=0),
        ]
    )
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=n, elem_types=elem_types),
            calls=full_calls,
        )
    )
    # The allocation callback changes the list count: the buffer keeps the first count, both
    # passes end at the count read afterwards, even if it changes again in between.
    for first_count, second_count in ((2, 1), (1, 2)):
        set_count = TraceOutWrite(1, 0, elem_list_addr + 0x04, struct.pack(">H", second_count))
        reset_count = TraceOutWrite(1, 0, elem_list_addr + 0x04, struct.pack(">H", 2))
        out.append(
            TraceCase(
                0x03775F04,
                [self_obj, data_ptr, 0, parent_heap],
                mem_patches=base_patches(num_elems=first_count, elem_types=(62, 63)),
                calls=[
                    TraceCallMock(ret_r3=0),
                    TraceCallMock(ret_r3=100),
                    TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                    TraceCallMock(target=0x03624108, ret_r3=new_heap),
                    _arc_mock(arc_base),
                    TraceCallMock(target=0x03ADF278, ret_r3=0),
                    TraceCallMock(ret_r3=buf_addr, out_writes=[set_count]),
                    TraceCallMock(target=0x04004FD0, ret_r3=0),
                    TraceCallMock(target=0x03ADF2C8, ret_r3=0),
                    TraceCallMock(ret_r3=elems_base),
                    TraceCallMock(target=0x030B0F34, ret_r3=0, out_writes=[reset_count]),
                    TraceCallMock(target=0x0392BF64, ret_r3=1),
                    TraceCallMock(ret_r3=0x02),
                    TraceCallMock(ret_r3=0),
                    TraceCallMock(target=0x03775EE4, ret_r3=0),
                    TraceCallMock(ret_r3=0),
                ],
            )
        )
    # 9. parseASResource returns false on 1st element
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=1, elem_types=(62,)),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=100),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=buf_addr),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ADF2C8, ret_r3=0),
                TraceCallMock(ret_r3=elems_base),
                TraceCallMock(target=0x030B0F34, ret_r3=0),
                TraceCallMock(target=0x0392BF64, ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 10. getFirstResource returns null
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=1, elem_types=(62,)),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=100),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=buf_addr),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ADF2C8, ret_r3=0),
                TraceCallMock(ret_r3=elems_base),
                TraceCallMock(target=0x030B0F34, ret_r3=0),
                TraceCallMock(target=0x0392BF64, ret_r3=1),
                TraceCallMock(ret_r3=0x02),
                TraceCallMock(ret_r3=0),
                TraceCallMock(target=0x03775EE4, ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 11. Multiple-inheritance thunk 0x03776A1C (subtracts 544 / 0x220 from this)
    out.append(
        TraceCase(
            0x03776A1C,
            [self_obj + 544, data_ptr, 0, parent_heap],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=100),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=0),
            ],
        )
    )
    # 12. Isolated-lib (mutation testing) cases with all external/exported calls mocked
    iso_full_patches = base_patches(num_elems=n, elem_types=elem_types)
    iso_full_patches.append(_word(buf_addr + n * 4, 0xDEADBEEF))
    iso_full = [
        TraceCallMock(ret_r3=1),  # isDualHeap
        TraceCallMock(target=0x03625228, ret_r3=512),
        TraceCallMock(target=0x03625228, ret_r3=512),
        TraceCallMock(target=0x03624108, ret_r3=new_heap),
        _arc_mock(arc_base),
        TraceCallMock(target=0x03ACFDBC, ret_r3=0x22222222),
        TraceCallMock(target=0x03ADF278, ret_r3=0),
        TraceCallMock(ret_r3=buf_addr),  # alloc
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x030B0C38, ret_r3=0),  # src->assureTerm
        TraceCallMock(target=0x030B0C38, ret_r3=0),  # src->assureTerm
        TraceCallMock(target=0x04004FD0, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
    ]
    for i in range(n):
        iso_full.append(TraceCallMock(target=0x0392D1B4, ret_r3=elems_base + i * 0x80))
        iso_full.append(TraceCallMock(target=0x030B0F34, ret_r3=0))
        iso_full.append(TraceCallMock(target=0x03AD41F4, ret_r3=0))
    iso_full.append(TraceCallMock(target=0x03AD41F4, ret_r3=0))
    for _ in range(4):
        iso_full.append(TraceCallMock(target=0x03ACFDFC, ret_r3=0))
    iso_full.append(TraceCallMock(target=0x03AD425C, ret_r3=0))
    for i in range(n):
        iso_full.append(TraceCallMock(target=0x0392BF64, ret_r3=1))
        iso_full.append(TraceCallMock(ret_r3=0x01 << (i % 3)))
    iso_full.extend(
        [
            TraceCallMock(ret_r3=0),  # applyResParameterArchive
            TraceCallMock(target=0x03775EE4, ret_r3=elems_base),
            TraceCallMock(ret_r3=300),  # m4
            TraceCallMock(ret_r3=42),  # m5
            TraceCallMock(ret_r3=0),  # adjust
        ]
    )
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=iso_full_patches,
            calls=iso_full,
        )
    )
    # 12a. The list count changes during the allocation, as in the linked cases above
    for first_count, second_count in ((2, 1), (1, 2)):
        set_count = TraceOutWrite(1, 0, elem_list_addr + 0x04, struct.pack(">H", second_count))
        reset_count = TraceOutWrite(1, 0, elem_list_addr + 0x04, struct.pack(">H", 2))
        out.append(
            TraceCase(
                0x03775F04,
                [self_obj, data_ptr, 0, parent_heap],
                mem_patches=base_patches(num_elems=first_count, elem_types=(62, 63)),
                calls=[
                    *iso_full[:7],
                    TraceCallMock(ret_r3=buf_addr, out_writes=[set_count]),
                    *iso_full[8:13],
                    TraceCallMock(target=0x0392D1B4, ret_r3=elems_base),
                    TraceCallMock(target=0x030B0F34, ret_r3=0, out_writes=[reset_count]),
                    *[TraceCallMock(target=0x03AD41F4, ret_r3=0) for _ in range(2)],
                    *[TraceCallMock(target=0x03ACFDFC, ret_r3=0) for _ in range(4)],
                    TraceCallMock(target=0x03AD425C, ret_r3=0),
                    TraceCallMock(target=0x0392BF64, ret_r3=1),
                    TraceCallMock(ret_r3=0x02),
                    TraceCallMock(ret_r3=0),  # applyResParameterArchive
                    TraceCallMock(target=0x03775EE4, ret_r3=0),
                    TraceCallMock(ret_r3=0),  # adjust
                ],
            )
        )
    # 12b. Non-dual heap boundary: max_size == 168 (must take >= 168 branch & call twice)
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=168),
                TraceCallMock(ret_r3=168),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=0),
            ],
        )
    )
    # 12c. Dual heap boundary: max_size == 168 (must take >= 168 branch & call twice)
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(),
            calls=[
                TraceCallMock(ret_r3=1),
                TraceCallMock(target=0x03625228, ret_r3=168),
                TraceCallMock(target=0x03625228, ret_r3=168),
                TraceCallMock(target=0x03624108, ret_r3=0),
            ],
        )
    )
    # 13. Isolated dual heap < 168 + alloc fails
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=2),
            calls=[
                TraceCallMock(ret_r3=1),
                TraceCallMock(target=0x03625228, ret_r3=100),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ACFDBC, ret_r3=0x22222222),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 14. Isolated non-dual heap < 168 + makeASResource fails
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=1),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=100),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ACFDBC, ret_r3=0x22222222),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=buf_addr),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x0392D1B4, ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    # 15. Isolated non-dual heap >= 168 + parseASResource fails
    out.append(
        TraceCase(
            0x03775F04,
            [self_obj, data_ptr, 0, parent_heap],
            mem_patches=base_patches(num_elems=1),
            calls=[
                TraceCallMock(ret_r3=0),
                TraceCallMock(ret_r3=512),
                TraceCallMock(ret_r3=512),
                TraceCallMock(target=0x037D36AC, ret_r3=0x88006200),
                TraceCallMock(target=0x03624108, ret_r3=new_heap),
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ACFDBC, ret_r3=0x22222222),
                TraceCallMock(target=0x03ADF278, ret_r3=0),
                TraceCallMock(ret_r3=buf_addr),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x0392D1B4, ret_r3=elems_base),
                TraceCallMock(target=0x030B0F34, ret_r3=0),
                TraceCallMock(target=0x03AD41F4, ret_r3=0),
                TraceCallMock(target=0x03AD41F4, ret_r3=0),
                *[TraceCallMock(target=0x03ACFDFC, ret_r3=0) for _ in range(4)],
                TraceCallMock(target=0x03AD425C, ret_r3=0),
                TraceCallMock(target=0x0392BF64, ret_r3=0),
                TraceCallMock(ret_r3=0),
            ],
        )
    )
    return out


def att_client_parse_cases():
    self_obj = 0x88000000
    data_ptr = 0x88000400
    heap = 0x88000800
    heap_vtbl = 0x88001000
    res_vtbl = 0x88001400
    arc_base = 0x88002000
    root_addr = arc_base + 0x70
    obj_addr = root_addr + 0x40
    params_addr = obj_addr + 0x20
    strs_addr = 0x88003000
    att_types_buf = 0x88004000
    checks_buf = 0x88004200
    check0 = 0x88004400

    def base_patches(num_checks=0, att_type="Lock", action_type="Talk", cold_enums=False):
        import zlib

        att_names = [
            "Action",
            "Lock",
            "SwordSearch",
            "Attack",
            "Appeal",
            "JumpRide",
            "NameBalloon",
            "LookOnly",
        ]
        att_type_hash = zlib.crc32(b"AttType") & 0xFFFFFFFF
        action_type_hash = zlib.crc32(b"ActionType") & 0xFFFFFFFF
        p0_addr = params_addr + 0x00
        p1_addr = params_addr + 0x08
        s_att_addr = strs_addr + 0x00
        s_act_addr = strs_addr + 0x20
        patches = [
            _dummy_vtable(heap_vtbl),
            _dummy_vtable(res_vtbl),
            _word(self_obj + 0x00, 0, 0, 0, 0, 0, 0, 0, 0),
            _word(self_obj + 0x20, res_vtbl),
            _word(self_obj + 0x24C, self_obj + 0x258, 0x10263950, 32),
            _word(self_obj + 0x278, 0, 0, 0, 0, 0, 0, 0),
            _word(self_obj + 0x2A0, self_obj + 0x2AC, 0x10263950, 32),
            _word(self_obj + 0x2D8, self_obj + 0x2E4, 0x10263950, 32),
            _word(self_obj + 0x310, self_obj + 0x31C, 0x10263950, 32),
            _word(self_obj + 0x33C, 0, checks_buf),
            _word(check0 + 0x00, *([0] * 19)),
            _word(heap + 0x0C, heap_vtbl),
            _word(0x1046C8B0, 0x88006000),
            _word(0x10492390, 1),
            _word(arc_base + 0x14, 0x40),
            _word(root_addr + 0x00, 0x11111111),
            _u16(root_addr + 0x04, num_checks, 0x20),
            _u16(root_addr + 0x08, 1, 0x10),
            _word(obj_addr + 0x00, 0x22222222),
            _u16(obj_addr + 0x04, 2, 0x08),
            _word(p0_addr, att_type_hash, ((s_att_addr - p0_addr) >> 2) & 0x00FFFFFF),
            _word(p1_addr, action_type_hash, ((s_act_addr - p1_addr) >> 2) & 0x00FFFFFF),
            _cstr(s_att_addr, att_type),
            _cstr(s_act_addr, action_type),
            _cstr(strs_addr + 0x40, "Obj"),
            _word(0x1047AFB4, strs_addr + 0x60),
            _cstr(strs_addr + 0x60, "Check_"),
            _word(0x10558200, 8, att_types_buf),
        ]
        for i, name in enumerate(att_names):
            sa = strs_addr + 0x100 + i * 0x20
            patches.append(_cstr(sa, name))
            patches.append(_word(att_types_buf + i * 4, sa))
        act_table = 0x104959AC
        act_names = ["None", "Talk"] + [f"Act{i}" for i in range(2, 42)]
        for i, name in enumerate(act_names):
            sa = strs_addr + 0x300 + i * 0x10
            patches.append(_cstr(sa, name))
            patches.append(_word(act_table + i * 4, sa))
        prio_table = 0x10492798
        prio_names = ["Default", "Enemy", "Npc", "Obj", "ObjLow", "ObjMiddle", "ObjHigh", "Bullet"]
        for i, name in enumerate(prio_names):
            sa = strs_addr + 0x700 + i * 0x10
            patches.append(_cstr(sa, name))
            patches.append(_word(prio_table + i * 4, sa))
        if cold_enums:
            patches.extend(
                [
                    _word(0x10485EA0, 0),
                    _word(0x10485EA4, 0),
                    _word(0x104959A8, 0),
                    _word(0x10485EA8, 0),
                    _word(0x10485EAC, 0),
                    _word(0x104927B8, 0),
                ]
            )
        else:
            patches.extend(
                [
                    _word(0x10485EA0, 1),
                    _word(0x10485EA4, 1),
                    _word(0x104959A8, act_table),
                    _word(0x10485EA8, 1),
                    _word(0x10485EAC, 1),
                    _word(0x104927B8, prio_table),
                ]
            )
        return patches

    def prio_str(i):
        return strs_addr + 0x700 + i * 0x10

    def ctor_prio_mock():
        return TraceCallMock(
            target=0x035E07C0,
            ret_r3=0,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">II", self_obj + 0x31C, 0x10263910))],
        )

    out = []
    # 1. Null data
    out.append(TraceCase(0x035DEAC0, [self_obj, 0, 0, heap], mem_patches=base_patches(), calls=[]))
    # 2. Cold enum init + num_checks == 0 + PriorityType matches index 3 ("Obj")
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=base_patches(num_checks=0, cold_enums=True),
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x030BB668, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x0420CE6C, ret_r3=0),
                TraceCallMock(target=0x030AC648, ret_r3=0),
                TraceCallMock(target=0x030BB69C, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030BB668, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x0420CE6C, ret_r3=0),
                TraceCallMock(target=0x030AC648, ret_r3=0),
                TraceCallMock(target=0x030BB69C, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(ret_r3=0),
                ctor_prio_mock(),
                *[TraceCallMock(target=0x035E0368, ret_r3=prio_str(i)) for i in range(4)],
                TraceCallMock(target=0x04004FD0, ret_r3=0),
            ],
        )
    )
    # 3. Warm enums + num_checks == 1, AttCheck::make returns null
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=base_patches(num_checks=1),
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(ret_r3=checks_buf),
                TraceCallMock(target=0x035DBDD8, ret_r3=0),
            ],
        )
    )
    # 4. Warm enums + num_checks == 1, AttCheck::make succeeds
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=base_patches(num_checks=1),
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(ret_r3=checks_buf),
                TraceCallMock(target=0x035DBDD8, ret_r3=check0),
                TraceCallMock(target=0x030B0DF8, ret_r3=0),
                TraceCallMock(target=0x035E0614, ret_r3=0),
                TraceCallMock(target=0x035E0630, ret_r3=0),
                TraceCallMock(ret_r3=0),
                ctor_prio_mock(),
                *[TraceCallMock(target=0x035E0368, ret_r3=prio_str(i)) for i in range(4)],
                TraceCallMock(target=0x04004FD0, ret_r3=0),
            ],
        )
    )
    # 5. Unknown AttType + unknown ActionType + PriorityType fallback (no match -> Obj)
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=base_patches(num_checks=0, att_type="Unknown", action_type="Unknown"),
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(
                    ret_r3=0,
                    out_writes=[TraceOutWrite(1, 0, self_obj + 0x31C, b"Unknown\x00")],
                ),
                ctor_prio_mock(),
                *[TraceCallMock(target=0x035E0368, ret_r3=prio_str(i)) for i in range(8)],
                TraceCallMock(target=0x035E0368, ret_r3=prio_str(3)),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
            ],
        )
    )
    # 6. heap == 0 (calls HeapMgr::getCurrentHeap) + alloc fails
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, 0],
            mem_patches=base_patches(num_checks=1),
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030AA1AC, ret_r3=heap),
                TraceCallMock(ret_r3=0),
                TraceCallMock(target=0x035DBDD8, ret_r3=0),
            ],
        )
    )
    # 7. PriorityType matches index 0 ("Default")
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=base_patches(num_checks=0, att_type="Action", action_type="None"),
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(
                    ret_r3=0,
                    out_writes=[TraceOutWrite(1, 0, self_obj + 0x31C, b"Default\x00")],
                ),
                ctor_prio_mock(),
                TraceCallMock(target=0x035E0368, ret_r3=prio_str(0)),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
            ],
        )
    )
    # 8. Isolated-lib (mutation testing): num_checks == 1 + match + sentinel after buffer
    iso_check_patches = base_patches(num_checks=1, cold_enums=False)
    iso_check_patches.append(_word(checks_buf + 4, 0xDEADBEEF))
    iso_check_calls = [
        _arc_mock(arc_base),
        TraceCallMock(target=0x03ACFDBC, ret_r3=0),
        TraceCallMock(target=0x03ADEA7C, ret_r3=0),
        *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(2 * 3)],
        TraceCallMock(target=0x03ACFDBC, ret_r3=0),
        TraceCallMock(target=0x03ADEA7C, ret_r3=1),
        *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(2 * 3)],
        TraceCallMock(target=0x03AD425C, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x030B0C38, ret_r3=0),
        TraceCallMock(target=0x030B0C38, ret_r3=0),
        TraceCallMock(target=0x04004FD0, ret_r3=0),
        TraceCallMock(target=0x03ACFDFC, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x04004FD0, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x030B0C38, ret_r3=0),
        TraceCallMock(target=0x030B0C38, ret_r3=0),
        TraceCallMock(target=0x04004FD0, ret_r3=0),
        TraceCallMock(target=0x03ACFDFC, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x04004FD0, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x030B0C38, ret_r3=0),
        TraceCallMock(target=0x030B0C38, ret_r3=0),
        TraceCallMock(target=0x04004FD0, ret_r3=0),
        TraceCallMock(target=0x03ACFDFC, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x030B0FBC, ret_r3=0),
        TraceCallMock(target=0x04004FD0, ret_r3=0),
        TraceCallMock(target=0x030AA1AC, ret_r3=heap),
        TraceCallMock(ret_r3=checks_buf),
        TraceCallMock(target=0x035E0640, ret_r3=root_addr + 0x80),
        TraceCallMock(target=0x035E0648, ret_r3=checks_buf),
        TraceCallMock(target=0x035DBDD8, ret_r3=check0),
        TraceCallMock(target=0x035E0648, ret_r3=checks_buf),
        TraceCallMock(
            target=0x035E0650,
            ret_r3=check0,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">II", strs_addr + 0x60, 0x102EEFC4))],
        ),
        TraceCallMock(target=0x03AD41F4, ret_r3=0),
        TraceCallMock(target=0x035E0114, ret_r3=0),
        TraceCallMock(
            target=0x035E0614,
            ret_r3=0,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">II", 1, root_addr + 0x8C))],
        ),
        TraceCallMock(
            target=0x035E0630,
            ret_r3=0,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", checks_buf + 4))],
        ),
        TraceCallMock(ret_r3=0),
        TraceCallMock(target=0x035E0814, ret_r3=self_obj + 0x310),
        ctor_prio_mock(),
        TraceCallMock(target=0x035E0368, ret_r3=prio_str(0)),
        TraceCallMock(target=0x035E0230, ret_r3=0),
        TraceCallMock(target=0x035E0280, ret_r3=1),
        TraceCallMock(target=0x035E0100, ret_r3=0),
        TraceCallMock(target=0x035E081C, ret_r3=0),
        TraceCallMock(target=0x035E0100, ret_r3=0),
    ]
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, 0],
            mem_patches=iso_check_patches,
            calls=iso_check_calls,
        )
    )
    # 8b. Isolated-lib: 32-char string triggers len >= cap clamp in copySafeStrToFixed32
    long_patches = base_patches(num_checks=0)
    long_str_addr = strs_addr + 0x900
    long_patches.append(_cstr(long_str_addr, "A" * 32))
    long_patches.append(_word(0x10492798 + 3 * 4, long_str_addr))
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=long_patches,
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ACFDBC, ret_r3=0),
                TraceCallMock(target=0x03ADEA7C, ret_r3=0),
                *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(2 * 3)],
                TraceCallMock(target=0x03ACFDBC, ret_r3=0),
                TraceCallMock(target=0x03ADEA7C, ret_r3=1),
                *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(2 * 3)],
                TraceCallMock(target=0x03AD425C, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(ret_r3=0),
                TraceCallMock(target=0x035E0814, ret_r3=self_obj + 0x310),
                ctor_prio_mock(),
                TraceCallMock(target=0x035E0368, ret_r3=prio_str(0)),
                TraceCallMock(target=0x035E0230, ret_r3=0),
                TraceCallMock(target=0x035E0280, ret_r3=1),
                TraceCallMock(target=0x035E0100, ret_r3=0),
                TraceCallMock(target=0x035E081C, ret_r3=0),
                TraceCallMock(target=0x035E0100, ret_r3=0),
            ],
        )
    )
    # 9. Isolated-lib: shared-prefix non-matching AttType ("Loot" vs "Lock") + alloc fails + mChecks.mSize == 1 < num_checks == 2
    att9_patches = base_patches(num_checks=2, att_type="Loot", action_type="Unknown")
    att9_patches.append(_word(self_obj + 0x33C, 1, checks_buf))
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=att9_patches,
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ACFDBC, ret_r3=0),
                TraceCallMock(target=0x03ADEA7C, ret_r3=0),
                *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(8 * 3)],
                TraceCallMock(target=0x03ACFDBC, ret_r3=0),
                TraceCallMock(target=0x03ADEA7C, ret_r3=1),
                *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(41 * 3)],
                TraceCallMock(target=0x03AD425C, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(ret_r3=0),  # alloc fails, mChecks.mSize stays 1
                TraceCallMock(target=0x035E0640, ret_r3=root_addr + 0x80),
                TraceCallMock(target=0x035E0648, ret_r3=checks_buf),
                TraceCallMock(target=0x035DBDD8, ret_r3=check0),
                TraceCallMock(target=0x035E0648, ret_r3=checks_buf),
                TraceCallMock(
                    target=0x035E0650,
                    ret_r3=check0,
                    out_writes=[
                        TraceOutWrite(0, 0, 0, struct.pack(">II", strs_addr + 0x60, 0x102EEFC4))
                    ],
                ),
                TraceCallMock(target=0x03AD41F4, ret_r3=0),
                TraceCallMock(target=0x035E0114, ret_r3=0),
                TraceCallMock(
                    target=0x035E0614,
                    ret_r3=0,
                    out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">II", 1, root_addr + 0x8C))],
                ),
                TraceCallMock(
                    target=0x035E0630,
                    ret_r3=0,
                    out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", checks_buf + 4))],
                ),
                TraceCallMock(ret_r3=0),  # applyResParameterArchive
                TraceCallMock(target=0x035E0814, ret_r3=self_obj + 0x310),
                ctor_prio_mock(),
                TraceCallMock(target=0x035E0368, ret_r3=prio_str(0)),
                TraceCallMock(target=0x035E0230, ret_r3=0),
                TraceCallMock(target=0x035E0280, ret_r3=1),
                TraceCallMock(target=0x035E0100, ret_r3=0),
                TraceCallMock(target=0x035E081C, ret_r3=0),
                TraceCallMock(target=0x035E0100, ret_r3=0),
            ],
        )
    )
    # 10. Isolated-lib: missing params (searchResParam == -1) + num_checks == 0 + no PriorityType match
    out.append(
        TraceCase(
            0x035DEAC0,
            [self_obj, data_ptr, 0, heap],
            mem_patches=base_patches(num_checks=0, att_type="Unknown", action_type="Unknown"),
            calls=[
                _arc_mock(arc_base),
                TraceCallMock(target=0x03ACFDBC, ret_r3=0),
                TraceCallMock(target=0x03ADEA7C, ret_r3=0),
                *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(8 * 3)],
                TraceCallMock(target=0x03ACFDBC, ret_r3=0),
                TraceCallMock(target=0x03ADEA7C, ret_r3=1),
                *[TraceCallMock(target=0x030B0C38, ret_r3=0) for _ in range(41 * 3)],
                TraceCallMock(target=0x03AD425C, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x030B0C38, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(target=0x03ACFDFC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x030B0FBC, ret_r3=0),
                TraceCallMock(target=0x04004FD0, ret_r3=0),
                TraceCallMock(ret_r3=0),
                TraceCallMock(target=0x035E0814, ret_r3=self_obj + 0x310),
                ctor_prio_mock(),
                *[
                    c
                    for i in range(8)
                    for c in (
                        TraceCallMock(target=0x035E0368, ret_r3=prio_str(i)),
                        TraceCallMock(target=0x035E0230, ret_r3=0),
                        TraceCallMock(target=0x035E0280, ret_r3=0),
                        TraceCallMock(target=0x035E0100, ret_r3=0),
                    )
                ],
                TraceCallMock(target=0x035E0368, ret_r3=prio_str(3)),
                TraceCallMock(target=0x035E0230, ret_r3=0),
                TraceCallMock(target=0x035E081C, ret_r3=0),
                TraceCallMock(target=0x035E0100, ret_r3=0),
                TraceCallMock(target=0x035E0100, ret_r3=0),
            ],
        )
    )
    return out
