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


# Objects used by the action cases below.
_ACTION = 0x88001000
_OWNER = 0x88002000
_OBJECT_VTABLE = 0x88003000
_PARAMS = 0x88004000
_CONTROLLER = 0x88005000
_CHEMICAL = 0x88006000
_CHEMICAL_DATA = 0x88007000
_STRINGS = 0x88008000
_NAME = 0x88009600
_MODEL = 0x88009800
_HIT = 0x8800A000
_RIGID_BODY = 0x8800A400
_HP = 0x8800A600
_PLAYER_POS = 0x8800A800
_AS_NAME = 0x8800AA00
_AS_LIST = 0x8800AC00
_FRAME_TIME = 0x88009200
_LINKS = 0x8800B000
_HEAP = 0x8800B200
_EPSILON = struct.unpack(">f", b"\x34\x00\x00\x00")[0]
# The runner compares the contents of a stack vector only if its bytes read as text.
_TEXT = struct.unpack(">3f", b"AAAABBBBAAA\0")
# Speed, blend and frame time for which a step is exactly at a limit, or the speed at the target.
_SANDWORM_STEP_LIMITS = (
    (8.10909366607666, 0.3317752480506897, 4.0),
    (15.693353652954102, 0.29603278636932373, 4.0),
    (5.909095287322998, 0.21193969249725342, 96.0),
    (20.159103393554688, 0.21560007333755493, 128.0),
    (12.0, 0.5, -1.5139521360397339),
)


def _action_case(entry, calls, patches, arguments=()):
    random = 0x88009400
    frame = 0x88009000
    state = [
        _patch(_ACTION, _OWNER),
        _patch(_OWNER + 0xE8, _OBJECT_VTABLE),
        _patch(_OWNER + 0x1F8, _floats(1, 0, 0, 1, 0, 1, 0, 2, 0, 0, 1, 3)),
        _patch(_OWNER + 0x274, _floats(2, 4, 8)),
        _patch(_OWNER + 0x394, _AS_LIST),
        _patch(0x1047C258, frame),
        _patch(frame + 0xC0, _FRAME_TIME),
        _patch(_FRAME_TIME, _floats(1)),
        _patch(0x1046C948, random),
        _patch(random, struct.pack(">4I", 0x12345678, 0x23456789, 0x3456789A, 0x456789AB)),
        _patch(0x10463F38, 0),
        _patch(0x10549E00, _floats(1, 2, 0.5)),
        _patch(0x10549DE8, _floats(0, 1, 0)),
        _patch(0x10549810, _floats(1, 0, 0, 0, 1, 0, 0, 0, 1)),
        _patch(_NAME, 0x10263A00),
        _patch(_NAME + 4, _OBJECT_VTABLE),
    ]
    for offset in (0x0C, 0x1C, 0x3C, 0x54, 0x74, 0x8C, 0xBC, 0xD4, 0x134, 0x2AC, 0x2BC, 0x30C):
        state.append(_patch(_OBJECT_VTABLE + offset, 0x04221000 + offset))
    return TraceCase(
        entry,
        [_ACTION, *arguments],
        mem_patches=[*state, *patches],
        calls=[TraceCallMock(ret_r3=c) if isinstance(c, int) else c for c in calls],
    )


def _action_params(values):
    """Point parameter fields at their values. Strings are stored in the action itself."""
    for index, (field, value) in enumerate(values.items()):
        address = (_STRINGS if isinstance(value, str) else _PARAMS) + index * 0x20
        yield _patch(_ACTION + field, address)
        if isinstance(value, str):
            yield _patch(_ACTION + field + 4, _OBJECT_VTABLE)
            value = value.encode() + b"\0"
        elif isinstance(value, bool):
            value = bytes([value])
        elif isinstance(value, float):
            value = _floats(value)
        yield _patch(address, value)


def _out(argument, *values, **mock):
    return TraceCallMock(
        out_writes=[TraceOutWrite(0, argument, 0, _floats(*values))], **mock
    )


