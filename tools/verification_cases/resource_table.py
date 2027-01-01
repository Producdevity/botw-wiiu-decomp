"""Headered and legacy resource size tables with sorted hash and path entries."""

import struct
import zlib

from trace_io import TraceCase, TraceMemPatch

from .resource_callers import BUFFER, HANDLE, LOAD, RESOURCE, loaded, words


def cases(linked):
    for magic, hashes, names in [
        (0, 0, 0),
        (0x52535442, 2, 1),
        (0x52535442, 0, 1),
        (0x52535442, 0, 0),
        (0x52535442, 1, 5),
        (0x52535442, 0xFFFFFFFF, 0),
    ]:
        yield loaded(
            0x038EA0D4,
            [HANDLE],
            [words(RESOURCE + 8, 80), words(BUFFER, magic, hashes, names)],
            [*LOAD, 1] if linked else [0, 0, 0, RESOURCE, 1],
        )
    container, hashes, names, key, path = (
        0x88000100,
        0x88000200,
        0x88000300,
        0x88000700,
        0x88000800,
    )
    query = b"Lookup"
    crc = zlib.crc32(query)

    def patch(addr, *values):
        return TraceMemPatch(
            addr,
            struct.pack(
                ">" + str(len(values)) + "I", *[v & 0xFFFFFFFF for v in values]
            ),
        )

    def records(hs, ns, text=query):
        state = [
            patch(container + 0x30, len(hs), hashes, len(ns), names),
            patch(key, path, 0x10263910),
            TraceMemPatch(path, text + b"\0"),
        ]
        for i, (h, size) in enumerate(hs):
            state.append(patch(hashes + i * 8, h, size))
        for i, (name, size) in enumerate(ns):
            state.extend(
                [
                    TraceMemPatch(names + i * 0x84, name + b"\0"),
                    patch(names + i * 0x84 + 0x80, size),
                ]
            )
        return state

    hs = [(1, 111), (crc - 2, -123), (crc, 234), (crc + 2, 456), (0xFFFFFFFF, 999)]
    ns = [(b"A", 111), (b"Archive", -123), (query, 345), (b"Model", 567), (b"Z", 999)]
    # Place the first record at the heap boundary to expose reads before the array.
    start = 0x88000000
    yield TraceCase(
        0x038EA370,
        [container, crc],
        mem_patches=[
            patch(container + 0x30, 3, start),
            patch(start, 0, 1, crc, 234, 0xFFFFFFFF, 999),
        ],
    )
    for h in (0, 1, 2, crc - 2, crc - 1, crc, crc + 1, crc + 2, crc + 3, 0xFFFFFFFF):
        yield TraceCase(
            0x038EA344, [hashes, key], mem_patches=[patch(hashes, crc), patch(key, h)]
        )
        yield TraceCase(0x038EA370, [container, h], mem_patches=records(hs, ns))
    for text in (
        b"",
        b"A",
        b"Archive",
        b"Look",
        query,
        b"Lookup2",
        b"Model",
        b"Z",
        b"ZZ",
        b"\xff",
    ):
        state = records([], ns, text)
        yield TraceCase(0x038EA464, [names + 0x108, key], mem_patches=state)
        yield TraceCase(0x038EA62C, [container, key], mem_patches=state)
    for tables in (
        ([], []),
        (hs, ns),
        ([(crc, 333)], ns),
        ([], [(query, 333)]),
        ([(0, 333), (crc, -1)], ns),
        ([(0, 333), (crc, 1)], ns),
    ):
        state = records(*tables)
        yield TraceCase(0x038EA370, [container, crc], mem_patches=state)
        yield TraceCase(0x038EA62C, [container, key], mem_patches=state)
