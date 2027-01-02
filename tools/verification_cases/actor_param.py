"""Actor parameter resource lookup, asynchronous parse and fallback."""

from trace_io import TraceCallMock, TraceCase

from verification_cases import lod_state
from verification_cases.resource_callers import (
    ACTOR,
    BUFFER,
    FILTER,
    GET,
    HANDLE,
    HEAP,
    MANAGER,
    NAME,
    READY,
    RESOURCE,
    loaded,
    ready_handle,
    words,
)


def cases():
    yield from lod_state.cases()

    # The cached heap aliases the embedded disposer during factory construction.
    factory, thread, tls = 0x88001000, 0x88002100, 0x88002200
    manager, empty = 0x88002300, 0x88002400
    yield TraceCase(
        0x03727FBC,
        [factory, 0x20000],
        fpr=[1.0],
        mem_patches=[
            words(0x1046C8B0, manager),
            words(0x1046C920, tls),
            words(tls + 0x60, 3),
            words(thread + 0x70, 0, factory + 0x10),
            words(0x10549FEC, empty, 0x10263910),
        ],
        calls=[TraceCallMock(ret_r3=thread)] + [TraceCallMock() for _ in range(10)],
    )

    for active in (0, 1):
        for cursor in (0, 1, 2, 0xFFFFFFFF):
            patches = [
                words(ACTOR + 0x64, active),
                words(ACTOR + 0xCC + 8 * active, 2, HANDLE),
                words(ACTOR + 0xDC + 4 * active, cursor),
            ]
            yield loaded(0x03743B58, [ACTOR], patches, [])
            yield loaded(0x03743B94, [ACTOR], patches, [])
    for slot in (0, 1, 24, 25, 0xFFFFFFFF):
        yield loaded(0x03743A18, [ACTOR, slot, RESOURCE], [], [])

    entries = [
        0x0373AA18,
        *range(0x0373DB28, 0x03741C78 + 1, 0x370),
        0x037426C0,
        0x03742A30,
        0x03742DA0,
    ]
    for entry in entries:
        base = [
            words(ACTOR + 0xCC, 1, HANDLE),
            words(RESOURCE - 0x220 + 0x194, BUFFER, 0x10263910, 128),
            ready_handle(MANAGER + 0xB0 + 0x30),
        ]
        args = [MANAGER, ACTOR, FILTER, 1, HEAP]
        yield loaded(entry, args, [*base, words(ACTOR + 0x6C, RESOURCE)], [])
        yield loaded(entry, args, [*base, ready_handle(HANDLE, 10)], GET)
        yield loaded(entry, args, [*base, ready_handle(HANDLE, 10)], [*READY, 0])
        parse = [0, 0, *READY, 0, 1, *READY]
        yield loaded(entry, args, base, [*parse, *GET])
        yield loaded(
            entry,
            [MANAGER, ACTOR, FILTER, 25, HEAP],
            [*base, words(ACTOR + 0x68, RESOURCE)],
            [*parse, *GET],
        )
        yield loaded(entry, args, base, [*parse, *READY, 0, *GET])

        yield loaded(
            entry,
            [MANAGER, ACTOR, FILTER, 0xFFFFFFFF, HEAP],
            [*base, words(ACTOR + 0x68, RESOURCE)],
            [],
        )
        yield loaded(
            entry,
            [MANAGER, ACTOR, FILTER, 28, HEAP],
            [*base, words(FILTER, 1), ready_handle(MANAGER + 0xB0)],
            [*parse, *READY, 0, *GET],
        )
        yield loaded(
            entry,
            [MANAGER, ACTOR, FILTER, 9, HEAP],
            [*base, words(ACTOR + 0xCC, 2, HANDLE - 48), words(FILTER, 1)],
            [*parse, *GET],
        )

    for name in (0x1030D8F8, NAME):
        patches = [words(ACTOR + 0x64, 1), words(ACTOR + 0xD4, 3, HANDLE)]
        for idx, (slot, count, string) in enumerate(
            [(0x70, 0x244, 0x20), (0x84, 0x2E4, 0x20), (0x94, 0x264, 0xC)]
        ):
            group = FILTER + idx * 0x400
            table = HEAP + idx * 0x100
            patches.extend(
                [
                    words(ACTOR + slot, group),
                    words(group + count, 1, table),
                    words(table + string, name, 0x10263910),
                    ready_handle(MANAGER + 0x560 + idx * 0x30),
                    ready_handle(HANDLE + idx * 0x30, 10),
                ]
            )
        yield loaded(0x037209A0, [MANAGER, ACTOR, HEAP], patches, [*GET, 0, *GET, *GET])

    requests = [
        0x0373A7D0,
        *range(0x0373AD88, 0x0373D8E0 + 1, 0x248),
        0x03741FE8,
        0x03742230,
        0x03742478,
    ]
    for entry in requests:
        args = [MANAGER, ACTOR, 1, FILTER, FILTER, FILTER, HEAP, BUFFER]
        base = [words(ACTOR + 0xCC, 1, HANDLE), ready_handle(MANAGER + 0xB0 + 0x30)]
        yield loaded(
            entry,
            [MANAGER, ACTOR, 25, FILTER, FILTER, FILTER, HEAP, BUFFER],
            [
                *base,
                words(FILTER, NAME + 16, 0x10263910),
                ready_handle(MANAGER + 0x560),
            ],
            GET,
        )
        yield loaded(
            entry,
            args,
            [*base, words(FILTER, NAME, 0x10263910), words(HANDLE, 0)],
            [0, 0, 7],
        )
        yield loaded(entry, args, [*base, words(FILTER, NAME + 16, 0x10263910)], GET)
        yield loaded(
            entry,
            args,
            [*base, words(FILTER, NAME + 16, 0x10263910)],
            [*READY, 0],
        )

        # Reserve the last available handle, then exercise the exhausted-list fallback.
        for active in (0, 1):
            for cursor in (1, 2):
                handles = HANDLE + 0x100 * active
                selected = handles + (0x30 if cursor == 1 else 0)
                state = [
                    words(ACTOR + 0x64, active),
                    words(ACTOR + 0xCC + 8 * active, 2, handles),
                    words(ACTOR + 0xDC + 4 * active, cursor),
                ]
                for slot in (0, 24, 25, 28, 0xFFFFFFFF):
                    dummy = MANAGER + 0xB0 + (slot if slot < 28 else 0) * 0x30
                    yield loaded(
                        entry,
                        [MANAGER, ACTOR, slot, FILTER, FILTER, FILTER, HEAP, BUFFER],
                        [*state, words(FILTER, NAME + 16, 0x10263910), ready_handle(dummy)],
                        GET if slot in (0, 24, 0xFFFFFFFF) else [],
                    )
                for occupied in (False, True):
                    yield loaded(
                        entry,
                        args,
                        [
                            *state,
                            words(FILTER, NAME, 0x10263910),
                            ready_handle(selected) if occupied else words(selected, 0, 0, 0),
                        ],
                        [0, 0, 0, 0, 0],
                    )

    names = (
        0x274,
        0x288,
        0x2B0,
        0x2C4,
        0x2D8,
        0x2EC,
        0x300,
        0x314,
        0x328,
        0x33C,
        0x350,
        0x3A0,
        0x3B4,
        0x3C8,
        0x3DC,
        0x3F0,
        0x404,
        0x418,
        0x42C,
        0x440,
    )
    yield loaded(
        0x0371FBD4,
        [MANAGER, ACTOR, HEAP, BUFFER, 1],
        [
            words(ACTOR + 0x68, FILTER),
            words(ACTOR + 0xCC, len(names), HANDLE),
            *(ready_handle(MANAGER + 0xB0 + slot * 0x30) for slot in range(25)),
            *(words(FILTER + offset, NAME + 16, 0x10263910) for offset in names),
        ],
        GET * len(names),
    )