def _chemical_state(data_flags=0, flags=0, state=0, electric=0.0):
    # The shape and the two parameter objects are only used by linked functions.
    return [
        *(_patch(_CHEMICAL + offset, _RIGID_BODY) for offset in (0x10, 0x18, 0x50)),
        _patch(_RIGID_BODY, _OBJECT_VTABLE),
        _patch(_CHEMICAL + 0x14, _CHEMICAL_DATA),
        _patch(_CHEMICAL + 0x86, bytes([flags])),
        _patch(_CHEMICAL + 0x88, bytes([state])),
        _patch(_CHEMICAL + 0x180, _floats(electric)),
        _patch(_CHEMICAL_DATA + 0x19C, data_flags),
        _patch(0x1046D224, _CHEMICAL_DATA),
        _patch(0x1046C920, _CHEMICAL_DATA),
    ]


def _chemical_stay_enter(linked):
    def case(
        scale_time=1.0,
        attribute=0,
        attack=False,
        bind=False,
        reduce_rate=0.5,
        reduce_range=0.1,
        curve=0.0,
        chemical=True,
        body=_CONTROLLER,
        **state,
    ):
        calls = [_CHEMICAL if chemical else 0]
        if chemical:
            calls += [0] * (13 if linked else 3)
            if state.get("data_flags", 0) & 1 and not state.get("flags", 0) & 1:
                calls += [0] * (2 if linked else 1)
        calls += [_NAME, 0, body]
        if body:
            calls += [0, 0, 0, _RIGID_BODY, 0]
        params = {
            0x10: attribute,
            0x14: 5.0,
            0x18: curve,
            0x1C: reduce_rate,
            0x20: 0.25,
            0x24: reduce_range,
            0x2C: bind,
            0x30: attack,
            0x40: 10,
            0x44: 2,
            0x4C: scale_time,
        }
        return _action_case(
            0x02141460, calls, [*_action_params(params), *_chemical_state(**state)]
        )

    yield case()
    yield case(scale_time=2.0, attack=True, bind=True, curve=0.5)
    yield case(reduce_rate=5.0, curve=-0.5)
    yield case(reduce_rate=0.0, reduce_range=0.0, curve=_EPSILON)
    yield case(chemical=False, body=0)
    for attribute in (5, 32, 33):
        yield case(attribute=attribute, state=2)
    yield case(data_flags=1)
    yield case(data_flags=1, flags=1)
    yield case(state=2, data_flags=0x8108)
    yield case(data_flags=0x8108)
    # An electric object needs no remaining time, and the time is enough on its own.
    for data_flags in (0, 8, 0x100, 0x108):
        for flags in (0, 4):
            for electric in (0.0, 1.0):
                yield case(data_flags=data_flags, flags=flags, electric=electric)


