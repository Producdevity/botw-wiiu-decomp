"""Callers of the BYML reader, with synthetic files that hold the keys they look up."""

import struct
import zlib

from trace_io import TraceCallMock, TraceOutWrite

from .byml import (
    ARRAY,
    BOOL,
    FILE,
    FLOAT,
    HASH,
    INFO,
    INT,
    ITER,
    KEY,
    OUT,
    STRING,
    UINT,
    case,
    string_table,
    words,
)

SAFE_STRING = 0x88000A00
OWNER = 0x88000B00
SECOND_KEY = 0x88000C00
HASHES = 0x88000D00
OFFSETS = 0x88000D40
OBJECT = 0x88001000
VTABLE = 0x88003000
METHOD = 0x04009000
BUFFER = 0x88020000

SAFE_STRING_VTABLE = 0x10263910
ACTOR_INFO = 0x1046CA84
ACTOR = b"Actor"


def build(root):
    """Writes nested dicts, lists and scalars as a BYML file."""
    keys, strings = set(), set()

    def collect(value):
        if isinstance(value, dict):
            keys.update(value)
            for child in value.values():
                collect(child)
        elif isinstance(value, list):
            for child in value:
                collect(child)
        elif isinstance(value, str):
            strings.add(value)

    collect(root)
    keys, strings = sorted(keys), sorted(strings)
    # Tables are left out if they are empty. Files with empty tables are rejected.
    key_table = string_table(keys) if keys else b""
    text_table = string_table(strings) if strings else b""
    key_offset = 16 if keys else 0
    text_offset = 16 + len(key_table) if strings else 0
    body = bytearray(struct.pack(">HHIII", 0x4259, 2, key_offset, text_offset, 0))
    body += key_table + text_table

    def scalar(value):
        if isinstance(value, bool):
            return BOOL, int(value)
        if isinstance(value, float):
            return FLOAT, struct.unpack(">I", struct.pack(">f", value))[0]
        if isinstance(value, str):
            return STRING, strings.index(value)
        return (INT if value < 0x80000000 else UINT), value

    def write(value):
        start = len(body)
        if isinstance(value, dict):
            items = [(keys.index(key), value[key]) for key in sorted(value)]
            body.extend(bytes(4 + 8 * len(items)))
            entries = [
                (key, *(write(v) if isinstance(v, (dict, list)) else scalar(v)))
                for key, v in items
            ]
            node = words(HASH << 24 | len(items)) + b"".join(
                words(key << 8 | kind, data) for key, kind, data in entries
            )
            kind = HASH
        else:
            kinds_size = (len(value) + 3) & ~3
            body.extend(bytes(4 + kinds_size + 4 * len(value)))
            entries = [
                write(v) if isinstance(v, (dict, list)) else scalar(v) for v in value
            ]
            kinds = bytes(kind for kind, _ in entries).ljust(kinds_size, b"\0")
            node = (
                words(ARRAY << 24 | len(value))
                + kinds
                + words(*(data for _, data in entries))
            )
            kind = ARRAY
        body[start : start + len(node)] = node
        return kind, start

    _, offset = write(root)
    body[12:16] = words(offset)
    return bytes(body), offset


def actor_info(actor):
    """An actor table with one entry. None leaves the table empty."""
    data, offset = build(actor or {"name": "x"})
    return [
        (FILE, data),
        (ACTOR_INFO, words(INFO)),
        (INFO + 0x1C, words(FILE, HASHES, FILE, OFFSETS)),
        (INFO + 0x44, words(0 if actor is None else 1)),
        (HASHES, words(zlib.crc32(ACTOR))),
        (OFFSETS, words(offset)),
        (KEY, ACTOR + b"\0"),
        (SAFE_STRING, words(KEY, SAFE_STRING_VTABLE)),
    ]


# Results of the calls that are not reconstructed yet.
RESULTS = [[0] * 24, [1] * 24, [0, 1] * 12, [1, 0] * 12, [0, 0, 1] * 8, [2] * 24]

