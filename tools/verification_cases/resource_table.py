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


# The oracle only compares strings that are printable ASCII. Japanese state names are replaced with
# short tags (they have to fit in the original string), so that a check for the wrong state is found.
def state_name_tags(names):
    return [TraceMemPatch(addr, name.encode("ascii") + b"\0") for addr, name in names.items()]


# The destructor of an InlineParamPack resets the link of each of its entries.
PARAM_PACK_DTOR = [TraceCallMock(0x0378DA14)] * 32


def guardian_root_cases(linked):
    self_addr = 0x88000100
    guardian = 0x88001000
    sensor = 0x88001800
    msg = 0x88002000
    msg_vt = 0x88002200
    msg_type = 0x88002300
    guard_vt = 0x88002400
    ai_vt = 0x88002600
    msg_rcv_vt = 0x88002800
    child = 0x88002A00
    child_vt = 0x88002C00
    sub = 0x88002E00
    sub_vt = 0x88003000
    life = 0x88003200
    life_inner = 0x88003400
    life_inner_vt = 0x88003600
    life_sub_vt = 0x88003800
    hp_box = 0x88003A00
    hp_dead_box = 0x88003B00
    as_ctrl = 0x88003C00
    placement = 0x88003E00

    v_msg_type = 0x50008100
    v_guard_hp = 0x50008104
    v_guard_life = 0x50008108
    v_ai_child = 0x5000810C
    v_msg_rcv_reset = 0x50008110
    v_child_sub = 0x50008114
    v_sub_check = 0x50008118
    v_life_check = 0x5000811C
    v_life_inner_req = 0x50008120

    state_names = {
        0x1010CA5C: "Dormant",
        0x1010CA64: "Wait",
        0x1010CA6C: "Wake",
        0x1010CA74: "Chase",
        0x1010CA7C: "Stun",
        0x1010CA98: "Lost",
        0x1010CAA4: "Look",
        0x1010CAB0: "Sound",
        0x1010CABC: "React",
        0x1010CAD0: "Sight",
    }

    def p_u32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals]))

    def p_u8(addr, *vals):
        return TraceMemPatch(addr, bytes(vals))

    def base_patches(flags28=0, msg_rcvd=0, g_flags364=0, g_flags_e8c=0, s48=0, s49=0, s4a=0,
                     life_inner_ptr=life_inner, hp_val=10, mtype=0, p_state=1):
        return [
            *state_name_tags(state_names),
            p_u32(self_addr, guardian),
            p_u32(self_addr + 0x0C, ai_vt),
            p_u32(self_addr + 0x24, 0x1234),
            p_u32(self_addr + 0x28, flags28),
            p_u8(self_addr + 0x48, msg_rcvd),
            p_u32(self_addr + 0x4C, msg_rcv_vt),
            p_u32(ai_vt + 0xD4, v_ai_child),
            p_u32(msg_rcv_vt + 0x1C, v_msg_rcv_reset),
            p_u32(guardian + 0xE8, guard_vt),
            p_u32(guardian + 0xF4, 0),
            p_u32(guardian + 0x364, g_flags364),
            p_u32(guardian + 0x394, as_ctrl),
            p_u32(guardian + 0xE8C, g_flags_e8c),
            p_u32(guard_vt + 0x2BC, v_guard_hp),
            p_u32(guard_vt + 0x3FC, v_guard_life),
            p_u8(sensor + 0x48, s48, s49, s4a),
            p_u32(msg, msg_vt),
            p_u32(msg_vt + 0x24, v_msg_type),
            p_u32(msg_type, mtype),
            p_u32(child + 0x0C, child_vt),
            p_u32(child_vt + 0x24, v_sub_check),
            p_u32(child_vt + 0x2C, v_child_sub),
            p_u32(sub + 0x0C, sub_vt),
            p_u32(sub_vt + 0x24, v_sub_check),
            p_u32(life, life_inner_ptr),
            p_u32(life + 0x14, 0),
            p_u32(life + 0x1C, life_sub_vt),
            p_u32(life_sub_vt + 0x4C, v_life_check),
            p_u32(life_inner, life_inner_vt),
            p_u32(life_inner_vt + 0x2C, v_life_inner_req),
            p_u32(hp_box, hp_val & 0xFFFFFFFF),
            p_u32(hp_dead_box, 0),
            p_u32(placement + 0x3C, p_state),
        ]

    # Helpers that are linked into diff_runner when linked=True.
    def helper_normal():
        if linked:
            return [
                TraceCallMock(0x037B8284),
                TraceCallMock(0x02674E00),
                TraceCallMock(0x02674E3C),
            ]
        return [TraceCallMock(0x026A1834)]

    def helper_wake():
        if linked:
            return [
                TraceCallMock(0x02674B2C, ret_r3=guardian),
                TraceCallMock(0x0204151C, ret_r3=placement),
                TraceCallMock(0x0339A080),
                TraceCallMock(0x02674E00),
                TraceCallMock(0x02674E3C),
                TraceCallMock(0x037B8284),
            ]
        return [TraceCallMock(0x026A19D4)]

    def helper_lost():
        if linked:
            return [
                TraceCallMock(0x037B8284),
                TraceCallMock(0x02674E00),
                TraceCallMock(0x02674E3C),
            ]
        return [TraceCallMock(0x026A1DA8)]

    def helper_chase():
        if linked:
            return [
                TraceCallMock(0x02674EE8, ret_r3=1),
                TraceCallMock(0x030EC7DC),
                TraceCallMock(0x033AA78C, ret_r3=0),
                TraceCallMock(0x030EC7DC),
                TraceCallMock(0x037B8284),
                TraceCallMock(0x02674E00),
                TraceCallMock(0x02674E3C),
                *PARAM_PACK_DTOR,
            ]
        return [TraceCallMock(0x026A1AA8)]

    def helper_sound():
        if linked:
            return [
                TraceCallMock(0x02674F50, ret_r3=1),
                TraceCallMock(0x030EC7DC),
                TraceCallMock(0x037B8284),
                TraceCallMock(0x02674E00),
                TraceCallMock(0x02674E3C),
                *PARAM_PACK_DTOR,
            ]
        return [TraceCallMock(0x026A1CD8)]

    def helper_sight():
        if linked:
            return [
                TraceCallMock(0x02674EE8, ret_r3=1),
                TraceCallMock(0x030EC7DC),
                TraceCallMock(0x037B8284),
                TraceCallMock(0x02674E00),
                TraceCallMock(0x02674E3C),
                *PARAM_PACK_DTOR,
            ]
        return [TraceCallMock(0x026A1DF8)]

    def is_child_ret(ret):
        return TraceCallMock(0x037B82E8, ret_r3=ret)

    def life_req_calls(inner_nonnull=True, with_vcall=True):
        out = [TraceCallMock(v_guard_life, ret_r3=life)] if with_vcall else []
        out.append(TraceCallMock(0x02AEFF1C))
        if inner_nonnull:
            out.append(TraceCallMock(v_life_inner_req))
            out.append(TraceCallMock(0x04005140))
        return out

    # --- GuardianRoot::enter_ (0x026A1934) ---
    for g_ret, g_flags, p_state, is_dead in (
        (0, 0, 0, False),
        (guardian, 0, 1, False),
        (guardian, 1, 2, False),
        (guardian, 1, 1, True),
    ):
        cs = [
            TraceCallMock(0x02674A80),
            TraceCallMock(0x0378DA14),
            TraceCallMock(v_msg_rcv_reset),
            TraceCallMock(0x02674B2C, ret_r3=g_ret),
        ]
        if g_ret and (g_flags & 1):
            cs.append(TraceCallMock(0x0204151C, ret_r3=placement))
        cs.append(TraceCallMock(0x026A1884) if is_dead else TraceCallMock(0x026A1834) if not linked else TraceCallMock(0x037B8284))
        if not is_dead and linked:
            cs.extend([TraceCallMock(0x02674E00), TraceCallMock(0x02674E3C)])
        yield TraceCase(
            0x026A1934,
            [self_addr, 0],
            mem_patches=base_patches(g_flags_e8c=g_flags, p_state=p_state),
            calls=cs,
        )

    # --- GuardianRoot::handleMessage_ (0x026A2860) ---
    yield TraceCase(
        0x026A2860,
        [self_addr, msg],
        mem_patches=base_patches(),
        calls=[TraceCallMock(0x02674B2C, ret_r3=0)],
    )
    yield TraceCase(
        0x026A2860,
        [self_addr, 0],
        mem_patches=base_patches(),
        calls=[TraceCallMock(0x02674B2C, ret_r3=guardian)],
    )
    yield TraceCase(
        0x026A2860,
        [self_addr, msg],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02B3572C, ret_r3=1),
        ],
    )
    for mtype in (0x0800004B, 0x0800004C, 0x12345678):
        n_vcalls = 1 if mtype == 0x0800004B else (2 if mtype == 0x0800004C else 3)
        yield TraceCase(
            0x026A2860,
            [self_addr, msg],
            mem_patches=base_patches(flags28=0x10, mtype=mtype),
            calls=[
                TraceCallMock(0x02674B2C, ret_r3=guardian),
                TraceCallMock(0x02B3572C, ret_r3=0),
                *[TraceCallMock(v_msg_type, ret_r3=msg_type) for _ in range(n_vcalls)],
            ],
        )
    for hp_ret, hp_val in ((0, 0), (hp_box, 5), (hp_box, 0), (hp_box, -3)):
        cs = [
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02B3572C, ret_r3=0),
            *[TraceCallMock(v_msg_type, ret_r3=msg_type) for _ in range(3)],
            TraceCallMock(v_guard_hp, ret_r3=hp_ret),
        ]
        if hp_ret == 0 or hp_val > 0:
            cs.extend(helper_normal())
        yield TraceCase(
            0x026A2860,
            [self_addr, msg],
            mem_patches=base_patches(mtype=0x03000003, hp_val=hp_val),
            calls=cs,
        )

    # --- GuardianRoot::calc_ (0x026A1EC8) ---
    # Early returns: null guardian, null sensor, hp>0 with flag 0x40 off.
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(),
        calls=[TraceCallMock(0x02674A84), TraceCallMock(0x02674B2C, ret_r3=0), *helper_normal()],
    )
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(),
        calls=[
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=0),
            *helper_normal(),
        ],
    )
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(g_flags364=0x40),
        calls=[
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_box),
            *helper_normal(),
        ],
    )

    # !Dormant && !Stun && msg_rcvd -> reset and stun.
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(msg_rcvd=1),
        calls=[
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_box),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(0x031ABB78),
            TraceCallMock(0x0378DA14),
            TraceCallMock(v_msg_rcv_reset),
            TraceCallMock(0x02674E3C),
            TraceCallMock(0x02674E00),
            TraceCallMock(0x037B8284),
        ],
    )
    # !Dormant && flag 2 -> dead.
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(flags28=2),
        calls=[
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_box),
            is_child_ret(0),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(0x026A1884),
        ],
    )
    # Dormant && (awake || flag 1) -> wake.
    for flags28, awake in ((0, 1), (1, 0)):
        yield TraceCase(
            0x026A1EC8,
            [self_addr],
            mem_patches=base_patches(flags28=flags28),
            calls=[
                TraceCallMock(0x02674A84),
                TraceCallMock(0x02674B2C, ret_r3=guardian),
                TraceCallMock(0x02674C94, ret_r3=sensor),
                TraceCallMock(0x02B70518),
                TraceCallMock(v_guard_hp, ret_r3=hp_box),
                is_child_ret(1),
                is_child_ret(1),
                is_child_ret(1),
                TraceCallMock(0x0339A0D0, ret_r3=awake),
                *helper_wake(),
            ],
        )

    # Paths that allow a reaction (!React && !Stun, using hp_dead_box so *hp == 0).
    # 1) hp2 <= 0 -> changeGuardianToReaction
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(hp_val=0),
        calls=[
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_dead_box),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(0x0294BB94, ret_r3=1),
            TraceCallMock(v_guard_hp, ret_r3=hp_box),
            TraceCallMock(0x02674E3C),
            TraceCallMock(0x037B8284),
        ],
    )
    # 2) hp2 > 0, Dormant -> wake
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(hp_val=5),
        calls=[
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_dead_box),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(0x0294BB94, ret_r3=1),
            TraceCallMock(v_guard_hp, ret_r3=hp_box),
            is_child_ret(1),
            *helper_wake(),
        ],
    )
    # 3) Wait, Lost or Look -> reaction
    yield TraceCase(
        0x026A1EC8,
        [self_addr],
        mem_patches=base_patches(hp_val=5),
        calls=[
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_dead_box),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(0x0294BB94, ret_r3=1),
            TraceCallMock(v_guard_hp, ret_r3=0),
            is_child_ret(0),
            is_child_ret(0),
            is_child_ret(1),
            TraceCallMock(0x02674E3C),
            TraceCallMock(0x037B8284),
        ],
    )
    # 4) all three false, flag_2000 on (inner nonnull & null) and checkCanReact=0 off
    for f_e8c, inner_ptr, obj_rets in (
        (0x2000, life_inner, (0, 0, 0)),
        (0x2000, 0, (0, 0, 1)),
        (0, life_inner, (0, 1)),
        (0, life_inner, (0, 0, 0)),
    ):
        cs = [
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_dead_box),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(0x0294BB94, ret_r3=0),
        ]
        if f_e8c == 0:
            cs.extend([
                TraceCallMock(v_ai_child, ret_r3=child),
                TraceCallMock(v_child_sub, ret_r3=sub),
                is_child_ret(1),
                *helper_normal(),
            ])
        else:
            cs.extend([
                TraceCallMock(v_guard_hp, ret_r3=0),
                is_child_ret(0),
                is_child_ret(0),
                is_child_ret(0),
                is_child_ret(0),
                TraceCallMock(v_guard_life, ret_r3=life),
                *[TraceCallMock(v_life_check, ret_r3=r) for r in obj_rets],
                *life_req_calls(inner_ptr != 0, with_vcall=False),
                TraceCallMock(0x02674E3C),
                TraceCallMock(0x037B8284),
            ])
        yield TraceCase(
            0x026A1EC8,
            [self_addr],
            mem_patches=base_patches(g_flags_e8c=f_e8c, life_inner_ptr=inner_ptr),
            calls=cs,
        )
    # 5) all three false, flag_2000 off, need_reaction=1 and need_reaction=0
    for obj_rets in ((0, 0, 1), (0, 0, 0)):
        cs = [
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_dead_box),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(0x0294BB94, ret_r3=1),
            TraceCallMock(v_guard_hp, ret_r3=0),
            is_child_ret(0),
            is_child_ret(0),
            is_child_ret(0),
            is_child_ret(0),
            TraceCallMock(v_guard_life, ret_r3=life),
            *[TraceCallMock(v_life_check, ret_r3=r) for r in obj_rets],
        ]
        if not any(obj_rets):
            cs.extend([
                TraceCallMock(v_ai_child, ret_r3=child),
                TraceCallMock(v_child_sub, ret_r3=sub),
                is_child_ret(1),
                *helper_normal(),
            ])
        else:
            cs.extend([TraceCallMock(0x02674E3C), TraceCallMock(0x037B8284)])
        yield TraceCase(
            0x026A1EC8,
            [self_addr],
            mem_patches=base_patches(g_flags_e8c=0),
            calls=cs,
        )

    # No reaction is possible (first isChild(React)=1), (vcall_2c != 0 || vcall_24 != 0) branches
    sub_none_configs = [
        # (flags_e8c, inner_ptr, sub_ptr, sub_ok, wake, stun, react, chase, sight, s48, s49, s4a, helper)
        (0x2000, life_inner, sub, 0, 1, 0, 0, 0, 0, 1, 0, 0, helper_chase),
        (0x2000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, helper_chase),
        (0, life_inner, sub, 0, 1, 0, 0, 0, 0, 0, 0, 0, helper_normal),
        (0, life_inner, sub, 0, 0, 0, 1, 0, 0, 0, 0, 0, helper_sound),
        (0, life_inner, sub, 0, 0, 1, 0, 0, 0, 0, 0, 0, helper_sound),
        (0, life_inner, sub, 0, 0, 0, 0, 0, 1, 1, 0, 0, helper_chase),
        (0, life_inner, sub, 0, 0, 0, 0, 1, 0, 0, 0, 1, helper_chase),
        (0, life_inner, sub, 0, 0, 0, 0, 0, 1, 0, 0, 0, helper_lost),
        (0, life_inner, sub, 0, 0, 0, 0, 0, 0, 0, 1, 0, helper_sound),
        (0, life_inner, sub, 0, 0, 0, 0, 0, 0, 0, 0, 0, helper_normal),
    ]
    for f_e8c, inner_ptr, sub_ptr, sub_ok, wake, stun, react, chase, sight, s48, s49, s4a, hfn in sub_none_configs:
        cs = [
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_dead_box),
            is_child_ret(1),
        ]
        if f_e8c:
            cs.extend(life_req_calls(inner_ptr != 0))
        cs.extend([TraceCallMock(v_ai_child, ret_r3=child), TraceCallMock(v_child_sub, ret_r3=sub_ptr)])
        if not sub_ptr:
            cs.append(TraceCallMock(v_sub_check, ret_r3=sub_ok))
        cs.append(is_child_ret(wake))
        if not wake:
            cs.append(is_child_ret(stun))
            if not stun:
                cs.append(is_child_ret(react))
            if not stun and not react:
                cs.append(is_child_ret(chase))
                if not chase:
                    cs.append(is_child_ret(sight))
        cs.extend(hfn())
        yield TraceCase(
            0x026A1EC8,
            [self_addr],
            mem_patches=base_patches(g_flags_e8c=f_e8c, life_inner_ptr=inner_ptr, s48=s48, s49=s49, s4a=s4a),
            calls=cs,
        )

    # vcall_2c == 0 && vcall_24 == 0 branches
    sub_ok_configs = [
        # (chase, lost, wait, look, sound, s48, s49, s4a, helper_or_None)
        (1, 0, 0, 0, 0, 0, 0, 0, helper_lost),
        (1, 0, 0, 0, 0, 1, 0, 0, None),
        (0, 1, 0, 0, 0, 1, 0, 0, helper_chase),
        (0, 1, 0, 0, 0, 0, 0, 0, None),
        (0, 0, 0, 0, 1, 1, 0, 0, helper_sight),
        (0, 0, 0, 0, 1, 0, 0, 0, None),
        (0, 0, 0, 0, 0, 1, 0, 0, None),
        (0, 0, 0, 1, 0, 0, 0, 1, helper_chase),
        (0, 0, 0, 1, 0, 1, 0, 0, helper_sight),
        (0, 0, 0, 1, 0, 0, 1, 0, helper_sound),
        (0, 0, 1, 0, 0, 0, 0, 0, None),
    ]
    for chase, lost, wait, look, sound, s48, s49, s4a, hfn in sub_ok_configs:
        cs = [
            TraceCallMock(0x02674A84),
            TraceCallMock(0x02674B2C, ret_r3=guardian),
            TraceCallMock(0x02674C94, ret_r3=sensor),
            TraceCallMock(0x02B70518),
            TraceCallMock(v_guard_hp, ret_r3=hp_dead_box),
            is_child_ret(1),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_check, ret_r3=0),
            is_child_ret(chase),
        ]
        if not chase:
            cs.append(is_child_ret(lost))
            if not lost:
                cs.append(is_child_ret(wait))
                if not wait:
                    cs.append(is_child_ret(look))
                if not wait and not look:
                    cs.append(is_child_ret(sound))
        if hfn is not None:
            cs.extend(hfn())
        else:
            cs.append(TraceCallMock(0x03712C90))
        yield TraceCase(
            0x026A1EC8,
            [self_addr],
            mem_patches=base_patches(s48=s48, s49=s49, s4a=s4a),
            calls=cs,
        )


