"""Headered and legacy resource size tables with sorted hash and path entries."""

import struct
import zlib

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

from .resource_callers import BUFFER, HANDLE, LOAD, RESOURCE, loaded, sync_load, words


TASK_ARG = 0x88000000
TASK_HEAPS = 0x88000100
ALLOCATIONS = 0x88010000
MANAGER = 0x90000000
MANAGER_UPPER = 0x488558
# Offsets of subobjects whose constructors allocate them if they are at address zero.
ALLOCATED_LOWER = [0xD0, 0xD4, 0x114, 0x11C, *range(0x1CC, 0x22C, 8)]
ALLOCATED_LOWER += [*range(0x22C, 0x2AC, 16), 0x2AC, 0x2B4]
ALLOCATED_UPPER = [0x3C, 0x4C, 0x68, 0xC0, 0x118, 0x1B0, 0x1C4, 0x1D8, 0x3C8]
ALLOCATED_UPPER += [0x4AC, 0x4B0, 0x4B4, 0x4B8, 0x4CC, 0x4DC, 0x5B0]


def filled(at, size):
    """Nonzero memory, so that missing stores are noticed. The range may wrap around."""
    patches = []
    while size:
        at &= 0xFFFFFFFF
        count = min(size, 0x1000 - at % 0x1000)
        patches.append(TraceMemPatch(at, b"\xa5" * count))
        at += count
        size -= count
    return patches


def manager_cases(linked):
    def construct(self, calls, at=None):
        at = self if at is None else at
        return TraceCase(
            0x037E94E4,
            [self, TASK_ARG],
            mem_patches=[
                *filled(at, 0x300),
                *filled(at + MANAGER_UPPER, 0x5C0),
                *filled(ALLOCATIONS, 0x6000),
                words(TASK_ARG, TASK_HEAPS),
                words(TASK_HEAPS, 0x88000200, 0x88000300, 0x88000400, 0, 0, 1),
            ],
            calls=calls,
        )

    allocations = [
        TraceCallMock(ret_r3=ALLOCATIONS + i * 0x100, ret_r4=i + 1) for i in range(80)
    ]
    yield construct(MANAGER, allocations)
    yield construct(0, [TraceCallMock(ret_r3=MANAGER), *allocations[1:]], MANAGER)
    yield construct(0, [TraceCallMock()])
    # A drive name that does not fit into its buffer is cut off.
    small_buffer = TraceOutWrite(0, 0, 8, struct.pack(">I", 2))
    cut_off = list(allocations)
    cut_off[7] = TraceCallMock(0x030B0FBC, out_writes=[small_buffer])
    yield construct(MANAGER, cut_off)
    failures = [TraceCallMock() for _ in range(80)]
    # These map the last page. Without the linked callees, the runner captures all argument
    # registers of a call and would read past the end of memory through an unused -1.
    offsets = [*ALLOCATED_LOWER, *(MANAGER_UPPER + at for at in ALLOCATED_UPPER)]
    for offset in offsets if linked else []:
        yield construct(-offset & 0xFFFFFFFF, allocations)
        yield construct(-offset & 0xFFFFFFFF, failures)

    for can_submit in (0, 1):
        yield TraceCase(
            0x037EC2F0,
            [MANAGER],
            mem_patches=[
                *filled(MANAGER, 0x200),
                words(MANAGER + 0xE4, 0x88000200),
                words(MANAGER + 0x100, 0x88000300),
                words(MANAGER + 0x4889A8, 0x88000400),
            ],
            calls=[TraceCallMock(ret_r3=can_submit)],
        )


