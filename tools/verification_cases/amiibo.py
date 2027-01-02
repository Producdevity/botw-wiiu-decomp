"""Synthetic differential inputs for ItemAmiiboCreateFromDropTable::enter_ and calc_."""

from __future__ import annotations

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch

HEAP = 0x88000000
VTBL_STR_NOOP = 0x030B0C38  # SafeString::assureTerminationImpl_ (no-op)
FN_RET_0 = 0x029EDCDC  # returnConstInt<0>
FN_RET_1 = 0x029EDCD4  # returnConstInt<1>


def _be32(x: int) -> bytes:
    return struct.pack(">I", x & 0xFFFFFFFF)


def _bes32(x: int) -> bytes:
    return struct.pack(">i", x)


def _bef32(x: float) -> bytes:
    return struct.pack(">f", x)


def _enter_case(
    *,
    hist: int = 0,
    total: int = 0,
    start: int = 0,
    end: int = 10,
    mode1: int = 0,
    mode2: int = 0,
    big1: float = 50.0,
    big2: float = 50.0,
    big3: float = 50.0,
    small1: float = 50.0,
    small2: float = 50.0,
    small3: float = 50.0,
    drop1: float = 100.0,
    drop2: float = 100.0,
    drop3: float = 100.0,
    rng_seed: tuple[int, int, int, int] = (1, 2, 3, 4),
    force_big: int = 0,
    force_great: int = 0,
    table_idxs: list[int] | None = None,
    raw_counts: list[int] | None = None,
    src_str: bytes = b"Link_Amiibo\0",
    tbl_strs: list[bytes] | None = None,
    actor_pos: tuple[float, float, float] = (10.5, 20.25, -30.75),
    spawn_off: tuple[float, float, float] = (1.0, 2.0, 3.0),
    offset_scale: tuple[float, float, float] = (1.0, 2.0, 3.0),
    linked: bool = True,
) -> TraceCase:
    if table_idxs is None:
        table_idxs = [0] * 8
    if raw_counts is None:
        raw_counts = [5] * 8
    if tbl_strs is None:
        tbl_strs = [f"Tbl{i}".encode() + b"\0" for i in range(8)]

    self_addr = HEAP + 0x0000
    params_addr = HEAP + 0x1000
    actor_addr = HEAP + 0x2000
    sub39c_addr = HEAP + 0x2800
    table_mgr_addr = HEAP + 0x2C00
    mgr_addr = HEAP + 0x3000
    rng_addr = HEAP + 0x3800
    vtbl_str_addr = HEAP + 0x4000
    src_buf_addr = HEAP + 0x4400
    p_start = HEAP + 0x5000
    p_end = HEAP + 0x5010
    p_big1, p_big2, p_big3 = HEAP + 0x5020, HEAP + 0x5030, HEAP + 0x5040
    p_drop1, p_drop2, p_drop3 = HEAP + 0x5050, HEAP + 0x5060, HEAP + 0x5070
    p_small1, p_small2, p_small3 = HEAP + 0x5080, HEAP + 0x5090, HEAP + 0x50A0
    p_94 = HEAP + 0x5100

    patches = [
        TraceMemPatch(0x104634AC, _be32(mgr_addr)),
        TraceMemPatch(0x1046C948, _be32(rng_addr)),
        TraceMemPatch(0x1046D5B0, _be32(0)),  # gameDataMgr = null -> collectMatchingFlags returns cleanly
        TraceMemPatch(0x10549DD0, _bef32(spawn_off[0]) + _bef32(spawn_off[1]) + _bef32(spawn_off[2])),
        TraceMemPatch(rng_addr, b"".join(_be32(v) for v in rng_seed)),
        TraceMemPatch(self_addr + 0x00, _be32(actor_addr)),
        TraceMemPatch(self_addr + 0x18, _be32(p_start)),
        TraceMemPatch(self_addr + 0x1C, _be32(p_end)),
        TraceMemPatch(self_addr + 0x30, _be32(p_big1)),
        TraceMemPatch(self_addr + 0x34, _be32(p_big2)),
        TraceMemPatch(self_addr + 0x38, _be32(p_big3)),
        TraceMemPatch(self_addr + 0x3C, _be32(p_drop1)),
        TraceMemPatch(self_addr + 0x40, _be32(p_drop2)),
        TraceMemPatch(self_addr + 0x44, _be32(p_drop3)),
        TraceMemPatch(self_addr + 0x48, _be32(p_small1)),
        TraceMemPatch(self_addr + 0x4C, _be32(p_small2)),
        TraceMemPatch(self_addr + 0x50, _be32(p_small3)),
        TraceMemPatch(self_addr + 0x94, _be32(p_94)),
        TraceMemPatch(p_start, _bes32(start)),
        TraceMemPatch(p_end, _bes32(end)),
        TraceMemPatch(p_big1, _bef32(big1)),
        TraceMemPatch(p_big2, _bef32(big2)),
        TraceMemPatch(p_big3, _bef32(big3)),
        TraceMemPatch(p_drop1, _bef32(drop1)),
        TraceMemPatch(p_drop2, _bef32(drop2)),
        TraceMemPatch(p_drop3, _bef32(drop3)),
        TraceMemPatch(p_small1, _bef32(small1)),
        TraceMemPatch(p_small2, _bef32(small2)),
        TraceMemPatch(p_small3, _bef32(small3)),
        TraceMemPatch(p_94, b"".join(_bef32(v) for v in offset_scale)),
        TraceMemPatch(actor_addr + 0x204, _bef32(actor_pos[0])),
        TraceMemPatch(actor_addr + 0x214, _bef32(actor_pos[1])),
        TraceMemPatch(actor_addr + 0x224, _bef32(actor_pos[2])),
        TraceMemPatch(actor_addr + 0x39C, _be32(sub39c_addr)),
        TraceMemPatch(sub39c_addr + 0xAC, _be32(table_mgr_addr)),
        TraceMemPatch(vtbl_str_addr + 0x1C, _be32(VTBL_STR_NOOP)),
        TraceMemPatch(src_buf_addr, src_str),
        TraceMemPatch(mgr_addr + 0xE0, b"".join(_be32(0x100 + i) for i in range(0x39))),
        TraceMemPatch(mgr_addr + 0x1C4, _be32(src_buf_addr) + _be32(vtbl_str_addr)),
    ]

    for i in range(8):
        s_addr = HEAP + 0x6200 + i * 0x80
        patches.append(TraceMemPatch(s_addr, tbl_strs[i]))
        e_addr = self_addr + 0x98 + i * 0x0C
        patches.append(TraceMemPatch(e_addr, _be32(s_addr) + _be32(vtbl_str_addr) + _be32(0)))
        patches.append(TraceMemPatch(0x104B3840 + i * 8, _be32(s_addr) + _be32(vtbl_str_addr)))

    # Predict sead::Random::getU32 outputs for the exact mock call sequence when unlinked.
    # When linked (diff_runner default --follow all), exported functions run directly.
    # When linked=False (mutate.py isolated single-TU .so), seadSafeString.cpp (0x030b0fbc,
    # 0x030b0c38) IS linked and exported in the mutant .so, so only other external callees
    # consume mocks from this queue.
    calls: list[TraceCallMock] = [
        TraceCallMock(target=0x0200BFCC),  # copy info.name (un-exported memmove)
        TraceCallMock(target=0x029E92F4, ret_r3=hist),
        TraceCallMock(target=0x029E9390, ret_r3=total),
        TraceCallMock(target=0x02E193F4, ret_r3=mode1),
        TraceCallMock(target=0x02E18D74, ret_r3=mode2),
    ]
    if not linked:
        span_i = (end - start) & 0xFFFFFFFF
        if span_i >= 0x80000000:
            span_i -= 0x100000000
        span_f = float(span_i)
        if span_f == 0.0:
            span_i = 1
            span_f = 1.0
        numer_i = (span_i + total - end) & 0xFFFFFFFF
        if numer_i >= 0x80000000:
            numer_i -= 0x100000000
        rate_t = max(0.0, min(1.0, float(numer_i) / span_f))
        br = big1 if hist < 2 else (big2 if hist == 2 else (big3 if hist == 3 else 0.0))
        if br > 0.0:
            br = (100.0 - br) * rate_t + br
        # Mocked getU32 returns 0, so roll = 0.0f.
        calls.append(TraceCallMock(target=0x030C499C, ret_r3=0))
        big_hit = 1 if (0.0 < br) else 0
        if not big_hit:
            calls.append(TraceCallMock(target=0x029EF010, ret_r3=force_big))
            big_hit = 1 if force_big else 0
        if big_hit:
            calls.append(TraceCallMock(target=0x029EA630))
        else:
            gr = 100.0 if hist < 4 else 0.0
            calls.append(TraceCallMock(target=0x030C499C, ret_r3=0))
            if not (0.0 < gr):
                calls.append(TraceCallMock(target=0x029EF008, ret_r3=force_great))
        calls.append(TraceCallMock(target=0x030C499C, ret_r3=0))  # small roll
    for i in range(8):
        if not linked:
            calls.append(TraceCallMock(target=0x030B0CB8))  # operator=
        calls.append(TraceCallMock(target=0x0200BFCC))  # copy table_name
        if i >= 4 and (mode2 != 0 or mode1 != 0 or (mode1 == 0 and mode2 == 0)):
            # When linked=False, memmove is a no-op so table_name stays empty (len 0 < 63).
            if not linked or len(tbl_strs[i].split(b"\0", 1)[0]) < 63:
                calls.append(TraceCallMock(target=0x0200BFCC))  # append suffix
        calls.append(TraceCallMock(target=0x035E777C, ret_r3=table_idxs[i] & 0xFFFFFFFF))
        if table_idxs[i] >= 0:
            calls.append(TraceCallMock(target=0x035E7744, ret_r3=raw_counts[i] & 0xFFFFFFFF))
    if not linked:
        calls.append(TraceCallMock(target=0x022AE534))
    calls.append(TraceCallMock(target=0x022AE80C))

    return TraceCase(
        entry_addr=0x022AE9E0,
        gpr=[self_addr, params_addr],
        mem_patches=patches,
        calls=calls,
    )


