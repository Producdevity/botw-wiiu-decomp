"""Synthetic Havok allocator, array and loading cases for differential replay."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

RESERVE = 0x03F7657C
GROW = 0x03F76650
ALLOCATE = 0x03F8ACA4
FREE = 0x03F8B108
MOVE = 0x03F91D48

STACK = 0x88001000
STORAGE = 0x88002000
ALLOCATOR = 0x88003000
VTABLE = 0x88004000
RANGES = 0x88005000
SLABS = 0x88006000
BUFFER = 0x88007000
SLAB = 0x88010000
SLAB_SIZE = 0x1000
CACHED = 0x88060000
EXTERNAL = 0x80000000


def words(*values):
    return struct.pack(f">{len(values)}I", *(value & 0xFFFFFFFF for value in values))


def patch(address, *values):
    return TraceMemPatch(address, words(*values))


def allocators():
    return [
        patch(ALLOCATOR, VTABLE, VTABLE, VTABLE),
        patch(VTABLE, *(0x50000000 + 4 * offset for offset in range(14))),
    ]


def array_cases():
    for flags in (0, EXTERNAL):
        for result in (BUFFER, 0):
            for size in (0, 3):
                header = patch(STORAGE, RANGES, size, flags | 7)
                resize = TraceOutWrite(0, 1 if flags else 3, 0, words(96))
                calls = [TraceCallMock(ret_r3=result, out_writes=[resize])]
                patches = [header, *allocators()]
                yield TraceCase(
                    RESERVE,
                    [ALLOCATOR, STORAGE, 9, 8],
                    mem_patches=patches,
                    calls=calls,
                )
                yield TraceCase(
                    GROW, [ALLOCATOR, STORAGE, 8], mem_patches=patches, calls=calls
                )
    for src in (BUFFER, BUFFER + 8):
        yield TraceCase(MOVE, [BUFFER, src, 24])


def lifo_case(args, current, *, slabs=(), ranges=(), cache=0, full=False, calls=()):
    range_capacity = len(ranges) if full else 64
    slab_capacity = len(slabs) if full else 32
    last_end = ranges[-1][1] if ranges else 0
    slab_end = slabs[-1] + SLAB_SIZE if slabs else 0
    patches = [
        *allocators(),
        patch(
            STACK,
            0,
            STORAGE,
            SLAB_SIZE,
            current,
            slab_end,
            last_end,
            cache,
            ALLOCATOR,
            ALLOCATOR + 4,
            ALLOCATOR + 8,
        ),
        patch(
            STORAGE,
            RANGES,
            len(ranges),
            range_capacity,
            SLABS,
            len(slabs),
            slab_capacity,
            12,
        ),
        patch(RANGES, *(value for entry in ranges for value in entry)),
        patch(SLABS, *slabs),
    ]
    return TraceCase(
        ALLOCATE if len(args) == 1 else FREE,
        [STACK, *args],
        mem_patches=patches,
        calls=[TraceCallMock(ret_r3=value) for value in calls],
    )


def lifo_cases():
    slabs = [SLAB + i * SLAB_SIZE for i in range(20)]
    for count in (0, 1, 2, 3):
        for cache in (0, CACHED):
            for full in (False, True):
                current = slabs[count - 1] + 0xF00 if count else 0
                calls = (
                    ([] if cache else [slabs[count]])
                    + ([RANGES] if count else [])
                    + [SLABS]
                )
                yield lifo_case(
                    [SLAB_SIZE],
                    current,
                    slabs=slabs[:count],
                    cache=cache,
                    full=full,
                    calls=calls,
                )
    yield lifo_case([SLAB_SIZE + 1], 0, calls=[CACHED])
    yield lifo_case([CACHED, SLAB_SIZE + 1], 0)
    yield lifo_case([0, 0], 0)
    yield lifo_case([SLAB, SLAB_SIZE], SLAB + SLAB_SIZE)
    yield lifo_case([SLAB, 16], SLAB + 16, slabs=slabs[:1])
    yield lifo_case([SLAB, 16], SLAB + 16, slabs=slabs[:2], cache=CACHED)
    yield lifo_case([slabs[1] + 16, 16], slabs[1] + 32, slabs=slabs[:2])
    yield lifo_case(
        [slabs[1] + SLAB_SIZE, 16], slabs[1] + SLAB_SIZE + 16, slabs=slabs[:2]
    )
    for count in (1, 7, 8, 9, 17):
        links = [(slabs[i], slabs[i + 1], i) for i in range(count)]
        yield lifo_case(
            [slabs[count], 15],
            slabs[count] + 16,
            slabs=slabs[: count + 1],
            ranges=links,
        )
        yield lifo_case(
            [slabs[count] + 16, 15],
            slabs[count] + 32,
            slabs=slabs[: count + 1],
            ranges=links,
        )
        holes = [(SLAB + 64 * i + 32, SLAB + 64 * i + 48, 0) for i in range(count)]
        for ptr in (SLAB, SLAB + 16, SLAB + 48, SLAB + 64, SLAB + 0x980):
            yield lifo_case(
                [ptr, 15], slabs[count] + 32, slabs=slabs[: count + 1], ranges=holes
            )
        yield lifo_case(
            [CACHED, 16], slabs[count] + 32, slabs=slabs[: count + 1], ranges=holes
        )
        yield lifo_case(
            [slabs[count] + 8, 16],
            slabs[count] + 64,
            slabs=slabs[: count + 1],
            ranges=holes,
        )
    for count in (0, 1, 2, 9):
        holes = [(SLAB + 64 * i + 32, SLAB + 64 * i + 48, 0) for i in range(count)]
        yield lifo_case(
            [SLAB, 16],
            SLAB + 0x400,
            slabs=slabs[:1],
            ranges=holes,
            full=True,
            calls=[BUFFER],
        )


def allocation_input_cases():
    # The byte count looks like text and the mock replaces it before memory comparison.
    size = 0x41424340
    heaps = [
        patch(0x105BAF50, VTABLE, VTABLE),
        patch(VTABLE, *(0x50000000 + 4 * i for i in range(14))),
    ]
    resize = TraceCallMock(
        ret_r3=BUFFER, out_writes=[TraceOutWrite(0, 3, 0, words(64))]
    )
    yield TraceCase(
        0x03ED9FE8,
        [STACK, STORAGE, RANGES],
        mem_patches=[
            *heaps,
            patch(STACK + 0x84, size, 1, 1, 1),
            patch(STORAGE + 0x10, BUFFER, 0, 1, BUFFER, 0, 1),
            patch(RANGES + 0x10, BUFFER, 0, 1, BUFFER, 0, 1),
        ],
        calls=[resize],
    )
    yield TraceCase(
        0x0402B288,
        [STACK, STORAGE],
        mem_patches=[
            *heaps,
            patch(STACK + 0x40, BUFFER, size // 64, 0, 1),
            patch(STORAGE, BUFFER, 0, 1),
        ],
        calls=[resize, TraceCallMock()],
    )


def resize_cases():
    for capacity in (3, 8):
        for external in (0, EXTERNAL):
            patches = [
                *allocators(),
                patch(0x105BAF54, VTABLE),
                patch(STORAGE, RANGES, 3, capacity | external),
                patch(RANGES, 1, 2, 3),
                patch(SLABS, 4),
            ]
            resize = TraceOutWrite(0, 1 if external else 3, 0, words(32))
            calls = [TraceCallMock(ret_r3=BUFFER, out_writes=[resize])]
            for entry in (0x03FED590, 0x04029718):
                for size in (2, 5, 8):
                    yield TraceCase(
                        entry, [STORAGE, size], mem_patches=patches, calls=calls
                    )
            for index in (0, 1, 3):
                yield TraceCase(
                    0x040D8B34,
                    [STORAGE, index, SLABS],
                    mem_patches=patches,
                    calls=calls,
                )


def indexed_array_cases():
    for index in (0, 1, 2, 3):
        for addr in (0x0406F8D8, 0x0406FA0C):
            yield TraceCase(
                addr,
                [STACK, index],
                mem_patches=[
                    patch(STACK + 168, STORAGE, 2 << 16, RANGES),
                    patch(STORAGE, 1),
                    patch(STORAGE + 48, 2),
                    patch(RANGES, 3, 4),
                ],
            )
        for remap in (0, 2):
            yield TraceCase(
                0x03EB9118,
                [STACK, index, 42, 0, 0, 0, 0],
                mem_patches=[
                    patch(STACK + 20, 2),
                    patch(STACK + 44, 2),
                    patch(STACK + 160, SLABS, remap),
                    patch(SLABS, 1, 0),
                    patch(STACK + 280, STORAGE),
                    patch(STACK + 304, RANGES),
                ],
            )


def rig_blend_cases():
    pose, skeleton, rig, weights = SLAB, SLAB + 0x100, SLAB + 0x200, SLAB + 0x300
    src, dst, scratch, parents = SLAB + 0x500, SLAB + 0x600, SLAB + 0x800, SLAB + 0xA00
    transform = struct.pack(">12f", 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0)
    for direct, model in ((True, False), (False, True), (False, False)):
        for count in (0, 2):
            yield TraceCase(
                0x038118A8,
                [STACK, STORAGE, BUFFER],
                mem_patches=[
                    patch(STACK + 0x40, BUFFER + 0x100, count, weights),
                    patch(STACK + 0xC, rig),
                    patch(STACK + 0x64, 0x80 if direct else 0),
                    patch(STORAGE + 4, pose),
                    patch(pose, skeleton),
                    patch(skeleton + 0x1C, count),
                    patch(skeleton + 0xC, parents),
                    patch(parents, 0xFFFF0000),
                    patch(rig + 0x2C, skeleton),
                    patch(ALLOCATOR, SLABS),
                    patch(SLABS + 8, 0x400, scratch, scratch + 0x400),
                    patch(RANGES, src, dst),
                    patch(weights, 0, 0x3F000000),
                    TraceMemPatch(0x1047C437, bytes([int(model)])),
                    TraceMemPatch(src, transform * 2),
                    TraceMemPatch(scratch, transform * 2),
                    TraceMemPatch(BUFFER, transform),
                ],
                calls=[
                    TraceCallMock(ret_r3=x)
                    for x in (
                        [RANGES, 0] if direct else [ALLOCATOR, 0, RANGES, RANGES + 4]
                    )
                ],
            )


def sweep_cases():
    points = [(value << 16) | i for i, value in enumerate((0, 10, 20, 31, 65535))]
    for entry in (0x042D7FB8, 0x042D8114, 0x042D8278):
        for capacity in (5, 7, 8, 2):
            for cut in (1, 19, 20, 25, 30, 31, 45):
                yield TraceCase(
                    entry,
                    [STACK, SLAB, STORAGE, 2],
                    mem_patches=[
                        *allocators(),
                        patch(0x105BAF54, VTABLE),
                        patch(0x105D3B08, 4, 6, 8, 10, 12, 14),
                        patch(STACK, BUFFER, 5, capacity),
                        patch(BUFFER, *points),
                        patch(STORAGE, 0, cut << 16),
                    ],
                    calls=[TraceCallMock(ret_r3=BUFFER)],
                )


def listener_cases():
    owner, world, data = 0x88001000, 0x88002000, 0x88003000
    vtable, attached = 0x88005000, 0x04009000

    for target, indices in [(0x040BB510, [3, 6]), (0x0419A0E4, [6, 11])]:
        for size in (0, 1, 7, 8):
            patches = [
                patch(world + 0x120 + i * 12, data + i * 64, size, 8) for i in indices
            ]
            calls = []
            if size == 8:
                patches.extend([*allocators(), patch(0x105BAF54, VTABLE)])
                calls = [TraceCallMock(ret_r3=BUFFER + i * 64) for i in indices]
            yield TraceCase(target, [owner, world], mem_patches=patches, calls=calls)

    for refs in (1, 0x10000, 0x10001, 0x1FFFF):
        yield TraceCase(
            0x0408AA18,
            [world, owner],
            mem_patches=[
                patch(world + 0x1BC, data, 1, 2),
                patch(owner, vtable, refs, 0),
                patch(vtable + 0x2C, attached),
            ],
            calls=[TraceCallMock(attached)],
        )


def caller_cases():
    for capacity in (4, 0):
        heap = [*allocators(), patch(0x105BAF50, VTABLE, VTABLE)]
        grow = [TraceCallMock(ret_r3=BUFFER)]
        yield TraceCase(
            0x03F4E968,
            [STORAGE],
            mem_patches=[*heap, patch(STORAGE, RANGES, 0, capacity)],
            calls=grow,
        )
        yield TraceCase(
            0x042C6BD4,
            [STORAGE, 0x3456],
            mem_patches=[*heap, patch(STORAGE, 0, RANGES, 1, capacity)],
            calls=grow,
        )
    for capacity in (4, 0):
        context = STACK
        cursor = STORAGE
        target = RANGES
        cache = SLABS
        node = CACHED
        methods = [0x50000000 + 4 * offset for offset in range(24)]
        patches = [
            patch(context, 0, 0, target, cache),
            patch(target, VTABLE),
            patch(cursor, VTABLE),
            patch(VTABLE, *methods),
            patch(0x105BAF54, VTABLE),
            patch(cache + 0x20, BUFFER, 0, capacity),
            patch(node, CACHED + 0x100),
        ]
        lookup = [TraceCallMock(ret_r3=1), TraceCallMock(ret_r3=node)]
        register = TraceCallMock(ret_r3=0)
        grow = [TraceCallMock(ret_r3=BUFFER)] if capacity == 0 else []
        init_cursor = TraceCallMock(out_writes=[TraceOutWrite(0, 0, 0, words(VTABLE))])
        calls = [
            *lookup,
            *grow,
            register,
            init_cursor,
            TraceCallMock(ret_r3=0),
            *lookup,
            *grow,
            register,
            *lookup,
            *grow,
            register,
            TraceCallMock(ret_r3=cursor),
            init_cursor,
        ]
        args = [context, cursor, CACHED + 0x200, CACHED + 0x300, CACHED + 0x400]
        yield TraceCase(0x041FE43C, args, mem_patches=patches, calls=calls)


def mesh_cases():
    for grow_edges in (False, True):
        for grow_faces in (False, True):
            patches = [
                *allocators(),
                patch(0x105BAF54, VTABLE),
                patch(STACK + 0xC8, STORAGE, 1, 1 if grow_faces else 4),
                patch(STACK + 0xD4, RANGES, 2, 2 if grow_edges else 4),
                patch(STACK + 0xE0, SLABS, 2, 2),
                patch(STORAGE, 1, 0x7F000000),
                patch(RANGES, 0x00000001, 0, 0x0001FFFF, 0),
                patch(SLABS, 4, 9),
                patch(BUFFER, 0),
            ]
            calls = []
            if grow_edges:
                calls.append(TraceCallMock(ret_r3=RANGES))
            if grow_faces:
                calls.append(TraceCallMock(ret_r3=STORAGE))
            for entry in (0x04271CA8, 0x04271DFC):
                yield TraceCase(
                    entry, [STACK, BUFFER], mem_patches=patches, calls=calls
                )
            for value in (9, 15):
                insert = [] if value == 9 else [TraceCallMock(0x0426CD80, 2)]
                yield TraceCase(
                    0x0427107C,
                    [STACK, BUFFER + 4, 0x7F],
                    mem_patches=[*patches, patch(BUFFER + 4, value)],
                    calls=insert + calls,
                )


def edge_cases():
    # The table may be empty when a non-null block does not belong to a live slab.
    empty = lifo_case([SLAB, 16], 0)
    empty.mem_patches.append(patch(STORAGE + 12, 0, 0, 0))
    yield empty
    # Compare insertion positions at an existing range start.
    yield lifo_case([SLAB, 16], SLAB + 64, slabs=[SLAB], ranges=[(SLAB, SLAB + 16, 0)])


def local_array_cases():
    tls = CACHED + 0x100
    array = CACHED + 0x200
    router = [
        patch(tls, STACK),
        patch(STACK + 0x2C, ALLOCATOR),
        patch(0x105BAF54, VTABLE),
    ]

    # A full-slab allocation should leave no space and still use the current slab.
    for count in (0, 1, SLAB_SIZE // 16, SLAB_SIZE // 16 + 1):
        case = lifo_case(
            [SLAB_SIZE], SLAB, slabs=[SLAB], cache=CACHED, calls=[tls, BUFFER]
        )
        case.entry_addr = 0x03FCD688
        case.gpr = [array, count]
        case.mem_patches.extend(router)
        yield case

    # Crossing a previous gap or slab boundary requires the slow path.
    for target in (0x03EA9E6C, 0x03E969F8):
        for ranges in ([], [(SLAB, SLAB + 128, 0)]):
            base = SLAB + 128
            case = lifo_case(
                [base, 128], base + 128, slabs=[SLAB], ranges=ranges, calls=[tls]
            )
            case.entry_addr = target
            case.gpr = [array, 1]
            case.mem_patches.extend(
                [*router, patch(array, base, 1, EXTERNAL | 4, base, 4)]
            )
            yield case


def router_patches():
    return [
        *allocators(),
        patch(STORAGE, STACK),
        patch(STACK + 44, ALLOCATOR),
        patch(RANGES, 1),
    ]


def router_cases():
    patches = router_patches()
    for target in (0x0423E6F8, 0x0423E36C, 0x04240EA0, 0x0423DE0C, 0x04272728):
        yield TraceCase(target, [STACK, 1])
        yield TraceCase(target, [0, 0])
    buffer_fields = (
        0x03CEFF10,
        0x03CEFF80,
        0x03CF02A0,
        0x03CF0310,
        0x04227D4C,
        0x04227DBC,
        0x04228180,
        0x042281F0,
        0x04229844,
        0x042298B4,
    )
    for target in buffer_fields:
        yield TraceCase(target, [STACK])
    for result in (BUFFER, 0):
        cases = [(0x03F922F0, [48]), (0x03F9C1C4, [0, RANGES])]
        cases.extend((target, [0]) for target in buffer_fields)
        for target, args in cases:
            yield TraceCase(
                target,
                args,
                mem_patches=patches,
                calls=[TraceCallMock(ret_r3=STORAGE), TraceCallMock(ret_r3=result)],
            )
    yield TraceCase(0x03F9C1C4, [STACK, RANGES], mem_patches=[patch(RANGES, 1)])


def forward_cases():
    array_fields = {
        0x03FB04E8: 0,
        0x0433E278: 0,
        0x04275818: 12,
        0x0428EB6C: 0,
        0x042DB8C8: 16,
        0x042A9A60: 0,
        0x042AA99C: 0,
        0x03FAFC34: 0,
        0x03FAFF1C: 0,
        0x042AA698: 0,
        0x042AAA68: 0,
    }
    methods = [0x50000000 + 4 * offset for offset in range(24)]
    heap = [patch(0x105BAF54, VTABLE), patch(VTABLE, *methods)]
    for target, offset in array_fields.items():
        yield TraceCase(target, [0])
        for flags in (0, EXTERNAL):
            header = patch(STACK + offset, BUFFER, 1, 4 | flags)
            yield TraceCase(target, [STACK], mem_patches=[*heap, header])
    for target in (0x03FECFC0, 0x03FED2D0):
        for capacity in (4, 1):
            header = patch(STACK, BUFFER, 1, capacity)
            data = patch(STORAGE, 0x1234, 0xABCD)
            yield TraceCase(
                target,
                [STACK, STORAGE],
                mem_patches=[*heap, header, data],
                calls=[TraceCallMock(ret_r3=BUFFER)],
            )
        for returned in (BUFFER, 0):
            patches = [
                *heap,
                patch(STACK, 0, 0, EXTERNAL),
                patch(STORAGE, 0x1234, 0xABCD),
            ]
            yield TraceCase(
                target,
                [STACK, STORAGE],
                mem_patches=patches,
                calls=[TraceCallMock(ret_r3=returned)],
            )
        patches = [*heap, patch(STACK, BUFFER + 4, 0, 4), patch(BUFFER, 0x1234, 0xABCD)]
        yield TraceCase(target, [STACK, BUFFER], mem_patches=patches)
    for count in (0, 1):
        for other_count in (0, 1):
            patches = [
                patch(STACK + 12, ALLOCATOR),
                patch(STACK + 88, RANGES, SLABS),
                patch(RANGES + 516, count << 16),
                patch(SLABS + 516, other_count << 16),
            ]
            yield TraceCase(0x04080D08, [STACK, STORAGE, BUFFER], mem_patches=patches)
    yield TraceCase(0x041C5D64, [STACK, 0])
    yield TraceCase(0x041C5D64, [STACK, BUFFER], mem_patches=[patch(STACK + 24, 0)])
    for name in (0, RANGES, RANGES | 1):
        patches = [
            patch(STACK + 24, STORAGE),
            patch(STORAGE + 20, name),
            patch(RANGES, 0x41000000),
            patch(BUFFER, 0x42000000),
        ]
        for result in (0, 1):
            yield TraceCase(
                0x041C5D64,
                [STACK, BUFFER],
                mem_patches=patches,
                calls=[TraceCallMock(ret_r3=result)],
            )
    for result in (0, RANGES):
        patches = [
            patch(STORAGE, VTABLE),
            patch(ALLOCATOR, VTABLE),
            patch(VTABLE, *methods),
            patch(RANGES, 0x41000000),
        ]
        yield TraceCase(
            0x03FA0DA4,
            [STACK, STORAGE, ALLOCATOR],
            mem_patches=patches,
            calls=[TraceCallMock(ret_r3=result)],
        )
    for field in (0, BUFFER):
        for count in (1, 2):
            patches = [patch(STACK + 160, STORAGE), patch(STORAGE, field, 0, 2, count)]
            yield TraceCase(0x03F4A52C, [STACK], mem_patches=patches)
    for index in (0, 0xFFFFFFFF):
        patches = [patch(STACK, VTABLE), patch(VTABLE, *methods)]
        yield TraceCase(
            0x04214B28,
            [STACK],
            mem_patches=patches,
            calls=[TraceCallMock(ret_r3=index)],
        )
    for count in (0, 1):
        patches = [
            patch(STACK, STORAGE, count),
            patch(STORAGE + 20, BUFFER | 1, 0, RANGES | 2),
        ]
        yield TraceCase(0x04257724, [STACK], mem_patches=patches)
        patches = [
            patch(STACK, VTABLE, 0, RANGES),
            patch(VTABLE, *methods),
            patch(STACK + 128, SLABS, count << 24),
        ]
        yield TraceCase(0x0401DFD4, [STACK, STORAGE], mem_patches=patches)


def constructor_cases():
    targets = (
        0x03CF0438,
        0x03E737A4,
        0x03E79FB0,
        0x03E7C678,
        0x03E97978,
        0x03E97B00,
        0x03E98354,
        0x03ED2E08,
        0x03EDA240,
        0x03EDEEC8,
        0x03EE1930,
        0x03EE3EF0,
        0x03EF1124,
        0x03EF60E0,
        0x03F06BEC,
        0x03F08E80,
        0x03F27214,
        0x03F72434,
        0x03F7E688,
        0x0405B640,
        0x041C9DA8,
        0x041CAEE0,
        0x04246AE8,
        0x04279AFC,
        0x0427A134,
        0x0427A2D8,
        0x04285FF4,
        0x04290088,
        0x04291924,
        0x0429F534,
        0x042EBF0C,
        0x042EC0CC,
        0x042EE1E4,
        0x04314040,
        0x04314104,
        0x0433FE04,
        0x04341810,
        0x04343750,
    )
    patches = router_patches()
    for target in targets:
        for result in (BUFFER, 0):
            yield TraceCase(
                target,
                [0, RANGES],
                mem_patches=patches,
                calls=[TraceCallMock(ret_r3=STORAGE), TraceCallMock(ret_r3=result)],
            )
        yield TraceCase(
            target,
            [CACHED, RANGES],
            mem_patches=patches,
            calls=[TraceCallMock(ret_r3=STORAGE)],
        )


def ragdoll_skeleton_cases():
    model = STORAGE
    model_data = SLABS
    entries = model_data + 0x100
    names = model_data + 0x300
    filter_ptr = ALLOCATOR + 4
    bones = SLAB
    parents = bones + 0x100
    poses = parents + 0x100
    patches = [
        *allocators(),
        patch(STACK + 8, VTABLE),
        patch(model + 116, VTABLE),
        patch(model + 156, RANGES),
        patch(RANGES, model_data),
        patch(model_data + 20, entries - model_data - 20),
        patch(entries, names - entries, 0),
        patch(entries + 64, names + 4 - entries - 64, 0xFFFF),
        patch(names, 0x58000000, 0x59000000),
    ]
    for filtered in (False, True):
        for fail in (0, 1, 2, 3):
            values = [0, 2, BUFFER, 0, CACHED]
            # Each successful reserve invokes the allocator and the copy routine.
            for i, buf in enumerate([bones, parents, poses], 1):
                values += [0 if i == fail else buf, 0]
            values += [0, 0]
            if filtered:
                values.insert(1, 0)
                values += [2]
            calls = [TraceCallMock(ret_r3=x) for x in values]
            if filtered:
                calls[2].out_writes = [TraceOutWrite(0, 1, 0, words(3))]
            args = (
                [STACK, filter_ptr, model, ALLOCATOR]
                if filtered
                else [STACK, model, ALLOCATOR]
            )
            yield TraceCase(
                0x038200E0 if filtered else 0x0381FA80,
                args,
                mem_patches=patches,
                calls=calls,
            )


def ragdoll_slot_case(
    *, parts=1, animation=1, bones=1, controller=False, configured=False
):
    resources = STORAGE
    assets = STORAGE + 0x100
    asset = STORAGE + 0x200
    instance = STORAGE + 0x300
    part_list = STORAGE + 0x400
    part = STORAGE + 0x500
    descriptor = STORAGE + 0x600
    mesh_list = STORAGE + 0x700
    mesh = STORAGE + 0x800
    mapping = STORAGE + 0x900
    anim_list = STORAGE + 0xA00
    anim = STORAGE + 0xB00
    skeleton = STORAGE + 0xC00
    slots = RANGES
    part_buffer = RANGES + 0x100
    sub_buffer = RANGES + 0x200
    tls = SLABS
    router = SLABS + 0x100
    binding = SLABS + 0x200
    patches = [
        *allocators(),
        patch(ALLOCATOR + 12, VTABLE),
        patch(0x105BAF54, VTABLE),
        patch(STACK + 4, resources, 0, 1, slots),
        patch(resources + 24, 1, assets, 0, CACHED),
        patch(assets, asset),
        patch(asset + 36, anim_list, animation),
        patch(instance + 8, descriptor),
        patch(instance + 20, part_list, parts),
        patch(part_list, part),
        patch(part + 8, descriptor),
        patch(part + 0x90, mapping, 1),
        patch(part + 0xAC, 1),
        patch(descriptor + 0x40, 0),
        patch(descriptor + 0x90, mesh_list, 1),
        patch(mesh_list, mesh),
        patch(mesh + 12, 8),
        patch(mapping, 0, mesh),
        patch(anim_list, anim),
        patch(anim + 8, anim + 32, 0, bones),
        patch(skeleton + 28, bones),
        patch(skeleton + 64, bones),
        patch(tls, router),
        patch(router + 44, ALLOCATOR),
    ]
    values = [0, instance]
    if parts:
        values += [part_buffer, 0, sub_buffer]
    values += [CACHED, 0, 0]  # Binding container, setup and finalization.
    if animation:
        values += [tls, binding, 0]
        if bones:
            values += [BUFFER, 0, BUFFER + 0x100, 0]
        values += [CACHED, skeleton]
        if bones:
            values += [SLAB, 0, SLAB + 0x100, 0, SLAB + 0x200, 0, SLAB + 0x300, 0]
            patches += [patch(SLAB + 0x200, 0), patch(SLAB, *([0] * 12))]
        values += [0] * 16  # Remaining pose and cleanup callbacks return void.
    if not controller:
        args = [STACK, 0, ALLOCATOR, 0]
    else:
        aux = SLAB + 0x400
        group = SLAB + 0x500
        stage = SLAB + 0x600
        driver_target = SLAB + 0x700
        driver = SLAB + 0x800
        patches += [patch(driver_target + 4, 0xFFFF0001), patch(driver + 8, 0)]
        values = [1, aux, 1, slots] + values
        values += [CACHED, group, stage, 0, 0, 0]
        if configured:
            params = SLAB + 0x900
            patches += [
                patch(STACK + 8, params),
                patch(descriptor + 8, CACHED),
                patch(params + 0x98, 1 << 24),
            ]
            values += [params]
        values += [0, driver_target, tls, driver, 0, group, 0]
        args = [STACK, CACHED, 0, CACHED + 0x100, ALLOCATOR, 0]
    return TraceCase(
        0x03803BD4 if controller else 0x03803014,
        args,
        mem_patches=patches,
        calls=[TraceCallMock(ret_r3=x) for x in values],
    )


def ragdoll_slot_cases():
    for parts in (0, 1):
        for animation, bones in ((0, 0), (1, 0), (1, 1)):
            yield ragdoll_slot_case(parts=parts, animation=animation, bones=bones)
    for configured in (False, True):
        yield ragdoll_slot_case(
            parts=0, animation=0, bones=0, controller=True, configured=configured
        )


def cases():
    yield from ragdoll_slot_cases()
    yield from ragdoll_skeleton_cases()
    yield from constructor_cases()
    yield from forward_cases()
    yield from router_cases()
    yield from local_array_cases()
    yield from mesh_cases()
    yield from edge_cases()
    yield from array_cases()
    yield from lifo_cases()
    yield from indexed_array_cases()
    yield from rig_blend_cases()
    yield from sweep_cases()
    yield from listener_cases()
    yield from resize_cases()
    yield from allocation_input_cases()
    yield from caller_cases()