def _chemical_stay_calc():
    def case(calls, bind=False, side=0.0, curve=0.0, time=1.0, name="Root", patches=(), **state):
        params = {
            0x14: time,
            0x28: side,
            0x2C: bind,
            0x34: name,
            0x3C: _floats(1, 2, 3),
        }
        return _action_case(
            0x02141CE0,
            calls,
            [
                *_action_params(params),
                _patch(_ACTION + 0x50, _floats(0.5)),
                _patch(_ACTION + 0x54, _floats(2.25)),
                _patch(_ACTION + 0x5C, _floats(0.5)),
                _patch(_ACTION + 0x60, _floats(curve)),
                _patch(_ACTION + 0x80, _floats(1)),
                _patch(_ACTION + 0xB8, _OBJECT_VTABLE),
                _patch(_OWNER + 0xF4, _CONTROLLER),
                _patch(0x10485CD8, 0),
                *_chemical_state(**state),
                *patches,
            ],
        )

    # Body that is not bound: slow down, then turn and sway.
    still = _out(0, 0, 0, 0)
    moving = _out(0, _TEXT[0] * 2, 0, 0)
    turn = _out(0, 0, -1, 0, 1, 0, 0, 0, 0, 1)
    yield case([still, 0, 0, 0])
    yield case([moving, 0, 0, 0], patches=[_patch(_ACTION + 0x54, _floats(9))])
    for curve in (_EPSILON, -_EPSILON):
        yield case([moving, 0, 0, 0], curve=curve, side=curve)
    for sign in (1.0, -1.0):
        side = _out(2, 1, 0, 0)
        yield case([moving, turn, side, TraceCallMock(ret_f1=0.5), 0, 0, 0, 0], curve=sign, side=sign)
        yield case([still, turn, _out(2, 0, 0, 0), 0, 0, 0, 0, 0], curve=sign, side=sign)
    yield case(
        [still, _out(2, 0, 3, 0), TraceCallMock(ret_f1=0.5), 0, 0, 0, 0],
        side=2.0,
        patches=[
            _patch(_OWNER + 0x200, _floats(0)),
            _patch(_OWNER + 0x210, _floats(0)),
            _patch(_OWNER + 0x220, _floats(0)),
        ],
    )
    # Sway of a still body that gives a velocity of which the bytes read as text.
    sway = TraceCallMock(ret_f1=1.0)
    yield case([still, _out(2, 1, 1, 0), sway, 0, 0, 0, 0], side=_TEXT[0] * 2**0.5)
    yield case([0], time=0.0, patches=[_patch(_OWNER + 0xF4, 0)])

    # Time is up.
    expired = [_patch(_OWNER + 0xF4, 0), _patch(_ACTION + 0x80, _floats(0))]
    for remaining in (_EPSILON, 0.0):
        yield case(
            [0, 0, 0, 0, _CHEMICAL, 0, 0],
            data_flags=1,
            patches=[*expired, _patch(_ACTION + 0x80, _floats(remaining))],
        )
    yield case([0, 0, 0, 0, _CHEMICAL, 0], data_flags=1, flags=1, patches=expired)
    yield case([0, 0, 0, 0, _CHEMICAL, 0], patches=expired)
    yield case([0, 0, 0, 0, 0], patches=expired)

    # Object that is bound to the actor that created it.
    bound = [_patch(_ACTION + 0x58, b"\x01")]
    yield case([0, 0, 0], bind=True, patches=bound)
    yield case([1, 0, 0], bind=True, patches=bound)
    attach = [1, 0, 0, 0, 0]
    known = [_patch(_RIGID_BODY + 0xE8, _OBJECT_VTABLE)]
    yield case([_RIGID_BODY, 1, 0, 0, 0, *attach, 0, 0, 0], bind=True, patches=known)
    yield case([0, 0, 0, 0], bind=True)
    yield case([0, *attach, 0, 0], bind=True, name="")
    for known in (0, 1):
        yield case(
            [_RIGID_BODY, known, *([1, 0] if known else []), *attach, 0, 0, 0],
            bind=True,
            patches=[
                _patch(_RIGID_BODY + 0xE8, _OBJECT_VTABLE),
                _patch(0x10485CD8, 1),
                _patch(0x10485CDC, 0x1002BB68),
            ],
        )


