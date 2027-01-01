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
