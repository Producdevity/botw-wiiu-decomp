"""Placement objects, game data flags, flag lists and actor tags."""

from itertools import product

from trace_io import TraceCallMock, TraceOutWrite

from .byml import INFO, ITER, case, words
from .byml_callers import FILE, OFFSETS, SAFE_STRING, VTABLE, actor_info, build, copies

OBJECT = 0x88001000
ACTORS = 0x88020000
PLACEMENT_MGR = 0x88002000
GAME_DATA_MGR = 0x88003000
FLAG_BUFFER = 0x88004000
AREA_MGR = 0x88005000
LIST = 0x88000100
FLAGS = 0x88000200
METHOD = 0x04009000

ACTOR_INDEX = 2
TAG = 0x12


def flag_result(result, value):
    """The flag getter returns whether it succeeded, and writes the value to its first argument."""
    return TraceCallMock(
        ret_r3=result, out_writes=[TraceOutWrite(0, 0, 0, bytes([value]))]
    )


def object_cases():
    handles = [5, TAG << 24 | 5, 0xFFFFFFFF]
    results = [(0, 0), (0, 1), (1, 0), (1, 1)]
    for handle, tagged, flags6, (result, value) in product(
        handles, (0, 0x8000), (0, 0x40, 0x80, 0xC0, 0x1C0), results
    ):
        for actor_flags, flags0 in [
            ((0, 0), 0),
            ((0x40000000, 0), 0x40000000),
            ((0x000E0000, 1 << 24), 0x40000000),
            ((0x000E0000, 0), 0x40000000),
        ]:
            state = [
                (0x1047C318, words(PLACEMENT_MGR)),
                (PLACEMENT_MGR + 0x11C, words(ACTORS)),
                (ACTORS + 0x2D0 + 0x124 * ACTOR_INDEX, words(*actor_flags)),
                (0x1046D5B0, words(GAME_DATA_MGR)),
                (GAME_DATA_MGR + 0x700, words(FLAG_BUFFER, 0x01000000)),
                (GAME_DATA_MGR + 0x730, words(tagged)),
                (GAME_DATA_MGR + 0x740, words(TAG)),
                (FLAG_BUFFER, words(FLAG_BUFFER)),
                (0x1046E210, words(handle, handle)),
                (0x1047BE88, words(AREA_MGR)),
                (OBJECT, words(flags0, ACTOR_INDEX << 16 | flags6)),
                (OBJECT + 0x2C, words(handle)),
                (OBJECT + 0x38, words(1, 2, 3)),
            ]
            for entry, arguments in [
                (0x0313AB34, [OBJECT]),
                (0x0313ABCC, [OBJECT, 17]),
                (0x0313B578, [OBJECT, 0]),
                (0x0313B578, [OBJECT, 1]),
                (0x03395830, [OBJECT]),
                (0x033958A8, [OBJECT]),
                (0x03395970, [OBJECT]),
                (0x03395A58, []),
                (0x03395B14, [OBJECT]),
            ]:
                scene = case(entry, arguments, *state)
                scene.calls = [flag_result(result, value)] * 4
                yield scene
            for flag in (16, 17, 18, 19, 20):
                yield case(0x0313AAD8, [OBJECT, flag], *state)


def flag_list_cases():
    for count in (0, 1, 2, 3, 6):
        flags = [FLAGS + 0x10 * i for i in range(count)]
        state = [
            (LIST, words(count, 8, LIST + 0x20)),
            (LIST + 0x20, words(*flags, 0)),
            *((flag, words(VTABLE)) for flag in flags),
            (VTABLE + 0x14, words(METHOD)),
        ]
        # Hashes that lead to either side, to an exact match, and to a match after the search.
        for hashes in product((10, 50, 90), repeat=4):
            yield case(0x03208CD4, [LIST, 50], *state, returns=[*hashes, *hashes])


def tag_cases():
    actors = [
        {"tags": {f"tag{i}": value for i, value in enumerate((3, 5, 8, 13, 21))}},
        {"tags": {"tag0": 8}},
        {"tags": {"tag0": "text"}},
        {"tags": {}},
        {"tags": [3, 5]},
        {"tags": 0},
        {"name": 1},
    ]
    for actor in actors:
        data, root = build(actor)
        # The key table is sorted, so "tags" follows all of the tag names.
        for key_index in range(7):
            state = [
                (FILE, data),
                (ITER, words(FILE, FILE + root)),
                (INFO + 0x2C, words(key_index)),
            ]
            for tag in (0, 3, 4, 5, 8, 13, 21, 22, 0xFFFFFFFF):
                yield case(0x0310E678, [INFO, ITER, tag], *state)