def extension_cases():
    path, out, ext, buffer, text = (0x88000000 + i * 0x100 for i in range(5))
    entries, names = 0x88000500, 0x88000600
    compressed, empty = 0x1031FD70, text + 0x90

    def lookup(ext_text, position, stored, calls):
        pointers = [names + i * 0x20 for i in range(len(stored))]
        patches = [
            words(path, text, 0x10263910),
            TraceMemPatch(text, b"Model/Item.bfres\0"),
            words(out, buffer, 0x10263950, 4),
            words(ext, ext_text, 0x10263910),
            TraceMemPatch(text + 0x80, b"bxml\0"),
            TraceMemPatch(empty, b"\0unused\0"),
            words(MANAGER + 0x48871C, len(stored), 8, entries),
            words(entries, *pointers, names, names),
        ]
        for at, name in zip(pointers, stored):
            patches += [words(at, at + 8, 0x10263910), TraceMemPatch(at + 8, name)]
        return TraceCase(
            0x037F050C,
            [MANAGER, path, out, position & 0xFFFFFFFF, ext],
            mem_patches=patches,
            calls=calls,
        )

    for position in (-1, 0, 3, 4, 5):
        yield lookup(compressed, position, [], [])
    # The string becomes empty while its length is calculated.
    clear = TraceOutWrite(0, 0, 0, struct.pack(">I", empty))
    yield lookup(
        compressed,
        0,
        [],
        [*[TraceCallMock()] * 3, TraceCallMock(out_writes=[clear])],
    )
    stored = [b"bars\0", b"bxml\0", b"byml\0", b"sarc\0"]
    for count in (1, 2, 4):
        for results in ((0,), (-1, 0), (-1, -1, 0), (1, 0), (1, 1), (-1, 1), (-1, -1, 1)):
            # Three comparisons with the extensions of compressed files come first.
            calls = [*[0] * 9, *(result & 0xFFFFFFFF for result in results)]
            calls = [TraceCallMock(ret_r3=value) for value in calls]
            yield lookup(text + 0x80, 4, stored[:count], calls)


def unit_allocation_cases():
    thread, queue, task, unit, arg = (0x88000000 + i * 0x100 for i in range(5))
    node = 0x10

    def returns(value):
        return TraceCallMock(ret_r3=value)

    def process_queue(lane, result):
        begin = struct.pack(">III", task, task + 0x40 + node, node)
        end = struct.pack(">I", task + 0x40)
        processed = [returns(lane), returns(0), returns(0)] if lane >= 5 else [returns(lane)]
        return [
            returns(0),
            TraceCallMock(0x036283EC, out_writes=[TraceOutWrite(0, 0, 0, begin)]),
            TraceCallMock(0x03628460, out_writes=[TraceOutWrite(0, 0, 0, end)]),
            *processed,
            returns(result),
            returns(0),
        ]

    for lane in (4, 5, 6):
        for initialized in (0, 1):
            first = [returns(0), *process_queue(lane, 0), returns(0), returns(0), returns(0)]
            for calls in (
                [returns(unit), returns(initialized)],
                [returns(0), *process_queue(lane, unit), returns(initialized)],
                [*first, *process_queue(lane, unit), returns(initialized)],
            ):
                yield TraceCase(
                    0x037F24E0,
                    [MANAGER, arg],
                    mem_patches=[
                        *filled(MANAGER, 0x300),
                        words(MANAGER + 0xE4, thread),
                        words(thread + 0x12C, queue),
                        *filled(task, 0x100),
                        words(task, lane << 24),
                        words(arg, 0x88000500),
                    ],
                    calls=calls,
                )


def zeroed(at, size):
    patches = []
    while size:
        at &= 0xFFFFFFFF
        count = min(size, 0x1000 - at % 0x1000)
        patches.append(TraceMemPatch(at, b"\x00" * count))
        at += count
        size -= count
    return patches


