"""Player climbing, swimming and ladder transitions with synthetic contacts and input."""

from __future__ import annotations

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

_AI = 0x88000200
_PLAYER = 0x88001000
_CHILD = 0x88004200
_ACTOR = 0x88007000
_MANAGER = 0x88008000
_BODY = 0x8800A000
_VTABLE = 0x8800D000
_INPUT_THRESHOLD = 0.05
_TURN_LIMIT = (1 << 32) // 8
_YAW_STEP = (1 << 32) // 1024


def _word(value):
    return struct.pack(">I", value & 0xFFFFFFFF)


def _floats(*values):
    return struct.pack(f">{len(values)}f", *values)


def _patch(address, data):
    return TraceMemPatch(address, _word(data) if isinstance(data, int) else data)


def _case(entry, calls, patches=()):
    state = [
        _patch(_AI, _PLAYER),
        _patch(_AI + 0xC, _VTABLE),
        _patch(_PLAYER + 0xE8, _VTABLE),
        _patch(_ACTOR + 0xE8, _VTABLE),
        _patch(_CHILD + 0xC, _VTABLE),
        _patch(_PLAYER + 0x25C, _floats(1, 1, 2)),
        _patch(_PLAYER + 0x394, 0x88005000),
        _patch(_PLAYER + 0x1238, _floats(3, 2, -6)),
        _patch(_PLAYER + 0x1298, 0x88004100),
        _patch(_PLAYER + 0x1570, _floats(3)),
        _patch(_PLAYER + 0x1580, _floats(0.125)),
        _patch(_PLAYER + 0x1590, _floats(-4)),
        _patch(_PLAYER + 0x16DC, -1),
        _patch(_PLAYER + 0x1AC4, _floats(6)),
        _patch(_PLAYER + 0x1AFC, _floats(-1)),
        _patch(_PLAYER + 0x1B28, _floats(24)),
        _patch(_PLAYER + 0x1CFC, _floats(2, 3, 4)),
    ]
    for offset in (
        0xC,
        0x1C,
        0x24,
        0x2C,
        0x34,
        0xD4,
        0x2BC,
        0x614,
        0x88C,
        0x994,
        0xA74,
        0xB4C,
    ):
        state.append(_patch(_VTABLE + offset, 0x04220000 + offset))
    return TraceCase(
        entry,
        [_AI],
        mem_patches=[*state, *patches],
        calls=[TraceCallMock(ret_r3=c) if isinstance(c, int) else c for c in calls],
    )


def _ray(material, linked):
    return TraceCallMock(
        0x034CC2CC if linked else 0x02E37EFC,
        out_writes=[
            TraceOutWrite(0, 0, 0x20, bytes([material is not None])),
            TraceOutWrite(0, 0, 0x58, _word((material or 0) << 15)),
        ],
    )


def _cast(material, linked, *, reset=False):
    setup = [0, 0, 0] if reset else [0, 0]
    return [*setup, 0, 0, _ray(material, linked)]


def _vector(x, y, z):
    return TraceCallMock(out_writes=[TraceOutWrite(0, 1, 0, _floats(x, y, z))])


def _approach_on_x(direction):
    return [
        _patch(_PLAYER + 0x25C, _floats(direction, 0, 0)),
        _patch(_PLAYER + 0x1570, _floats(direction)),
        _patch(_PLAYER + 0x1580, _floats(0)),
        _patch(_PLAYER + 0x1590, _floats(0)),
    ]


def _yaw(turn):
    return TraceCallMock(0x02D5A5D8, out_writes=[TraceOutWrite(0, 1, 0, _word(turn))])


def _grab_ladder(linked):
    normals = [(0, 0)]
    for x, z in ((0.5, 1), (1, 0.5)):
        normals.extend((sx * x, sz * z) for sx in (-1, 1) for sz in (-1, 1))
    for x, z in normals:
        for material in (3, 4):
            cast = _cast(material, linked, reset=True)
            cast.extend((_vector(2, 3, 4), _vector(x, 0, z)))
            if not linked and (x or z):
                cast.append(TraceCallMock(0x030AB9A0, 0x10000000))
            yield _case(0x02D024A4, cast)
            yield _case(0x02D2D774, [*cast, 0, 0, 1])
    for surface in (0, 40):
        yield _case(
            0x02D2D774,
            [
                *_cast(4, linked, reset=True),
                _vector(2, 3, 4),
                _vector(0, 0, 0),
                0,
                0,
                0,
            ],
            [_patch(_PLAYER + 0x1AFC, _floats(surface))],
        )