def _chemical_stay_destroy(linked):
    known_type = [_patch(0x10485CD8, 1), _patch(0x10485CDC, 0x1002BB68)]
    # The linked search for the heap starts at the only root heap.
    heap = [
        _patch(0x1046C8B0, _HP),
        _patch(0x10549724, struct.pack(">3I", 1, 1, _HEAP + 0x80)),
        _patch(_HEAP + 0x80, _HEAP),
        _patch(_HEAP + 0x0C, _OBJECT_VTABLE),
        _patch(_HEAP + 0x28, struct.pack(">3I", _HEAP + 0x28, _HEAP + 0x28, 0)),
    ]
    find_heap = [0, 1, 0] if linked else [_HEAP]
    release = [0]

    def deleted(is_deleting=0):
        # The linked function finds no actor, because the access is not filled in here.
        return [is_deleting, *([] if linked or is_deleting else [0]), *release]

    def case(links=(), flags=0, patches=(), buffer=_LINKS, freed=False):
        calls = []
        state = [
            _patch(_ACTION + 0x120, struct.pack(">2I", len(links), buffer)),
            _patch(0x10485CD8, 0),
            _patch(_RIGID_BODY + 0xE8, _OBJECT_VTABLE),
            *heap,
        ]
        for index, (actor_id, link_calls) in enumerate(links):
            calls += link_calls
            state.append(
                _patch(
                    _LINKS + index * 12,
                    struct.pack(">3I", _CHEMICAL + index * 4, actor_id, (index + 1) << 24),
                )
            )
        if buffer and not freed:
            calls += [0] * len(links) + find_heap + [0]
        calls += [0] * (4 + (flags & 1))
        return _action_case(0x02140F90, calls, [*state, *patches], [flags])

    invalid = 0xFFFFFFFF
    yield case(buffer=0)
    yield case(flags=3)
    yield case([(1, [0])], flags=2)
    yield case([(invalid, [1, 0, *deleted()]), (invalid, [1, 0, *deleted(1)])])
    found = [1, _HIT, _RIGID_BODY, 1, 0, 0]
    yield case([(1, [*found, *deleted()]), (2, [0]), (3, [*found, *deleted(1)])])
    yield case([(1, [*found, *deleted()])], patches=known_type)
    yield case([(1, [1, 0, _RIGID_BODY, 0, 0, *deleted()])], patches=known_type)
    yield case([(1, [1, _HIT, 0, 0, *deleted()]), (0, [1, 0, 0, *deleted()])])
    clear = TraceCallMock(
        out_writes=[TraceOutWrite(1, 0, _ACTION + 0x120, struct.pack(">2I", 0, 0))]
    )
    yield case([(1, [clear])], freed=True)


def _chemical_stay_leave():
    for bind in (False, True):
        for parent, calls in ((0, []), (_RIGID_BODY, [0]), (_RIGID_BODY, [1, 0])):
            for known in (0, 1):
                yield _action_case(
                    0x0214237C,
                    [*([0] if bind else []), parent, *calls],
                    [
                        *_action_params({0x2C: bind}),
                        _patch(_RIGID_BODY + 0xE8, _OBJECT_VTABLE),
                        _patch(0x10485CD8, known),
                        _patch(0x10485CDC, 0x1002BB68 * known),
                    ],
                )