def material_table_cases(linked):
    table = 0x88100000
    arch_ptr = 0x88000000
    arch_data = 0x88000100
    name_buf = 0x88001000
    str_heap = 0x88002000
    heap_vtbl = 0x88002100
    key_str = 0x88002200

    mat_calls = [] if linked else [TraceCallMock(0x030C5D30)]
    for _ in range(36):
        mat_calls.append(TraceCallMock(ret_r3=name_buf))
        if not linked:
            mat_calls.append(TraceCallMock(0x030C5D30))
        for _ in range(36):
            mat_calls.append(TraceCallMock(ret_r3=name_buf))
            if not linked:
                mat_calls.append(TraceCallMock(0x030C5D30))
                mat_calls.append(TraceCallMock(0x03AD4F2C))
    mat_calls.append(TraceCallMock(ret_r3=0))

    yield TraceCase(
        0x034C6E08,
        [table, str_heap, arch_ptr],
        mem_patches=[
            *zeroed(table, 0x6B00),
            words(arch_ptr, arch_data),
            TraceMemPatch(name_buf, b"Stone\0"),
            TraceMemPatch(0x10549DB0, struct.pack(">ff", 1.25, -2.5)),
        ],
        calls=mat_calls,
    )

    def sub_case(num_lists, n_objs0, n_objs2, empty_bytes, dst_buf_size):
        # Use non-zero root_offset (0x10) so base + root_offset + 0x30u mutants are killed.
        patches = [
            *zeroed(table + 0x6AE0, 0x12B00),
            words(arch_ptr, arch_data),
            words(arch_data + 0x14, 0x10),
            words(arch_data + 0x40, 0, (num_lists << 16) | 3, 0),
            words(arch_data + 0x4C, 0, 0, (n_objs0 << 16) | 9),
            words(arch_data + 0x58, 0, 0, 0),
            words(arch_data + 0x64, 0, 0, (n_objs2 << 16) | 11),
            words(str_heap + 0xC, heap_vtbl),
            words(heap_vtbl + 0x2C, 0x50000010),
            TraceMemPatch(name_buf, b"Stone\0"),
            TraceMemPatch(name_buf + 0x10, b"submat_0\0"),
            TraceMemPatch(name_buf + 0x40, empty_bytes),
            words(key_str, name_buf + 0x10, 0x10263910),
            words(0x10549FEC, name_buf + 0x40, 0x10263910),
        ]
        for i in range(n_objs0):
            patches.append(words(arch_data + 0x70 + i * 8, 0x100 + i, (i + 2) << 16))
        for i in range(n_objs2):
            patches.append(words(arch_data + 0x90 + i * 8, 0x200 + i, (i + 3) << 16))
        rows0 = min(n_objs0, 36)
        rows2 = min(n_objs2, 36)
        for base_off, count in (
            (0x6C90, rows0),
            (0xCFB4, rows0 if num_lists >= 2 else 0),
            (0x132D8, rows2 if num_lists >= 3 else 0),
        ):
            for i in range(count):
                row = table + base_off + i * 0x2C0
                for j in range(12):
                    param = row + 0x1C + j * 0x38
                    patches.append(
                        words(param + 0xC, param + 0x18, 0x102CC75C, dst_buf_size)
                    )

        copied = empty_bytes.split(b"\0", 1)[0][:31]

        def append_rows(count):
            for _ in range(count):
                calls.append(TraceCallMock(ret_r3=name_buf))
                if not linked:
                    calls.append(TraceCallMock(0x030C5D30))
                for _ in range(12):
                    calls.append(TraceCallMock(ret_r3=key_str))
                    calls.append(TraceCallMock(ret_r3=0 if linked else key_str))
                    first_move = (
                        TraceCallMock(
                            0x04004FD0,
                            out_writes=[TraceOutWrite(0, 0, 0, copied)],
                        )
                        if copied
                        else TraceCallMock(0x04004FD0)
                    )
                    calls.append(first_move)
                    if not linked:
                        calls.append(TraceCallMock(0x030C5D30))
                        calls.append(TraceCallMock(0x03AD4F2C))
                    calls.append(TraceCallMock(0x04004FD0))

        calls = []
        if not linked:
            calls.append(TraceCallMock(0x030C5D30))
        calls.append(TraceCallMock(ret_r3=str_heap))
        append_rows(rows0)
        if num_lists >= 2:
            if not linked:
                calls.append(TraceCallMock(0x030C5D30))
            append_rows(rows0)
        if num_lists >= 3:
            if not linked:
                calls.append(TraceCallMock(0x030C5D30))
            append_rows(rows2)
        calls.append(TraceCallMock(0x50000010))
        calls.append(TraceCallMock(0x034C6FC4))
        return TraceCase(
            0x034C6FF4,
            [table, str_heap, arch_ptr],
            mem_patches=patches,
            calls=calls,
        )

    yield sub_case(1, 0, 0, b"\0", 32)
    yield sub_case(2, 1, 0, b"\0", 32)
    yield sub_case(3, 2, 2, b"abc\0", 32)
    yield sub_case(3, 1, 1, b"a" * 40 + b"\0", 4)
    yield sub_case(1, 37, 0, b"\0", 32)

    # Caller 0x038dcb00 (loadPhysMaterialTables): exercises both loadMaterialTable and
    # loadSubMaterialTable end-to-end when linked.
    if linked:
        sys_data = 0x88040000
        mat_call = loaded(
            0x038DCB00,
            [sys_data, str_heap, table],
            [
                *zeroed(table, 0x19600),
                *zeroed(sys_data + 0x8D60, 0x20),
                words(BUFFER, arch_data),
                words(arch_data + 0x14, 0),
                words(arch_data + 0x30, 0, (1 << 16) | 3, 0),
                words(arch_data + 0x3C, 0, 0, 0),
                words(str_heap + 0xC, heap_vtbl),
                words(heap_vtbl + 0x2C, 0x50000010),
                TraceMemPatch(name_buf, b"Stone\0"),
                TraceMemPatch(0x10549DB0, struct.pack(">ff", 1.25, -2.5)),
            ],
            [HANDLE],
        )
        load_res = sync_load()[:-1]
        mat_call.calls.extend(load_res)
        mat_call.calls.extend(TraceCallMock(ret_r3=name_buf) for _ in range(36 * 37))
        mat_call.calls.append(TraceCallMock(ret_r3=0))
        mat_call.calls.append(TraceCallMock(ret_r3=HANDLE))
        mat_call.calls.extend(load_res)
        mat_call.calls.extend(
            [
                TraceCallMock(ret_r3=str_heap),
                TraceCallMock(0x50000010),
                TraceCallMock(0x034C6FC4),
            ]
        )
        yield mat_call


