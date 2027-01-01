"""Passes of the placement thread over a small set of actors."""

from itertools import product

from trace_io import TraceCallMock, TraceOutWrite

from .byml import case, words

MGR = 0x88000100
MAP = 0x88000800
FRAMES = 0x88000900
RESOURCES = 0x88000A00
ACTORS = 0x8A000000
FIRST = ACTORS + 0x2D0
STRIDE = 0x124
COUNT = ACTORS + 0x1D4EE4

VALID, WANTED, LATER, REQUESTED, CREATED, LOW = 1, 2, 4, 8, 0x10, 0x20
FAILED, BLOCKED = 0x40, 0x80
PLACED, STUCK_ONCE, STUCK_TWICE = 0x4000, 0x4000000, 0x8000000


def state(actors, flags=0, loading=(0, 0), load_state=0, unload_state=0, system=0):
    memory = [
        (MGR, bytes(0x680)),
        (MGR + 0x18, words(unload_state, load_state)),
        (MGR + 0xC0, words(0x44FA0000, 0, 0xC47A0000)),
        (MGR + 0x100, words(5)),
        (MGR + 0x11C, words(ACTORS, 0, MAP)),
        (MGR + 0x55C, words(flags)),
        (MGR + 0x63C, words(FRAMES)),
        (MAP + 0x70, words(MAP, *loading)),
        (FRAMES + 0x68, words(0x86)),
        (0x1054AB18, words(0, 1000)),
        (0x10580378, words(system << 16)),
        (RESOURCES, bytes(0x100)),
        (RESOURCES + 8, words(MAP)),
        (RESOURCES + 0x80 + 8, words(MAP)),
        (RESOURCES + 0x80 + 0x48, words(1)),
        (COUNT, words(len(actors))),
    ]
    for i, actor in enumerate(actors):
        at = FIRST + STRIDE * i
        flags0, flags4, delay, frame, owner, resources, check = actor
        memory += [
            (at, words(flags0, flags4, delay << 16 | frame << 8, owner)),
            (at + 0x90, words(resources, check)),
        ]
    return memory


def actor(flags0, flags4=PLACED, delay=0, frame=0, owner=0, resources=0, check=0):
    return flags0, flags4, delay, frame, owner, resources, check


SCENES = [
    [],
    [actor(0), actor(VALID, 0), actor(VALID)],
    [actor(VALID | WANTED), actor(VALID | LATER), actor(VALID | LOW), actor(VALID | LATER, PLACED | 0x80)],
    [actor(VALID | WANTED | CREATED), actor(VALID | LATER | BLOCKED), actor(VALID | LOW | CREATED | FAILED)],
    [actor(VALID | WANTED | REQUESTED), actor(VALID | LATER | REQUESTED, PLACED | 0x80)],
    [
        actor(VALID | WANTED | BLOCKED),
        actor(VALID | WANTED | BLOCKED, PLACED | STUCK_ONCE),
        actor(VALID | WANTED | BLOCKED, PLACED | STUCK_ONCE | STUCK_TWICE),
        actor(VALID | LOW | BLOCKED, PLACED | STUCK_ONCE | STUCK_TWICE),
    ],
]
for _delay, _frame, _owner in product((0, 3, 4), (4, 5, 6), (0, 1)):
    SCENES.append(
        [
            actor(VALID | CREATED, PLACED, _delay, _frame, _owner, resources, check)
            for resources, check in [(0, 0), (RESOURCES, 0), (RESOURCES, 1), (RESOURCES + 0x80, 0)]
        ]
    )


def cases():
    results = [[0], [1], [0, 1], [1, 0], [0, 0, 1], [9], [0, 9], [0xFFFFFFFF]]
    for scene, result in product(SCENES, results):
        for arguments in ([MGR, 0, 0], [MGR, 1, 0]):
            for flags, unload_state, system in [(0, 4, 0), (0x8000100, 3, 0x80), (0x1000000, 4, 0)]:
                run = case(0x037C8758, arguments, *state(scene, flags, (0, 0), 4, unload_state, system))
                # The same value is used for both halves of 64-bit results.
                run.calls = [
                    TraceCallMock(ret_r3=0 if i % 2 else result[i % len(result)], ret_r4=result[i % len(result)])
                    if result == [9]
                    else TraceCallMock(ret_r3=result[i % len(result)], ret_r4=6)
                    for i in range(120)
                ]
                yield run
    for flags in (2, 0x10000):
        for scene in SCENES[1:5]:
            yield case(0x037C8758, [MGR, 0, 0], *state(scene, flags), returns=[0] * 60)
    # The map finishes loading while the thread sleeps.
    done = TraceOutWrite(1, 0, MAP + 0x74, words(0, 0))
    for loading in ((1, 0), (0, 1), (0, 0), (-1, 0)):
        for only_load in (0, 1):
            for load_state in (0, 1, 4):
                run = case(0x037C8758, [MGR, 0, only_load], *state([], 0, loading, load_state))
                run.calls = [
                    TraceCallMock(out_writes=[done] if i == 6 else []) for i in range(40)
                ]
                yield run
    # All flags that end the pass are set while an actor is being handled.
    for call, flag in product(range(5, 30), (2, 0x10000)):
        run = case(0x037C8758, [MGR, 1, 0], *state(SCENES[2] + SCENES[4] + SCENES[3], 0, (0, 0), 4))
        stop = TraceOutWrite(1, 0, MGR + 0x55C, words(flag))
        run.calls = [TraceCallMock(out_writes=[stop] if i == call else []) for i in range(80)]
        yield run
