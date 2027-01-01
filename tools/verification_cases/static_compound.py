"""Box casts against randomly built trees of the static compound shape."""

import random
import struct

from trace_io import TraceCallMock, TraceOutWrite

from .broad_phase import floats
from .byml import case, words

COMPOUND = 0x88000100
SHAPE = 0x88000200
VTABLE = 0x88000240
TRANSFORM = 0x88000300
TARGET = 0x88000380
STREAM_TLS = 0x880003C0
ROUTER_TLS = 0x880003C4
STREAM = 0x88000400
ROUTER = 0x88000440
COLLECTOR = 0x88000480
HEAP_VTABLE = 0x88000500
LOG = 0x88000600
NODES = 0x88010000
STACK = 0x88030000
GET_AABB = 0x04009000
VISIT_LEAF = 0x04136658
TIME = 0xFFFFFF00


def build_tree(source, depth, max_side):
    """Nodes in depth-first order. The number of nodes below a node is always even."""
    sides = bytes(
        source.randrange(max_side + 1) << 4 | source.randrange(max_side + 1)
        for _ in range(3)
    )
    if depth == 0 or source.random() < 0.15:
        return [sides + bytes([0]) + struct.pack(">H", source.randrange(0x10000))]
    first = build_tree(source, depth - 1, max_side)
    second = build_tree(source, depth - 1, max_side)
    offset = (len(first) + 1) // 2
    node = sides + bytes([0x80 | offset >> 16]) + struct.pack(">H", offset & 0xFFFF)
    return [node, *first, *second]


def chain(depth):
    """Every level adds an entry to the stack."""
    leaf = bytes(6)
    inner = bytes([0, 0, 0, 0x80, 0, 1])
    return [part for _ in range(depth) for part in (inner, leaf)] + [leaf]


def run(nodes, box, move, size=100.0, log_space=0, slab=8192, end=STACK + 0x8000, fractions=(), grown=False):
    low, high = box
    tolerance = 0.25
    memory = [
        (COMPOUND + 0x40, words(NODES, len(nodes))),
        (COMPOUND + 0x50, floats(0, 0, 0, 0, size, size, size, 0)),
        (NODES, b"".join(nodes)),
        (SHAPE, words(VTABLE)),
        (VTABLE + 0x34, words(GET_AABB)),
        (TRANSFORM, floats(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 7, 8, 9, 0)),
        (TARGET, floats(7 + move[0], 8 + move[1], 9 + move[2], 0)),
        (STREAM_TLS, words(STREAM, ROUTER)),
        (STREAM, words(LOG, LOG, 0, LOG + 12 * log_space)),
        (LOG, bytes(0x40)),
        (ROUTER + 8, words(slab, STACK, end, 0)),
        (STACK, bytes(0xC00)),
        (0x105BB210, floats(0.5, 0.5, 0.5, 0.5)),
        (0x105BB2A0, floats(*[1 / 226] * 4)),
        (0x105BAF54, words(HEAP_VTABLE)),
        (HEAP_VTABLE + 0x2C, words(GET_AABB + 8)),
    ]
    scene = case(0x04132780, [COMPOUND, SHAPE, TRANSFORM, TARGET, COLLECTOR], *memory)
    scene.fpr = [tolerance] + [0.0] * 7

    bounds = TraceOutWrite(0, 2, 0, floats(*low, 0, *high, 0))
    calls = [TraceCallMock(ret_r3=STREAM_TLS)]
    if log_space > 0:
        calls.append(TraceCallMock(TIME, ret_r3=1000))
    calls.append(TraceCallMock(ret_r3=SHAPE, out_writes=[bounds]))
    calls.append(TraceCallMock(ret_r3=ROUTER_TLS))
    if slab < 3072 or end < STACK + 3072:
        calls.append(TraceCallMock(ret_r3=STACK + 0x1000))
    for fraction in fractions:
        # Leaves that are hit shorten the ray.
        stop = TraceOutWrite(0, 2, 0x1C, floats(fraction))
        calls.append(TraceCallMock(VISIT_LEAF, out_writes=[stop]))
    scene.calls = calls
    return scene


INSTANCES = 0x88001000
SHAPES = 0x88002000
SHAPE_VTABLE = 0x88002800
QUERY = 0x88003000
RESULT = 0x88003100
BODY = 0x88003200
RAY = 0x88003300
CAST_RAY = 0x04009010
CAST_WITH_COLLECTOR = 0x04009018
MEMCPY = 0x04005298
INVALID = 0xFFFFFFFF