def awareness_cases(linked):
    awareness = 0x88000000
    heap = 0x88001000
    unit = 0x88002000
    res = 0x88003000
    vtbl = 0x88004000
    arch = 0x88005000
    pool1, pool2, pool3 = 0x88010000, 0x88011000, 0x88012000

    def build_archive(base, obj_specs, list_idx=0):
        # Root list at base + 0x40 (root_offset = 0x10), child lists at base + 0x4c (+12 bytes).
        num_lists = list_idx + 1
        root_addr = base + 0x40
        list_base = root_addr + 0xC
        obj_base = list_base + num_lists * 12
        list_addr = list_base + list_idx * 12
        patches = [
            words(base + 0x14, 0x10),
            words(root_addr, 0, (num_lists << 16) | 3, 0),
            words(
                list_addr,
                0,
                0,
                (len(obj_specs) << 16) | ((obj_base - list_addr) // 4),
            ),
        ]
        param_cur = obj_base + len(obj_specs) * 8
        data_cur = param_cur + sum(len(params) for _, params in obj_specs) * 8
        for idx, (target_hash, params) in enumerate(obj_specs):
            obj_addr = obj_base + idx * 8
            p_off_words = (param_cur - obj_addr) // 4
            patches.append(
                words(obj_addr, target_hash, (len(params) << 16) | p_off_words)
            )
            for p_hash, val in params:
                d_off_words = (data_cur - param_cur) // 4
                patches.append(words(param_cur, p_hash, d_off_words))
                patches.append(words(data_cur, val & 0xFFFFFFFF))
                param_cur += 8
                data_cur += 4
        return patches

    def load_mocks(ok=True):
        if not linked:
            return [TraceCallMock(ret_r3=res if ok else 0)]
        return [
            TraceCallMock(0x037ED494),
            TraceCallMock(0x040050C0, ret_r3=heap),
            TraceCallMock(0x037EE09C, ret_r3=1),
            TraceCallMock(0x037EE0E0, ret_r3=1),
            TraceCallMock(0x04004FD0),
            TraceCallMock(
                0x036295E4,
                ret_r3=0,
                out_writes=[
                    TraceOutWrite(
                        0, 0, (-0xC) & 0xFFFFFFFF, struct.pack(">III", 2 << 24, 4, unit)
                    )
                ],
            ),
            TraceCallMock(0x037EEBBC),
            TraceCallMock(0x036296F8, ret_r3=0),
            TraceCallMock(0x037F573C, ret_r3=0),
            TraceCallMock(0x037F58B8, ret_r3=1 if ok else 0),
        ]

    def unload_mocks():
        if not linked:
            return [TraceCallMock()]
        return [
            TraceCallMock(0x036295E4, ret_r3=0),
            TraceCallMock(
                0x037EEBBC,
                out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">III", 1 << 24, 0, 0))],
            ),
        ]

    def prologue_mocks():
        if linked:
            return []
        return [TraceCallMock(), TraceCallMock(), TraceCallMock()]

    def epilogue_mocks(loaded_still_active=True):
        if not linked:
            return [TraceCallMock(), TraceCallMock()]
        if loaded_still_active:
            return [
                TraceCallMock(0x036295E4, ret_r3=0),
                TraceCallMock(0x037EEBBC),
            ]
        return []

    def base_patches(extra):
        return [
            *filled(awareness, 0xD0),
            *filled(pool1, 0x1000),
            *filled(pool2, 0x1000),
            *filled(pool3, 0x1000),
            words(awareness + 0x84, 0, 0, 0, 0, 0),
            words(awareness + 0x98, 0, 0, 0, 0, 0),
            words(awareness + 0xAC, 0, 0, 0, 0, 0),
            words(awareness + 0xC4, heap),
            words(0x1047C3C8, MANAGER),
            words(0x1046C920, MANAGER),
            words(MANAGER + 0x60, heap),
            words(heap + 0x80, awareness),
            words(0x10485EEC, 0),
            words(unit + 0x20, res),
            words(res, vtbl, arch),
            words(vtbl + 0xC, 0x50000000),
            *extra,
        ]

    # 1) Null heap early return.
    yield TraceCase(0x03178F48, [awareness], mem_patches=[words(awareness + 0xC4, 0)])

    # 2) Resource load failure & dynamic cast failure in section 1.
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches([]),
        calls=[*prologue_mocks(), *load_mocks(False), *epilogue_mocks()],
    )
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches([]),
        calls=[
            *prologue_mocks(),
            *load_mocks(True),
            TraceCallMock(0x50000000, ret_r3=0),
            *epilogue_mocks(),
        ],
    )

    def archive_lookup_mocks(arch_addr, list_idx=0):
        ms = [
            TraceCallMock(0x50000000, ret_r3=1),
            TraceCallMock(
                0x03ADF318,
                out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", arch_addr))],
            ),
        ]
        if not linked:
            ms.append(TraceCallMock(0x03ACFDBC, ret_r3=0))
        ms.append(TraceCallMock(0x03ADF278, ret_r3=list_idx))
        return ms

    # 3) Empty object list and allocation failure in section 1.
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(build_archive(arch, [])),
        calls=[
            *prologue_mocks(),
            *load_mocks(True),
            *archive_lookup_mocks(arch),
            *epilogue_mocks(),
        ],
    )
    sec1_objs = [(0x101, [(1, 0), (2, 1)]), (0x102, [(3, 1)])]
    sec2_objs = [(0x201, [(4, 1), (5, 0)]), (0x202, [(6, 1)])]
    sec3_objs = [
        (0x301, [(10, 1), (11, 2), (12, 3), (13, 4), (14, 5)]),
        (0x302, [(10, 6), (11, 7), (12, 8), (13, 9), (14, 10)]),
    ]
    arch1, arch2, arch3 = arch, arch + 0x200, arch + 0x400
    all_arch_patches = [
        *build_archive(arch1, sec1_objs, list_idx=1),
        *build_archive(arch2, sec2_objs, list_idx=0),
        *build_archive(arch3, sec3_objs, list_idx=0),
    ]
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(all_arch_patches),
        calls=[
            *prologue_mocks(),
            *load_mocks(True),
            *archive_lookup_mocks(arch1, list_idx=1),
            TraceCallMock(0x0308E60C, ret_r3=0),
            *epilogue_mocks(),
        ],
    )

    def sec1_success_mocks(pre_full=False):
        ms = [
            *load_mocks(True),
            *archive_lookup_mocks(arch1, list_idx=1),
            TraceCallMock(0x0308E60C, ret_r3=pool1),
            TraceCallMock(0x03869894, ret_r3=0x10),
            TraceCallMock(ret_r3=pool1),
            TraceCallMock(0x03869894, ret_r3=0x20),
            TraceCallMock(ret_r3=pool1 + 0x1C),
            *unload_mocks(),
        ]
        return ms

    def sec2_success_mocks(pre_full=False):
        ms = [
            *load_mocks(True),
            *archive_lookup_mocks(arch2),
            TraceCallMock(0x0308E60C, ret_r3=pool2),
            TraceCallMock(0x03869924, ret_r3=0x40),
        ]
        if pre_full or not linked:
            ms.append(TraceCallMock(ret_r3=pool2))
        ms.append(TraceCallMock(0x03869924, ret_r3=0x80))
        if pre_full or not linked:
            ms.append(TraceCallMock(ret_r3=pool2 + 0x1C))
        ms.extend(unload_mocks())
        return ms

    def sec3_success_mocks(arch_addr=arch3):
        return [
            *load_mocks(True),
            *archive_lookup_mocks(arch_addr),
            TraceCallMock(0x0308E60C, ret_r3=pool3),
            TraceCallMock(ret_r3=pool3),
            TraceCallMock(ret_r3=pool3 + 0x2C),
            *unload_mocks(),
        ]

    # 4) Full success across all 3 sections (normal + pre-filled sets hitting find/overwrite).
    for pre_full in (False, True):
        extra = list(all_arch_patches)
        if pre_full:
            extra.extend(
                [
                    words(awareness + 0x84 + 0xC, 2),
                    words(awareness + 0x98 + 0xC, 2),
                    words(awareness + 0xAC + 0xC, 2),
                ]
            )
        yield TraceCase(
            0x03178F48,
            [awareness],
            mem_patches=base_patches(extra),
            calls=[
                *prologue_mocks(),
                *sec1_success_mocks(pre_full),
                *sec2_success_mocks(pre_full),
                *sec3_success_mocks(),
                *epilogue_mocks(loaded_still_active=False),
            ],
        )

    # 5) Section 2 fail (cast=0, alloc=0) and section 3 fail (alloc=0, >5 params).
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(all_arch_patches),
        calls=[
            *prologue_mocks(),
            *sec1_success_mocks(),
            *load_mocks(True),
            TraceCallMock(0x50000000, ret_r3=0),
            *epilogue_mocks(),
        ],
    )
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(all_arch_patches),
        calls=[
            *prologue_mocks(),
            *sec1_success_mocks(),
            *load_mocks(True),
            *archive_lookup_mocks(arch2),
            TraceCallMock(0x0308E60C, ret_r3=0),
            *epilogue_mocks(),
        ],
    )
    arch3_empty = arch + 0x700
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(
            [*all_arch_patches, *build_archive(arch3_empty, [])]
        ),
        calls=[
            *prologue_mocks(),
            *sec1_success_mocks(),
            *sec2_success_mocks(),
            *load_mocks(True),
            *archive_lookup_mocks(arch3_empty),
            *epilogue_mocks(),
        ],
    )
    arch3_overflow = arch + 0x600
    overflow_objs = [
        (0x303, [(10, 1), (11, 2), (12, 3), (13, 4), (14, 5), (15, 6)]),
    ]
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(
            [*all_arch_patches, *build_archive(arch3_overflow, overflow_objs)]
        ),
        calls=[
            *prologue_mocks(),
            *sec1_success_mocks(),
            *sec2_success_mocks(),
            *load_mocks(True),
            *archive_lookup_mocks(arch3_overflow),
            TraceCallMock(0x0308E60C, ret_r3=pool3),
            *epilogue_mocks(),
        ],
    )

    # A row with fewer than five parameters keeps the remaining values of the row before it.
    arch3_short = arch + 0x800
    short_objs = [
        (0x304, [(10, 1), (11, 2), (12, 3), (13, 4), (14, 5)]),
        (0x305, [(10, 6), (11, 7)]),
    ]
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(
            [*all_arch_patches, *build_archive(arch3_short, short_objs)]
        ),
        calls=[
            *prologue_mocks(),
            *sec1_success_mocks(),
            *sec2_success_mocks(),
            *sec3_success_mocks(arch3_short),
            *epilogue_mocks(loaded_still_active=False),
        ],
    )

    # The heap is read after the archive lookup. The loops read only the counts again, and they
    # end when the index equals the count.
    arch_a, arch_b = arch + 0x900, arch + 0xA00
    rows = [(0x101, [(1, 1), (2, 1)]), (0x102, [(3, 1)]), (0x103, [(4, 1)])]
    other_rows = [(0x104, [(5, 1), (6, 1)]), (0x105, [(7, 1)]), (0x106, [(8, 1)])]
    list_word, obj_word = arch_a + 0x54, arch_a + 0x5C
    to_other = (arch_b - arch_a) // 4

    def set_word(at, value):
        return [TraceOutWrite(1, 0, at, struct.pack(">I", value))]

    lookup = archive_lookup_mocks(arch_a)
    lookup[1].out_writes += set_word(awareness + 0xC4, heap + 0x100)
    yield TraceCase(
        0x03178F48,
        [awareness],
        mem_patches=base_patches(
            [*build_archive(arch_a, rows), *build_archive(arch_b, other_rows)]
        ),
        calls=[
            *prologue_mocks(),
            *load_mocks(True),
            *lookup,
            TraceCallMock(0x0308E60C, ret_r3=pool1),
            TraceCallMock(
                0x03869894,
                ret_r3=0x10,
                out_writes=set_word(obj_word, (2 << 16) | (6 + to_other)),
            ),
            TraceCallMock(0x03869894, ret_r3=0x20),
            TraceCallMock(
                ret_r3=pool1, out_writes=set_word(list_word, (3 << 16) | (3 + to_other))
            ),
            TraceCallMock(0x03869894, ret_r3=0x40),
            TraceCallMock(ret_r3=pool1, out_writes=set_word(list_word, 1 << 16)),
            TraceCallMock(0x03869894, ret_r3=0x80),
            TraceCallMock(ret_r3=pool1, out_writes=set_word(list_word, 3 << 16)),
            *unload_mocks(),
            *load_mocks(True),
            TraceCallMock(0x50000000, ret_r3=0),
            *epilogue_mocks(),
        ],
    )

    # Caller 0x03179dbc (initAwarenessParts): exercises loadSystemData + all 3 init calls.
    if linked:
        params_arg = 0x88006000
        for part_rets in ([1, 1, 1], [1, 1, 0], [1, 0], [0]):
            yield TraceCase(
                0x03179DBC,
                [awareness, params_arg, heap],
                mem_patches=base_patches(
                    [*all_arch_patches, words(params_arg, 1, 2, 3)]
                ),
                calls=[
                    *prologue_mocks(),
                    *sec1_success_mocks(),
                    *sec2_success_mocks(),
                    *sec3_success_mocks(),
                    *epilogue_mocks(loaded_still_active=False),
                    *(TraceCallMock(ret_r3=r) for r in part_rets),
                ],
            )