def _enter_cases(linked: bool) -> list[TraceCase]:
    # Strings that exercise empty, short, near-full (truncation), and overflowing lengths
    # in FixedSafeString<0x40> append for modes 0 ("(Normal)"), 1 ("(Parasail)"), 2 ("(Remain)").
    s_empty = b"\0"
    s_short = b"DropA\0"
    s_near = b"A" * 58 + b"\0"  # avail = 6 < suffix len (8 or 10) -> truncated copy
    s_full = b"B" * 63 + b"\0"  # avail = 1 -> src_len = 0 -> early skip
    s_over = b"C" * 72 + b"\0"  # longer than 0x40 -> truncated copy in copySafeString

    return [
        # hist=0, big_hit via roll, mode=0, entry[1]>0, short + near + full + over strings
        _enter_case(
            hist=0, total=5, start=0, end=10, mode1=0, mode2=0,
            big1=100.0, small1=100.0, drop1=120.0,
            rng_seed=(1, 2, 3, 4),
            raw_counts=[10, 8, 4, 4, 3, 3, 5, 5],
            tbl_strs=[s_short, s_empty, s_over, s_short, s_empty, s_short, s_near, s_full],
            linked=linked,
        ),
        # hist=1, big_hit=0 -> great_hit=1, mode=1, small_hit=0, span=0, entry[1]==0
        _enter_case(
            hist=1, total=10, start=5, end=5, mode1=1, mode2=0,
            big1=0.0, small1=0.0, drop1=50.0,
            rng_seed=(10, 20, 30, 40),
            table_idxs=[0, -1, 2, 3, 4, 5, 6, 7],
            raw_counts=[2, 0, 4, 4, 7, 3, 5, 5],
            src_str=b"X" * 60 + b"\0",
            tbl_strs=[s_empty, s_over, s_short, s_short, s_empty, s_short, s_near, s_full],
            linked=linked,
        ),
        # hist=2, big2 > 0, mode=2, small_hit=1, entry[1]==0
        _enter_case(
            hist=2, total=100, start=2, end=8, mode1=1, mode2=1,
            big2=100.0, small2=100.0, drop2=200.0,
            rng_seed=(100, 200, 300, 400),
            table_idxs=[0, -1, 2, 3, 4, 5, 6, 7],
            raw_counts=[3, 0, 1, 1, 2, 2, 10, 10],
            src_str=b"\0",
            tbl_strs=[s_short, s_short, s_short, s_short, s_empty, s_short, s_near, s_full],
            linked=linked,
        ),
        # hist=2, big2 <= 0, mode=2, small_hit=0, drop2 negative -> scaled < 1 clamp
        _enter_case(
            hist=2, total=0, start=0, end=10, mode1=0, mode2=1,
            big2=-5.0, small2=0.0, drop2=-10.0,
            rng_seed=(7, 8, 9, 10),
            raw_counts=[1, 1, 1, 1, 100, 100, 100, 100],
            tbl_strs=[s_short, s_short, s_short, s_short, s_near, s_near, s_near, s_near],
            linked=linked,
        ),
        # hist=3, big3 > 0, mode=0, small3=50, drop3=300
        _enter_case(
            hist=3, total=5, start=2, end=8, mode1=0, mode2=0,
            big3=100.0, small3=100.0, drop3=300.0,
            rng_seed=(11, 22, 33, 44),
            raw_counts=[1, 1, 1, 1, 2, 2, 2, 2],
            tbl_strs=[s_short, s_short, s_short, s_short, s_short, s_short, s_near, s_full],
            linked=linked,
        ),
        # hist=3, big3=0 -> great_hit=0, mode=1, small3=0
        _enter_case(
            hist=3, total=1, start=10, end=20, mode1=1, mode2=0,
            big3=0.0, small3=0.0, drop3=0.0,
            rng_seed=(55, 66, 77, 88),
            raw_counts=[10, 6, 4, 4, 3, 3, 5, 5],
            tbl_strs=[s_short, s_short, s_short, s_short, s_short, s_short, s_near, s_full],
            linked=linked,
        ),
        # hist=4 (>=4), big_hit=0, great_hit=0, mode=0, entry[1]>0
        _enter_case(
            hist=4, total=50, start=0, end=10, mode1=0, mode2=0,
            rng_seed=(99, 101, 103, 107),
            raw_counts=[10, 6, 4, 4, 3, 3, 5, 5],
            tbl_strs=[s_short, s_short, s_short, s_short, s_full, s_empty, s_short, s_near],
            linked=linked,
        ),
        # hist=0, rate_t < 0 clamp, mode=0, all table_idxs = -1
        _enter_case(
            hist=0, total=0, start=50, end=100, mode1=0, mode2=0,
            big1=50.0, small1=50.0, drop1=50.0,
            rng_seed=(123, 456, 789, 1011),
            table_idxs=[-1] * 8,
            tbl_strs=[s_short, s_short, s_short, s_short, s_short, s_short, s_short, s_short],
            linked=linked,
        ),
        # hist=0, big_hit=0 (big1=0), great_hit=1, entry[1]>0 (covers great_hit split path!)
        _enter_case(
            hist=0, total=5, start=0, end=10, mode1=0, mode2=0,
            big1=0.0, small1=100.0, drop1=100.0,
            rng_seed=(17, 19, 23, 29),
            raw_counts=[12, 8, 4, 4, 6, 4, 3, 3],
            tbl_strs=[s_short] * 8,
            linked=linked,
        ),
        # hist=1, big_hit=0, great_hit=1, entry[1]>0, mode=1, small_hit=0
        _enter_case(
            hist=1, total=5, start=0, end=10, mode1=1, mode2=0,
            big1=0.0, small1=0.0, drop1=100.0,
            rng_seed=(31, 37, 41, 43),
            raw_counts=[2, 2, 4, 4, 10, 10, 3, 3],
            tbl_strs=[s_short] * 8,
            linked=linked,
        ),
        # hist=0, big_hit=1, mode=2, small_hit=0, negative clamp on entry[0] and entry[1]
        _enter_case(
            hist=0, total=100, start=0, end=10, mode1=0, mode2=1,
            big1=100.0, small1=0.0, drop1=100.0,
            rng_seed=(47, 53, 59, 61),
            raw_counts=[1, 1, 2, 2, 2, 2, 20, 20],
            tbl_strs=[s_short, s_short, s_short, s_short, s_empty, s_short, s_near, s_full],
            linked=linked,
        ),
        # hist=0, big_hit=1, rate_t in (0, 1), mode=0, spawn_off & actor_pos varied
        _enter_case(
            hist=0, total=3, start=0, end=10, mode1=0, mode2=0,
            big1=100.0, small1=100.0, drop1=80.0,
            rng_seed=(67, 71, 73, 79),
            raw_counts=[5, 3, 2, 2, 1, 1, 4, 2],
            actor_pos=(-12.5, 0.0, 99.75),
            spawn_off=(0.5, -1.5, 2.25),
            offset_scale=(2.0, 0.5, -1.0),
            tbl_strs=[s_short] * 8,
            linked=linked,
        ),
    ]


