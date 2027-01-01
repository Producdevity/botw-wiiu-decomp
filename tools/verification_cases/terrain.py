"""Terrain tiles, visibility tests and the sort that is used for draw lists."""

import random
import struct
from itertools import product

from trace_io import TraceCallMock

from .byml import case, words

OBJECT = 0x88000100
RECT = 0x88000600
PART = 0x88000640
POINT = 0x88000680
MASK = 0x880006C0
RESULT = 0x88000700
VTABLE = 0x88000800
VIEWS = 0x88001000
VIEW_DATA = 0x88002000
ARRAY = 0x88003000
METHOD = 0x04009000


def floats(*values):
    return struct.pack(f">{len(values)}f", *values)


def sort_cases():
    source = random.Random(2)
    for size in (0, 1, 2, 3, 4, 5, 8, 13):
        for spread in (2, 5, 100):
            keys = [source.randrange(spread) for _ in range(size)]
            data = b"".join(struct.pack(">2H", i, key) for i, key in enumerate(keys))
            for entry in (0x035BE484, 0x03924C44):
                yield case(entry, [ARRAY], (ARRAY, words(size) + data + bytes(8)))

            objects = [ARRAY + 0x100 + 0x20 * i for i in range(size)]
            memory = [(ARRAY + 0x40, words(*objects, 0))]
            for at, key in zip(objects, keys):
                memory.append((at + 12, words(key) + floats(source.randrange(3))))
            yield case(
                0x0399CD70, [ARRAY], *memory, (ARRAY + 0x1C, words(ARRAY + 0x40, 0, size))
            )
            for _ in range(3):
                run = case(
                    0x03A4FCF8, [ARRAY, METHOD], *memory, (ARRAY, words(size, 16, ARRAY + 0x40))
                )
                run.calls = [
                    TraceCallMock(ret_r3=source.choice((0xFFFFFFFF, 0, 1))) for _ in range(100)
                ]
                yield run


PLANES = [
    [],
    [(1, 0, 0, 5)],
    [(-1, 0, 0, 5), (0, 1, 0, 2), (0, 0, 1, 9)],
    [(0, -1, 0, 0.5), (0, 0, -1, 1), (0.6, 0.8, 0, 3)],
    [(1, 0, 0, 1.95)],
    [(1, 0, 0, 2)],
    [(0, 1, 0, 1)],
    [(0, 0, 1, 1)],
    [(0, 1, 0, 1.5)],
    [(1, 0, 0, 0), (0, 1, 0, -3)],
    [(0, 0, 0, 0)] * 24 + [(1, 1, 1, -100)],
]