def env_mgr_cases(linked):
    env = 0x88100000
    world_mgr = 0x88000000
    alloc = 0x88200000
    env_sub_offsets = [
        0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x130, 0x140, 0x14C,
        0x178, 0x184, 0x190,
        0x392A4, 0x392B4, 0x392C4, 0x392D4, 0x392E4, 0x392F4, 0x39304,
        0x393C4, 0x393D4, 0x393E0,
        0x3CD3C, 0x3CD48, 0x3CD58, 0x3CD68, 0x3CD78, 0x3CD88, 0x3CD98,
        0x3CDA8, 0x3CDB8, 0x3CDC8,
        0x3CDF4, 0x3CE04, 0x3CE14, 0x3CE24, 0x3CE34, 0x3CE44,
    ]

    def normal_calls(self_val):
        # aglParameter.cpp is pulled in directly by worldEnvMgr.cpp (so 0x03ACFE58 and
        # 0x03AD4ED0 are always linked); only 0x03670EF0 is unlinked during mutation.
        ms = [] if linked else [TraceCallMock(0x03670EF0)]
        ms.extend(TraceCallMock(0x0420CBD8) for _ in range(9))
        ms.append(TraceCallMock(0x0363D0B8, ret_r3=self_val))
        ms.append(TraceCallMock(0x0363D104))
        return ms

    # Boundary case for initEnvPalette (idx = 16 -> i = 8) so i < 8u and cloud field
    # offset mutants are killed even when isolated helpers are mocked.
    pal16 = env + 0x19C + 16 * 0x468
    ss_buf = world_mgr + 0x800
    ss_txt = world_mgr + 0x820
    pal_calls = []
    if not linked:
        init_node = [
            TraceCallMock(0x030B0DA8),
            TraceCallMock(0x030C5D30),
            TraceCallMock(0x03AD4F2C),
        ]
        for _ in range(28):
            pal_calls.extend(init_node)
        pal_calls.extend([*init_node, TraceCallMock(0x0364CB2C), TraceCallMock(0x0364CB2C)])

        def append_palette_param(array_mock=None):
            pal_calls.append(TraceCallMock(0x0364CB68, ret_r3=ss_buf))
            pal_calls.append(TraceCallMock(0x0364CB68, ret_r3=ss_buf))
            if array_mock is not None:
                pal_calls.append(array_mock)
            pal_calls.extend(init_node)
            pal_calls.append(TraceCallMock(0x0364CB2C))
            pal_calls.append(TraceCallMock(0x0364CB2C))

        for _ in range(5):
            append_palette_param(TraceCallMock(0x0364E12C, ret_r3=pal16 + 0x200))
        append_palette_param(TraceCallMock(0x0364E140, ret_r3=pal16 + 0x42C))
        for _ in range(7):
            append_palette_param(TraceCallMock(0x0364E12C, ret_r3=pal16 + 0x2A0))
        append_palette_param(TraceCallMock(0x0364E140, ret_r3=pal16 + 0x43C))
        for _ in range(13):
            append_palette_param()

    yield TraceCase(
        0x0363D76C,
        [env, 16],
        mem_patches=[
            *zeroed(env, 0x5000),
            words(0x1047BE88, world_mgr),
            TraceMemPatch(world_mgr + 0x648, b"\x00"),
            words(ss_buf, ss_txt, 0x10263910),
            TraceMemPatch(ss_txt, b"p\0"),
        ],
        calls=pal_calls,
    )

    for loaded_flag in (0, 1):
        yield TraceCase(
            0x0363FF58,
            [env],
            mem_patches=[
                *filled(env, 0x3CF20),
                words(0x1047BE88, world_mgr),
                TraceMemPatch(world_mgr + 0x648, bytes([loaded_flag])),
            ],
            calls=normal_calls(env),
        )
    # Null self -> operator new succeeds / fails.
    yield TraceCase(
        0x0363FF58,
        [0],
        mem_patches=[
            *filled(env, 0x3CF20),
            words(0x1047BE88, world_mgr),
            TraceMemPatch(world_mgr + 0x648, b"\x01"),
        ],
        calls=[TraceCallMock(0x0308E578, ret_r3=env), *normal_calls(env)],
    )
    yield TraceCase(
        0x0363FF58,
        [0],
        mem_patches=[
            words(0x1047BE88, world_mgr),
            TraceMemPatch(world_mgr + 0x648, b"\x01"),
        ],
        calls=[TraceCallMock(0x0308E578, ret_r3=0)],
    )
    # Subobject wraparound cases (linked only, matching manager_cases).
    if linked:
        for off in env_sub_offsets:
            self_addr = (-off) & 0xFFFFFFFF
            for alloc_ret in (alloc, 0):
                yield TraceCase(
                    0x0363FF58,
                    [self_addr],
                    mem_patches=[
                        *filled(self_addr, 0x1A0),
                        *filled((self_addr + 0x391B4) & 0xFFFFFFFF, 0x3D80),
                        *filled(alloc, 0x200),
                        words(0x1047BE88, world_mgr),
                        TraceMemPatch(world_mgr + 0x648, b"\x01"),
                    ],
                    calls=[
                        *[TraceCallMock(ret_r3=alloc_ret) for _ in range(16)],
                    ],
                )