def _context_actions(linked):
    for entry in (0x02D022D4, 0x02D2DBEC):
        swimming = entry == 0x02D2DBEC
        lookup = []
        if swimming:
            lookup = [0, 0, 0, 0] if linked else [0]
            for found in (0, 1):
                special = [0, 0, 0x0180000A, 0] if linked else [0x0180000A]
                yield _case(entry, [*special, found, 0, 1, 0, 0])
        pressed = [*lookup, 0, 1, 0]
        for action in (21, 22, 25, 28):
            yield _case(entry, pressed, [_patch(_PLAYER + 0x16DC, action)])
        for action, link_id, lock, target, valid in (
            (26, -1, 0, 0, 0),
            (26, 3, 0, 0, 0),
            (26, 3, _MANAGER, _ACTOR, 1),
            (27, 5, 0, _ACTOR, 0),
        ):
            link = _word(_MANAGER) + _word(link_id) + b"\x03"
            resolve = TraceCallMock(
                0x03172C48, 1, out_writes=[TraceOutWrite(0, 1, 0, link)]
            )
            constructor = [] if linked else [0]
            yield _case(
                entry,
                [*pressed, *constructor, resolve, lock, target, valid],
                [_patch(_PLAYER + 0x16DC, action)],
            )


def _climb_update(linked):
    setup = [0, 0] if linked else [0, 0, 0]
    for leave in (0, 1):
        for direction in (0, 1, 2):
            yield _case(
                0x02D0296C, [*setup, 0, _CHILD, 1, leave, 1, 0, direction, 0, 0]
            )
    yield _case(0x02D0296C, [*setup, 1, *_cast(4, linked, reset=True), 0, 0])
    if not linked:
        yield _case(
            0x02D0296C,
            [*setup, 0, _CHILD, 1, 0, 1],
            [_patch(_PLAYER + 0x1AC4, _floats(_INPUT_THRESHOLD))],
        )
        for direction in (-1, 1):
            yield _case(
                0x02D024A4,
                [*_cast(None, linked, reset=True), 0],
                _approach_on_x(direction),
            )
        for yaw in (-_YAW_STEP, 0, _YAW_STEP):
            yield _case(
                0x02D0296C,
                [*setup, 0, _CHILD, 1, 0, 1, _yaw(yaw), 2 if yaw <= 0 else 0],
                [_patch(_PLAYER + 0x16A0, _TURN_LIMIT)],
            )


