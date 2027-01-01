"""Small synthetic BYML files for the iterators, the file checks and the actor lookup."""

import struct
import zlib

from trace_io import TraceCallMock, TraceCase, TraceMemPatch

FILE = 0x88010000
ITER = 0x88000100
OUT = 0x88000200
KEY = 0x88000300
DATA = 0x88000400
NODE = 0x88000500
INFO = 0x88000600
HASHES = 0x88000700
OFFSETS = 0x88000800
ALLOCATED = 0x88000900

STRING, ARRAY, HASH, TABLE = 0xA0, 0xC0, 0xC1, 0xC2
BOOL, INT, FLOAT, UINT, NULL = 0xD0, 0xD1, 0xD2, 0xD3, 0xFF

KEYS = ["alpha", "bravo", "charlie", "delta", "echo", "foxtrot", "golf", "hotel"]
STRINGS = ["one", "three", "two"]
PAIRS = [
    (0, INT, 5),
    (1, STRING, 1),
    (2, FLOAT, 0x3F800000),
    (3, BOOL, 1),
    (4, NULL, 0),
    (5, UINT, 0x80000001),
    (6, INT, 0xFFFFFFFB),
    (7, HASH, 0x10),
]
PROBES = [*KEYS, "", "aaa", "brav", "bravp", "zulu"]


def words(*values):
    return struct.pack(f">{len(values)}I", *(value & 0xFFFFFFFF for value in values))


def string_table(strings):
    first = 8 + 4 * len(strings)
    addresses, body = [first], b""
    for string in strings:
        body += string.encode() + b"\0"
        addresses.append(first + len(body))
    table = words(TABLE << 24 | len(strings), *addresses) + body
    return table + b"\0" * (-len(table) % 4)


def hash_node(pairs):
    return words(HASH << 24 | len(pairs)) + b"".join(
        words(key << 8 | kind, value) for key, kind, value in pairs
    )


def array_node(pairs):
    kinds = bytes(kind for _, kind, _ in pairs)
    return (
        words(ARRAY << 24 | len(pairs))
        + kinds
        + b"\0" * (-len(kinds) % 4)
        + words(*(value for _, _, value in pairs))
    )


def document(root, version=2):
    keys, strings = string_table(KEYS), string_table(STRINGS)
    string_offset = 16 + len(keys)
    root_offset = string_offset + len(strings)
    header = struct.pack(">HHIII", 0x4259, version, 16, string_offset, root_offset)
    return header + keys + strings + root, root_offset


def case(entry, registers, *patches, returns=()):
    return TraceCase(
        entry,
        [value & 0xFFFFFFFF for value in registers],
        mem_patches=[TraceMemPatch(address, data) for address, data in patches],
        calls=[TraceCallMock(ret_r3=value) for value in returns],
    )


def iterator_cases():
    for build, count in [
        (hash_node, len(PAIRS)),
        (hash_node, 3),
        (hash_node, 0),
        (array_node, len(PAIRS)),
    ]:
        data, root = document(build(PAIRS[:count]))
        state = [
            (FILE, data),
            (ITER, words(FILE, FILE + root)),
            (OUT, words(FILE, FILE + 4, 0, 0)),
        ]
        yield case(0x0396CE3C, [ITER], *state)
        for probe in PROBES:
            key = (KEY, probe.encode() + b"\0")
            for entry in (0x0396BFF0, 0x0396C038):
                yield case(entry, [ITER, KEY], *state, key)
            for entry in (
                0x0396C0C0,
                0x0396C1DC,
                0x0396C2BC,
                0x0396C384,
                0x0396C450,
                0x0396C540,
                0x0396C600,
                0x0396C6C8,
            ):
                yield case(entry, [ITER, OUT, KEY], *state, key)
        for index in range(-1, count + 2):
            for entry in (
                0x0396C764,
                0x0396C824,
                0x0396C904,
                0x0396CB30,
                0x0396CBCC,
                0x0396CC68,
                0x0396CD04,
                0x0396CDA0,
                0x0396CE88,
            ):
                if index >= 0 or entry == 0x0396CE88:
                    yield case(entry, [ITER, OUT, index], *state)
            for out in (0, OUT):
                yield case(0x0396C948, [ITER, out, OUT + 8, index], *state)

    data, root = document(hash_node(PAIRS))
    state = [(FILE, data), (ITER, words(FILE, FILE + root)), (OUT, words(1, 2))]
    yield case(0x0396CE3C, [ITER], (ITER, words(FILE, 0)))
    yield case(0x0396C0C0, [ITER, OUT, KEY], *state, (FILE + 4, words(0)))
    for kind in (0, STRING, INT, FLOAT, BOOL, UINT, NULL):
        for value in (0, 1, 2, 0x80000000):
            # Only small values are valid string indices.
            for entry in (0x0396C300, 0x0396C42C, 0x0396C4EC, 0x0396C5DC, 0x0396C69C):
                if entry != 0x0396C300 or value < 3:
                    yield case(
                        entry,
                        [ITER, OUT, DATA],
                        *state,
                        (DATA, struct.pack(">IB3x", value, kind)),
                    )
    # Iterators that are allocated when no destination is given.
    for result in (0, ALLOCATED):
        for key in (b"hotel\0", b"echo\0", b"zulu\0"):
            yield case(
                0x0396C1DC, [ITER, 0, KEY], *state, (KEY, key), returns=[result]
            )
        yield case(0x0396C824, [ITER, 0, 7], *state, returns=[result])
        yield case(0x0396BE78, [0, ITER], *state, returns=[result])
        yield case(0x0396BDD8, [0, FILE], *state, returns=[result])


