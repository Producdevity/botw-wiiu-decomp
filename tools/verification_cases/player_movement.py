import struct
from itertools import product

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def _words(address, *values):
    return TraceMemPatch(address, struct.pack(f">{len(values)}I", *values))


def _floats(address, *values):
    return TraceMemPatch(address, struct.pack(f">{len(values)}f", *values))


def _speed_cases(player, linked):
    resources, table, entries, params = 0x88004200, 0x88005000, 0x88006000, 0x88007000
    clock, delta = 0x88008000, 0x88009000
    state = [
        _words(player + 0x39C, resources),
        _words(player + 0x8EC, 1),
        _floats(player + 0x123C, 1.0),
        _floats(player + 0x1AC4, 0.75),
        _floats(player + 0x1AF0, 2.0),
        _words(resources + 0x78, table),
        _floats(params + 0x31C, 0.25),
    ]
    if linked:
        state.extend(
            [
                _words(0x1047C258, clock),
                _words(0x1054ABA0, 0),
                _words(clock + 0xC0, delta),
                _floats(delta, 1.0),
            ]
        )
    changes = [(0.5, 0.0), (1.0, 0.125), (10.0, 0.125)]
    alternate = params + 0x400
    for count, depth, penalty, (speed, acceleration) in product(
        (1, 21, 22), (0.125, 0.25, 0.75, 1.25), (0.5, -0.5), changes
    ):
        first, player_params = (
            (alternate, params) if count > 21 else (params, alternate)
        )
        yield TraceCase(
            0x02D69ED8,
            [player],
            [acceleration, 30.0],
            mem_patches=state
            + [
                _floats(player + 0x1AE4, speed),
                _floats(player + 0x1AFC, 1.0 + depth),
                _words(table + 0x240, count, entries),
                _words(entries, first),
                _words(entries + 21 * 4, player_params),
                _floats(alternate + 0x31C, 2.0),
                _floats(params + 0x30C, penalty),
            ],
            calls=[TraceCallMock(0x04005070, 0)] if linked else [],
        )


def _turn_cases(player):
    angle, threshold = 0x88003000, 0x88003004
    half_turn = 1 << 31
    for window in (0, 1 << 29):
        for offset in (-1, 0, 1):
            direction = half_turn - window + offset
            deviation = min(direction, (1 << 32) - direction)
            yield TraceCase(
                0x02D69D4C,
                [player, angle, threshold],
                mem_patches=[_words(angle, direction, window)],
                calls=[
                    TraceCallMock(0x037CD5BC, ret_r4=distance)
                    for distance in (deviation, window, half_turn - window)
                ],
            )

    angles = 0x88004000
    for scale in (-half_turn - 256, -half_turn, -half_turn + 128):
        yield TraceCase(
            0x02D681F0,
            [player, angles],
            mem_patches=[
                _floats(player + 0x1B18, scale),
                _words(angles, 1, 3, 5),
            ],
        )


def _orientation_cases(player):
    output = 0x88003000
    for x, y, z in [
        (0, 1, 0),
        (0, -1, 0),
        (0, 0, 0),
        (1, 0, 0),
        (0, 0, 1),
        (-1, 0, -1),
        (-1, 0, 1),
        (1, 0, -1),
        (1, 0, 1),
    ]:
        yield TraceCase(
            0x02D5A5D8,
            [player, output],
            mem_patches=[_floats(player + 0x1568, 1, 0, x, 1, 0, 0, y, 2, 0, -1, z, 3)],
        )

    angles = 0x88004000
    for offset in (0, 4, 8, 12, 16, 24, 32, 40, 64):
        position = output + offset
        yield TraceCase(
            0x02D7A680,
            [output, angles, position],
            mem_patches=[
                _words(angles, 0x39000000, 0x614F0E2B, 0xBEEFFACE),
                _words(position, 0x7F800001, 0x80000000, 0xFF800029),
            ],
        )

    rotation = struct.pack(">9f", 1, 0, 0, 0, 0, -1, 0, 1, 0)
    for entry in (0x02D683F4, 0x02D68564, 0x02D6859C):
        calls = [TraceCallMock(0x04210E90, ret_f1=-1.0)] if entry == 0x02D6859C else []
        calls.append(
            TraceCallMock(0x020344EC, out_writes=[TraceOutWrite(0, 0, 0, rotation)])
        )
        yield TraceCase(
            entry,
            [player, angles] if entry == 0x02D683F4 else [player],
            [] if entry == 0x02D683F4 else [1.0],
            mem_patches=[
                _floats(player + 0x1568, 1, 0, 0, 1, 0, 1, 0, 2, 0, 0, 1, 3),
                _floats(player + 0x1B18, 0.5),
                _floats(angles, 0, 1, 0),
            ],
            calls=calls,
        )


def cases(linked=True):
    player = 0x88001000
    yield from _speed_cases(player, linked)
    yield from _turn_cases(player)
    yield from _orientation_cases(player)