def set_leaves(source, nodes, count):
    """Replaces the values of the leaves with indices of instances."""
    return [
        node if node[3] & 0x80 else node[:4] + struct.pack(">H", source.randrange(count))
        for node in nodes
    ]


def cast_ray(source, nodes, start, end, flags, filtered, collector, hits, types, level, log_space, block):
    direction = [b - a for a, b in zip(start, end)]
    inverse = [1 / d if d else 3.4e38 for d in direction]
    memory = [
        (COMPOUND, bytes(0x80)),
        (COMPOUND + 0x18, bytes([4])),
        (COMPOUND + 0x20, words(INSTANCES)),
        (COMPOUND + 0x40, words(NODES, len(nodes))),
        (COMPOUND + 0x50, floats(0, 0, 0, 0, 100, 100, 100, 0)),
        (NODES, b"".join(nodes)),
        (STREAM_TLS, words(STREAM, ROUTER)),
        (STREAM, words(LOG, LOG, 0, LOG + 12 * log_space)),
        (LOG, bytes(0x100)),
        (ROUTER + 8, words(256 if block else 8192, STACK, STACK + 0x8000, 0)),
        (STACK, bytes(0xC00)),
        (0x105BB120, floats(1, 1, 1, 1)),
        (0x105BB2A0, floats(*[1 / 226] * 4)),
        (RAY, floats(*start, 0, *direction, 1, *inverse, 0)),
        (QUERY, words(COMPOUND, 0, 0, 0) + floats(*start, 0, *end, 0)),
        (QUERY + 0x30, words(3, BODY if filtered else 0, 0, 0, RESULT, 0, 0, 0, 0, 0, 0, 0)),
        (QUERY + 0x60, words(INVALID, BODY, COLLECTOR if collector else 0)),
        (RESULT, floats(0, 0, 0, 0, 1) + words(INVALID, 0, 0) + words(*[INVALID] * 8, level)),
        (BODY, words(SHAPE, 1, BODY + 0x40, 0)),
        (SHAPE_VTABLE + 0x3C, words(CAST_RAY, 0, CAST_WITH_COLLECTOR)),
    ]
    for i in range(4):
        half = 0.5**0.5
        rotation = ((0, 0, 0, 1), (half, 0, 0, half), (0, 0.6, 0, 0.8), (0, 0, 1, 0))[i]
        memory += [
            (INSTANCES + 0x40 * i, floats(i, 2 * i, -i) + words(flags[i])),
            (INSTANCES + 0x40 * i + 0x10, floats(*rotation, 2, 0.5, 4, 1) + words(SHAPES + 0x10 * i)),
            (SHAPES + 0x10 * i, words(SHAPE_VTABLE, 0, types[i] << 24)),
        ]
    scene = case(0x04137FF4, [COMPOUND + 0x40, RAY, QUERY], *memory)

    calls = [TraceCallMock(ret_r3=ROUTER_TLS)]
    if block:
        calls.append(TraceCallMock(ret_r3=STACK + 0x1000))
    calls.append(TraceCallMock(ret_r3=STREAM_TLS))
    for hit in hits:
        fraction, key = hit
        # Results of shapes: written directly, or to the collector of the caller.
        direct = [
            TraceOutWrite(1, 0, RESULT + 0x10, floats(fraction)),
            TraceOutWrite(1, 0, RESULT + 0x20 + 4 * level, words(key)),
        ]
        collected = [
            TraceOutWrite(0, 3, 0x1E0 - 0xB0 + 0x10, words(SHAPE)),
            # Without the extra information, its initial value is used.
            TraceOutWrite(
                0, 3, 0x1A0 - 0xB0, floats(0, 1, 0, 0, fraction) + (words(7) if key == 3 else b"")
            ),
            TraceOutWrite(0, 3, 0x1C0 - 0xB0, words(key, 5, INVALID)),
        ]
        if collector:
            calls.append(TraceCallMock())
        elif filtered:
            missed = fraction > 1
            calls.append(TraceCallMock(out_writes=[] if missed else collected))
            if not missed:
                calls += [TraceCallMock()] * (2 if level == 0 else 1)
        else:
            result = 0x00FFFFFF if fraction > 1 else 0x01000000
            calls.append(TraceCallMock(ret_r3=result, out_writes=direct))
    if log_space:
        # Times are requested before and after each leaf.
        timed = []
        for call in calls:
            timed.append(call)
        calls = timed
    scene.calls = calls
    return scene


