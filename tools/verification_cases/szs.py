"""Yaz0 files that are generated from synthetic data, as a whole and in parts."""

import random
import struct

from .byml import case, words

CONTEXT = 0x88000100
WORKER = 0x88000200
SOURCE = 0x88010000
OUTPUT = 0x88020000


def compress(data):
    """Greedy Yaz0 encoder."""
    out, position = bytearray(struct.pack(">4s3I", b"Yaz0", len(data), 0, 0)), 0
    while position < len(data):
        flags, items = 0, bytearray()
        for bit in range(8):
            if position >= len(data):
                break
            best, distance = 0, 0
            for start in range(max(0, position - 0x1000), position):
                length = 0
                while (
                    length < 273
                    and position + length < len(data)
                    and data[start + length] == data[position + length]
                ):
                    length += 1
                if length > best:
                    best, distance = length, position - start
            if best < 3:
                flags |= 0x80 >> bit
                items.append(data[position])
                position += 1
                continue
            offset = distance - 1
            if best < 18:
                items += bytes([(best - 2) << 4 | offset >> 8, offset & 0xFF])
            else:
                items += bytes([offset >> 8, offset & 0xFF, best - 18])
            position += best
        out.append(flags)
        out += items
    return bytes(out)


def samples():
    source = random.Random(1)
    noise = bytes(source.randrange(256) for _ in range(90))
    yield b"a"
    yield noise[:40]
    yield b"ab" * 30
    yield noise + noise[10:60] + b"\x07" * 300 + noise[:20]
    yield b"".join(noise[i : i + 9] + b"\x01\x02\x03" * (i % 7) for i in range(0, 80, 5)) * 2


def cases():
    for data in samples():
        file = compress(data)
        size = len(data)
        memory = [(SOURCE, file + bytes(64)), (OUTPUT - 32, b"\xaa" * (size + 128))]
        for shift in (0, 1, 31):
            output = OUTPUT + shift
            yield case(0x04215480, [output, SOURCE], *memory)
            for limit in (0, size // 2, size, size + 9):
                for padding in (0, 32, 33):
                    yield case(
                        0x04215778,
                        [CONTEXT, SOURCE, len(file) + padding],
                        *memory,
                        (CONTEXT, words(output, 0, limit, 0, 0, 16 << 8)),
                    )
            # A wrong size in the header, so that the last copy is too long.
            for wrong in (size - 1, size - 2):
                for limit in (0, wrong):
                    yield case(
                        0x04215778,
                        [CONTEXT, SOURCE, len(file)],
                        *memory,
                        (SOURCE + 4, words(wrong)),
                        (CONTEXT, words(output, 0, limit, 0, 0, 16 << 8)),
                    )
                yield case(0x04215480, [output, SOURCE], *memory, (SOURCE + 4, words(wrong)))
        for space in (0, size - 1, size, size + 1):
            yield case(
                0x042155D4,
                [OUTPUT, space, SOURCE],
                *memory,
                returns=[0x59617A30, size, size],
            )
        # Every way to split the file, resumed with the state that the first part leaves behind.
        for end in range(1, min(len(file), 60)):
            yield case(
                0x04215778,
                [CONTEXT, SOURCE, end],
                *memory,
                (CONTEXT, words(OUTPUT, 0, 0, 0, 0, 16 << 8)),
            )
        for step in (0, 1, 2):
            for mask, flags in ((0, 0), (0x80, 0x80), (1, 0), (0x10, 0xFF)):
                for length in (1, 2, 20):
                    state = words(
                        OUTPUT + 20, 200, 0, mask << 24 | flags << 16 | 0x1200, step, 4 << 16
                    )
                    yield case(
                        0x04215778, [CONTEXT, SOURCE + 17, length], *memory, (CONTEXT, state)
                    )

    header = compress(b"test")
    for start in range(16):
        for limit in (0, 2, 9):
            for length in (1, 2, 16 - start, 20):
                for broken in (0, 0xFF):
                    yield case(
                        0x04215688,
                        [CONTEXT, SOURCE + start, length],
                        (SOURCE, header),
                        (SOURCE + start, bytes([header[start] ^ broken])),
                        (CONTEXT, words(OUTPUT, 0, limit, 0, 0, (16 - start) << 8)),
                    )

    file = compress(next(samples()) * 5)
    for number in (1, 2, 3):
        for status in (-1, 0):
            for header_size in (0, 16):
                yield case(
                    0x042146A8,
                    [WORKER, number],
                    (SOURCE, file + bytes(64)),
                    (WORKER + 0x98, words(OUTPUT, 9, 0, 0, 0, header_size << 8)),
                    (WORKER + 0x118, words(SOURCE, len(file), 24, status)),
                )