VECTOR = {"X": 1.0, "Y": 2.0, "Z": 3.0}
ACTORS = [
    None,
    {"name": "x"},
    {
        "aabbMin": VECTOR,
        "aabbMax": VECTOR,
        "lookAtOffsetY": 2.0,
        "rigidBodyCenterY": 3.0,
        "elink": "Effect",
        "slink": "Sound",
        "normal0StuffNum": 3,
        **{f"normal0ItemName0{i}": "Item" for i in (1, 2, 3)},
        **{f"normal0ItemNum0{i}": i for i in (1, 2, 3)},
        "variationMatAnim": "Anim",
        "variationMatAnimFrame": 4,
        "traverse_limit": 5.0,
    },
    {"aabbMin": VECTOR, "elink": "Effect", "variationMatAnim": ""},
]


def actor_cases():
    destination = (OBJECT, b"".join(words(0, 0) for _ in range(64)))
    strings = [
        (OBJECT + 4 + 0x50 * i, words(OBJECT + 0x200 + 0x40 * i, SAFE_STRING_VTABLE, 0x40))
        for i in range(3)
    ]
    for actor in ACTORS:
        state = [*actor_info(actor), destination]
        for returns in RESULTS:
            for entry, registers in [
                (0x0249CE18, [OBJECT, SAFE_STRING]),
                (0x0249D3B4, [OBJECT, SAFE_STRING]),
                (0x0249DA5C, [OBJECT, SAFE_STRING]),
                (0x0249DCB8, [OBJECT, SAFE_STRING]),
                (0x029EFDC4, [SAFE_STRING]),
                (0x02EBB970, [OBJECT, SAFE_STRING, 3, 0]),
                (0x03085A40, [SAFE_STRING]),
                (0x0308747C, [SAFE_STRING]),
                (0x03087670, [SAFE_STRING]),
                (0x03089C7C, [SAFE_STRING]),
                (0x03395D00, [SAFE_STRING]),
                (0x0310EC64, [INFO, KEY, OBJECT, OBJECT + 12, 1]),
                (0x0310EE60, [INFO, KEY]),
                (0x0310F1A0, [INFO, OBJECT, KEY]),
                (0x0310F5D8, [INFO, KEY]),
                (0x0310F678, [INFO, KEY, OBJECT, OBJECT + 4]),
                (0x03110CB4, [INFO, KEY, OBJECT, OBJECT + 4]),
            ]:
                yield case(entry, registers, *state, returns=returns)
            yield case(
                0x0310FCCC, [INFO, KEY, OBJECT], *state, *strings, returns=returns
            )


def copies(scene, results, root, log=()):
    """Makes the calls of a scene write an iterator for the root node to their first argument.

    Iterators are assigned with OSBlockMove, which is not executed. Without the write, every
    iterator that a caller looks up would stay empty. The calls in log instead return an enabled
    log entry through their second argument.
    """
    write = TraceOutWrite(0, 0, 0, words(FILE, root))
    entry = TraceOutWrite(0, 1, 0, words(OBJECT, 0x01000000))
    scene.calls = [
        TraceCallMock(ret_r3=result, out_writes=[entry if i in log else write])
        for i, result in enumerate(results)
    ]
    return scene


NODES = [
    [1.5, 2.5, 3.5, 4.5],
    [1, 2, 3, 4],
    ["one", "two"],
    [],
    {
        "Burnable": 1,
        "Capaciter": 1,
        "InitValue": "text",
        "Comment": "text",
        "Entry": "text",
        "Evfl": "text",
        "attdefpriority": "text",
        "class": "text",
        "elink": "Effect",
        "file": "text",
        "name": "text",
        "slink": "Sound",
        "traverse_limit": 5.0,
        "variationMatAnim": "Anim",
        "variationMatAnimFrame": 4,
        "normal0StuffNum": 3,
        **{f"normal0ItemName0{i}": "Item" for i in (1, 2, 3)},
        **{f"normal0ItemNum0{i}": i for i in (1, 2, 3)},
    },
]


