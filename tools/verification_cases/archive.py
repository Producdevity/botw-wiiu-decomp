"""Archives that are generated from synthetic data, and the file device that reads them."""

import struct

from trace_io import TraceOutWrite

from .byml import case, words

DEVICE = 0x88000000
ARCHIVE = 0x88000100
HANDLE = 0x88000200
LOAD_ARG = 0x88000300
STRING = 0x88000400
OUTPUT = 0x88000600
VTABLE = 0x88000700
ENTRIES = 0x88001000
BUFFER = 0x88003000
FILE = 0x88010000

SAFE_STRING_VTABLE = 0x10263910
SHARC_VTABLE = 0x104185A4
KEY = 0x65
FILES = {
    "a.bin": b"first",
    "dir/b.bin": b"second file",
    "dir/c.bin": b"",
    "map/d.bin": bytes(range(40)),
    # Both names have the same hash, which also has the highest bit set.
    "\xc3\xa9~\xbc": b"one",
    "\xc3\xa9}!": b"the other",
}


def hash32(name, key=KEY):
    value = 0
    for c in name.encode("latin-1"):
        value = (value * key + (c - 256 if c > 127 else c)) & 0xFFFFFFFF
    return value


def build(files=FILES, named=True):
    """Returns the archive, and the offsets of its entries, names and data."""
    order = sorted(files, key=hash32)
    entries, names, data = bytearray(), bytearray(), bytearray()
    previous, count = None, 0
    for name in order:
        count = count + 1 if hash32(name) == previous else 1
        previous = hash32(name)
        name_offset = count << 24 | len(names) // 4 if named else 0
        entries += words(previous, name_offset, len(data), len(data) + len(files[name]))
        text = name.encode("latin-1") + b"\0"
        names += text + bytes(-len(text) % 4)
        data += files[name] + bytes(-len(files[name]) % 8)
    names_at = 0x20 + len(entries) + 8
    data_at = names_at + len(names)
    header = struct.pack(">4sHHIIHH", b"SARC", 0x14, 0xFEFF, data_at + len(data), data_at, 0x100, 0)
    header += struct.pack(">4sHHI", b"SFAT", 0x0C, len(order), KEY)
    file = header + entries + struct.pack(">4sHH", b"SFNT", 8, 0) + names + data
    return bytes(file), 0x20, names_at, data_at


def string(text):
    data = text if isinstance(text, bytes) else text.encode("latin-1")
    return STRING, words(STRING + 16, SAFE_STRING_VTABLE, 0, 0) + data + bytes(16)


def archive(files=FILES, named=True, vtable=SHARC_VTABLE):
    file, entries_at, names_at, data_at = build(files, named)
    fields = words(vtable, FILE, len(file), len(file), 0, 1 << 24)
    fields += words(FILE, FILE + 0x14, FILE + names_at, len(files), FILE + entries_at)
    return [(ARCHIVE, fields + words(FILE + data_at, 0)), (FILE, file)]


def device(**kwargs):
    return [(DEVICE, bytes(0x54) + words(ARCHIVE)), *archive(**kwargs)]


def mocked():
    """An archive whose functions are all mocked."""
    vtable = (VTABLE, words(*(0x50000000 + 4 * i for i in range(0x20))))
    return [(DEVICE, bytes(0x54) + words(ARCHIVE)), (ARCHIVE, words(VTABLE)), vtable]


