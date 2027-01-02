"""Flame of a Lyzalfos that is bound to a node of the grabbed actor or starts without one.

Mocks are consumed by position. ChemicalAttack::enter_ and the string callback are exported, so the
linked library runs them and needs the answers of the calls in ChemicalAttack::enter_ instead.
"""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

ENTER = 0x022EFD2C
SAFE_STRING_VTABLE = 0x10263910
SAFE_STRING_TERMINATE = 0x030B0C38

SELF = 0x88001000
ACTOR = 0x88002000
OTHER_ACTOR = 0x88003000
TARGET = 0x88004000
VTABLE = 0x88005000
PARAMS = 0x88006000
NODE_NAME = 0x88007000
TARGET_POS = 0x88007100
CHEMICAL = 0x88007200

CHECK_TYPE = 0x04F00000
ON_ACQUIRE = 0x04F00010
GET_CHEMICAL = 0x04F00020


def words(addr, *vals):
    data = b"".join(struct.pack(">f" if isinstance(v, float) else ">i", v) for v in vals)
    return TraceMemPatch(addr, data)


def pointers(addr, *vals):
    return TraceMemPatch(addr, struct.pack(f">{len(vals)}I", *vals))


def enter(linked, *, target=TARGET, is_actor=True, frames=8, chemical=True, changes_actor=None):
    """changes_actor names the call after which the action belongs to another actor."""
    patches = [
        pointers(SELF, ACTOR),
        pointers(SELF + 0x58, *(PARAMS + 4 * i for i in range(7))),
        pointers(SELF + 0x88, VTABLE),
        words(PARAMS, frames, 0, 0, 3, 1.0, 1.0, 0.25, 0.5, 0.75),
        pointers(TARGET + 0xE8, VTABLE),
        pointers(VTABLE + 0xC, CHECK_TYPE),
        pointers(VTABLE + 0x54, ON_ACQUIRE),
        pointers(VTABLE + 0x30C, GET_CHEMICAL),
        pointers(SAFE_STRING_VTABLE + 0x1C, SAFE_STRING_TERMINATE),
        pointers(NODE_NAME, NODE_NAME + 8, SAFE_STRING_VTABLE),
        TraceMemPatch(NODE_NAME + 8, b"Weapon_R\0"),
        words(TARGET_POS, 1.5, -2.5, 3.5),
        pointers(CHEMICAL + 8, 0xFFFFFFFF),
    ]
    for actor, direction in [(ACTOR, (1.0, 2.0, 2.0)), (OTHER_ACTOR, (-3.0, 0.0, 4.0))]:
        patches.append(pointers(actor + 0xE8, VTABLE))
        patches += [words(actor + 0x200 + 0x10 * i, v) for i, v in enumerate(direction)]

    bound = target and is_actor
    chemical_addr = CHEMICAL if chemical else 0
    calls = [("enter", TraceCallMock())]
    if linked:
        calls.append(("enter chemical", TraceCallMock(ret_r3=chemical_addr)))
        if chemical:
            calls.append(("enable chemical", TraceCallMock()))
    calls.append(("link", TraceCallMock(ret_r3=target)))
    if target:
        calls.append(("type", TraceCallMock(ret_r3=int(is_actor))))
    if bound:
        calls += [
            ("node name", TraceCallMock(ret_r3=NODE_NAME)),
            ("acquire", TraceCallMock()),
            ("on acquire", TraceCallMock()),
        ]
        if not linked:
            calls.append(("terminate", TraceCallMock()))
        calls += [("matrix", TraceCallMock()), ("bind", TraceCallMock())]
    emitter = struct.pack(">12f", *(0.5 * i for i in range(12)))
    calls.append(("emitter", TraceCallMock(out_writes=[TraceOutWrite(0, 1, 0, emitter)])))
    if bound:
        calls.append(("position", TraceCallMock(ret_r3=TARGET_POS)))
    calls += [
        ("chemical", TraceCallMock(ret_r3=chemical_addr)),
        ("finish", TraceCallMock()),
    ]
    for name, call in calls:
        if name == changes_actor:
            call.out_writes.append(TraceOutWrite(1, 0, SELF, struct.pack(">I", OTHER_ACTOR)))
    return TraceCase(ENTER, [SELF, PARAMS], mem_patches=patches, calls=[c for _, c in calls])


def cases(linked=True):
    yield enter(linked)
    yield enter(linked, target=0)
    yield enter(linked, is_actor=False)
    yield enter(linked, chemical=False)
    for frames in (-4, 0, 1, 2, 0x7FFFFFFF):
        yield enter(linked, frames=frames)
        yield enter(linked, frames=frames, target=0)
    for name in ("enter", "link", "type", "node name", "acquire", "on acquire", "matrix", "bind"):
        yield enter(linked, changes_actor=name)
    yield enter(linked, changes_actor="emitter", target=0)