def copied_iterator_cases():
    objects = [
        *((at, bytes(0x100)) for at in (OBJECT, OBJECT + 0x1000, BUFFER)),
        *((at + 12, words(VTABLE)) for at in (OBJECT, OBJECT + 0x1000, BUFFER)),
        (VTABLE, words(*[METHOD] * 64)),
        (0x1046C8B0, words(OBJECT)),
        (0x1046D388, words(OBJECT)),
        (0x10469978, words(OBJECT)),
        (0x1047C184, words(OBJECT)),
    ]
    strings = [
        (OBJECT + 4 + 0x50 * i, words(BUFFER + 0x200 + 0x40 * i, SAFE_STRING_VTABLE, 0x40))
        for i in range(3)
    ]
    for node in NODES:
        data, root = build(node)
        state = [
            *actor_info({"name": "x"}),
            *objects,
            (FILE, data),
            (OFFSETS, words(root)),
            (ITER, words(FILE, FILE + root)),
            (OWNER + 0x10, words(ITER)),
            (OWNER + 0x14, words(KEY, SAFE_STRING_VTABLE)),
            (OWNER + 0x60, words(KEY, SAFE_STRING_VTABLE)),
            (OWNER + 0x88, words(ITER)),
            (SECOND_KEY, b"name\0"),
        ]
        for results in [
            [BUFFER] * 200,
            [0] * 200,
            [1] * 200,
            [0, BUFFER] * 100,
            [BUFFER, 0] * 100,
            [BUFFER, BUFFER, 0] * 67,
            [1, 0, 0, 0, 0, 0],
            [0, 1, 0, 0, 0, 0],
        ]:
            for entry, registers in [
                (0x02E4E9B8, [OWNER, ITER, OBJECT]),
                (0x02EBB970, [OBJECT, SAFE_STRING, 3, 0]),
                (0x03085A40, [SAFE_STRING]),
                (0x0308747C, [SAFE_STRING]),
                (0x03087670, [SAFE_STRING]),
                (0x03089C7C, [SAFE_STRING]),
                (0x0310E064, [OBJECT, FILE, OBJECT + 0x1000, 0]),
                (0x0310E064, [OBJECT, FILE, OBJECT + 0x1000, OBJECT + 0x1000]),
                (0x0310EE60, [INFO, KEY]),
                (0x0310EF6C, [ITER]),
                (0x0310EFF8, [ITER]),
                (0x0310F678, [INFO, KEY, OBJECT, OBJECT + 4]),
                (0x03110CB4, [INFO, KEY, OBJECT, OBJECT + 4]),
                (0x031C79B4, [OWNER, SAFE_STRING]),
                (0x031EFB0C, [OWNER, OBJECT, OBJECT + 0x1000]),
                (0x03241FF8, [OBJECT, ITER]),
                (0x032444E0, [OBJECT, ITER, OBJECT + 0x1000]),
                (0x032451EC, [OBJECT, ITER, OBJECT + 0x1000]),
                (0x03245EF8, [OBJECT, ITER, OBJECT + 0x1000]),
                (0x03246C04, [OBJECT, ITER, OBJECT + 0x1000]),
                (0x0324733C, [OBJECT, ITER, OBJECT + 0x1000]),
                (0x03247BAC, [OBJECT, ITER, OBJECT + 0x1000]),
                (0x035D5FB0, [OWNER, KEY]),
            ]:
                yield copies(case(entry, registers, *state), results, FILE + root)
            yield copies(
                case(0x0310FCCC, [INFO, KEY, OBJECT], *state, *strings),
                results,
                FILE + root,
            )
        for mode in (0, 1, 3):
            arguments = [OWNER, OBJECT, SAFE_STRING, OBJECT + 0x40]
            scene = case(0x034311C0, arguments, *state, (OBJECT + 0x40, words(mode)))
            yield copies(scene, [1] * 8, FILE + root)
        for log in range(3):
            for entry, registers in [
                (0x035D5E7C, [OWNER, OUT, KEY]),
                (0x035D5FB0, [OWNER, KEY]),
                (0x035D6090, [OWNER, OUT, KEY, SECOND_KEY]),
                (0x035D61F8, [OWNER, OUT, KEY]),
            ]:
                yield copies(case(entry, registers, *state), [0] * 6, FILE + root, {log})
                # A failed lookup: nothing is copied before the message is logged.
                scene = copies(
                    case(entry, registers, *state), [0] * 6, FILE + root, {log}
                )
                scene.calls[0].out_writes = []
                yield scene


def cases():
    yield from actor_cases()
    yield from copied_iterator_cases()