def _calc_case(
    *,
    dbg_flag: int = 0,
    done_2c: bool = False,
    done_24: bool = False,
    flag_8be: int = 1,
    flag_8b0: int = 0,
    flag_8b1: int = 0,
    flag_8bc: int = 0,
    timer_word: int = 0,
    timer_byte: int = 0,
    timer_ready: int = 0,
    release_ret: int = 0,
    elapsed_f: float = 0.0,
    interval: int = 0,
    frame: int = 0,
    table_idx: int = 0,
    item_idx: int = 0,
    entry_count: int = 2,
    mode: int = 0,
    flag_112: int = 0,
    lang_idx: int = 0,
    entry_str: bytes = b"DropTableA\0",
    item_str: bytes = b"Item_A\0",
    pair_first: bytes = b"Other\0",
    pair_second: bytes = b"Other2\0",
    special_ok: int = 0,
    special_flag_out: int = 1,
    init_region_table: bool = False,
    alt_entry0_count: int | None = None,
    linked: bool = True,
) -> TraceCase:
    self_addr = HEAP + 0x0000
    actor_addr = HEAP + 0x2000
    sub39c_addr = HEAP + 0x2800
    table_mgr_addr = HEAP + 0x2C00
    vtbl_self = HEAP + 0x4000
    vtbl_str = HEAP + 0x4100
    p_interval = HEAP + 0x5000
    entry_buf = HEAP + 0x6000
    item_obj = HEAP + 0x6200
    item_buf = HEAP + 0x6240
    pair1_buf = HEAP + 0x6400
    pair2_buf = HEAP + 0x6480
    amiibo_mgr = HEAP + 0x7000
    gdt_mgr = HEAP + 0x7400
    gdt_sub = HEAP + 0x7500
    gdt_obj = HEAP + 0x7600

    patches = [
        TraceMemPatch(0x10463088, bytes([dbg_flag])),
        TraceMemPatch(0x104634AC, _be32(amiibo_mgr)),
        TraceMemPatch(0x1046D5B0, _be32(gdt_mgr)),
        TraceMemPatch(0x1054A598, bytes([0xFF, 0x80, 0x40, 0xFF])),
        TraceMemPatch(0x10549DD0, _bef32(1.0) + _bef32(2.0) + _bef32(3.0)),
        TraceMemPatch(0x10549DDC, _bef32(2.0) + _bef32(3.0) + _bef32(4.0)),
        TraceMemPatch(amiibo_mgr + 0xE0, _be32(lang_idx)),
        TraceMemPatch(gdt_mgr + 0x710, _be32(gdt_sub)),
        TraceMemPatch(gdt_mgr + 0x714, bytes([1])),
        TraceMemPatch(gdt_sub + 0x00, _be32(gdt_obj)),
        TraceMemPatch(self_addr + 0x00, _be32(actor_addr)),
        TraceMemPatch(self_addr + 0x0C, _be32(vtbl_self)),
        TraceMemPatch(self_addr + 0x10, _be32(p_interval)),
        TraceMemPatch(self_addr + 0x0F8, _be32(table_idx)),
        TraceMemPatch(self_addr + 0x0FC, _be32(item_idx)),
        TraceMemPatch(self_addr + 0x100, _be32(frame)),
        TraceMemPatch(self_addr + 0x10C, _be32(mode)),
        TraceMemPatch(self_addr + 0x112, bytes([flag_112])),
        TraceMemPatch(self_addr + 0x8A8, _be32(timer_word)),
        TraceMemPatch(self_addr + 0x8AC, bytes([timer_byte])),
        TraceMemPatch(self_addr + 0x8B0, bytes([flag_8b0])),
        TraceMemPatch(self_addr + 0x8B1, bytes([flag_8b1])),
        TraceMemPatch(self_addr + 0x8B4, _be32(0x1234)),
        TraceMemPatch(self_addr + 0x8B8, _bef32(elapsed_f)),
        TraceMemPatch(self_addr + 0x8BC, bytes([flag_8bc])),
        TraceMemPatch(self_addr + 0x8BD, bytes([0])),
        TraceMemPatch(self_addr + 0x8BE, bytes([flag_8be])),
        TraceMemPatch(p_interval, _be32(interval)),
        TraceMemPatch(actor_addr + 0x39C, _be32(sub39c_addr)),
        TraceMemPatch(sub39c_addr + 0xAC, _be32(table_mgr_addr)),
        TraceMemPatch(vtbl_self + 0x24, _be32(FN_RET_1 if done_24 else FN_RET_0)),
        TraceMemPatch(vtbl_self + 0x2C, _be32(FN_RET_1 if done_2c else FN_RET_0)),
        TraceMemPatch(vtbl_str + 0x1C, _be32(VTBL_STR_NOOP)),
        TraceMemPatch(entry_buf, entry_str),
        TraceMemPatch(item_buf, item_str),
        TraceMemPatch(item_obj, _be32(item_buf) + _be32(vtbl_str)),
        TraceMemPatch(pair1_buf, pair_first),
        TraceMemPatch(pair2_buf, pair_second),
    ]

    if not init_region_table:
        # Warm region key table to avoid mutating lock globals in most cases.
        table_vals = [
            0x00FFFFFF, 0x00010000, 0x00010001, 0x00010100, 0x00010101,
            0x00010201, 0x00010300, 0x00010500, 0x00010800, 0x00010700,
            0x00010600, 0x00014000, 0x00014100,
        ]
        patches.append(TraceMemPatch(0x10486860, _be32(1)))
        patches.append(TraceMemPatch(0x1048685C, _be32(1)))
        patches.append(TraceMemPatch(0x104896E0, _be32(len(table_vals))))
        patches.append(TraceMemPatch(0x104896E4, _be32(0x104896F8)))
        patches.append(TraceMemPatch(0x104896F8, b"".join(_be32(v) for v in table_vals)))

    for i in range(8):
        e_addr = self_addr + 0x98 + i * 0x0C
        ec = alt_entry0_count if (i == 0 and alt_entry0_count is not None) else entry_count
        patches.append(TraceMemPatch(e_addr, _be32(entry_buf) + _be32(vtbl_str) + _be32(ec)))

    for i in range(3):
        base = self_addr + 0x114 + i * 0x98
        f_buf = pair1_buf if i == 1 else HEAP + 0x6500 + i * 0x20
        s_buf = pair2_buf if i == 2 else HEAP + 0x6600 + i * 0x20
        if i != 1:
            patches.append(TraceMemPatch(f_buf, b"None1\0"))
        if i != 2:
            patches.append(TraceMemPatch(s_buf, b"None2\0"))
        patches.append(TraceMemPatch(base, _be32(f_buf) + _be32(vtbl_str)))
        patches.append(TraceMemPatch(base + 0x4C, _be32(s_buf) + _be32(vtbl_str)))

    calls: list[TraceCallMock] = []
    if dbg_flag and not linked:
        calls.append(TraceCallMock(target=0x03490C8C))
    # Timer alert check
    calls.append(TraceCallMock(target=0x0378C788, ret_r3=timer_ready))
    if timer_ready and flag_8b0 and not flag_8b1:
        calls.append(TraceCallMock(target=0x0359BD24))

    if not linked:
        calls.append(TraceCallMock(target=FN_RET_1 if done_2c else FN_RET_0, ret_r3=1 if done_2c else 0))
        if not done_2c:
            calls.append(TraceCallMock(target=FN_RET_1 if done_24 else FN_RET_0, ret_r3=1 if done_24 else 0))

    done = done_2c or done_24
    if done:
        if flag_8be:
            ready = False
            calls.append(TraceCallMock(target=0x0378C788, ret_r3=timer_ready))
            if timer_ready and (timer_word or timer_byte):
                calls.append(TraceCallMock(target=0x0378C980))
                calls.append(TraceCallMock(target=0x0379241C))
                ready = elapsed_f > 0.0  # threshold check driven by elapsed_f patch
            elif flag_8bc:
                calls.append(TraceCallMock(target=0x0379241C))
                ready = elapsed_f > 0.0
            if ready:
                calls.append(TraceCallMock(target=0x0348EC20, ret_r3=release_ret))
                if release_ret:
                    calls.append(TraceCallMock(target=0x0378A374))
    else:
        if item_idx < entry_count:
            need_timer_check = bool(timer_word or timer_byte)
            if need_timer_check:
                calls.append(TraceCallMock(target=0x0378C788, ret_r3=timer_ready))
            if not need_timer_check or timer_ready:
                fire = (frame == 0) if interval == 0 else ((frame % interval) == 0)
                if fire:
                    if need_timer_check:
                        calls.append(TraceCallMock(target=0x0378C980))
                    calls.append(TraceCallMock(target=0x0200BFCC))  # copy table_name
                    if table_idx >= 4 and mode in (0, 1, 2):
                        if not linked or len(entry_str.split(b"\0", 1)[0]) < 63:
                            calls.append(TraceCallMock(target=0x0200BFCC))  # append suffix
                    if mode == 2 and flag_112 and table_idx == 6 and item_idx == 0:
                        if init_region_table and not linked:
                            calls.extend([
                                TraceCallMock(target=0x030AC77C, ret_r3=HEAP + 0x7800),
                                TraceCallMock(target=0x030BB668),
                                TraceCallMock(target=0x030BB69C),
                            ])
                        if lang_idx in (7, 8, 9, 10):
                            from trace_io import TraceOutWrite

                            if not linked:
                                calls.extend([
                                    TraceCallMock(target=0x030B0CB8),
                                    TraceCallMock(target=0x022B4B28),
                                ])
                            calls.append(
                                TraceCallMock(
                                    target=0x0320FA14,
                                    ret_r3=special_ok,
                                    out_writes=[TraceOutWrite(mode=0, arg_idx=1, offset=0, data=bytes([special_flag_out]))],
                                )
                            )
                            if special_ok and special_flag_out == 0:
                                calls.append(TraceCallMock(target=0x022B1278))
                                return TraceCase(entry_addr=0x022B2744, gpr=[self_addr], mem_patches=patches, calls=calls)
                    calls.append(TraceCallMock(target=0x022AFCA4, ret_r3=item_obj))
                    calls.append(TraceCallMock(target=0x022B1278))
                    matched = (item_str == pair_first or item_str == pair_second)
                    if matched:
                        calls.append(TraceCallMock(target=0x022B1278))

    return TraceCase(entry_addr=0x022B2744, gpr=[self_addr], mem_patches=patches, calls=calls)


