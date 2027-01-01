import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch


def cases():
    yield from viewport_cases()
    manager, tls, thread = 0x88000100, 0x88000200, 0x88000300
    parent, leaf, other, last = 0x88001000, 0x88001100, 0x88001200, 0x88001300
    roots, independent = 0x88002000, 0x88002100
    vtable = 0x88003000
    ptr = 0x88004000

    def patch(addr, *values):
        return TraceMemPatch(addr, struct.pack(">" + str(len(values)) + "I", *values))

    def tree(heap, *children):
        start = heap + 0x28
        nodes = [start, *(child + 0x18 for child in children), start]
        yield patch(heap + 0xC, vtable)
        yield patch(start, nodes[-2], nodes[1], len(children), 0x18)
        for previous, node, following in zip(nodes, nodes[1:], nodes[2:]):
            yield patch(node, previous, following)

    def case(addr, first, second, returns, cached=0, current=0):
        return TraceCase(
            addr,
            [first, second],
            mem_patches=[
                patch(0x1046C920, tls),
                patch(tls + 0x60, 3),
                patch(manager + 4, parent),
                patch(thread + 0x70, current, cached),
                patch(0x10549724, 2, 2, roots),
                patch(0x1054977C, 2, 2, independent),
                patch(roots, parent, other),
                patch(independent, leaf, last),
                patch(vtable + 0x8C, 0x04009000),
                *tree(parent, leaf, other),
                *tree(leaf),
                *tree(other),
                *tree(last),
            ],
            calls=[TraceCallMock(ret_r3=value) for value in returns],
        )

    for size in (0, 2):
        yield TraceCase(
            0x030A9D44,
            mem_patches=[
                patch(0x1046C8B4, manager),
                patch(manager, ptr, 0x1000),
                patch(0x10549724, size, 2, roots),
            ],
            calls=[TraceCallMock(ret_r3=parent)],
        )
    for result in (0, thread):
        yield case(0x030AA1AC, manager, 0, [result], current=other)
    yield case(0x030AA420, manager, leaf, [thread], current=other)
    for result in [[0], [1, 0, 0], [1, 0, 1, 1], [1, 1, 0], [1, 1, 1]]:
        yield case(0x030A93CC, parent, ptr, result)
    for cached, current, returns in [
        (leaf, other, [1]),
        (leaf, other, [0, 1]),
        (leaf, leaf, [0, 0, 0, 0, 0, 0, 0]),
        (parent, other, [0, 0, 1, 1, 1, 0]),
        (parent, 0, [0, 1, 0, 0, 0]),
        (0, parent, [0, 1, 0, 1, 1, 0]),
        (0, parent, [0, 0, 0, 1, 0]),
        (parent, parent, [0, 0, 0, 0, 1, 0]),
        (0, 0, [0, 0, 0, 0, 1, 0]),
        (0, 0, [0, 0, 0, 0, 0, 0]),
    ]:
        yield case(0x030A9EB8, manager, ptr, [thread, *returns], cached, current)
    yield case(0x030A9EB8, manager, ptr, [0, 0, 1, 0, 0, 0])

    obj = 0x88008000
    for entry, args, returns in [
        (0x03A98728, [obj, 4, 0], [thread, ptr]),
        (0x03A42588, [obj, 1], [thread, 1]),
        (0x020F0CD4, [obj, 1], [thread, 1, 0, thread, 1, 0]),
    ]:
        caller = case(entry, obj, 1, returns, cached=leaf, current=leaf)
        caller.gpr = args
        caller.mem_patches.extend(
            [
                patch(0x1046C8B0, manager),
                patch(vtable + 0x34, 0x50000004),
                patch(vtable + 0x3C, 0x50000008),
                patch(obj + 0x18, ptr),
                patch(obj + 0x28, ptr),
                patch(obj + 0x30, ptr + 0x100),
            ]
        )
        yield caller

    yield from tree_cases()


def tree_cases():
    parent, first, middle, last = 0x88000100, 0x88000200, 0x88000300, 0x88000400

    def node(addr, owner=0, child=0, following=0, previous=0):
        return TraceMemPatch(
            addr, struct.pack(">IIII", owner, child, following, previous)
        )

    tree = [
        node(parent, child=first),
        node(first, parent, 0, middle, last),
        node(middle, parent, 0, last, first),
        node(last, parent, 0, 0, middle),
    ]
    for target in (first, middle, last):
        yield TraceCase(0x0308ED3C, [target], mem_patches=tree)
        for func in (0x0308EEE4, 0x0308EF50):
            yield TraceCase(func, [parent, target], mem_patches=tree)
    yield TraceCase(
        0x0308ED3C,
        [first],
        mem_patches=[node(parent, child=first), node(first, parent, 0, 0, first)],
    )


def viewport_cases():
    viewport, fb, dst = 0x88000100, 0x88000200, 0x88000300
    device, vtable = 0x88000400, 0x88000500

    def patch(addr, fmt, *values):
        return TraceMemPatch(addr, struct.pack(">" + fmt, *values))

    for posture in range(7):
        state = [
            patch(viewport, "4fI", 36, 22, 182, 121, posture),
            patch(fb, "6f", 640, 360, 7, 9, 1287, 729),
            patch(0x1046C92C, "I", device),
            patch(device + 0xC, "I", vtable),
            patch(vtable + 0x24, "3I", 0x04009000, 0, 0x04009004),
        ]
        for addr in [0x030C4238, 0x030C4448, 0x030C44CC, 0x030C4564, 0x030C45D0]:
            yield TraceCase(addr, [viewport, dst, fb], mem_patches=state)
        for alias in (viewport, viewport + 8, fb, fb + 8, fb + 16):
            yield TraceCase(0x030C4238, [viewport, alias, fb], mem_patches=state)
        yield TraceCase(0x030C40DC, [viewport, fb], mem_patches=state)
    yield TraceCase(
        0x030C40DC, [viewport, fb], mem_patches=[patch(fb, "2f", -0.0, -0.0)]
    )
    yield TraceCase(0x030C3FC4, [viewport], fpr=[8, 16, -3, -9])
