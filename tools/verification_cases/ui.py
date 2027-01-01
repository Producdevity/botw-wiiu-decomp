import re
import struct
from pathlib import Path

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def ui_cases(linked=True):
    screen, layout, heap, vt = 0x88000100, 0x88000200, 0x88000300, 0x88000400
    controller, panes, slots = 0x88000500, 0x88000600, 0x88000700
    name, formatted, names = 0x88000800, 0x88000900, 0x88000A00
    lock, group, user = 0x88000B00, 0x88000C00, 0x88000D00
    alloc, enter, leave = 0x04009000, 0x04009004, 0x04009008

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    state = [
        patch(screen + 0x18, layout),
        patch(screen + 0x78, name, 0x10263910),
        patch(heap + 0xC, vt),
        patch(vt + 0x34, alloc),
        TraceMemPatch(name, b"Test\0"),
        patch(0x1047F018, 0x88001000, lock),
        patch(lock, vt),
        patch(vt + 0x14, enter, 0, leave),
        patch(group + 0x10, group + 0x10, group + 0x10, 0, 0),
        TraceMemPatch(controller, b"\xff" * 32),
        TraceMemPatch(panes, b"\xff" * 24),
        TraceMemPatch(slots, b"\xff" * 24),
        TraceMemPatch(names, b"\xff" * 8),
    ]
    root, child, parts, tag = 0x88000E00, 0x88001100, 0x88001200, 0x88001300
    visitor, full_name, anim, pane_vt = 0x88001400, 0x88001500, 0x88001600, 0x88001800
    kind = 0x0400900C
    state.extend(
        [
            patch(pane_vt + 0x14, kind),
            patch(root + 8, pane_vt),
            patch(root + 0x14, child),
            patch(root + 0xAC, parts),
            patch(layout + 0xC, root),
            patch(parts + 0xC, root),
            patch(parts + 0x50, layout),
            TraceMemPatch(root + 0x80, b"Root\0"),
            TraceMemPatch(child + 0x80, b"Button\0"),
            patch(child, root + 0x14),
            patch(child + 8, pane_vt),
            patch(child + 0x14, child + 0x14),
            patch(tag + 4, 0x10),
            TraceMemPatch(tag + 0x10, b"Idle,Run\0"),
        ]
    )
    helper_state = state + [
        patch(
            visitor,
            layout,
            parts,
            parts,
            parts,
            parts,
            parts,
            0,
            heap,
            controller + 0xC,
        ),
        patch(controller + 0xC, 1, panes, 2, slots),
        patch(panes, child, parts, full_name),
        TraceMemPatch(full_name, b"Root_Button\0"),
    ]

    def find_tag(result):
        return TraceCallMock(0x03C49D3C, result)

    def copy(data):
        return TraceCallMock(0x04004FD0, out_writes=[TraceOutWrite(0, 0, 0, data)])

    def format_name(data):
        return TraceCallMock(0x030B0E10, out_writes=[TraceOutWrite(0, 0, 12, data)])

    parts_type = TraceCallMock(kind, 0x10491790)
    leaf_type = TraceCallMock(kind, 0)
    visit_leaf = [
        format_name(b"Root_Button\0"),
        TraceCallMock(alloc, full_name),
        copy(b"Root_Button"),
        leaf_type,
    ]
    visit = [find_tag(tag), copy(b"Root"), *visit_leaf]

    def traversal(pane, depth, calls, *patches):
        return TraceCase(
            0x03A3CF7C,
            [pane, depth, visitor],
            mem_patches=helper_state + list(patches),
            calls=calls,
        )

    yield traversal(child, 0, [find_tag(tag), leaf_type])
    yield traversal(
        child, 0, [find_tag(tag), leaf_type], TraceMemPatch(tag + 0x10, b",A,,B,C,,\0")
    )
    yield traversal(child, 0, [find_tag(tag), leaf_type], patch(visitor + 0x18, 1))
    yield traversal(child, 1, visit)
    for depth in (2, 3, 4):
        yield traversal(
            child, depth, [find_tag(tag), format_name(b"Root\0"), *visit_leaf]
        )
    yield traversal(child, 5, [find_tag(tag), *visit_leaf])
    yield traversal(child, 6, [find_tag(tag), *visit_leaf])
    for depth in (0, 4):
        yield traversal(
            root, depth, [find_tag(0), parts_type, TraceCallMock(0x03A3CF7C, 2)]
        )
    yield traversal(root, 5, [find_tag(0), parts_type])

    def resolve(index, action, nested=True):
        return [
            TraceCallMock(0x03A307E4, anim + index * 0x80),
            TraceCallMock(alloc, 0x88002000 + index * 0x100),
            *([copy(b"Root_")] if nested else []),
            copy(action),
        ]

    def animations(calls, *patches):
        return TraceCase(
            0x03A3D564,
            [controller + 0x14, controller + 0xC, heap],
            mem_patches=helper_state + list(patches),
            calls=calls,
        )

    gather = [find_tag(tag), *resolve(0, b"Idle"), *resolve(1, b"Run")]
    yield animations(gather)
    yield animations(gather, patch(slots, anim), patch(slots + 12, anim + 0x80))
    yield animations(gather, patch(controller + 0x14, 1))
    yield animations(
        [
            find_tag(tag),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(alloc, 0x88002000),
            TraceCallMock(0x04004FD0),
            copy(b"Idle"),
        ],
        TraceMemPatch(tag + 0x10, b"Idle\0"),
        TraceMemPatch(full_name, b"Button\0"),
    )
    longest_name = b"B" * 63
    yield animations(
        [find_tag(tag), *resolve(0, longest_name)],
        TraceMemPatch(tag + 0x10, longest_name + b"\0"),
    )
    yield animations(
        [
            *gather,
            find_tag(tag),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(0x03A307E4, anim + 0x80),
        ],
        patch(controller + 0xC, 2),
        patch(panes + 12, child, parts, full_name),
    )
    yield animations(
        [
            find_tag(tag),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(alloc, 0x88002000),
            copy(b"But"),
        ],
        TraceMemPatch(tag + 0x10, b"Idle\0"),
        TraceMemPatch(full_name, b"Butto\0"),
    )
    yield animations(
        [find_tag(tag), *resolve(0, b"Idle", False), *resolve(1, b"Run", False)],
        patch(parts + 0x50, 0),
    )
    yield animations(
        [
            find_tag(tag),
            *resolve(0, b"Idle"),
            TraceCallMock(0x03A307E4, anim),
            TraceCallMock(0x03A307E4, 0),
        ],
        TraceMemPatch(tag + 0x10, b",Idle,,Idle,Run,\0"),
    )
    yield animations([find_tag(tag)], TraceMemPatch(tag + 0x10, b"\0"))

    source = (
        Path(__file__).resolve().parents[2]
        / "src/Game/UI/uiScreenXLinkInitialization.cpp"
    ).read_text()
    for entry in re.findall(r"BOTW_EXPORT\(\s*(0x[0-9a-f]+)", source):
        for tagged in (True, False):
            calls = [TraceCallMock(0x0308E5A0, controller), TraceCallMock(alloc, panes)]
            if not linked:
                fields = struct.pack(
                    ">9I", layout, 0, 0, 0, 0, 0, 0, heap, controller + 0xC
                )
                calls.append(
                    TraceCallMock(
                        0x03A3CF10, out_writes=[TraceOutWrite(0, 0, 0, fields)]
                    )
                )
            calls.extend([find_tag(0), parts_type])
            if tagged:
                calls.extend([*visit, TraceCallMock(alloc, slots), *gather])
            else:
                calls.extend([find_tag(0), leaf_type, find_tag(0)])
            calls.extend([TraceCallMock(alloc, formatted), TraceCallMock(0x030B0E10)])
            if not linked:
                calls.append(TraceCallMock(0x03BA0C50))
            calls.append(TraceCallMock(0x0308E5B4, names))
            if linked:
                calls.extend(
                    [
                        TraceCallMock(enter),
                        TraceCallMock(0x03B9BE40, group),
                        TraceCallMock(0x0308E5A0, user),
                        TraceCallMock(0x03B9CBC8),
                        TraceCallMock(leave),
                    ]
                )
            else:
                calls.append(TraceCallMock(0x03B877C4, user))
            calls.extend(
                [
                    TraceCallMock(0x03B9F1C8),
                    TraceCallMock(0x03A3DD94, 1),
                    TraceCallMock(0x03B9F6BC),
                ]
            )
            yield TraceCase(
                int(entry, 16), [screen, heap, 1], mem_patches=state, calls=calls
            )