def _backseat_korok_wait(linked):
    wait, appear, disappear, other = (_STRINGS + 0x80 * i for i in range(4))

    def case(hidden, distance, current, finished=0, wait_name="Wait"):
        names = [
            _patch(wait, wait_name.encode() + b"\0"),
            _patch(appear, b"Appear\0"),
            _patch(disappear, b"Disappear\0"),
            _patch(other, b"Wait\0"),
            _patch(_ACTION + 0x10, _PARAMS),
            _patch(_ACTION + 0x14, _PARAMS + 4),
            _patch(_PARAMS, _floats(5, 10)),
            _patch(_ACTION + 0x38, bytes([hidden])),
            _patch(_AS_NAME, current),
            _patch(_AS_NAME + 4, _OBJECT_VTABLE),
            _patch(_PLAYER_POS, _floats(_TEXT[0] + 2, _TEXT[1], _TEXT[2])),
            _patch(_OWNER + 0x204, _floats(2)),
            _patch(_OWNER + 0x200, _floats(_TEXT[0])),
            _patch(_OWNER + 0x1F8, _floats(_TEXT[0], _TEXT[0])),
        ]
        for field, name in ((0x18, wait), (0x20, appear), (0x28, disappear)):
            names += [
                _patch(_ACTION + field, name),
                _patch(_ACTION + field + 4, _OBJECT_VTABLE),
            ]
        is_waiting = current == wait or (current == other and wait_name == "Wait")
        calls = [] if linked else [_PLAYER_POS]
        calls.append(TraceCallMock(ret_f1=distance))
        if hidden and distance > 5:
            hidden = 0
            calls += [_AS_NAME, 0, 0, 0]
            if is_waiting:
                calls += [0, 0]
        elif not hidden and distance < 10:
            hidden = 1
            calls += [0, 0]
        calls += [_AS_NAME, 0, 0, 0]
        if current == disappear:
            calls.append(finished)
        if not hidden:
            if current == disappear and finished:
                calls += [0, 0]
            else:
                calls += [_AS_NAME, 0, 0, 0]
                if current == appear:
                    calls += [finished] + [0, 0] * finished
        calls += [
            TraceCallMock(
                out_writes=[
                    TraceOutWrite(0, 0, 0, _floats(0.25, 0.5, 0.75)),
                    TraceOutWrite(0, 1, 0, _floats(3)),
                ]
            ),
            0,
            TraceCallMock(ret_f1=0.25),
            0,
            _out(0, *range(1, 13)),
            0,
            0,
        ]
        # The player position is only linked through a global.
        patches = [*names, _patch(0x10463F38, 0)]
        if linked:
            patches += [_patch(0x10549DD0, _floats(_TEXT[0] + 2, _TEXT[1], _TEXT[2]))]
        return _action_case(0x020F9E38, calls, patches)

    for current in (wait, other, appear, disappear):
        for finished in (0, 1):
            for distance in (3.0, 5.0, 8.0):
                yield case(1, distance, current, finished)
            for distance in (3.0, 10.0, 15.0):
                yield case(0, distance, current, finished)
    for name in ("WaitX", "Wai", "Xait"):
        yield case(1, 8.0, other, wait_name=name)


