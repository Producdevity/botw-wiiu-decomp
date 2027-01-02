"""Synthetic initialization cases for UMii parameter construction."""

from __future__ import annotations

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch

from verification_cases.resource_callers import words

SAFESTRING_VTABLE = 0x10263910


def _cstr(addr: int, text: bytes) -> TraceMemPatch:
    return TraceMemPatch(addr, text + b"\x00")


def cases():
    umii = 0x88001000
    strings = 0x88003000

    empty_str = strings + 0x00
    rot_names = [
        (strings + 0x10, b"rot_cravicle"),
        (strings + 0x30, b"rot_arm"),
        (strings + 0x50, b"rot_leg"),
        (strings + 0x70, b"rot_crotch"),
    ]
    rot_labels = [
        (strings + 0x90, b"l0"),
        (strings + 0xA0, b"l1"),
        (strings + 0xB0, b"l2"),
        (strings + 0xC0, b"l3"),
    ]
    long_user = strings + 0x100

    base_patches = [
        _cstr(empty_str, b""),
        words(0x1046F608, empty_str),
        words(0x10549FEC, empty_str, SAFESTRING_VTABLE),
        *(_cstr(addr, text) for addr, text in rot_names),
        *(_cstr(addr, text) for addr, text in rot_labels),
        *(
            words(0x10554104 + idx * 8, addr, SAFESTRING_VTABLE)
            for idx, (addr, _) in enumerate(rot_names)
        ),
        *(
            words(0x10554900 + idx * 8, addr, SAFESTRING_VTABLE)
            for idx, (addr, _) in enumerate(rot_labels)
        ),
    ]

    def vec3(addr: int, x: float, y: float, z: float) -> TraceMemPatch:
        return TraceMemPatch(addr, struct.pack(">3f", x, y, z))

    # Standard in-place construction with default eye_ctrl base offset.
    yield TraceCase(
        0x0342C838,
        [umii],
        mem_patches=[
            *base_patches,
            vec3(0x105540B0, 0.0, 0.03, 0.0),
        ],
    )

    # Distinct eye_ctrl base offset and >64-byte dummy user string to test truncation.
    yield TraceCase(
        0x0342C838,
        [umii],
        mem_patches=[
            *base_patches,
            vec3(0x105540B0, 1.25, -2.5, 3.75),
            _cstr(long_user, b"A" * 72),
            words(0x1046F608, long_user),
        ],
    )

    # Empty dummy user string and self-aliased dummy user pointer.
    yield TraceCase(
        0x0342C838,
        [umii],
        mem_patches=[
            *base_patches,
            vec3(0x105540B0, 0.0, 0.03, 0.0),
            words(0x1046F608, empty_str),
        ],
    )
    yield TraceCase(
        0x0342C838,
        [umii],
        mem_patches=[
            *base_patches,
            vec3(0x105540B0, 0.0, 0.03, 0.0),
            words(0x1046F608, umii + 0x19C),
        ],
    )

    # Heap-allocating constructor path (self == nullptr): allocation failure and success.
    yield TraceCase(
        0x0342C838,
        [0],
        mem_patches=[
            *base_patches,
            vec3(0x105540B0, 0.0, 0.03, 0.0),
        ],
        calls=[TraceCallMock(target=0x0308E578, ret_r3=0)],
    )
    yield TraceCase(
        0x0342C838,
        [0],
        mem_patches=[
            *base_patches,
            vec3(0x105540B0, 0.0, 0.03, 0.0),
        ],
        calls=[TraceCallMock(target=0x0308E578, ret_r3=umii)],
    )
