"""Arrays with and without cookies for the compiler's construction and destruction helpers."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch

COOKIE_SIZE = 0x104809B8
ARRAY = 0x88001000
SOURCE = 0x88003000
STACK_ARGS = 0x7FFFC008
# Addresses outside of .text, so calls to them are recorded instead of executed.
CONSTRUCT, DESTRUCT, ALLOCATE, FREE = 0x04009000, 0x04009008, 0x04009010, 0x04009018


def words(at, *values):
    return TraceMemPatch(
        at,
        struct.pack(f">{len(values)}I", *(value & 0xFFFFFFFF for value in values)),
    )


def case(entry, registers, *patches, returns=()):
    return TraceCase(
        entry,
        [value & 0xFFFFFFFF for value in registers],
        mem_patches=[words(COOKIE_SIZE, 8), *patches],
        calls=[TraceCallMock(ret_r3=value) for value in returns],
    )


def cases():
    for array in (0, ARRAY):
        for count in (-1, 0, 1, 3):
            for returned in (0, ARRAY - 0x100):
                returns = [returned] if array == 0 else []
                for constructor in (0, CONSTRUCT):
                    yield case(
                        0x0420CB94, [array, count, 12, constructor, DESTRUCT], returns=returns
                    )
                    yield case(
                        0x0420CBD8, [array, count, 12, constructor], returns=returns
                    )
                    yield case(
                        0x0420CC28, [array, count, 12, constructor, DESTRUCT], returns=returns
                    )
                    for cookie, source, allocator, fill in [
                        (0, 0, 0, 0),
                        (8, 0, ALLOCATE, 1),
                        (8, SOURCE, 0, 0),
                        (0, SOURCE, ALLOCATE, 1),
                        (-returned, 0, 0, 1),
                    ]:
                        yield case(
                            0x0420CA64,
                            [array, count, 12, cookie, source, constructor, 0, allocator],
                            words(STACK_ARGS, 0, 0, fill),
                            returns=returns,
                        )

    for array in (0, ARRAY):
        for stored in (0, 1, 3):
            for error in (0, 4):
                cookie = words(ARRAY - 8, max(stored * 12, 1) + error, ~stored)
                for count in (-1, 0, 2):
                    for destructor in (0, DESTRUCT):
                        for release in (0, 1):
                            yield case(
                                0x0420CD64, [array, count, 12, destructor, release], cookie
                            )
                            for size, deallocator in [(0, 0), (8, 0), (8, FREE)]:
                                # Without a cookie, -1 would be a count of 2^32 - 1 elements.
                                if count == -1 and size == 0 and destructor:
                                    continue
                                yield case(
                                    0x0420CC7C,
                                    [array, count, 12, size, destructor, release, deallocator, 0],
                                    cookie,
                                )