def _sandworm_blown_off(linked):
    def case(
        body=True,
        on_ground=1,
        bones=(0, 1, 1, 2),
        clear=True,
        move_time=0.0,
        timer=2.0,
        entry_hp=15,
        hp=True,
        entered=0,
        hit=_HIT,
        hit_flags=2,
        rigid_name="Head",
        rigid=_RIGID_BODY,
        rigid_hit=1,
        damage="Damage",
        small="Small",
        finished=1,
        forward=(1, 0, 0),
        velocity=(0, _TEXT[1], 0),
        blend=0.5,
        frame_time=1.0,
        known_type=0,
        model=_MODEL,
    ):
        calls = [_CONTROLLER if body else 0]
        if body:
            calls.append(on_ground)
            keep_moving = False
            if on_ground and -1 not in bones and model:
                # Text that stays behind on the stack would show up in later calls.
                x, y, z = (1, 2, 5) if linked or clear or move_time > 0 else _TEXT
                calls.append(_out(1, 1, 0, 0, x, 0, 1, 0, y, 0, 0, 1, z))
                calls.append(_out(1, 1, 0, 0, y, 0, 1, 0, x, 0, 0, 1, z))
                calls.append(_out(1, x, x - 1, z))
                if linked:
                    calls += [0] * 20 if clear else [0, 0, 0, 0, 1]
                else:
                    calls.append(int(clear))
                keep_moving = clear
            if not keep_moving and move_time > 0:
                calls.append(0)
                keep_moving = move_time > frame_time
            if keep_moving:
                calls += [1, _out(2, *forward), _out(1, *velocity)]
                calls += [0, TraceCallMock(ret_f1=blend), 0, 0]
            calls += [0, 0]
        calls.append(0)
        if timer > _EPSILON:
            calls.append(_HP if hp else 0)
        calls.append(hit)
        if not entered and hit and hit_flags & 2:
            is_damage = False
            if rigid_name:
                calls += [_NAME, 0, 0, rigid]
                if rigid:
                    calls.append(rigid_hit)
                is_damage = bool(rigid and rigid_hit)
            if (is_damage and damage) or small:
                calls += [0, 0]
        calls += [finished] + [0, 0] * finished
        unit = _MODEL + 0x40
        params = {
            0x10: 10,
            0x20: "AS",
            0x28: damage,
            0x30: small,
            0x38: rigid_name,
        }
        patches = [
            *_action_params(params),
            _patch(_ACTION + 0x40, struct.pack(">2h", *bones[:2])),
            _patch(_ACTION + 0x60, struct.pack(">2h", *bones[2:])),
            _patch(_ACTION + 0x80, _floats(move_time, timer)),
            _patch(_ACTION + 0x90, entry_hp),
            _patch(_ACTION + 0x94, bytes([entered])),
            _patch(_OWNER + 0x330, model),
            _patch(_MODEL + 0x1C, 2),
            _patch(_MODEL + 0x24, unit),
            _patch(unit, struct.pack(">3I", unit + 0x10, unit + 0x14, unit + 0x10)),
            _patch(unit + 0x10, struct.pack(">2I", _MODEL + 0x100, _MODEL + 0x200)),
            _patch(_MODEL + 0x174, _OBJECT_VTABLE),
            _patch(_MODEL + 0x274, _OBJECT_VTABLE),
            _patch(_HP, 5),
            _patch(_HIT + 0x1C, _OBJECT_VTABLE),
            _patch(_HIT + 0x18E, struct.pack(">H", hit_flags)),
            _patch(_FRAME_TIME, _floats(frame_time)),
            _patch(0x10488D50, known_type),
            _patch(0x1048A3B0, 0x100976A4 * known_type),
        ]
        return _action_case(0x023931DC, calls, patches)

    yield case()
    yield case(known_type=1)
    yield case(body=False, entered=1, finished=0)
    yield case(on_ground=0)
    yield case(model=0)
    for index in range(4):
        bones = [0, 1, 1, 2]
        bones[index] = -1
        yield case(bones=bones)
    yield case(bones=(2, 1, 1, 2))
    for move_time in (0.5, 1.0, 2.0):
        yield case(clear=False, move_time=move_time)
    yield case(clear=False)

    # Approach of the target speed of 12.
    def speed(value, **options):
        return case(velocity=(value, _TEXT[1], 0), **options)

    text_below, text_above = struct.unpack(">2f", b"A0AAAPAA")
    fast, slow = (struct.unpack(">f", struct.pack(">f", v))[0] for v in (0.65, 0.05))
    yield speed(text_below - fast, blend=0.0)
    yield speed(text_above + fast, blend=0.0)
    yield speed(text_below - slow, blend=0.96875)
    yield speed(text_above + slow, blend=0.96875)
    yield speed(2 * text_below - 12, blend=0.5)
    yield speed(2 * text_above - 12, blend=0.5)
    yield speed(12.0)
    yield speed(11.0, blend=-1.0, frame_time=20.0)
    yield speed(float("nan"))
    for values in _SANDWORM_STEP_LIMITS:
        value, blend, frame_time = values
        yield speed(value, blend=blend, frame_time=frame_time)
    for forward in ((0, 0, 0), (0, 1, 0), (0, 0, 1), (1, 2, 3)):
        yield case(forward=forward, velocity=(1, 2, 3))

    # Damage since the action started.
    for entry_hp in (14, 15, 16):
        yield case(entry_hp=entry_hp)
    for entry_hp in (10, 11):
        yield case(entry_hp=entry_hp, hp=False)
    yield case(timer=_EPSILON)

    # Animation for the damage. Without a name, the one for small damage is used.
    yield case(entered=1)
    yield case(hit=0)
    yield case(hit_flags=0xFFFD)
    for small in ("Small", ""):
        for finished in (0, 1):
            yield case(small=small, finished=finished)
            yield case(small=small, finished=finished, damage="")
            yield case(small=small, finished=finished, rigid_name="")
            yield case(small=small, finished=finished, rigid=0)
            yield case(small=small, finished=finished, rigid_hit=0)


