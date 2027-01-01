import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch


def cases(linked=True):
    self, actor, target, speed = 0x88000100, 0x88001000, 0x88003000, 0x88004000
    vt, weapon_vt, table, params, entry = (
        0x88005000,
        0x88006000,
        0x88007000,
        0x88008000,
        0x88009000,
    )
    query_mgr, weapon_kind, squat, kind = 0x4009000, 0x4009004, 0x4009008, 0x400900C

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    state = [
        patch(self, actor),
        patch(self + 0x18, speed, speed),
        patch(speed, 0x3F800000),
        patch(actor + 0xE8, vt),
        patch(vt + 0x314, query_mgr),
        patch(vt + 0x63C, squat),
        patch(vt + 0xC, kind),
        patch(target + 0xE8, weapon_vt),
        patch(weapon_vt + 0xC, weapon_kind),
        patch(actor + 0x1C18, 0x3F800000, 0x40000000, 0x40400000),
        patch(actor + 0x1C68, 0x3F800000),
        patch(actor + 0x39C, params),
        patch(params + 0x78, table),
        patch(table + 0x240, 22, entry),
        patch(entry, params),
        patch(entry + 0x54, params),
        patch(params + 0x8DC, 0x40400000),
        patch(actor + 0x91C, 0x8800A000, 0, 20),
        patch(0x10523770, 0x8800B000, 0x10263910),
        TraceMemPatch(0x8800B000, b"Weapon\0"),
        patch(0x10470628, 0x8800C000),
    ]
    for first, second, hit in [(0, 0, 0), (0, 1, 0), (1, 0, 0), (1, 1, 1)]:
        calls = []
        if not linked:
            calls.append(TraceCallMock(0x02D82148, 0))
        calls.extend([TraceCallMock(0x02D6B514), TraceCallMock(0x0370F4FC, 1)])
        if not linked:
            calls.append(TraceCallMock(0x02DA588C, 0))
        calls.extend(
            [
                TraceCallMock(query_mgr, params),
                TraceCallMock(0x033BCCD8, target),
                TraceCallMock(weapon_kind, 1),
                TraceCallMock(squat, second),
                TraceCallMock(0x0249FF68, hit),
            ]
        )
        if not hit:
            if not linked:
                calls.append(TraceCallMock(0x0378DCA0))
            calls.append(TraceCallMock(0x02D71FE8, first))
            if not first:
                calls.append(TraceCallMock(0x03292A28, second))
            if linked:
                calls.extend([TraceCallMock(kind, 0), TraceCallMock(kind, 0)])
            else:
                calls.extend([TraceCallMock(0x02DA588C, 0), TraceCallMock(0x0294CAA0)])
            calls.append(TraceCallMock(0x0378DA14))
        else:
            calls.append(TraceCallMock(0x02DA3758))
            if linked:
                calls.extend([TraceCallMock(kind, 0), TraceCallMock(kind, 0)])
            else:
                calls.extend(
                    [
                        TraceCallMock(0x02DA588C, 0),
                        TraceCallMock(0x0294D96C),
                        TraceCallMock(0x02D331B4, 0x10523770),
                        TraceCallMock(0x030B0C38),
                        TraceCallMock(0x030B0C38),
                    ]
                )
            calls.extend(
                [
                    TraceCallMock(0x04004FD0),
                    TraceCallMock(0x02D97750),
                    TraceCallMock(0x03584EC8 if linked else 0x03572CD4),
                ]
            )
        yield TraceCase(0x02CFA6C0, [self], mem_patches=state, calls=calls)

    for finished in (0, 1):
        calls = [] if linked else [TraceCallMock(0x02D82148)]
        calls.extend([TraceCallMock(0x02D6B514), TraceCallMock(0x0370F4FC)])
        for _ in range(3):
            calls.append(TraceCallMock(0x0370E458, 0x10523770))
            if not linked:
                calls.extend(TraceCallMock() for _ in range(3))
        calls.extend(
            [TraceCallMock(0x03712D8C, 1), TraceCallMock(0x0370E3BC, finished)]
        )
        yield TraceCase(0x02CFA6C0, [self], mem_patches=state, calls=calls)