def archive_cases():
    paths = [*FILES, "missing", "dir", "/", "", "a.bin/"]
    for named in (True, False):
        for path in paths:
            memory = [*archive(named=named), string(path), (OUTPUT, b"\xaa" * 16)]
            yield case(0x04214CC0, [ARCHIVE, STRING], *memory)
            yield case(0x04214B28, [ARCHIVE, STRING, OUTPUT], *memory)
            yield case(0x04215104, [ARCHIVE, STRING], *memory)
            yield case(0x030B6CD0, [ARCHIVE, STRING], *memory)
            yield case(0x04214E50, [ARCHIVE, OUTPUT, STRING], *memory)
            yield case(0x04214C00, [STRING, KEY], *memory)

    # Damaged tables: a wrong name, a name behind the data, and a hash that no name matches.
    _, entries_at, names_at, data_at = build()
    for index in range(len(FILES)):
        at = FILE + entries_at + 16 * index
        for path in FILES:
            for value in (0x01000000, 0x01000001, 0x01FFFFFF, 0x01000000 | data_at - names_at):
                patch = (at + 4, words(value))
                yield case(0x04214CC0, [ARCHIVE, STRING], *archive(), patch, string(path))
    twins = [n for n in FILES if n.startswith("\xc3")]
    renamed = {twins[0]: b"", twins[1]: b""}
    file, _, renamed_names_at, _ = build(renamed)
    for name in twins:
        blank = (FILE + renamed_names_at, b"x" * 4)
        both = (FILE + renamed_names_at, b"x\0\0\0" * 4)
        for patch in (blank, both):
            yield case(0x04214CC0, [ARCHIVE, STRING], *archive(renamed), patch, string(name))

    for entry_id in (-1, 0, 1, len(FILES) - 1, len(FILES), 0x7FFFFFFF):
        for info in (0, OUTPUT):
            yield case(0x04214BA8, [ARCHIVE, entry_id, info], *archive())
            yield case(0x04214BA8, [ARCHIVE, entry_id, info], *archive(), (ARCHIVE + 0x2C, words(0)))
    for begin, end in ((8, 7), (8, 8), (8, 9)):
        patch = (FILE + entries_at + 8, words(begin, end))
        for info in (0, OUTPUT):
            yield case(0x04214BA8, [ARCHIVE, 0, info], *archive(), patch)
    for entry_id in (-2, -1, 0, 3):
        memory = [(ARCHIVE, words(VTABLE)), (VTABLE, words(*range(0x50000000, 0x50000020)))]
        yield case(0x04214B28, [ARCHIVE, STRING, OUTPUT], *memory, returns=[entry_id & 0xFFFFFFFF, FILE])
        yield case(0x030B6CD0, [ARCHIVE, STRING], *memory, returns=[entry_id & 0xFFFFFFFF])
    for result in (0, 1, 0x100, 0x1FF):
        memory = [(ARCHIVE, words(VTABLE)), (VTABLE, words(*range(0x50000000, 0x50000020)))]
        yield case(0x030B6C94, [ARCHIVE, FILE, 16, 0], *memory, returns=[result])

    for size in range(8):
        hashes = [2 * i + 0x7FFFFFFA for i in range(size)]
        table = (ENTRIES, b"".join(words(h, 0, 0, 0) for h in hashes) + bytes(16))
        for value in range(0x7FFFFFF9, 0x7FFFFFFC + 2 * size):
            yield case(0x04214C74, [value, ENTRIES, 0, size], table)
            yield case(0x04214C74, [value, ENTRIES, min(1, size), size], table)


def directory_cases():
    """Names that fit, names that are cut, and a name behind the data block."""
    _, entries_at, _, _ = build()
    for capacity in (0, 1, 4, 256):
        for start in (0, 2, len(FILES), 100):
            for max_count in (0, 1, 3, 100):
                entries = b"".join(
                    words(ENTRIES + 0x110 * i + 12, SAFE_STRING_VTABLE + 0x40, capacity)
                    + b"\xaa" * 0x104
                    for i in range(len(FILES))
                )
                memory = [(OUTPUT, words(start)), (ENTRIES, entries)]
                args = [ARCHIVE, OUTPUT, ENTRIES, max_count]
                yield case(0x04214F68, args, *memory, *archive())
                yield case(0x04214F68, args, *memory, *archive(named=False), returns=[0] * 8)
                far = (FILE + entries_at + 4, words(0x01FFFFFF))
                yield case(0x04214F68, args, *memory, *archive(), far)


def prepare_cases():
    file, _, names_at, data_at = build()
    fields = (ARCHIVE, words(SHARC_VTABLE, *range(1, 13)))
    valid = (FILE, file)
    yield case(0x04215158, [ARCHIVE, 0], fields)
    empty = build({})[0]
    for entry in (0x04215158, 0x030B6C94):
        yield case(entry, [ARCHIVE, FILE], fields, valid)
        yield case(entry, [ARCHIVE, FILE], fields, (FILE, empty))

    def damaged(at, data):
        return case(0x04215158, [ARCHIVE, FILE], fields, valid, (FILE + at, data))

    signatures = (0x00, 0x14, names_at - 8)
    for at in signatures:
        for i in range(4):
            yield damaged(at + i, b"?")
    for mark in (b"\xff\xfe", b"\xfe\xfe", b"\xff\xff", b"\x00\xff", b"\xfe\x00"):
        yield damaged(6, mark)
        yield case(
            0x04215158, [ARCHIVE, FILE], fields, valid, (FILE + 6, mark), (0x10549FE8, words(1))
        )
    for at, good in ((0x04, 0x14), (0x10, 0x100), (0x18, 0x0C), (names_at - 4, 8)):
        for value in (good - 1, good + 1, 0):
            yield damaged(at, struct.pack(">H", value))
    for count in (0x3FFF, 0x4000, 0xFFFF):
        table = (FILE + 0x20 + 16 * count, b"SFNT\0\x08\0\0")
        memory = [fields, valid, (FILE + 0x1A, struct.pack(">H", count)), table]
        memory.append((FILE + 0x0C, words(0x100000)))
        yield case(0x04215158, [ARCHIVE, FILE], *memory)
    for offset in (0, names_at - 1, names_at, names_at + 1, 0x7FFFFFFF, 0x80000000):
        yield damaged(0x0C, words(offset))


