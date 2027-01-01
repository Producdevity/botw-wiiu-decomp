import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch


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
    return cases