def remains_fire_drone_cases(linked):
    self_addr = 0x88000100
    actor = 0x88001000
    actor_vt = 0x88001800
    skel = 0x88002000
    skel_buf = 0x88002200
    bone_slot = 0x88002400
    bone_obj = 0x88002600
    bone_slot2 = 0x88002440
    bone_obj2 = 0x88002700
    bone_vt = 0x88002800
    time_mgr = 0x88002A00
    rate_box = 0x88002C00
    guard = 0x88002E00
    guard_vt = 0x88003000
    hp_box = 0x88003200
    ai_vt = 0x88003400
    child = 0x88003600
    child_vt = 0x88003800
    sub = 0x88003A00
    sub_vt = 0x88003C00
    found = 0x88003E00
    ev_e = 0x88004000
    ev_s1 = 0x88004100
    ev_s2 = 0x88004200
    xl_user = 0x88004400
    xl_info = 0x88004500
    link_e8_vt = 0x88004600
    link_140_vt = 0x88004800

    v_bone_mtx = 0x50008200
    v_guard_hit = 0x50008204
    v_actor_hp = 0x50008208
    v_actor_1b4 = 0x5000820C
    v_ai_child = 0x50008210
    v_child_sub = 0x50008214
    v_child_34 = 0x50008218
    v_sub_24 = 0x5000821C
    v_link_e8_rst = 0x50008220
    v_link_140_rst = 0x50008224

    state_names = {0x10148744: "Stop", 0x10148754: "Alarm"}

    # With these directions the vector that is passed on reads as text, so the oracle compares it.
    text_dir = struct.unpack(">3f", struct.pack(">3I", 0xC1424344, 0x45464748, 0xC9420000))

    # The same is true for the rotation of the bottom bone that follows from this angle.
    start_angle, angle_step = struct.unpack(">2f", struct.pack(">2I", 0xC03564B3, 0x3F19999A))
    next_angle = struct.unpack(">f", struct.pack(">f", start_angle + angle_step))[0]

    def p_u32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "I", *[v & 0xFFFFFFFF for v in vals]))

    def p_s16(addr, a, b):
        return TraceMemPatch(addr, struct.pack(">hh", a, b))

    def p_f32(addr, *vals):
        return TraceMemPatch(addr, struct.pack(">" + str(len(vals)) + "f", *vals))

    def p_u8(addr, *vals):
        return TraceMemPatch(addr, bytes(vals))

    def bone_mtx_out(px=1.0, py=2.0, pz=3.0):
        buf = struct.pack(">12f", 1.0, 0.0, 0.0, px, 0.0, 1.0, 0.0, py, 0.0, 0.0, 1.0, pz)
        return TraceOutWrite(0, 1, 0, buf)

    def base_patches(slot_val=1, bones_on=True, f104=0, f15c=0, f165=0, f166=0,
                     timer218=0.0, hp_val=10, xlink_mode="valid"):
        # xlink_mode: "valid", "mismatch", "null"
        e_id, s1_id, s2_id = (10, 20, 30)
        patches = [
            *state_name_tags(state_names),
            p_u32(0x1047C258, time_mgr),
            p_u32(0x1054ABA0, slot_val, slot_val, slot_val, slot_val),
            p_u32(0x10549DF4, 0, 0x3F800000, 0),
            p_f32(0x10463374, angle_step),
            p_u32(0x1046337C, 0x3E000000),
            p_u32(0x10463380, 0x3F000000),
            p_u32(time_mgr + 0xC0, rate_box, rate_box, rate_box),
            p_f32(rate_box, 1.5),
            p_u32(self_addr, actor),
            p_u32(self_addr + 0x0C, ai_vt),
            p_u32(ai_vt + 0xD4, v_ai_child),
            p_u8(self_addr + 0x104, f104),
            p_u32(self_addr + 0x108, link_e8_vt),
            p_u32(link_e8_vt + 0x1C, v_link_e8_rst),
            p_u8(self_addr + 0x15C, f15c),
            p_u32(self_addr + 0x160, link_140_vt),
            p_u32(link_140_vt + 0x1C, v_link_140_rst),
            p_u8(self_addr + 0x165, f165, f166),
            p_s16(self_addr + 0x168, 0 if bones_on else -1, 0),
            p_s16(self_addr + 0x188, 0 if bones_on else -1, 0),
            p_s16(self_addr + 0x1A8, 0 if bones_on else -1, 0),
            p_s16(self_addr + 0x1C8, 0 if bones_on else -1, 0),
            p_f32(self_addr + 0x20C, 0.25, start_angle, 0.1, timer218),
            p_u32(actor + 0xE8, actor_vt),
            p_f32(actor + 0x1FC, text_dir[0]),
            p_f32(actor + 0x20C, text_dir[1]),
            p_f32(actor + 0x21C, text_dir[2]),
            p_u32(actor + 0x330, skel),
            p_u32(actor_vt + 0x1B4, v_actor_1b4),
            p_u32(actor_vt + 0x2BC, v_actor_hp),
            p_u32(skel + 0x1C, 2),
            p_u32(skel + 0x24, skel_buf),
            p_u32(skel_buf, bone_slot, bone_slot2),
            p_u32(bone_slot, bone_obj),
            p_u32(bone_slot2, bone_obj2),
            p_u32(bone_obj + 0x74, bone_vt),
            p_u32(bone_obj2 + 0x74, bone_vt),
            p_u32(bone_vt + 0x64, v_bone_mtx),
            p_u32(guard + 0x1C, guard_vt),
            p_u32(guard_vt + 0x24, v_guard_hit),
            p_u32(hp_box, hp_val & 0xFFFFFFFF),
            p_u32(child + 0x0C, child_vt),
            p_u32(child_vt + 0x24, v_sub_24),
            p_u32(child_vt + 0x2C, v_child_sub),
            p_u32(child_vt + 0x34, v_child_34),
            p_u32(sub + 0x0C, sub_vt),
            p_u32(sub_vt + 0x24, v_sub_24),
            p_u32(xl_info, 77),
        ]
        if xlink_mode == "null":
            patches.append(p_u32(self_addr + 0x1E8, 0, e_id, 0, s1_id, 0, s2_id))
        else:
            ev_id_delta = 0 if xlink_mode == "valid" else 1
            patches.extend([
                p_u32(self_addr + 0x1E8, ev_e, e_id, ev_s1, s1_id, ev_s2, s2_id),
                p_u32(ev_e + 0x0C, e_id + ev_id_delta, xl_user, xl_info),
                p_u32(ev_s1 + 0x0C, s1_id + ev_id_delta, xl_user, xl_info),
                p_u32(ev_s2 + 0x0C, s2_id + ev_id_delta, xl_user, xl_info),
            ])
        return patches

    def helper_step_selector():
        if linked:
            return [
                TraceCallMock(0x0379864C),
                TraceCallMock(0x030EC7DC),
                TraceCallMock(0x037B8284),
                *PARAM_PACK_DTOR,
            ]
        return [TraceCallMock(0x0285F248)]

    def helper_emit_guard(f165=0, xlink_mode="valid"):
        if not linked:
            return [TraceCallMock(0x0285FF38)]
        out = [
            TraceCallMock(0x02510EF4 if f165 else 0x0379864C),
            TraceCallMock(0x030EC7DC),
        ]
        if xlink_mode == "valid":
            out.extend([
                TraceCallMock(0x03B9F470),
                TraceCallMock(0x03BA12A8),
                TraceCallMock(0x03B95AD8),
                TraceCallMock(0x03B9F470),
                TraceCallMock(0x03BA12A8),
                TraceCallMock(0x03B95AD8),
            ])
        out.append(TraceCallMock(0x037B8284))
        out.extend(PARAM_PACK_DTOR)
        return out

    def fade_calls(xlink_mode="valid"):
        if xlink_mode != "valid":
            return []
        one = [TraceCallMock(0x03B9F470), TraceCallMock(0x03BA12A8), TraceCallMock(0x03B95AD8)]
        return one * 3

    def prologue_calls(bones_on=True, f165=0, body_stop=0, cross_nonzero=True,
                       guard_nonnull=True, hp_ret=0, hp_val=10, f166=0, timer218=0.0,
                       body_writes=()):
        out = [TraceCallMock(0x04005070, ret_r3=0), TraceCallMock(0x02034490)]
        if linked:
            # 0x0204EE68 is linked from actStraightLine24.cpp
            pass
        else:
            out.append(TraceCallMock(0x0204EE68, ret_f1=next_angle))
        if bones_on:
            # Bone 1 (Bottom)
            out.extend([
                TraceCallMock(v_bone_mtx, out_writes=[bone_mtx_out(1.0, 2.0, 3.0)]),
                TraceCallMock(0x02000AFC),
                TraceCallMock(0x03986004),
            ])
            # Bone 2 (Top)
            out.extend([
                TraceCallMock(v_bone_mtx, out_writes=[bone_mtx_out(4.0, 5.0, 6.0)]),
                TraceCallMock(0x02000AFC),
                TraceCallMock(0x03986004),
            ])
            # Bone 3 (Searchlight)
            cx_bytes = struct.pack(">3f", 1.0, 2.0, 3.0) if cross_nonzero else struct.pack(">3f", 0.0, 0.0, 0.0)
            out.extend([
                TraceCallMock(v_bone_mtx, out_writes=[bone_mtx_out(7.0, 8.0, 9.0)]),
                TraceCallMock(0x03C6FC8C, out_writes=[TraceOutWrite(0, 2, 0, cx_bytes)]),
                TraceCallMock(0x03C6FC8C),
                TraceCallMock(0x03986004),
            ])
            # Bone 4 (Body)
            if f165:
                out.append(TraceCallMock(0x037B82E8, ret_r3=body_stop))
                if body_stop:
                    out.append(TraceCallMock(0x0379241C, out_writes=list(body_writes)))
            out.append(TraceCallMock(v_bone_mtx, out_writes=[bone_mtx_out(2.0, 3.0, 4.0)]))
            if not linked:
                out.append(TraceCallMock(0x04210514, ret_f1=0.5))
            out.extend([TraceCallMock(0x02000AFC), TraceCallMock(0x03986004)])
        out.append(TraceCallMock(0x02B62BC8, ret_r3=guard if guard_nonnull else 0))
        if guard_nonnull:
            out.append(TraceCallMock(v_guard_hit, ret_r3=0))
            out.append(TraceCallMock(0x0285F864))
        out.append(TraceCallMock(v_actor_hp, ret_r3=hp_ret))
        if hp_ret and hp_val <= 0:
            if not f166:
                out.append(TraceCallMock(0x031ABB78))
            out.append(TraceCallMock(0x0379241C))
            if timer218 > 30.0:
                out.append(TraceCallMock(v_actor_1b4))
        return out

    # 1) Bones on + cross nonzero + hp<=0 f166=0 timer>30 + vcall_2c!=0 Alarm f165=1 xlink valid
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(slot_val=1, bones_on=True, f165=1, f166=0, timer218=31.0, hp_val=0),
        calls=[
            *prologue_calls(bones_on=True, f165=1, body_stop=1, cross_nonzero=True, hp_ret=hp_box, hp_val=0, f166=0, timer218=31.0),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=sub),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x025112E4),
            TraceCallMock(0x0339A0C4),
            *fade_calls("valid"),
        ],
    )
    # 1b) The body bone index changes during the calls before the bone is read.
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(bones_on=True, f165=1),
        calls=[
            *prologue_calls(
                bones_on=True,
                f165=1,
                body_stop=1,
                body_writes=[TraceOutWrite(1, 0, self_addr + 0x1C8, struct.pack(">hh", 1, 5))],
            ),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=sub),
            TraceCallMock(0x037B82E8, ret_r3=0),
            TraceCallMock(0x02511378),
        ],
    )
    # 2) slot>=3 + bones on + cross zero + hp<=0 f166=1 timer<=30 + vcall_2c==0,vcall_24==1 Alarm f165=0 xlink mismatch
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(slot_val=5, bones_on=True, f165=0, f166=1, timer218=5.0, hp_val=-1, xlink_mode="mismatch"),
        calls=[
            *prologue_calls(bones_on=True, f165=0, cross_nonzero=False, hp_ret=hp_box, hp_val=-1, f166=1, timer218=5.0),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_24, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=1),
            *helper_step_selector(),
            TraceCallMock(0x0339A0C4),
            *fade_calls("mismatch"),
        ],
    )
    # 3) vcall_2c!=0 Alarm f165=0 xlink null + guard=0 + hp=0
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(bones_on=False, f165=0, xlink_mode="null"),
        calls=[
            *prologue_calls(bones_on=False, guard_nonnull=False, hp_ret=0),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=sub),
            TraceCallMock(0x037B82E8, ret_r3=1),
            *helper_step_selector(),
            TraceCallMock(0x0339A0C4),
        ],
    )
    # 4) vcall_2c!=0 !Alarm f165=0 -> step selector; f165=1 -> base calc
    for f165 in (1, 0):
        cs = [
            *prologue_calls(bones_on=False, f165=f165, hp_ret=hp_box, hp_val=5),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=sub),
            TraceCallMock(0x037B82E8, ret_r3=0),
        ]
        cs.extend(helper_step_selector() if not f165 else [TraceCallMock(0x02511378)])
        yield TraceCase(
            0x02860124,
            [self_addr],
            mem_patches=base_patches(bones_on=False, f165=f165, hp_val=5),
            calls=cs,
        )
    # 5) vcall_2c==0 vcall_24==0 v34==0 -> base calc
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(bones_on=False),
        calls=[
            *prologue_calls(bones_on=False),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_24, ret_r3=0),
            TraceCallMock(v_child_34, ret_r3=0),
            TraceCallMock(0x02511378),
        ],
    )
    # 6) vcall_2c==0 vcall_24==0 v34==1 !Alarm: active=1 found!=0 -> buzzer + 0285fd40 + 0285ff38
    if linked:
        # 0x0285FC50 checks actor vcall 0x2BC and up to 3 isChild calls.
        check_active_calls = [
            TraceCallMock(v_actor_hp, ret_r3=hp_box),
            TraceCallMock(0x037B82E8, ret_r3=1),
        ]
    else:
        check_active_calls = [TraceCallMock(0x0285FC50, ret_r3=1)]
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(bones_on=False, f165=0, hp_val=5, xlink_mode="valid"),
        calls=[
            *prologue_calls(bones_on=False, hp_ret=hp_box, hp_val=5),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_24, ret_r3=0),
            TraceCallMock(v_child_34, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=0),
            *check_active_calls,
            TraceCallMock(0x0285F764, ret_r3=found),
            TraceCallMock(0x0359BAA8, ret_r3=ev_s2, ret_r4=30),
            TraceCallMock(0x0285FD40),
            *helper_emit_guard(f165=0, xlink_mode="valid"),
        ],
    )
    # 7) vcall_2c==0 vcall_24==0 v34==1 !Alarm: active=0 f104=1 -> 0285ff38 + reset link e8
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(bones_on=False, f104=1, f165=1, xlink_mode="valid"),
        calls=[
            *prologue_calls(bones_on=False, f165=1),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_24, ret_r3=0),
            TraceCallMock(v_child_34, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=0),
            *(
                [TraceCallMock(v_actor_hp, ret_r3=hp_box), TraceCallMock(0x037B82E8, ret_r3=0), TraceCallMock(0x037B82E8, ret_r3=0), TraceCallMock(0x037B82E8, ret_r3=0)]
                if linked
                else [TraceCallMock(0x0285FC50, ret_r3=0)]
            ),
            *helper_emit_guard(f165=1, xlink_mode="valid"),
            TraceCallMock(0x0378DA14),
            TraceCallMock(v_link_e8_rst),
        ],
    )
    # 8) vcall_2c==0 vcall_24==0 v34==1 Alarm f15c=1 f165=1 / f165=0 -> fade + reset link 140
    for f165 in (1, 0):
        cs = [
            *prologue_calls(bones_on=False, f165=f165),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_24, ret_r3=0),
            TraceCallMock(v_child_34, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=1),
        ]
        if f165:
            cs.append(TraceCallMock(0x025112E4))
        else:
            cs.extend(helper_step_selector())
        cs.extend([
            TraceCallMock(0x0339A0C4),
            *fade_calls("valid"),
            TraceCallMock(0x0378DA14),
            TraceCallMock(v_link_140_rst),
        ])
        yield TraceCase(
            0x02860124,
            [self_addr],
            mem_patches=base_patches(bones_on=False, f15c=1, f165=f165, xlink_mode="valid"),
            calls=cs,
        )
    # 9) vcall_2c==0 vcall_24==0 v34==1 Alarm f15c=0 -> base calc
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(bones_on=False, f15c=0),
        calls=[
            *prologue_calls(bones_on=False),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_24, ret_r3=0),
            TraceCallMock(v_child_34, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x037B82E8, ret_r3=1),
            TraceCallMock(0x02511378),
        ],
    )
    # 10) Boundary case: hp<=0, f166=1, timer218 == 30.0f (kills 30.0f < timer218 -> <= mutant).
    yield TraceCase(
        0x02860124,
        [self_addr],
        mem_patches=base_patches(bones_on=False, f166=1, timer218=30.0, hp_val=0),
        calls=[
            *prologue_calls(bones_on=False, hp_ret=hp_box, hp_val=0, f166=1, timer218=30.0),
            TraceCallMock(v_ai_child, ret_r3=child),
            TraceCallMock(v_child_sub, ret_r3=0),
            TraceCallMock(v_sub_24, ret_r3=0),
            TraceCallMock(v_child_34, ret_r3=0),
            TraceCallMock(0x02511378),
        ],
    )
    # --- RemainsFireDroneNormal::enter_ (0x0285F424) boundary cases (mCount=8 vs 9) ---
    sub39c = 0x88005000
    holder = 0x88005100
    elem_buf = 0x88005200
    elem0 = 0x88005300
    elem8 = 0x88005400
    sub394 = 0x88005500
    sub3a0 = 0x88005600
    for count in (8, 9):
        enter_patches = [
            p_u32(self_addr, actor),
            p_u8(self_addr + 0x165, 1),
            p_u32(actor + 0x38C, 0),
            p_u32(actor + 0x394, sub394),
            p_u32(actor + 0x39C, sub39c),
            p_u32(actor + 0x3A0, sub3a0),
            p_u32(sub39c + 0x78, holder),
            p_u32(holder + 0x240, count, elem_buf),
            p_u32(elem_buf, elem0),
            p_u32(elem_buf + 8 * 4, elem8),
            p_u32(elem0 + 0x2C, 0x1111),
            p_u32(elem0 + 0x4C, 0x2222),
            p_u32(elem8 + 0x2C, 0x3333),
            p_u32(elem8 + 0x4C, 0x4444),
            p_u32(0x1047C3D8, 0x88005700),
        ]
        enter_calls = [
            TraceCallMock(0x02510968),
            TraceCallMock(0x02511338),
            TraceCallMock(0x03798804),
            TraceCallMock(0x0285F330),
            TraceCallMock(0x02C19B48),
            TraceCallMock(0x02C199C0, ret_r3=0x88005800),
            TraceCallMock(0x02C14F90),
            TraceCallMock(0x0370DBDC if linked else 0x0370DCF8),
            TraceCallMock(0x037FFFE4, ret_r3=0x88005900),
            TraceCallMock(0x034C44A4),
        ]
        yield TraceCase(0x0285F424, [self_addr, 0], mem_patches=enter_patches, calls=enter_calls)


def cases(linked):
    yield from manager_cases(linked)
    yield from extension_cases()
    yield from unit_allocation_cases()
    yield from material_table_cases(linked)
    yield from awareness_cases(linked)
    yield from env_mgr_cases(linked)
    yield from guardian_root_cases(linked)
    yield from remains_fire_drone_cases(linked)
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