def tag_caller_cases():
    """Callers that look up an actor by name and check its tags."""
    tags = {
        0x029EFDC4: [
            0x2AAB5F92, 0x0F3FC1B8, 0x09731E0D, 0x923A4962, 0x60493FD1,
            0x7881F260, 0x24903B32, 0xBA0FD800, 0x38B880EB,
        ],
        0x03085A40: [0xF535E420, 0x14185415],
        0x03089C7C: [0x8F5D0D55, 0x2813D81B],
    }
    target = 0x88001800
    for entry, hashes in tags.items():
        for present in [[], *([tag] for tag in hashes), sorted(hashes)]:
            data, root = build({"tags": {f"tag{i}": v for i, v in enumerate(present)}})
            state = [
                *actor_info({"name": "x"}),
                (FILE, data),
                (OFFSETS, words(root)),
                (INFO + 0x2C, words(len(present))),
                (0x1046CE34, words(OBJECT)),
                (OBJECT + 0x14, words(2, 1)),
                (OBJECT + 0xE8, words(VTABLE)),
                (VTABLE, words(*[METHOD] * 256)),
                (target, words(0, 0)),
            ]
            for results in ([OBJECT] * 12, [0] * 12, [OBJECT, target] + [0] * 10):
                yield copies(case(entry, [SAFE_STRING], *state), results, FILE + root)


def effect_cases():
    """Behaviors that create an effect if a flag of their actor is set."""
    for entry, bit in [(0x029B8380, 53), (0x029B83FC, 54)]:
        for flags in (0, 1 << (bit - 32)):
            for name in (b"\0", b"Effect\0"):
                yield case(
                    entry,
                    [LIST],
                    (LIST, bytes(0x40)),
                    (LIST + 0x0, words(OBJECT)),
                    (LIST + 0x14, words(FLAGS, 0x10263910)),
                    (FLAGS, name),
                    (OBJECT + 0x36C, words(0, flags)),
                )


def spawn_cases():
    """Whether actors may appear, including the times and weathers that their data excludes."""
    links = 0x88006000
    clear = bytes(0x80)
    for actor in [
        {"name": "x"},
        {"times": ["Night", 3, "Noon"], "weathers": ["Rain"]},
        {"times": [], "weathers": [f"W{i}" for i in range(18)]},
        {"times": 1, "weathers": ["Rain"]},
    ]:
        data, root = build(actor)
        keys = sorted(actor)
        info = [
            *actor_info({"name": "x"}),
            (FILE, data),
            (OFFSETS, words(root)),
            (INFO + 0x30, words(keys.index("weathers") if "weathers" in keys else 7)),
            (INFO + 0x34, words(keys.index("times") if "times" in keys else 7)),
        ]
        lists = b"".join(words(0) + words(0, 0x10263910) * 16 for _ in range(2))
        for name in (b"Actor\0", b"Missing\0"):
            state = [*info, (FLAGS, name)]
            yield copies(
                case(0x031107C4, [INFO, FLAGS, OBJECT], *state, (OBJECT, lists)),
                [0] * 60,
                FILE + root,
            )

        actors = [
            (0x1047C318, words(PLACEMENT_MGR)),
            (PLACEMENT_MGR + 0x11C, words(ACTORS)),
            (ACTORS + 0x2D0 + 0xD8, words(FLAGS, 0x10263910)),
            (FLAGS, b"Actor\0"),
        ]
        for flags0, flags6, owner, has_links, skip in product(
            (0, 0x400, 0x8000, 0x80), (0, 0x200), (0, 1), (0, links), (0, 1)
        ):
            for results in ([0] * 12, [1] * 12, [0] * 4 + [1] * 8, [0, 1] * 6):
                run = case(
                    0x02A3577C,
                    [OBJECT, skip],
                    *info,
                    *actors,
                    (OBJECT, clear),
                    (OBJECT, words(flags0, flags6)),
                    (OBJECT + 0x24, words(owner, has_links)),
                    (links, clear),
                    (links, words(links, 0)),
                    (links + 0x30, words(links if skip else 0)),
                )
                yield copies(run, results, FILE + root)


def dictionary_cases():
    names = [b"", b"a", b"b", b"ab"]
    nodes = 0x88000108
    strings = 0x88000400
    data = b"".join(words(len(name)) + name.ljust(4, b"\0") for name in names)
    offsets = [strings + 8 * i + 4 for i in range(len(names))]
    for links in [
        [(0xFFFFFFFF, 1, 0), (0, 1, 2), (1, 2, 1), (8, 3, 0)],
        [(0xFFFFFFFF, 3, 0), (0, 1, 2), (1, 1, 2), (8, 2, 1)],
    ]:
        table = b""
        for i, (bit, left, right) in enumerate(links):
            at = nodes + 16 * i + 8
            name = offsets[i] - at if i else 0
            table += words(bit, left << 16 | right, name, 0)
        for query in [*names, b"c", b"abc"]:
            yield case(
                0x03C06EF4,
                [nodes - 8, 0x88000600, len(query)],
                (nodes, table),
                (strings, data),
                (0x88000600, query + b"\0"),
            )


def cases():
    yield from object_cases()
    yield from flag_list_cases()
    yield from tag_cases()
    yield from tag_caller_cases()
    yield from effect_cases()
    yield from spawn_cases()
    yield from dictionary_cases()