def _calc_cases(linked: bool = True) -> list[TraceCase]:
    s_short = b"DropTableA\0"
    s_empty = b"\0"
    s_near = b"A" * 58 + b"\0"
    s_full = b"B" * 63 + b"\0"
    s_over = b"C" * 70 + b"\0"
    def c(**kw: object) -> TraceCase:
        return _calc_case(linked=linked, **kw)  # type: ignore[arg-type]
    return [
        # Debug draw on + timer alert + done via vcall 0x2c + flag_8be=0
        c(dbg_flag=1, done_2c=True, flag_8be=0, timer_ready=1, flag_8b0=1, flag_8b1=0),
        # Done via vcall 0x24 + timer ready + release returns 0
        c(done_24=True, flag_8be=1, timer_word=1, timer_ready=1, elapsed_f=99.0, release_ret=0),
        # Done via vcall 0x2c + flag_8bc=1 + release returns 1
        c(done_2c=True, flag_8be=1, flag_8bc=1, elapsed_f=99.0, release_ret=1),
        # Done via vcall 0x2c + not ready yet
        c(done_2c=True, flag_8be=1, flag_8bc=0, timer_word=0, timer_byte=0),
        # item_idx >= entry_count advancing to next table and finishing at table_idx=7
        c(table_idx=2, item_idx=2, entry_count=2, alt_entry0_count=9),
        c(table_idx=7, item_idx=2, entry_count=2),
        c(table_idx=8, item_idx=0, frame=5, entry_count=1, alt_entry0_count=0),
        c(table_idx=9, item_idx=0, entry_count=1),
        # Timer wait early return
        c(timer_word=1, timer_ready=0),
        c(timer_byte=1, timer_ready=0),
        # Interval skip (0, non-zero, and upper-byte endianness check)
        c(interval=0, frame=1),
        c(interval=3, frame=2),
        c(interval=0x00000200, frame=0x00000200),
        c(interval=0x00020000, frame=0x00020000),
        c(interval=0x01020304, frame=0x01020303),
        # Interval fire with timer reset + table_idx < 4 + pair match first_str
        c(timer_byte=1, timer_ready=1, interval=3, frame=3, table_idx=1, item_str=b"Match1\0", pair_first=b"Match1\0"),
        # pair match second_str
        c(interval=0, frame=0, table_idx=2, item_str=b"Match2\0", pair_second=b"Match2\0"),
        # mode=0, 1, 2 suffix appends with short, empty, near-full, full strings
        c(table_idx=4, mode=0, entry_str=s_short),
        c(table_idx=4, mode=0, entry_str=s_empty),
        c(table_idx=4, mode=0, entry_str=s_near),
        c(table_idx=4, mode=0, entry_str=s_full),
        c(table_idx=5, mode=1, entry_str=s_short),
        c(table_idx=5, mode=1, entry_str=s_empty),
        c(table_idx=5, mode=1, entry_str=s_near),
        c(table_idx=5, mode=1, entry_str=s_full),
        c(table_idx=6, mode=2, entry_str=s_short),
        c(table_idx=6, mode=2, entry_str=s_empty),
        c(table_idx=6, mode=2, entry_str=s_near),
        c(table_idx=6, mode=2, entry_str=s_full),
        c(table_idx=6, mode=3, entry_str=s_over),
        # Special region lookup: cold table init + all 4 matching lang_idx + special spawn ok & fallback
        c(table_idx=6, item_idx=0, mode=2, flag_112=1, lang_idx=7, init_region_table=True, special_ok=1, special_flag_out=0),
        c(table_idx=6, item_idx=0, mode=2, flag_112=1, lang_idx=8, special_ok=1, special_flag_out=0),
        c(table_idx=6, item_idx=0, mode=2, flag_112=1, lang_idx=8, special_ok=1, special_flag_out=1),
        c(table_idx=6, item_idx=0, mode=2, flag_112=1, lang_idx=9, special_ok=0, special_flag_out=0),
        c(table_idx=6, item_idx=0, mode=2, flag_112=1, lang_idx=10, special_ok=1, special_flag_out=0),
        c(table_idx=6, item_idx=0, mode=2, flag_112=1, lang_idx=20),
    ]


def cases(linked: bool = True) -> list[TraceCase]:
    return [*_enter_cases(linked), *_calc_cases(linked)]