def device_cases():
    no_archive = (DEVICE + 0x54, words(0))
    null_string = (STRING, words(0))
    for path in (*FILES, "missing"):
        memory = [*device(), string(path), (HANDLE, b"\xaa" * 40), (OUTPUT, b"\xaa" * 16)]
        for entry, args in (
            (0x03096298, [DEVICE, HANDLE, STRING, 0]),
            (0x03096544, [DEVICE, OUTPUT, STRING]),
            (0x03096670, [DEVICE, OUTPUT, STRING]),
            (0x0309671C, [DEVICE, OUTPUT, STRING]),
            (0x030967A4, [DEVICE, HANDLE, STRING]),
        ):
            yield case(entry, args, *memory)
            yield case(entry, args, *memory, no_archive)
            yield case(entry, args, *memory, null_string, returns=[0, 0])
            if args[1] == HANDLE:
                yield case(entry, [DEVICE, 0, *args[2:]], *memory)
        for div_size in (0, 1, 4, 5, 11):
            for target, heap in ((0, 0), (BUFFER, 0), (0, BUFFER)):
                arg = (LOAD_ARG, words(STRING + 16, SAFE_STRING_VTABLE, target, 64, heap, 0))
                rest = (LOAD_ARG + 24, words(div_size, 0) + b"\xaa" * 16)
                for extra in ([], [no_archive]):
                    yield case(
                        0x0309617C, [DEVICE, LOAD_ARG], *memory, arg, rest, *extra, returns=[7]
                    )

    for length in (0, 7, 12):
        for div_size in (0, 1, 4, 5, 12):
            arg = (LOAD_ARG, words(STRING + 16, SAFE_STRING_VTABLE, 0, 64, 0, 0, div_size, 0))
            load = case(0x0309617C, [DEVICE, LOAD_ARG], *mocked(), arg, returns=[FILE])
            # The archive fills in where the file is.
            load.calls[0].out_writes.append(TraceOutWrite(0, 2, 0, words(8, length)))
            yield load
    for result in (0, 1, 2, 0x100, 0x1FF):
        memory = [*mocked(), string("a.bin"), (HANDLE, bytes(40))]
        for entry in (0x03096298, 0x030967A4):
            yield case(entry, [DEVICE, HANDLE, STRING, 0], *memory, returns=[result])
        for entry in (0x03096544, 0x03096670):
            yield case(entry, [DEVICE, OUTPUT, STRING], *memory, returns=[result])
        yield case(0x03096848, [DEVICE, HANDLE], *memory, returns=[result])
        for output in (0, OUTPUT):
            args = [DEVICE, output, HANDLE, BUFFER, 3]
            yield case(0x030968AC, args, *memory, returns=[result])
            yield case(0x030968AC, args, *memory, no_archive)
    yield case(0x03096848, [DEVICE, HANDLE], *device())
    yield case(0x03096848, [DEVICE, HANDLE], *device(), no_archive)

    data = FILE + 0x1000
    for position in (0, 3, 39, 40, 41, 0xFFFFFFFF):
        state = (HANDLE, words(DEVICE, DEVICE, data, 8, 40, position))
        memory = [*device(), state, (data, bytes(range(1, 65)))]
        for size in (0, 1, 37, 40, 41, 0xFFFFFFFF):
            for output in (0, OUTPUT):
                yield case(0x0309637C, [DEVICE, output, HANDLE, BUFFER, size], *memory)
        for origin in range(5):
            for offset in (-41, -40, -3, -1, 0, 1, 37, 40, 41):
                yield case(0x0309641C, [DEVICE, HANDLE, offset, origin], *memory)
        for entry in (0x030964E0, 0x0309660C):
            yield case(entry, [DEVICE, OUTPUT, HANDLE], *memory)
            yield case(entry, [DEVICE, OUTPUT, 0], *memory)
            yield case(entry, [DEVICE, OUTPUT, HANDLE], *memory, no_archive)
        yield case(0x03096278, [DEVICE, HANDLE], *memory)
        yield case(0x030980AC, [DEVICE, HANDLE], *memory)


def cases():
    for result in (0, ARCHIVE):
        yield case(0x04214A10, [0], (ARCHIVE, b"\xaa" * 0x38), returns=[result])
    yield case(0x04214A10, [ARCHIVE], (ARCHIVE, b"\xaa" * 0x38))
    yield from archive_cases()
    yield from directory_cases()
    yield from prepare_cases()
    yield from device_cases()