def node_cases():
    for count in (0, 1, 2, 7):
        pairs = [(key * 3 + 2, kind, value) for key, kind, value in PAIRS[:count]]
        node = [(NODE, words(FILE)), (OUT, b"\xaa" * 16)]
        for index in range(-2, 24):
            hashes = [*node, (FILE, hash_node(pairs) + bytes(16))]
            for entry in (0x0396D270, 0x0396D364):
                yield case(entry, [NODE, OUT, index], *hashes)
            for entry in (0x0396D2D8, 0x0396D3DC):
                yield case(entry, [NODE, index], *hashes)
        for index in range(-2, count + 2):
            values = [*node, (FILE, array_node(pairs) + bytes(16))]
            yield case(0x0396D184, [NODE, OUT, index], *values)
        for probe in PROBES:
            yield case(
                0x0396D03C,
                [NODE, KEY],
                (NODE, words(FILE)),
                (FILE, string_table(KEYS[:count])),
                (KEY, probe.encode() + b"\0"),
            )


def file_cases():
    for magic in (0x4258, 0x4259, 0x5942):
        for version in (0, 1, 2, 3):
            header = struct.pack(">HH12x", magic, version)
            for entry in (0x0396D438, 0x0396D5AC):
                yield case(entry, [FILE], (FILE, header))

    valid = string_table(STRINGS)
    tables = [
        valid,
        string_table(["same", "same"]),
        string_table(["b", "a"]),
        string_table(["a", "b", "a"]),
        string_table(["only"]),
        string_table([]),
        words(HASH << 24 | 3) + valid[4:],
        # Wrong first address, decreasing addresses, and a string without a terminator.
        words(TABLE << 24 | 1, 17, 22) + bytes(16),
        words(TABLE << 24 | 1, 15, 22) + bytes(16),
        words(TABLE << 24 | 1, 16, 16) + bytes(16),
        words(TABLE << 24 | 2, 20, 30, 25) + bytes(16),
        words(TABLE << 24 | 1, 16, 20) + b"abcd\0\0\0\0",
    ]
    for table in tables:
        yield case(0x0396D464, [FILE], (FILE, table))

    data, root = document(hash_node(PAIRS))
    strings = struct.unpack_from(">I", data, 8)[0]
    key_end = struct.unpack_from(">I", data, 16 + 4 + 4 * len(KEYS))[0]
    string_end = struct.unpack_from(">I", data, strings + 4 + 4 * len(STRINGS))[0]
    offsets = [
        (keys, text, end)
        for keys in (0, 16)
        for text in (0, strings)
        for end in (0, 1, key_end - 1, key_end, string_end - 1, string_end, root)
    ]
    for header in offsets:
        file = [(FILE, data), (FILE + 4, words(*header)), (OUT, words(1, 2))]
        yield case(0x0396D5AC, [FILE], *file)
        yield case(0x0396BDD8, [OUT, FILE], *file)
    for broken in (16, strings):
        yield case(0x0396D5AC, [FILE], (FILE, data), (FILE + broken, b"\0"))
    # The string table may start inside the key table as long as it is past the relative end.
    for shift in (-1, 0, 1):
        start = key_end + shift
        yield case(
            0x0396D5AC,
            [FILE],
            (FILE, data[: 16 + key_end] + bytes(64)),
            (FILE + 8, words(start, 0x400)),
            (FILE + start, valid),
        )


def actor_cases():
    names = [b"Item_A", b"Item_B", b"Enemy_C", b"Npc_D", b"Obj_E"]
    for count in (0, 1, 2, 5):
        hashes = sorted(zlib.crc32(name) for name in names[:count])
        state = [
            (INFO + 0x1C, words(FILE, HASHES, FILE, OFFSETS)),
            (INFO + 0x44, words(count)),
            (HASHES, words(*hashes, 0)),
            (OFFSETS, words(*(0x100 + 8 * i for i in range(count)), 0)),
            (OUT, words(1, 2)),
        ]
        for name in [*names, b"Missing", b""]:
            for log_failure in (0, 1):
                yield case(
                    0x0310E564,
                    [INFO, OUT, KEY, log_failure],
                    *state,
                    (KEY, name + b"\0"),
                )


def cases():
    yield from iterator_cases()
    yield from node_cases()
    yield from file_cases()
    yield from actor_cases()
