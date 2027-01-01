"""State transitions with working factory and state callbacks."""

from trace_io import TraceCallMock, TraceCase, TraceOutWrite

from verification_cases.resource_callers import words


def cases(linked=True):
    screen, factory, state, old = 0x88000100, 0x88011000, 0x88011100, 0x88011200
    factory_vt, state_vt, new_id = 0x88011300, 0x88011400, 0x88011500
    create, get_id, enter, leave = 0x04009010, 0x04009014, 0x04009018, 0x0400901C
    objects = [
        words(factory, factory_vt),
        words(factory_vt + 0x14, create),
        words(state, state_vt),
        words(old, state_vt),
        words(state_vt + 0x14, get_id, 0, enter, 0, 0, 0, leave),
    ]
    start = [TraceCallMock(create, state), TraceCallMock(enter)]
    stop = [TraceCallMock(get_id, new_id + 0x10), TraceCallMock(leave)]
    for current in (0, old):
        for target in (0, new_id):
            yield TraceCase(
                0x03625E5C,
                [screen, target],
                mem_patches=[*objects, words(screen, factory, 0, current)],
                calls=((stop if current else []) + start) if target else [],
            )

    # Leaving a state can redirect or cancel the pending transition.
    for replacement in (0, new_id + 0x20):
        redirect = TraceOutWrite(1, 0, screen + 4, replacement.to_bytes(4, "big"))
        yield TraceCase(
            0x03625E5C,
            [screen, new_id],
            mem_patches=[*objects, words(screen, factory, 0, old)],
            calls=[stop[0], TraceCallMock(leave, out_writes=[redirect])]
            + (start if replacement else []),
        )

    if not linked:
        return

    manager, slots, pane = 0x88012000, 0x88012100, 0x88012300
    common = [
        *objects,
        words(0x1047E650, manager),
        words(manager + 0x14, 0, slots),
        words(slots, 0),
        words(screen + 0x40, factory, 0, 0),
        words(screen + 0xD0, factory, 0, 0),
    ]

    def transition(entry, patches, results):
        return TraceCase(
            entry,
            [screen],
            mem_patches=common + patches,
            calls=[TraceCallMock(ret_r3=value) for value in results] + start,
        )

    for mode in (0, 1):
        yield transition(0x02F16E54, [words(screen + 0xEC, mode)], [])
    yield transition(0x02F17840, [], [])
    yield transition(0x02F1715C, [words(screen + 0xEC, 0)], [])
    yield transition(
        0x02F1715C,
        [words(screen + 0xEC, 1), words(screen + 0x264, 0), words(0x1046D3AC, 0)],
        [1, 0, pane, 0, 0],
    )
    yield transition(0x02F58F80, [], [])
    yield transition(
        0x02F59670,
        [words(0x1046BDD8, 0), words(0x10469878, pane), words(0x1046A05C, 0x01000000)],
        [0, 0, 0],
    )
    yield transition(
        0x02FA0BE0,
        [words(screen + 0x1B70, pane), words(pane + 0x30, 0), words(screen + 0x1C30, 0x90)],
        [],
    )
    yield transition(
        0x0300341C,
        [words(screen + 0x1B70, pane), words(pane + 0x30, 2)],
        [0, 0, 1],
    )
