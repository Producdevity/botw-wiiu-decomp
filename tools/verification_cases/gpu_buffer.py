"""Uniform blocks and vertex streams that are shared with the GPU."""

from .byml import case, words

LAYOUT = 0x88000100
MEMBERS = 0x88000200
MEMBER_LIST = 0x88000300
VTABLE = 0x88000400
SOURCE = 0x88001000
BLOCK = 0x88002000
METHOD = 0x04009000


def cases():
    values = [(SOURCE, words(*(0x01020304 * (i + 1) for i in range(32)))), (BLOCK, bytes(512))]
    for rows in (-1, 0, 1, 3):
        for stride in (-4, 0, 3, 4):
            for columns in (-1, 0, 1, 4):
                yield case(
                    0x03A83CF0, [BLOCK + 64, SOURCE, rows, stride, columns], *values
                )

    layout = [
        (LAYOUT, words(MEMBER_LIST)),
        (LAYOUT + 0x28, words(VTABLE)),
        (VTABLE + 0x1C, words(METHOD)),
        (MEMBER_LIST, words(MEMBERS)),
        (
            MEMBERS,
            b"".join(words(0, offset << 16, kind << 24) for offset, kind in [(0, 1), (16, 3), (48, 5)]),
        ),
    ]
    for member in range(3):
        for index in (0, 1, 2):
            for rows in (0, 1, 3):
                for stride in (1, 4):
                    yield case(
                        0x03A83F6C,
                        [LAYOUT, BLOCK, member, SOURCE, index, rows],
                        *values,
                        *layout,
                        returns=[stride],
                    )

    for size in (0, 3, 4, 20):
        for swap in (0, 1):
            for flags in (0, 0x00010000, 0x00000100, 0x00010100):
                yield case(
                    0x03B684D8,
                    [LAYOUT, swap],
                    *values,
                    (LAYOUT, words(SOURCE, size, 0)),
                    (0x1047EEA4, words(flags)),
                )
