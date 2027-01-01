"""Preloaded handles and direct resources for synchronous loads and resource callbacks."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

OWNER = 0x88000000
MANAGER = 0x88010000
ACTOR = 0x88020000
HANDLE = 0x88021000
UNIT = 0x88022000
RESOURCE = 0x88023000
VTABLE = 0x88024000
NAME = 0x88025000
FILTER = 0x88026000
HEAP = 0x88027000
ARCHIVE = 0x88028000
BUFFER = 0x88029000


def words(at, *values):
    return TraceMemPatch(at, struct.pack(f">{len(values)}I", *values))


def ready_handle(at, flags=2):
    return words(at, flags << 24, 4, UNIT)


def loaded(entry, args, patches, returns):
    return TraceCase(
        entry,
        args,
        mem_patches=[
            ready_handle(HANDLE),
            ready_handle(ARCHIVE),
            words(UNIT + 12, 14),
            words(UNIT + 32, RESOURCE),
            words(UNIT + 0x284, NAME, 0x10263910),
            words(RESOURCE, VTABLE, BUFFER),
            words(RESOURCE + 404, BUFFER, 0x10263910, 128),
            words(VTABLE + 12, 0x50000000),
            words(VTABLE + 28, 0x50000004),
            words(VTABLE + 52, 0x50000008),
            words(VTABLE + 0x74, 0x5000000C),
            words(HANDLE + 0x2C, VTABLE),
            TraceMemPatch(NAME, b"test.bin\0"),
            words(ACTOR + 8, NAME, 0x10263910),
            words(0x10549FEC, NAME + 16, 0x10263910),
            words(0x1047C3C8, MANAGER),
            words(0x1046C920, MANAGER),
            words(MANAGER + 96, HEAP),
            *patches,
        ],
        calls=[TraceCallMock(ret_r3=value) for value in returns],
    )


READY = [0, 0, 1]
GET = [*READY, 1]
LOAD = [0, *GET]


def byml_cases():
    for count in (0, 1):
        nodes = TraceOutWrite(0, 1, 0, struct.pack(">II", BUFFER, BUFFER))
        # An empty list, an already parsed subresource, and both outcomes of parsing.
        scenarios = [(10, READY)] if count else [(2, [])]
        if count:
            scenarios.extend(
                [
                    (2, [0, 0, *READY, 0, *READY, *GET, NAME, 0, *READY]),
                    (2, [0, 0, *READY, 0, 1, *READY, *GET, NAME, 0, *READY]),
                    (2, [0, 0, *READY, 0, 0, 0, 0]),
                ]
            )
        for flags, results in scenarios:
            scene = loaded(
                0x0359230C,
                [OWNER, 0],
                [
                    words(OWNER + 4, count, HANDLE, 0),
                    words(MANAGER + 0xF50, FILTER),
                    words(BUFFER, 0xC0000000 | count),
                    ready_handle(HANDLE, flags),
                ],
                [MANAGER, 0, count, *results],
            )
            scene.calls[1] = TraceCallMock(0x0359218C, out_writes=[nodes])
            yield scene
        flow = loaded(
            0x031EFB0C,
            [OWNER, HEAP, ARCHIVE],
            [
                words(0x1046D388, MANAGER),
                words(OWNER + 0x14, NAME, 0x10263910),
                words(OWNER + 0x60, NAME, 0x10263910),
                words(HEAP + 0xC, VTABLE),
                words(BUFFER, 0xC0000000 | count),
            ],
            [0, 1, 1, HANDLE, 0, 0, 0, 0, 0, 0, 0, 0],
        )
        flow.calls[2] = TraceCallMock(0x0396C2BC, 1, out_writes=[nodes])
        yield flow

    for count in (0, 1):
        case = loaded(
            0x02E4E9B8,
            [OWNER, HANDLE, HEAP],
            [words(BUFFER, 0xC0000000 | count)],
            [*GET, 0, FILTER, FILTER, 1, 0, 0, 0],
        )
        case.calls[len(GET)] = TraceCallMock(
            target=0x0396BDD8,
            out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">II", BUFFER, BUFFER))],
        )
        yield case


def array_flag_cases():
    index, key = 0x0396C904, 0x0396C2BC
    group, entry, vector = BUFFER, BUFFER + 16, BUFFER + 32

    def node(target, data):
        iterator = struct.pack(">II", BUFFER, data)
        return TraceCallMock(target, 1, out_writes=[TraceOutWrite(0, 1, 0, iterator)])

    def components(size, value, integer):
        for axis in range(size):
            if integer:
                yield TraceCallMock(0x0396CD04)
                target, data = 0x0396CBCC, struct.pack(">i", value + axis)
            else:
                target, data = 0x0396CD04, struct.pack(">f", value + axis + 0.5)
            yield TraceCallMock(target, 1, out_writes=[TraceOutWrite(0, 1, 0, data)])

    for address, dimension in (
        (0x032444E0, 0),
        (0x032451EC, 0),
        (0x03245EF8, 0),
        (0x03246C04, 2),
        (0x0324733C, 3),
        (0x03247BAC, 4),
    ):
        for use_fallback in (False, True):
            case = loaded(
                address,
                [OWNER, FILTER, HEAP],
                [
                    words(group, 0xC0000001),
                    words(entry, 0xC1000000),
                    words(vector, 0xC0000000 | dimension),
                    words(HEAP + 12, VTABLE),
                    words(OWNER, 0, 1, HANDLE),
                    words(FILTER, BUFFER, group),
                ],
                [],
            )
            calls = [node(index, group), TraceCallMock(0x0308EACC), node(index, entry)]
            calls.append(TraceCallMock(0x037D36AC))
            flag_hash = TraceOutWrite(0, 0, 0, struct.pack(">I", 0x12345678))
            calls.append(TraceCallMock(0x0323EF2C, 1, out_writes=[flag_hash]))
            calls.extend(TraceCallMock() for _ in range(6))  # Flag property setters.
            if dimension:
                for bound in (-10, 10):
                    calls.extend([node(key, group), node(index, vector)])
                    calls.extend(components(dimension, bound, integer=use_fallback))
            else:
                calls.extend(TraceCallMock(0x04004FD0) for _ in range(4))
            calls.extend([node(key, group), node(index, entry), node(key, group)])
            calls.extend([TraceCallMock(0x0308E5A0, ACTOR), TraceCallMock(0x50000008, RESOURCE)])
            calls.append(TraceCallMock())
            if dimension:
                calls.extend([node(index, group), node(index, vector)])
                calls.extend(components(dimension, 1, integer=use_fallback))
            else:
                value = NAME + 16 if use_fallback else NAME
                string = TraceOutWrite(0, 1, 0, struct.pack(">I", value))
                calls.append(TraceCallMock(0x0396CB30, 1, out_writes=[string]))
                if not use_fallback:
                    calls.append(TraceCallMock(0x0308E5A0, ARCHIVE))
                    calls.extend(
                        TraceCallMock(0x04004FD0, out_writes=[TraceOutWrite(0, 0, 0, b"test.bin")])
                        for _ in range(3)
                    )
            case.calls = calls
            yield case


def manager_load_cases():
    for entry in (0x037EDB2C, 0x037EE13C):
        synchronous = entry == 0x037EE13C
        # The archive either supplies the file, rejects it or permits a filesystem retry.
        for found, retry in ((True, False), (False, False), (False, True)):
            case = loaded(
                entry,
                [MANAGER, HANDLE, ACTOR + 8, FILTER],
                [
                    ready_handle(HANDLE, 10),
                    words(FILTER + 0x10, VTABLE, BUFFER),
                    words(BUFFER + 8, 3),
                    words(MANAGER + 0xD0, 0x400 if found else 0),
                    words(MANAGER + 0xE4, HEAP),
                    words(MANAGER + 0xF4, OWNER),
                    words(MANAGER + 0x4885B4, ARCHIVE),
                    words(UNIT + 0x274, ARCHIVE),
                    words(MANAGER + 0x4885BC, int(retry)),
                    words(HEAP + 0x80, OWNER),
                ],
                [],
            )
            path = struct.pack(">II", NAME, 0x10263910)
            case.calls.append(
                TraceCallMock(
                    target=0x037ED494,
                    out_writes=[
                        TraceOutWrite(0, 1, 8, path),
                        TraceOutWrite(0, 1, 23, bytes([retry])),
                        TraceOutWrite(0, 1, 25, bytes([retry])),
                        TraceOutWrite(0, 1, 60, struct.pack(">I", ARCHIVE)),
                        TraceOutWrite(0, 1, 72, path),
                    ],
                )
            )
            if synchronous:
                case.calls.extend(
                    [TraceCallMock(0x040050C0, HEAP), TraceCallMock(0x037EE09C, int(found))]
                )
                if found:
                    case.calls.append(TraceCallMock(0x037EE0E0))
            if retry:
                case.calls.extend([TraceCallMock(0x030B19B4), TraceCallMock(0x037ED918)])
            case.calls.append(TraceCallMock(0x50000008, int(found)))
            if not found:
                case.calls.append(TraceCallMock(0x50000008))
            if retry:
                case.calls.append(TraceCallMock(0x030B0DF8))
            if found or retry:
                case.calls.extend([TraceCallMock(0x50000000, 1), TraceCallMock(0x50000000, 1)])
                if synchronous:
                    case.calls.append(TraceCallMock(0x040050C0, HEAP))
                case.calls.append(TraceCallMock(0x037D90F4))
                if synchronous:
                    case.calls.extend([TraceCallMock(0x036296F8), TraceCallMock(0x037F5CD0)])
            yield case
    busy = loaded(0x037EE13C, [MANAGER, HANDLE, ACTOR + 8, 0], [ready_handle(HANDLE, 10)], [])
    busy.calls = [
        TraceCallMock(0x037ED494),
        TraceCallMock(0x040050C0, HEAP),
        TraceCallMock(0x037EE09C, 1),
        TraceCallMock(0x037EE0E0, 1),
    ]
    yield busy


def cases():
    yield from byml_cases()
    yield from manager_load_cases()
    yield from array_flag_cases()
    yield loaded(
        0x0312D884,
        [OWNER],
        [
            ready_handle(OWNER + 0x220, 6),
            words(OWNER + 0x2A0, MANAGER),
            words(OWNER + 0x250, 1),
        ],
        [0, 0, *READY, 0, 0, 0, *GET, 1, 1],
    )
    for entry in range(0x0372E650, 0x03739FC0 + 1, 0x810):
        for name, returns, retry in [
            (NAME, [0, 0, *GET, 0], False),
            (NAME, [0] * 20 + GET + [0, 0], False),
            (NAME, [0] * 7 + [1, 0, 0, *GET, 0], False),
            (NAME, [0] * 7 + [1] + [0] * 24, True),
            (NAME + 16, [0, *GET, 0], False),
        ]:
            case = loaded(
                entry,
                [MANAGER, ACTOR, 1, NAME, NAME, name, ARCHIVE, HEAP],
                [
                    words(ACTOR + 0xCC, 1, HANDLE),
                    words(RESOURCE - 0x220 + 0x194, BUFFER, 0x10263910, 128),
                    ready_handle(MANAGER + 0xB0 + 0x30),
                ],
                returns,
            )
            case.calls[0] = TraceCallMock(
                target=0x030B0E10, out_writes=[TraceOutWrite(0, 0, 12, b"test.bin\0")]
            )
            if retry:
                case.calls[8] = TraceCallMock(
                    target=0x0371EB40,
                    out_writes=[TraceOutWrite(0, 2, 0x3C, struct.pack(">I", 1))],
                )
            yield case
    for entry, slot in (
        (0x038DC5AC, 0x46B0),
        (0x038DC908, 0x8D68),
        (0x038DCA04, 0x8D6C),
        (0x038DCBD8, 0x8D70),
        (0x038DCE58, 0x9184),
    ):
        yield loaded(
            entry,
            [OWNER, OWNER if entry == 0x038DC5AC else 0, 0],
            [words(OWNER + slot, HANDLE)],
            [*LOAD, BUFFER],
        )
    yield loaded(
        0x031B3F24,
        [OWNER, HEAP, HANDLE],
        [words(RESOURCE + 0x24, ACTOR)],
        [*GET, 0, 1, 1],
    )
    yield loaded(
        0x031B3F24,
        [OWNER, HEAP, HANDLE],
        [words(RESOURCE + 0x28, ACTOR), words(OWNER + 0x284, FILTER)],
        GET,
    )
    yield loaded(0x039325B8, [OWNER, HEAP], [ready_handle(OWNER + 0x14)], GET)
    yield loaded(0x03591EFC, [HANDLE, ACTOR, 0], [], [*READY, *GET, 1])
    yield loaded(
        0x03591FF4,
        [OWNER, 0, 0],
        [
            words(0x1047C390, ACTOR),
            words(ACTOR + 0x30, MANAGER),
            ready_handle(MANAGER + 0xDFC),
        ],
        [0, *READY, *GET, 1],
    )
    yield loaded(0x035F863C, [OWNER], [words(OWNER + 0x18, HANDLE)], [*READY, *GET])
    yield loaded(0x035F88B4, [OWNER], [words(OWNER + 0x1C, HANDLE)], [*READY, *GET])
    yield loaded(
        0x0312E568,
        [OWNER, 0],
        [ready_handle(OWNER + 0x120), words(RESOURCE + 0x40, 3)],
        [0, *GET],
    )
    yield loaded(
        0x0312E758, [OWNER, 0, 1], [ready_handle(OWNER + 0x120)], [*GET, 1, 0, 1, 0]
    )
    yield loaded(
        0x0348352C,
        [OWNER, 0, HEAP],
        [
            words(OWNER + 8, HANDLE),
            words(RESOURCE + 0x20, 2, BUFFER),
            words(BUFFER + 0x6C, 1),
        ],
        [0, *GET],
    )
    yield loaded(
        0x034CD27C,
        [OWNER, HANDLE],
        [ready_handle(HANDLE, 10), words(RESOURCE + 0x24, ACTOR)],
        [*GET, 1],
    )
    yield loaded(
        0x034BF418,
        [OWNER, HEAP],
        [words(OWNER + 0x80, HANDLE), words(ACTOR + 0x18, BUFFER)],
        [*GET, ACTOR, ACTOR, 1, FILTER, FILTER, 1],
    )
    yield loaded(
        0x032E0620,
        [OWNER],
        [
            ready_handle(0x1054D588, 10),
            words(OWNER + 4, ACTOR),
            words(ACTOR + 4, NAME, VTABLE),
            words(RESOURCE + 8, 4),
            words(ACTOR + 0x39C, FILTER),
            words(FILTER + 0x78, HEAP),
            words(HEAP + 0x244, MANAGER),
        ],
        [*GET, 0, 0, 0],
    )
    yield loaded(0x03431054, [OWNER, HEAP], [ready_handle(OWNER + 0x24)], [0, *LOAD, 0])
    yield loaded(0x0378298C, [OWNER, ACTOR + 8], [ready_handle(OWNER + 0x6ED8)], LOAD)
    yield loaded(
        0x037BA2E8,
        [OWNER, ACTOR + 8, HEAP],
        [
            ready_handle(OWNER + 0x14),
            words(HEAP + 12, VTABLE),
            words(FILTER + 0x54, BUFFER, 0),
            words(0x105802E4, 4, BUFFER),
            words(0x105802D4, 4, BUFFER),
        ],
        [0, *LOAD, FILTER] + [0] * 32,
    )
    yield loaded(
        0x038814EC,
        [OWNER, NAME, 0],
        [
            ready_handle(OWNER + 0x64),
            words(UNIT + 0x310, ACTOR),
            words(ACTOR + 12, VTABLE),
        ],
        [0, *LOAD, 1],
    )
    yield loaded(
        0x032012C4,
        [OWNER, ACTOR + 8],
        [ready_handle(OWNER + 0x6B4)],
        [*LOAD, *GET] + [1] * 24,
    )
    yield loaded(
        0x02DB33FC,
        [OWNER],
        [
            words(OWNER + 4, ACTOR),
            words(ACTOR + 0x39C, HEAP),
            words(HEAP + 0x68, FILTER),
            words(FILTER + 0x260, NAME, VTABLE),
            ready_handle(OWNER + 0x10),
            ready_handle(OWNER + 0x40),
        ],
        [0, 0, 0, 0, 0, 1, 0, *GET],
    )
    yield loaded(0x02F35F90, [OWNER], [words(OWNER + 0x0C, HANDLE)], [0, 0, *GET])
    yield loaded(
        0x02FFB404,
        [OWNER],
        [
            words(OWNER + 0x6C, ACTOR),
            words(ACTOR + 12, FILTER),
            words(FILTER + 8, VTABLE),
            words(VTABLE + 0x5C, 0x50000010),
            words(OWNER + 0x80, HANDLE),
            ready_handle(HANDLE, 10),
        ],
        [HEAP, MANAGER, *GET],
    )
    yield loaded(
        0x038FFE48,
        [OWNER],
        [
            ready_handle(OWNER + 0x9C),
            words(UNIT + 12, 1),
            words(OWNER + 4, NAME, VTABLE),
            words(OWNER + 0x50, NAME),
        ],
        [0, 0, *READY, 0, *GET, *READY],
    )
    yield loaded(
        0x03599928,
        [OWNER, 0],
        [ready_handle(ACTOR + 0x34), words(UNIT + 12, 1), words(ACTOR, NAME, VTABLE)],
        [ACTOR, 1, 1, 0, 0, *READY, 0, *GET, *READY],
    )
    yield loaded(
        0x032AEB68,
        [OWNER, HEAP],
        [ready_handle(OWNER + 0x14 + 0x30 * i) for i in range(5)]
        + [ready_handle(FILTER + 0x1C)],
        [0] * 20
        + [*GET, 0] * 3
        + [*GET, ACTOR, ACTOR, *GET, ACTOR, ACTOR, FILTER, FILTER]
        + [0] * 24,
    )
    yield loaded(
        0x0371C270,
        [OWNER, HEAP, FILTER],
        [ready_handle(OWNER + 0xB0 + 0x30 * i) for i in range(28)]
        + [words(0x1047D740, MANAGER), ready_handle(MANAGER + 0x14)],
        [HEAP] + [0] * 51 + [HANDLE, 0, 1] * 23 + [0] * 20,
    )
    tables = loaded(0x038DCB00, [OWNER, HEAP, ACTOR], [], [HANDLE])
    tables.calls.extend(sync_load())
    tables.calls.append(TraceCallMock(ret_r3=ARCHIVE))
    tables.calls.extend(sync_load())
    yield tables
    layers = loaded(
        0x038DC6E0, [OWNER, HEAP, FILTER, 0], [words(FILTER + 0x100, 1, 0)], [HANDLE]
    )
    layers.calls.extend(sync_load())
    yield layers
    pack = loaded(
        0x035F7D70,
        [OWNER, FILTER],
        [
            words(OWNER + 0x14, HANDLE),
            words(HANDLE, 0, 0, 0),
            words(0x1046E12C, ACTOR),
            words(0x10485D30, 1),
            words(0x10490DF0, BUFFER),
        ],
        [0] * 7,
    )
    pack.calls.extend(sync_load())
    yield pack
    event = loaded(
        0x031CA760,
        [OWNER, ACTOR + 8, HEAP],
        [words(OWNER + 0x17504, HEAP)]
        + [
            words(RESOURCE + off, NAME, 0x10263910)
            for off in (0x2EC, 0x35C, 0x370, 0x4F4)
        ]
        + [
            words(HEAP + off, HEAP + off + 12, 0x10263950, 8)
            for off in (12, 36, 112, 188)
        ],
        [0, 0, 0, 0, HEAP] + [0] * 10,
    )
    event.calls.extend(sync_load())
    yield event


def sync_load():
    # The task at Handle + 0x0c publishes the unit pointer at Handle + 0x08.
    completed = TraceCallMock(
        target=0x036296F8,
        out_writes=[TraceOutWrite(0, 0, (-4) & 0xFFFFFFFF, struct.pack(">I", UNIT))],
    )
    return (
        [TraceCallMock(ret_r3=v) for v in (0, HEAP, 0, 0, 0, 0, 0)]
        + [completed]
        + [TraceCallMock(ret_r3=v) for v in (0, 0, 0, *GET, BUFFER, 0)]
    )