def update_cases():
    controller, user, vt, slots = 0x88000100, 0x88000200, 0x88000300, 0x88000400
    animation, config, name = 0x88000500, 0x88000900, 0x88000A00
    get_action = 0x04009000

    def patch(addr, fmt, *values):
        return TraceMemPatch(addr, struct.pack(">" + fmt, *values))

    state = [
        patch(controller, "III", vt, 0, user),
        patch(controller + 0x18, "IH", slots, 7),
        patch(vt + 0x5C, "I", get_action),
        patch(user + 0x18, "I", config),
        TraceMemPatch(name, b"Action\0"),
    ]
    calls = []
    for i, (playing, active, speed) in enumerate(
        [
            (False, 0, 1),
            (False, 1, 1),
            (True, 0, 1),
            (True, 1, 1),
            (True, 0, -1),
            (True, 1, -1),
        ]
    ):
        anim = animation + i * 0x40
        state.extend(
            [
                patch(slots + 12 * i, "IIB", anim, name, active),
                patch(anim + 0xC, "fB", 4.25 + i, playing),
                patch(anim + 0x2C, "f", speed),
            ]
        )
        if playing:
            if speed < 0:
                calls.append(TraceCallMock(0x03C457DC, 30))
            if not active:
                calls.append(TraceCallMock(get_action, name))
            calls.append(TraceCallMock(ret_r3=config))
        elif active:
            calls.append(TraceCallMock(0x03B9FBC4))
    source = (
        Path(__file__).resolve().parents[2] / "src/Game/UI/uiScreenXLinkExtra.cpp"
    ).read_text()
    for entry in re.findall(
        r"BOTW_EXPORT\((0x[0-9a-f]+), &updateScreenXLinkAnims\)", source
    ):
        yield TraceCase(int(entry, 16), [controller], mem_patches=state, calls=calls)


def accessor_cases():
    controller, user, owner = 0x88000100, 0x88000200, 0x88000300
    panes, animations, name = 0x88000400, 0x88000500, 0x88000600

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    state = [
        patch(controller + 8, user, 2, panes, 2, animations),
        patch(panes, 0, 0, name, 0, 0, name + 4),
        patch(animations, 0, name + 8, 0, 0, name + 12, 0),
        patch(owner + 0x8C, controller + 4),
        TraceMemPatch(name, b"hud\0map\0off\0on\0"),
    ]
    source = (
        Path(__file__).resolve().parents[2] / "src/Game/UI/uiScreenXLinkAccessors.cpp"
    ).read_text()
    for entry, method in re.findall(
        r"BOTW_EXPORT\((0x[0-9a-f]+), &\w+::(\w+)\)", source
    ):
        if method == "emitByName":
            yield TraceCase(int(entry, 16), [owner, name], mem_patches=state)
            yield TraceCase(
                int(entry, 16),
                [owner, name],
                mem_patches=[*state, patch(controller + 8, 0)],
            )
        else:
            for index in (1, 2, 0xFFFFFFFF):
                yield TraceCase(int(entry, 16), [controller, index], mem_patches=state)