def ray_cases():
    source = random.Random(33)
    for number in range(900):
        nodes = set_leaves(source, build_tree(source, source.choice((0, 1, 2, 4)), source.choice((3, 9))), 4)
        start = [source.uniform(-30, 130) for _ in range(3)]
        end = [source.uniform(0, 100) if source.random() < 0.8 else a for a in start]
        mode = number % 3
        base = source.choice((0x00, 0x00, 0x01, 0x02, 0x06, 0x07, 0x10))
        flags = [base | source.choice((0, 0, 0x20 if mode == 1 else 0)) for _ in range(4)]
        hits = [
            (source.choice((0.9, 0.5, 0.25, 2.0)), source.choice((3, INVALID))) for _ in range(12)
        ]
        types = [source.choice((1, 10, 11)) for _ in range(4)]
        filtered = mode == 1
        yield cast_ray(
            source, nodes, start, end, flags, filtered, mode == 2, hits, types,
            source.choice((0, 2)), 0, number % 7 == 0,
        )
    for log_space in (1, 2, 5):
        nodes = [bytes([0, 0, 0, 0, 0, 1])]
        run = cast_ray(
            source, nodes, (-5, 50, 50), (105, 50, 50), [0] * 4, False, False,
            [(0.5, 3)], [1] * 4, 0, log_space, False,
        )
        run.calls[2:2] = [TraceCallMock(TIME, ret_r3=500)]
        run.calls.append(TraceCallMock(TIME, ret_r3=600))
        yield run


def visible_ray_cases():
    """The rays that shapes receive are temporary. Here, the function of the shape copies them.

    The function is a part of the game that copies 32 bytes from its second to its first argument.
    It has no result, so only the calls whose result is ignored are used.
    """
    copy_function = 0x04073818
    source = random.Random(35)
    for number in range(120):
        nodes = [bytes(4) + struct.pack(">H", number % 4)]
        flags = [source.choice((0x00, 0x02, 0x06)) for _ in range(4)]
        start = [source.uniform(-30, 130) for _ in range(3)]
        run = cast_ray(
            source, nodes, start, [50 + source.uniform(-9, 9) for _ in range(3)], flags,
            number % 2 == 0, number % 2 == 1, [], [1] * 4, 0, 0, False,
        )
        run.mem_patches += case(
            0, [], (SHAPE_VTABLE + 0x3C, words(copy_function, 0, copy_function))
        ).mem_patches
        yield run


def far_instance_cases():
    """The index of the instance does not fit into 16 bits."""
    index = 0x10002
    source = random.Random(36)
    run = cast_ray(
        source, [bytes(3) + bytes([index >> 16]) + struct.pack(">H", index & 0xFFFF)],
        (-5, 50, 50), (105, 50, 50), [0x10] * 4, False, False, [(0.5, 3)], [1] * 4, 0, 0, False,
    )
    run.mem_patches += case(
        0, [], (INSTANCES + 0x40 * index, floats(0, 0, 0) + words(0) + floats(*[1] * 8) + words(SHAPES))
    ).mem_patches
    yield run


def large_tree():
    """The second child is so far away that its distance does not fit into 16 bits."""
    distance = 0x10000
    root = bytes([0, 0, 0, 0x81, 0, 0])
    return [root, bytes(6)] + [bytes(6)] * (2 * distance - 1)


def cases():
    yield from ray_cases()
    yield from visible_ray_cases()
    yield from far_instance_cases()
    source = random.Random(21)
    for number in range(260):
        nodes = build_tree(source, source.choice((0, 1, 2, 3, 5)), source.choice((3, 9, 15)))
        low = [source.uniform(-20, 110) for _ in range(3)]
        high = [value + source.choice((0, 1, 8)) for value in low]
        move = [source.choice((0, source.uniform(-150, 150))) for _ in range(3)]
        fractions = source.choice(((), (0.5,) * 8, (0.9, 0.6, 0.4, 0.2, 0.1), (0.0,)))
        settings = ({}, {"log_space": 1}, {"log_space": 2}, {"slab": 1024}, {"end": STACK + 64})
        yield run(nodes, (low, high), move, fractions=fractions, **settings[number % 5])
    for nodes in ([], chain(3), chain(64), chain(66)):
        yield run(nodes, ((-5, 10, 10), (-4, 11, 11)), (200, 0, 0))
    # A leaf with other contents, so that the wrong node would be noticed.
    nodes = large_tree()
    nodes[0x20000] = bytes([0xF0, 0, 0, 0, 0, 9])
    yield run(nodes, ((-5, 10, 10), (-4, 11, 11)), (40, 0, 0))