def view_cases():
    for planes, index in product(PLANES, (0, 1, 2)):
        plane_data = b"".join(floats(*plane) for plane in planes)
        empty = words(0) + bytes(16)
        views = [
            (VIEWS, bytes(0x280)),
            (VIEWS + 0x1C8, words(2)),
            (VIEWS + 0x26C, words(2, VIEW_DATA)),
            # A plane that hides everything follows the last one that counts.
            (VIEW_DATA + 0x3DC, words(len(planes)) + plane_data + floats(1, 1, 1, -100)),
            (VIEW_DATA + 0x574 + 0x3DC, words(1) + floats(0, 0, 1, 1) if index == 1 else empty),
        ]
        tile = [
            (OBJECT, bytes(0x280)),
            (OBJECT, words(VTABLE)),
            (VTABLE + 0x34, words(METHOD)),
            (OBJECT + 8, floats(1)),
            (OBJECT + 20, floats(3)),
            (OBJECT + 0x1C, floats(2, 0, 1, -1)),
            (OBJECT + 0x38, words(VIEWS, index)),
            (RECT, floats(0.5, 1, 2, 3)),
            (PART, floats(0.25, 0.5, 0.75, 1)),
        ]
        for partial in (0, 1):
            flag = (OBJECT + 0x34, bytes([partial]))
            yield case(0x036D0014, [OBJECT, RECT], *views, *tile, flag)
        yield case(0x036D0320, [OBJECT, RECT, PART], *views, *tile)
        for radius in (-1, 0, 0.5, 2, 4):
            for excluded in (0, 1, 2):
                yield case(
                    0x03B0C6F4,
                    [VIEWS, POINT, 0, MASK],
                    *views,
                    (POINT, floats(4, 1, 5, radius)),
                    (MASK, words(excluded)),
                )

    # One limit of the box at a time is moved to the other side of the tile.
    box = [-10, -10, -10, 10, 10, 10]
    boxes = [box]
    for axis in range(3):
        # The second pair of values only touches the tile.
        touching = ((2.75, 4.25), (1, 3), (3, 5))[axis]
        for side, value in ((0, 9.5), (3, -9.5), (3, touching[0]), (0, touching[1])):
            changed = list(box)
            changed[axis + side] = value
            boxes.append(changed)
    for limits, number, offset in product(boxes, range(6), (-20, 0, 3)):
        planes = [(0, 0, 0, 0)] * 6
        planes[number] = [(1, 0, 0), (-1, 0, 0), (0, 1, 0), (0, -1, 0), (0, 0, 1), (0, 0, -1)][
            number
        ] + (offset,)
        yield case(
            0x036D0E40,
            [OBJECT, RECT, PART],
            (OBJECT, bytes(0x280)),
            (OBJECT, words(VTABLE)),
            (VTABLE + 0x34, words(METHOD)),
            (OBJECT + 8, floats(1)),
            (OBJECT + 20, floats(3)),
            (OBJECT + 0x1C, floats(2, 0, 1, -1)),
            (OBJECT + 0x1DC, b"".join(floats(*plane) for plane in planes)),
            (OBJECT + 0x254, floats(*limits)),
            (RECT, floats(0.5, 1, 2, 3)),
            (PART, floats(0.25, 0.5, 0.75, 1)),
        )

    normals = [(1, 0, 0), (-1, 0, 0), (0, 1, 0), (0, -1, 0), (0, 0, 1), (0, 0, -1)]
    for position in product((0.5, 1.5, 3.5), repeat=3):
        for distance in (0, 1):
            for index in (0, 1, 512):
                base = VIEW_DATA + 8 + 0x14C * (index % 512)
                yield case(
                    0x030F6964,
                    [VIEW_DATA, POINT, MASK, MASK + 4],
                    (base, b"".join(floats(*(0 if sum(n) > 0 else 4,) * 3) for n in normals)),
                    (base + 0xD8, b"".join(floats(*n) for n in normals)),
                    (POINT, floats(*position)),
                    (MASK, floats(distance) + words(index)),
                )


