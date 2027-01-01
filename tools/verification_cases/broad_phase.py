"""Ray and box casts against small, randomly built bounding volume trees."""

import random
import struct

from trace_io import TraceCallMock

from .byml import case, words

WORLD = 0x88000100
INPUT = 0x88000300
COLLECTOR = 0x88000400
VTABLE = 0x88000500
TLS = 0x88000600
ROUTER = 0x88000700
TARGETS = 0x88000800
HEAP_VTABLE = 0x88000C00
NODES = 0x88010000
HANDLES = 0x88020000
STACK = 0x88030000
METHOD = 0x04009000


def floats(*values):
    return struct.pack(f">{len(values)}f", *values)


def build_tree(source, count, spread):
    """Returns the nodes of a tree with random boxes as leaves. Node 0 stands for no node."""
    nodes = [bytes(32)]

    def add(low, high, first, second):
        nodes.append(floats(*low, 0, *high) + struct.pack(">2H", first, second))
        return len(nodes) - 1

    def build(leaves):
        if len(leaves) == 1:
            low, high, value = leaves[0]
            return add(low, high, value, 0), low, high
        leaves.sort(key=lambda leaf: leaf[0][source.randrange(3)])
        half = len(leaves) // 2
        first, low_a, high_a = build(leaves[:half])
        second, low_b, high_b = build(leaves[half:])
        low = [min(pair) for pair in zip(low_a, low_b)]
        high = [max(pair) for pair in zip(high_a, high_b)]
        return add(low, high, first, second), low, high

    leaves = []
    for value in range(count):
        low = [source.randrange(-spread, spread) for _ in range(3)]
        high = [x + source.randrange(1, 4) for x in low]
        leaves.append((low, high, value))
    root = build(leaves)[0] if leaves else 0
    return nodes, root


def chain(depth):
    """A tree where every ray along x pushes a node at each level."""
    nodes = [bytes(32)]
    for level in range(depth):
        nodes.append(floats(0, -1, -1, 0, 9, 1, 1) + struct.pack(">2H", 2 * level + 2, 2 * level + 3))
        nodes.append(floats(5, -1, -1, 0, 9, 1, 1) + struct.pack(">2H", level, 0))
    nodes.append(floats(0, -1, -1, 0, 9, 1, 1) + struct.pack(">2H", depth, 0))
    return nodes, 1


def memory(trees, slab=4096, end=STACK + 0x4000, first_non_lifo=0):
    state = [
        (COLLECTOR, words(VTABLE)),
        (VTABLE + 0x14, words(METHOD)),
        (TLS, words(ROUTER)),
        (ROUTER + 8, words(slab, STACK, end, first_non_lifo)),
        (0x105BB120, floats(1, 1, 1, 1)),
        (0x105BB210, floats(0.5, 0.5, 0.5, 0.5)),
        (0x105BAF54, words(HEAP_VTABLE)),
        (HEAP_VTABLE + 0x2C, words(METHOD + 8)),
        (STACK, bytes(0x400)),
        (WORLD + 0xC0, words(HANDLES, 0, 0, HANDLES + 0x1000, 0, 0)),
        (HANDLES, words(*(0x1000 + i for i in range(200)))),
        (HANDLES + 0x1000, words(*(0x2000 + i for i in range(200)))),
    ]
    at = NODES
    for i, (nodes, root) in enumerate(trees):
        state.append((at, b"".join(nodes)))
        state.append((WORLD + 0x40 + 0x20 * i, words(at, 0, 0, 0, 0, 0, root << 16, 0)))
        at += 32 * len(nodes)
    return state


def run(entry, registers, state, fractions, blocks=()):
    scene = case(entry, registers, *state)
    scene.calls = [TraceCallMock(ret_r3=TLS)] + [
        TraceCallMock(ret_r3=block, ret_f1=fraction)
        for block, fraction in zip([*blocks, *[STACK + 0x800] * 300], fractions * 300)
    ]
    return scene


def shape_cases():
    """Convex shapes with equal and with different distances."""
    source = random.Random(11)
    vertices, direction, result = 0x88001000, 0x88000900, 0x88000940
    lowest = (0x105BB350, floats(*[-3.0e38] * 4))
    for groups in (0, 1, 2, 3, 5):
        for spread in (1, 2, 50):
            for _ in range(12):
                values = [float(source.randrange(-spread, spread + 1)) for _ in range(12 * groups)]
                towards = [float(source.randrange(-2, 3)) for _ in range(3)]
                yield case(
                    0x0402C690,
                    [WORLD, direction, result],
                    lowest,
                    (WORLD + 0x40, words(vertices, groups)),
                    (vertices, floats(*values, *[1.0] * 12)),
                    (direction, floats(*towards, 0)),
                )


def cases():
    yield from shape_cases()
    source = random.Random(7)
    rays = [
        ((-20, 0, 0), (20, 0, 0)),
        ((20, 1, -1), (-20, 2, 1)),
        ((0, 0, 0), (0, 0, 0)),
        ((1, -9, 2), (1, 9, 2)),
        ((5, 5, -30), (4, 3, 30)),
        ((-8, -8, -8), (8, 8, 8)),
    ]
    for number in range(30):
        spread = source.choice((3, 8))
        trees = [build_tree(source, source.choice((0, 1, 2, 5, 12)), spread) for _ in range(4)]
        for start, end in rays:
            for fractions in ([1.0], [0.5, 0.25], [0.0], [1.0, 0.6, 0.5, 0.45]):
                settings = [{}, {"slab": 64}, {"end": STACK + 64}, {"first_non_lifo": STACK}]
                state = memory(trees, **settings[number % 4])
                ray = [(INPUT, floats(*start, 0) + words(1, TARGETS, 16)), (TARGETS, floats(*end, 0))]
                yield run(0x04146E10, [WORLD, INPUT, COLLECTOR, 0], [*state, *ray], fractions)
                extents = source.choice(((0, 0, 0), (1, 1, 1), (0.25, 3, 0.5)))
                box = (INPUT, floats(*start, 0, *end, 0, *extents, 0))
                yield run(0x04147E30, [WORLD, INPUT, COLLECTOR], [*state, box], fractions)

    # More nodes than fit on the initial stack.
    for depth in (3, 64, 66):
        empty = ([bytes(32)], 0)
        state = memory([chain(depth), empty, empty, empty])
        ray = [(INPUT, floats(-1, 0, 0, 0) + words(1, TARGETS, 16)), (TARGETS, floats(20, 0, 0, 0))]
        yield run(0x04146E10, [WORLD, INPUT, COLLECTOR, 0], [*state, *ray], [1.0])
        box = (INPUT, floats(-1, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 0))
        yield run(0x04147E30, [WORLD, INPUT, COLLECTOR], [*state, box], [1.0])

    # Several rays at once are handled by another function.
    for count in (2, 3, 20):
        for stride in (0, 8):
            for settings in ({}, {"slab": 64}, {"slab": 128}, {"end": STACK + 200}, {"first_non_lifo": STACK}):
                state = memory([([bytes(32)], 0)] * 4, **settings)
                rays_input = [
                    (INPUT, floats(0, 0, 0, 0) + words(count, TARGETS, 16)),
                    (TARGETS, floats(*(float(i) for i in range(4 * count)))),
                ]
                blocks = [STACK + 0x800, STACK + 0x1000, STACK + 0x1800]
                yield run(
                    0x04146E10, [WORLD, INPUT, COLLECTOR, stride], [*state, *rays_input], [1.0], blocks
                )