def _swim_update(linked):
    name, text, health = 0x88011100, 0x88011120, 0x88011160
    state = [
        _patch(name, text),
        _patch(name + 4, _VTABLE),
        _patch(text, b"test\0"),
        _patch(health, 7),
        _patch(_BODY + 0x1CC, _floats(10)),
        _patch(_PLAYER + 0x1AFC, _floats(0)),
        _patch(_PLAYER + 0x1AA6, b"\x01"),
        _patch(_PLAYER + 0x1328, _MANAGER),
        _patch(_MANAGER + 0x74, _ACTOR),
        _patch(_ACTOR + 0x1B8, 0x10),
    ]
    setup = [0, _BODY] if linked else [0, 0, _BODY]
    animation = [name, 0, 0] if linked else [name, 0, 0, 0]

    def update(sequence, patches=(), extra=()):
        return _case(
            0x02D2DE5C, [*setup, *extra, *animation, *sequence], [*state, *patches]
        )

    yield update(
        [0, 0, 0, _CHILD, 0, _CHILD, 0, 0],
        [_patch(_AI + 0x2D, b"\x01"), _patch(_BODY + 0x1CC, _floats(-4))],
        [*animation, 0],
    )
    yield update([1, 0, 0, 0, 0, _CHILD, 0, _CHILD, 0, 0], [_patch(name, 0x101E21D0)])
    for active in (0, 1):
        yield update([active, 0, 0, 1], [_patch(_BODY + 0x158, b"\x01")])
    for item in ([0], [_ACTOR, _ACTOR, 1]):
        for can_exit in ([health], [0, 0, 0, 0], [0, 0, 1], [0, 0, 0, 1]):
            yield update([*item, *can_exit, 0, 0], [_patch(_PLAYER + 0x8EC, 8)])

    changeable = [0, 0, 0, _CHILD, 1]
    for current in ([1], [0, 1]):
        for buttons in ([1], [0, 1]):
            surface = [] if linked else [0]
            yield update([*changeable, *current, *surface, 0, *buttons])
        for buttons in ([1, 0], [0, 1, 0], [0, 0, _CHILD, 0, 0]):
            yield update([*changeable, 0, 0, *current, *buttons])
    yield update([0, 1, 1])
    if not linked:
        yield update(
            [*changeable, 0, 0, 1, 0, 0, 0],
            [_patch(_PLAYER + 0x12A9, b"\x01")],
        )
        for flags in (0, 0x04, 0x10):
            contact = [*changeable, 0, 0, 0, 0, 1, 1, 1, _yaw(_YAW_STEP), 0]
            if flags:
                contact.append(0)
            yield update(
                [*contact, *_cast(None, linked, reset=True), 0, 1, 0],
                [
                    _patch(_PLAYER + 0x8DC, 2),
                    _patch(_ACTOR + 0x1B8, flags),
                    _patch(_PLAYER + 0x16A0, _TURN_LIMIT),
                ],
            )
        yield update(
            [0, 0, 0, _CHILD, 0, _CHILD, 1, 0, 0, 0, 0, 1, 0],
            [_patch(_PLAYER + 0x1AC4, _floats(_INPUT_THRESHOLD))],
        )
    for depth in (-1, 12):
        for current in range(7):
            finished = [0, 0, 0, _CHILD, 0, _CHILD, 1]
            yield update(
                [*finished, *([0] * current), 1],
                [_patch(_PLAYER + 0x1AC4, _floats(depth))],
            )


def _ladder(linked):
    stationary = [
        _patch(_PLAYER + offset, _floats(0)) for offset in (0x1570, 0x1580, 0x1590)
    ]
    clear = _cast(None, linked)
    for front in ([], stationary):
        for material in (None, 3, 4, 8):
            surface = _cast(material, linked)
            yield _case(0x02D07AE8, _cast(material, linked, reset=True), front)
            jump = [0, 0, 1, *clear, *surface]
            yield _case(0x02D06FD4, jump, front)
            if material is None:
                yield _case(0x02D07588, jump, front)
            for direction in (0, 1):
                overhead = [] if direction else [*clear, 0]
                yield _case(
                    0x02D07588,
                    [1, *overhead, *surface],
                    [*front, _patch(_PLAYER + 0x90C, bytes([direction]))],
                )
    for ceiling in (2.1, 3.8, 25):
        overhead = [*_cast(3, linked), _vector(0, ceiling, 0), 0]
        yield _case(0x02D07588, [1, *overhead, *clear])

    def update(sequence, patches=()):
        return _case(
            0x02D07CE8,
            [0, 0, _CHILD, *sequence],
            [_patch(_AI + 0x20, b"\x01"), *patches],
        )

    for front in ([], stationary):
        for material in (None, 2, 4):
            landing = [1, 0, 0, 0, 1]
            yield update(
                [*landing, *_cast(material, linked), 0, 0, _ray(None, linked)], front
            )
    yield update([1, 1, 1])
    if not linked:
        for direction in (-1, 1):
            yield update(
                [1, 0, 0, 0, 1, *clear, 0, 0, _ray(None, linked)],
                _approach_on_x(direction),
            )
        yield _case(
            0x02D07CE8,
            [0, 0, 1, _CHILD, 1, 1, 1, 0],
            [
                _patch(_AI + 0x20, b"\x01"),
                _patch(_PLAYER + 0x1AC4, _floats(_INPUT_THRESHOLD)),
            ],
        )
    yield update([1, 0, 1, 0, 0, 1], [_patch(_AI + 0x21, b"\x01")])
    yield update([1, 0, 0, 1, 1])
    for current in range(7):
        yield update([0, _CHILD, 1, *([0] * current), 1])
    yield update([0, _CHILD, 0, 0, 0, 0, 0, 0, 0])


def cases(linked=True):
    yield from _grab_ladder(linked)
    yield from _context_actions(linked)
    yield from _climb_update(linked)
    yield from _swim_update(linked)
    yield from _ladder(linked)