def cases(linked):
    yield from manager_cases(linked)
    yield from extension_cases()
    yield from unit_allocation_cases()
    yield from material_table_cases(linked)
    yield from awareness_cases(linked)
    yield from env_mgr_cases(linked)
    for magic, hashes, names in [
        (0, 0, 0),
        (0x52535442, 2, 1),
        (0x52535442, 0, 1),
        (0x52535442, 0, 0),
        (0x52535442, 1, 5),
        (0x52535442, 0xFFFFFFFF, 0),
    ]:
        yield loaded(
            0x038EA0D4,
            [HANDLE],
            [words(RESOURCE + 8, 80), words(BUFFER, magic, hashes, names)],
            [*LOAD, 1] if linked else [0, 0, 0, RESOURCE, 1],
        )
    container, hashes, names, key, path = (
        0x88000100,
        0x88000200,
        0x88000300,
        0x88000700,
        0x88000800,
    )
    query = b"Lookup"
    crc = zlib.crc32(query)

    def patch(addr, *values):
        return TraceMemPatch(
            addr,
            struct.pack(
                ">" + str(len(values)) + "I", *[v & 0xFFFFFFFF for v in values]
            ),
        )

    def records(hs, ns, text=query):
        state = [
            patch(container + 0x30, len(hs), hashes, len(ns), names),
            patch(key, path, 0x10263910),
            TraceMemPatch(path, text + b"\0"),
        ]
        for i, (h, size) in enumerate(hs):
            state.append(patch(hashes + i * 8, h, size))
        for i, (name, size) in enumerate(ns):
            state.extend(
                [
                    TraceMemPatch(names + i * 0x84, name + b"\0"),
                    patch(names + i * 0x84 + 0x80, size),
                ]
            )
        return state

    hs = [(1, 111), (crc - 2, -123), (crc, 234), (crc + 2, 456), (0xFFFFFFFF, 999)]
    ns = [(b"A", 111), (b"Archive", -123), (query, 345), (b"Model", 567), (b"Z", 999)]
    # Place the first record at the heap boundary to expose reads before the array.
    start = 0x88000000
    yield TraceCase(
        0x038EA370,
        [container, crc],
        mem_patches=[
            patch(container + 0x30, 3, start),
            patch(start, 0, 1, crc, 234, 0xFFFFFFFF, 999),
        ],
    )
    for h in (0, 1, 2, crc - 2, crc - 1, crc, crc + 1, crc + 2, crc + 3, 0xFFFFFFFF):
        yield TraceCase(
            0x038EA344, [hashes, key], mem_patches=[patch(hashes, crc), patch(key, h)]
        )
        yield TraceCase(0x038EA370, [container, h], mem_patches=records(hs, ns))
    for text in (
        b"",
        b"A",
        b"Archive",
        b"Look",
        query,
        b"Lookup2",
        b"Model",
        b"Z",
        b"ZZ",
        b"\xff",
    ):
        state = records([], ns, text)
        yield TraceCase(0x038EA464, [names + 0x108, key], mem_patches=state)
        yield TraceCase(0x038EA62C, [container, key], mem_patches=state)
    for tables in (
        ([], []),
        (hs, ns),
        ([(crc, 333)], ns),
        ([], [(query, 333)]),
        ([(0, 333), (crc, -1)], ns),
        ([(0, 333), (crc, 1)], ns),
    ):
        state = records(*tables)
        yield TraceCase(0x038EA370, [container, crc], mem_patches=state)
        yield TraceCase(0x038EA62C, [container, key], mem_patches=state)