def _water_float_params(velocity_max=0.5):
    return [
        *_action_params(
            {
                0x10: 0.5,
                0x3C: 10,
                0x40: 5,
                0x44: False,
                0x48: False,
                0x4C: "",
                0x60: 0.9,
                0x64: 0.8,
                0x68: velocity_max,
                0x6C: 2.0,
            }
        ),
        _patch(_ACTION + 0x54, _floats(5)),
    ]


def _water_float_enter(linked):
    def case(velocity, front=(1, 0, 0), velocity_max=0.5):
        calls = [0, _CONTROLLER, _RIGID_BODY, _out(1, *velocity), _out(1, 0.1, 0.2, 0.3)]
        front_patches = [
            _patch(_OWNER + offset, _floats(value))
            for offset, value in zip((0x200, 0x210, 0x220), front)
        ]
        return _action_case(
            0x0245FC4C, calls, [*_water_float_params(velocity_max), *front_patches]
        )

    yield _action_case(0x0245FC4C, [0, 0], _water_float_params())
    yield case((0, 1, 0))
    yield case((0, 1, 0), velocity_max=-1.0)
    yield case((3, 7, 4), front=(0, 0, 1))
    yield case((3, 7, 4), front=(0.25, 0.5, 0.125))
    yield case((3, 7, -4), front=(0.25, 0.5, 0.125), velocity_max=0.1)
    yield case((0.5, 0, 0), front=(0.5, 0, 0))
    for front in (-2, -1, -0.5, 0.5, 0.75, 1):
        yield case((50, 0, 0), front=(front, 0, 0), velocity_max=0.1)


def _water_float_calc(linked):
    def case(in_water=1, flow=0, flags=0):
        add = (1, 2, 3)
        text_sum = _out(1, *(text - value for text, value in zip(_TEXT, add)))
        decay = TraceCallMock(ret_f1=0.5)
        calls = [0, 0, _CONTROLLER]
        calls += [0, decay, text_sum, 0, decay, text_sum, 0]
        if not linked:
            calls.append(in_water)
        if in_water:
            mass = TraceCallMock(ret_f1=2.0)
            if flow == 1 or flags & 0x10:
                calls += [mass, 0]
            calls += [0, mass, 0]
        patches = [
            *_water_float_params(),
            _patch(_ACTION + 0x70, _floats(2, 4, 6, 2, 4, 6)),
            _patch(_CONTROLLER + 0xE6, struct.pack(">H", flags)),
            _patch(_CONTROLLER + 0x14C, _floats(*(text / 4 for text in _TEXT))),
            _patch(_CONTROLLER + 0x158, bytes([flow])),
            _patch(_OWNER + 0x437, bytes([in_water])),
            _patch(_OWNER + 0x474, _floats(10)),
        ]
        return _action_case(0x0245FF88, calls, patches)

    yield _action_case(0x0245FF88, [0, 0, 0], _water_float_params())
    yield case(in_water=0)
    for flow, flags in ((0, 0), (1, 0), (2, 0), (0, 0x10), (0, 0xFFEF), (1, 0x10)):
        yield case(flow=flow, flags=flags)


def _object_actions(linked):
    yield from _chemical_stay_enter(linked)
    yield from _chemical_stay_calc()
    yield from _chemical_stay_destroy(linked)
    yield from _chemical_stay_leave()
    yield from _backseat_korok_wait(linked)
    yield from _sandworm_blown_off(linked)
    yield from _water_float_enter(linked)
    yield from _water_float_calc(linked)


def cases(linked=True):
    yield from _grab_ladder(linked)
    yield from _context_actions(linked)
    yield from _climb_update(linked)
    yield from _swim_update(linked)
    yield from _ladder(linked)
    yield from _object_actions(linked)