def tile_cases():
    tree = (OBJECT, words(0, VIEW_DATA, 0, 0) + floats(1 / 64) + words(2 << 8))
    tiles = [(0, 0, 100), (20, 20, 40), (25, 25, 10)]
    data = [
        (VIEW_DATA + 0x460 * i, floats(x, y, 0, 0, x - size / 2, y - size / 2, size))
        for i, (x, y, size) in enumerate(tiles)
    ]
    source = random.Random(3)
    # The first four are exactly on a limit.
    positions = [(0, 0), (50, 0), (0, -50), (35.9375, 0), (25, 25), (22, 29), (1, 39), (-49, 49), (51, 0), (0, -51), (40, 20), (20.5, 24)]
    for position in positions:
        for count in (0, 1, 2, 3):
            for margin in (0, 2, 10):
                run = case(0x03687B84, [OBJECT, POINT, count], tree, *data, (POINT, floats(*position)))
                run.fpr = [margin] + [0.0] * 7
                yield run
        for count, flags, limit in product((0, 1, 3), (0, 1, 2, 3), (1, 9)):
            inside = [
                (VIEW_DATA + 0x460 * i + 0x1C, bytes([source.choice((0x12, 0x40))]) * 25)
                for i in range(3)
            ]
            extra = [(VIEW_DATA + 0x68, bytes([count & 1]) + bytes(0x200))]
            if limit == 9 and count:
                # Coordinates of -1, -1.5, 2 and 2.5 in the most detailed tile.
                for axis, coordinate in product((0, 1), (-1, -1.5, 2, 2.5)):
                    x, y, size = tiles[count - 1]
                    corner = [x - size / 2, y - size / 2]
                    corner[axis] = position[axis] - coordinate * size
                    moved = (VIEW_DATA + 0x460 * (count - 1) + 0x10, floats(*corner))
                    yield case(
                        0x03695D78,
                        [RESULT, RESULT + 8, POINT, MASK, OBJECT, limit],
                        tree,
                        *data,
                        *inside,
                        moved,
                        (POINT, floats(*position)),
                        (MASK, bytes([3, 0, count])),
                    )
            state = [tree, *data, *inside, *extra, (POINT, floats(*position))]
            yield case(0x03695C7C, [RESULT, RESULT + 8, POINT, OBJECT, count], *state)
            yield case(
                0x03695D78,
                [RESULT, RESULT + 8, POINT, MASK, OBJECT, limit],
                *state,
                (MASK, bytes([flags, 0, count])),
            )
        for index, kind in product(range(3), (0x12, 0x3F, 0x40)):
            fields = [
                (VIEW_DATA + 0x460 * index + 0x1C, bytes([kind]) * 25),
                (VIEW_DATA + 0x460 * index + 0x36, bytes([source.choice((0x00, 0x11, 0x23, 0x32))])),
                (
                    VIEW_DATA + 0x460 * index + 0x3A,
                    struct.pack(">19h", *(1000 * (i % 5) for i in range(19))),
                ),
                (
                    VIEW_DATA + 0x460 * index + 0x60,
                    b"".join(words(0, 0, i << 24, 1000 + i, 0, 0) for i in range(25)),
                ),
            ]
            limits = list(product((0, 6000), (2000, 8192), (0, 6000), (2000, 8192)))
            # With the texel size of 128, these touch the position in the center of the first tile.
            limits += [(4224, 8192, 8000, 0), (0, 3968, 8000, 0), (8000, 0, 4224, 8192), (8000, 0, 0, 3968)]
            for bounds in limits:
                yield case(
                    0x03687C60,
                    [OBJECT, RESULT, POINT, index],
                    tree,
                    *data,
                    *fields,
                    (VIEW_DATA + 0x460 * index + 0x2B8, struct.pack(">8h", *bounds, 0, 0, 0, 0) * 25),
                    (POINT, floats(*position)),
                )


def sampling_cases():
    """Functions that read the height, normal or color textures of the tile at a position."""
    source = random.Random(5)
    info, textures, layers = MASK, 0x88008000, 0x88009000
    size, row_stride, texel_stride = 8, 8 * 16, 16
    texels = bytes(source.randrange(256) for _ in range(0x1000))
    tree = (OBJECT, words(0, VIEW_DATA, 0, 0) + floats(1 / 64) + words(2 << 8))
    for position in [(0, 0), (10, -20), (49, 49), (-50, -50), (30.5, 7.25), (60, 0)]:
        for border in (0, 0.25, -0.5, 3.5, -3.5, 1e6):
            for flat in (False, True):
                memory = [
                    tree,
                    (VIEW_DATA, floats(0, 0, 0, 0, -50, -50, 100)),
                    (VIEW_DATA + 0x1C, bytes([0x40]) * 25),
                    (POINT, floats(*position)),
                    (info, bytes([3, 0, 1, 0])),
                    (info + 1104, words(textures)),
                    (textures, bytes(0x400)),
                    (textures + 1400, words(texel_stride)),
                    (layers, b"\x7f\xff" * 0x800 if flat else texels),
                ]
                for layer in range(2):
                    slot = textures + layer * 12
                    memory += [
                        (slot + 16, floats(border)),
                        (slot + 14, struct.pack(">H", size)),
                        (slot + 12, struct.pack(">H", row_stride)),
                        (textures + 180 + 4 * layer, words(layers)),
                    ]
                for entry in (
                    0x03695ED4,
                    0x03696680,
                    0x03696E08,
                    0x03699D0C,
                    0x0369C990,
                    0x0369D1F0,
                    0x0369DB48,
                ):
                    for layer in (0, 1):
                        outputs = [RESULT]
                        if entry in (0x03696E08, 0x0369D1F0):
                            outputs.append(RESULT + 0x10)
                        run = case(
                            entry, [*outputs, POINT, info, OBJECT, 9, layer], *memory
                        )
                        run.fpr = [10.0, 500.0] + [1.0] * 6
                        yield run


def cases():
    yield from sort_cases()
    yield from view_cases()
    yield from tile_cases()
    yield from sampling_cases()
