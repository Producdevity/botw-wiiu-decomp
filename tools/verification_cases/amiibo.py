"""Synthetic differential inputs for ItemAmiiboCreateFromDropTable::enter_ and calc_."""

from __future__ import annotations

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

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


def _item_amiibo_root_enter_case(
    *,
    region_idx: int = 0,
    series_id: int = 0,
    src_str: bytes = b"Link_Amiibo\0",
    cold_region: bool = False,
    cold_subtype: bool = False,
    cold_series: bool = False,
    unknown_subtype: bool = False,
    moved_str: bytes | None = None,
    linked: bool = True,
) -> TraceCase:
    self_addr = HEAP + 0x0000
    mgr_addr = HEAP + 0x1000
    str_buf = HEAP + 0x2000
    vtbl_str = HEAP + 0x2100

    region_vals = [
        0x00FFFFFF, 0x00010000, 0x00010001, 0x00010100, 0x00010101,
        0x00010201, 0x00010300, 0x00010500, 0x00010800, 0x00010700,
        0x00010600, 0x00014000, 0x00014100,
    ]
    if unknown_subtype:
        region_vals[0] = 0x00099900
    subtype_vals = [65535, 256, 257, 258, 259, 261, 264, 263, 262, 320, 321]
    series_vals = [
        99999, 4, 22, 14, 23, 27, 591, 851, 852, 854, 856, 859,
        858, 857, 853, 860, 843, 844, 845, 846, 847, 848, 850,
    ]

    patches = [
        TraceMemPatch(0x104634AC, _be32(mgr_addr)),
        TraceMemPatch(mgr_addr + 0xE0, _be32(region_idx) + _be32(series_id)),
        TraceMemPatch(mgr_addr + 0x1C4, _be32(str_buf) + _be32(vtbl_str)),
        TraceMemPatch(vtbl_str + 0x1C, _be32(VTBL_STR_NOOP)),
        TraceMemPatch(str_buf, src_str),
        # Pre-mark static mutex helper initialized so follow=all skips internal init calls.
        TraceMemPatch(0x1049240C, _be32(1)),
    ]
    if not cold_region:
        tbl_addr = HEAP + 0x4000 if region_idx == len(region_vals) else 0x104896F8
        patches.extend([
            TraceMemPatch(0x10486860, _be32(1)),
            TraceMemPatch(0x1048685C, _be32(1)),
            TraceMemPatch(0x104896E0, _be32(len(region_vals))),
            TraceMemPatch(0x104896E4, _be32(tbl_addr)),
            TraceMemPatch(tbl_addr, b"".join(_be32(v) for v in region_vals) + _be32(0x00010300)),
        ])
    if not cold_subtype:
        patches.extend([
            TraceMemPatch(0x10486858, _be32(1)),
            TraceMemPatch(0x10486854, _be32(1)),
            TraceMemPatch(0x10489790, _be32(len(subtype_vals))),
            TraceMemPatch(0x10489794, _be32(0x10489798)),
            TraceMemPatch(0x10489798, b"".join(_be32(v) for v in subtype_vals)),
        ])
    if not cold_series:
        patches.extend([
            TraceMemPatch(0x10486868, _be32(1)),
            TraceMemPatch(0x10486864, _be32(1)),
            TraceMemPatch(0x1048972C, _be32(len(series_vals))),
            TraceMemPatch(0x10489730, _be32(0x10489734)),
            TraceMemPatch(0x10489734, b"".join(_be32(v) for v in series_vals)),
        ])

    r_key = region_vals[region_idx] if region_idx < len(region_vals) else region_vals[0]
    sub_key = (r_key >> 8) & 0xFFFF
    sub_val = sub_key if sub_key in subtype_vals else subtype_vals[0]

    calls: list[TraceCallMock] = []
    if not linked:
        calls.append(TraceCallMock(target=0x030B0FBC))
    if moved_str is not None:
        # The second termination check moves the string: the length comes from the new buffer,
        # the characters from the buffer that was read first.
        fn_assure = 0x037924F0
        patches.extend([
            TraceMemPatch(vtbl_str + 0x1C, _be32(fn_assure)),
            TraceMemPatch(str_buf + 0x80, moved_str),
        ])
        moved = TraceOutWrite(mode=0, arg_idx=0, offset=0, data=_be32(str_buf + 0x80))
        calls.extend([
            TraceCallMock(target=fn_assure),
            TraceCallMock(target=fn_assure, out_writes=[moved]),
        ])
    elif not linked:
        calls.extend([TraceCallMock(target=VTBL_STR_NOOP)] * 2)
    calls.append(TraceCallMock(target=0x04004FD0))
    if cold_region:
        if not linked:
            calls.append(TraceCallMock(target=0x030AC77C, ret_r3=HEAP + 0x3000))
        calls.extend([TraceCallMock(target=0x030BB668), TraceCallMock(target=0x030BB69C)])
    if cold_subtype:
        if not linked:
            calls.append(TraceCallMock(target=0x030AC77C, ret_r3=HEAP + 0x3000))
        calls.extend([TraceCallMock(target=0x030BB668), TraceCallMock(target=0x030BB69C)])
    if sub_val == 259:
        calls.append(TraceCallMock(target=0x037B8284))
    else:
        if sub_val == 256:
            if cold_series:
                if not linked:
                    calls.append(TraceCallMock(target=0x030AC77C, ret_r3=HEAP + 0x3000))
                calls.extend([TraceCallMock(target=0x030BB668), TraceCallMock(target=0x030BB69C)])
            if not linked:
                idx = series_id if series_id < len(series_vals) else 0
                calls.append(TraceCallMock(target=0x026D9F98, ret_r3=0x10489734 + idx * 4))
        calls.append(TraceCallMock(target=0x037B8284))
        if not linked:
            calls.append(TraceCallMock(target=0x026DA048))

    return TraceCase(
        entry_addr=0x026D8EBC,
        gpr=[self_addr, 0],
        mem_patches=patches,
        calls=calls,
    )


def _item_amiibo_root_enter_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _item_amiibo_root_enter_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        # All 3 tables cold + series -> Epona A (4)
        c(region_idx=1, series_id=1, cold_region=True, cold_subtype=True, cold_series=True),
        # Series -> Epona B (845), empty string
        c(region_idx=1, series_id=18, src_str=b"\0"),
        # Series -> DropTable (22), long string (> 48 chars truncation)
        c(region_idx=1, series_id=2, src_str=b"A" * 60 + b"\0"),
        # Series -> out of range (99 -> 99999)
        c(region_idx=1, series_id=99),
        # Wolf Link (region_idx=6 -> 0x010300 -> 259)
        c(region_idx=6, src_str=b"WolfLink\0"),
        # Non-series, non-wolf (region_idx=0 -> 65535)
        c(region_idx=0),
        # Region index == count boundary (kills < -> <= mutation using sentinel at index 13)
        c(region_idx=13),
        # Region index out of range -> fallback 0
        c(region_idx=40),
        # Unknown subtype key -> search miss fallback 0
        c(region_idx=0, unknown_subtype=True),
        # Subtype hit at last entry (region_idx=12 -> 0x014100 -> 321)
        c(region_idx=12),
        # String buffer replaced between the two reads of its pointer
        c(region_idx=0, moved_str=b"Moved\0"),
    ]


def _banana_mode_calc_case(
    *,
    child_finished: int = 0,
    child_failed: int = 0,
    is_banana_child: int = 1,
    flags74: int = 0,
    time_up: float = 0.0,
    timer_after_tick: float = 10.0,
    owner_flags64: int = 0,
    as_event_ret: int = 0,
    held_actor_ret: int = 1,
    link_idx: int = 0,
    resolve_ret: int = 0,
    rtti_pass: int = 1,
    is_valid_ret: int = 1,
    target_y: float = 10.0,
    actor_y: float = 10.0,
    fan_out_children: bool = False,
    walk_second_child: bool = False,
    init_rtti: bool = False,
    null_link_ptr: bool = False,
    linked: bool = True,
) -> TraceCase:
    self_addr = HEAP + 0x0000
    actor_addr = HEAP + 0x0400
    as_list_addr = HEAP + 0x0600
    owner_addr = HEAP + 0x0800
    vtbl_self = HEAP + 0x1000
    child_addr = HEAP + 0x1200
    vtbl_child = HEAP + 0x1400
    sub_child_addr = HEAP + 0x1600
    vtbl_sub_child = HEAP + 0x1800
    p_time_up = HEAP + 0x1A00
    found_actor = HEAP + 0x2000
    vtbl_found = HEAP + 0x2C00
    proc_ref = HEAP + 0x2400
    mtx_addr = found_actor + 0x1F8
    param_node = HEAP + 0x2800

    # Dummy link node inside param_pack for ActionBase::setDynamicParamImpl when unlinked.
    # For linked=True, mParams = nullptr so setAITreeVariableEntry returns cleanly.
    patches = [
        TraceMemPatch(self_addr + 0x00, _be32(actor_addr)),
        TraceMemPatch(self_addr + 0x0C, _be32(vtbl_self)),
        TraceMemPatch(self_addr + 0x34, bytes([1])),
        TraceMemPatch(self_addr + 0x38, _be32(0)),
        TraceMemPatch(self_addr + 0x3C, _be32(0)),
        TraceMemPatch(self_addr + 0x54, _be32(p_time_up)),
        TraceMemPatch(self_addr + 0x5C, _bef32(timer_after_tick)),
        TraceMemPatch(self_addr + 0x74, struct.pack(">H", flags74 & 0xFFFF)),
        TraceMemPatch(p_time_up, _bef32(time_up)),
        TraceMemPatch(actor_addr + 0x214, _bef32(actor_y)),
        TraceMemPatch(actor_addr + 0x394, _be32(as_list_addr)),
        TraceMemPatch(owner_addr + 0x18, _be32(HEAP + 0x3000) + _bes32(link_idx) + bytes([0])),
        TraceMemPatch(owner_addr + 0x64, _be32(owner_flags64)),
        # vtbl_self: getCurrentChild (offset 0xD4 = slot 25)
        TraceMemPatch(vtbl_self + 0xD4, _be32(0x029EDCD0 if False else 0x027FE888)),
        # Use child_addr via simple stub returning r3=child_addr? No, mock indirect calls via vtbl.
        TraceMemPatch(vtbl_child + 0x24, _be32(FN_RET_1 if child_failed else FN_RET_0)),
        TraceMemPatch(vtbl_child + 0x2C, _be32(FN_RET_1 if child_finished else FN_RET_0)),
        TraceMemPatch(child_addr + 0x04, _be32(0)),
        TraceMemPatch(child_addr + 0x0B, bytes([0x80 if fan_out_children else (0x10 if walk_second_child else 0x00)])),
        TraceMemPatch(child_addr + 0x0C, _be32(vtbl_child)),
        TraceMemPatch(vtbl_child + 0xC4, _be32(FN_RET_1)),  # getNumChildren = 1
        TraceMemPatch(vtbl_child + 0xF4, _be32(0x030E0414)),  # placeholder overridden by mock
        TraceMemPatch(vtbl_child + 0xD4, _be32(0x029EDCDC)),  # getCurrentChild = 0
        TraceMemPatch(sub_child_addr + 0x04, _be32(0)),
        TraceMemPatch(sub_child_addr + 0x0B, bytes([0x00])),
        TraceMemPatch(sub_child_addr + 0x0C, _be32(vtbl_sub_child)),
        TraceMemPatch(found_actor + 0xE8, _be32(vtbl_found)),
        TraceMemPatch(vtbl_found + 0x0C, _be32(FN_RET_1 if rtti_pass else FN_RET_0)),
        TraceMemPatch(mtx_addr + 0x0C, _bef32(1.0)),
        TraceMemPatch(mtx_addr + 0x1C, _bef32(target_y)),
        TraceMemPatch(mtx_addr + 0x2C, _bef32(3.0)),
        TraceMemPatch(0x10485CD8, _be32(0 if init_rtti else 1)),
        TraceMemPatch(0x10485CDC, _be32(0 if init_rtti else 0x1013BBC8)),
    ]

    # Point vtbl_self + 0xD4 to an un-exported sentinel so mock returns child_addr deterministically.
    FN_GET_CHILD_SENTINEL = 0x037924F0
    FN_GET_CHILD_IDX_SENTINEL = 0x03792500
    FN_GET_SUB_SENTINEL = 0x03792510
    patches.append(TraceMemPatch(vtbl_self + 0xD4, _be32(FN_GET_CHILD_SENTINEL)))
    patches.append(TraceMemPatch(vtbl_child + 0xF4, _be32(FN_GET_CHILD_IDX_SENTINEL)))
    if walk_second_child:
        patches.append(TraceMemPatch(vtbl_child + 0xD4, _be32(FN_GET_SUB_SENTINEL)))

    # Set actor_link.ptr_at_4 via out_write on kActorRefConstructAddr (0x031F9DC0).
    calls: list[TraceCallMock] = [
        TraceCallMock(target=FN_GET_CHILD_SENTINEL, ret_r3=child_addr),
    ]
    if not linked:
        calls.append(TraceCallMock(target=FN_RET_1 if child_finished else FN_RET_0, ret_r3=child_finished))
        if not child_finished:
            calls.append(TraceCallMock(target=FN_RET_1 if child_failed else FN_RET_0, ret_r3=child_failed))

    done = bool(child_finished or child_failed)
    if done:
        calls.append(TraceCallMock(target=0x037B82E8, ret_r3=is_banana_child))
        if is_banana_child and (flags74 & 2) == 0:
            calls.append(TraceCallMock(target=0x037B8284))
        elif not linked:
            calls.append(TraceCallMock(target=0x030EA2CC))
        return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)

    calls.append(TraceCallMock(target=0x037B82E8, ret_r3=is_banana_child))
    if not is_banana_child:
        if (flags74 & 8) == 0:
            calls.append(TraceCallMock(target=0x04005140))
            calls.append(TraceCallMock(target=0x02B38984))
        return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)

    if time_up > 0.0:
        calls.append(TraceCallMock(target=0x037924B4))
        if timer_after_tick <= 1.1920928955078125e-07 and (flags74 & 1) == 0:
            calls.append(TraceCallMock(target=0x037B8284))

    if (flags74 & 2) == 0 and (flags74 & 4) != 0:
        calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr))
        if (owner_flags64 & 0x100) == 0:
            calls.append(TraceCallMock(target=0x0280D4C4))
            calls.append(TraceCallMock(target=0x037B8284))
            return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)

    calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr))
    if (owner_flags64 & 0x80) == 0:
        if (flags74 & 2) == 0 and (flags74 & 1) == 0:
            calls.append(TraceCallMock(target=0x037B8284))
        else:
            calls.append(TraceCallMock(target=0x0370F324, ret_r3=as_event_ret))
            if as_event_ret:
                calls.append(TraceCallMock(target=0x04005140))
                calls.append(TraceCallMock(target=0x02B38984))
                calls.append(TraceCallMock(target=0x0280D584))
    else:
        calls.append(TraceCallMock(target=0x0370F324, ret_r3=as_event_ret))
        if as_event_ret:
            calls.append(TraceCallMock(target=0x04005140))
            calls.append(TraceCallMock(target=0x02B38984))
        elif (flags74 & 1) != 0 and (flags74 & 2) == 0:
            calls.append(TraceCallMock(target=0x0378AF4C, ret_r3=held_actor_ret))
            if not held_actor_ret:
                calls.append(TraceCallMock(target=0x037B8284))
                return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)

    calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr))
    if link_idx == -1:
        calls.append(TraceCallMock(target=0x031F9DC0, ret_r3=0))
        if not linked:
            calls.append(TraceCallMock(target=0x031F9D70))
        return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)

    calls.append(TraceCallMock(target=0x0378D87C, ret_r3=proc_ref))
    calls.append(TraceCallMock(target=0x0378D8DC, ret_r3=found_actor if resolve_ret else 0))
    resolved_ok = False
    if resolve_ret:
        if not linked:
            calls.append(TraceCallMock(target=FN_RET_1 if rtti_pass else FN_RET_0, ret_r3=rtti_pass))
        if rtti_pass:
            resolved_ok = True
            ptr_val = 0 if null_link_ptr else found_actor
            calls.append(
                TraceCallMock(
                    target=0x031F9DC0,
                    ret_r3=found_actor,
                    out_writes=[TraceOutWrite(mode=0, arg_idx=0, offset=4, data=_be32(ptr_val))],
                )
            )
        else:
            calls.append(TraceCallMock(target=0x031F9DC0, ret_r3=0))
    calls.append(TraceCallMock(target=0x030BB69C))
    if not resolved_ok or null_link_ptr:
        if not linked:
            calls.append(TraceCallMock(target=0x031F9D70))
        return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)

    if not linked:
        # The linked 0x030E3A9C makes no mocked call and returns the matrix in the actor.
        calls.append(TraceCallMock(target=0x030E3A9C, ret_r3=mtx_addr))
    calls.append(TraceCallMock(target=0x030E46B0, ret_r3=is_valid_ret))
    if is_valid_ret or abs(target_y - actor_y) > 2.5:
        calls.append(TraceCallMock(target=0x037B8284))
        if not linked:
            calls.append(TraceCallMock(target=0x031F9D70))
        return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)

    # TargetPos
    calls.append(TraceCallMock(target=FN_GET_CHILD_SENTINEL, ret_r3=child_addr))
    if fan_out_children:
        if not linked:
            calls.append(TraceCallMock(target=FN_RET_1, ret_r3=1))
        calls.append(TraceCallMock(target=FN_GET_CHILD_IDX_SENTINEL, ret_r3=sub_child_addr))
        if not linked:
            calls.append(TraceCallMock(target=0x0280E3A0))
        else:
            calls.append(TraceCallMock(target=0x030E9720, ret_r3=0))
    else:
        pos_target = 0x030E9720 if linked else 0x0280E1E8
        calls.append(TraceCallMock(target=pos_target, ret_r3=0))
        if walk_second_child:
            calls.append(TraceCallMock(target=FN_GET_SUB_SENTINEL, ret_r3=sub_child_addr))
            calls.append(TraceCallMock(target=pos_target, ret_r3=0))

    # TargetActor
    calls.append(TraceCallMock(target=FN_GET_CHILD_SENTINEL, ret_r3=child_addr))
    calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr))
    if fan_out_children:
        if not linked:
            calls.append(TraceCallMock(target=FN_RET_1, ret_r3=1))
        calls.append(TraceCallMock(target=FN_GET_CHILD_IDX_SENTINEL, ret_r3=sub_child_addr))
        if not linked:
            calls.append(TraceCallMock(target=0x0280E4EC))
        else:
            calls.append(TraceCallMock(target=0x030EC3D8))
    else:
        calls.append(TraceCallMock(target=0x030EC3D8))
        if walk_second_child:
            calls.append(TraceCallMock(target=FN_GET_SUB_SENTINEL, ret_r3=sub_child_addr))
            calls.append(TraceCallMock(target=0x030EC3D8))

    if not linked:
        calls.append(TraceCallMock(target=0x031F9D70))

    return TraceCase(entry_addr=0x0280D63C, gpr=[self_addr], mem_patches=patches, calls=calls)


def _banana_mode_calc_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _banana_mode_calc_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        # Finished, banana child, not yet released -> change to release
        c(child_finished=1, is_banana_child=1, flags74=0),
        # Finished, banana child, already released -> setFinished
        c(child_finished=1, is_banana_child=1, flags74=2),
        # Failed, not banana child -> setFinished
        c(child_failed=1, is_banana_child=0, flags74=0),
        # Running, not banana child, notify done (bit 3 clear)
        c(is_banana_child=0, flags74=0),
        # Running, not banana child, already notified (bit 3 set)
        c(is_banana_child=0, flags74=8),
        # Timer expires with bit 0 clear -> change to release, plus link_idx=-1
        c(time_up=60.0, timer_after_tick=0.0, flags74=0, link_idx=-1),
        # Timer active > eps, ack received & owner 0x100 flag clear -> release & return
        c(time_up=60.0, timer_after_tick=30.0, flags74=4, owner_flags64=0),
        # owner 0x80 clear, bit 1 clear, bit 0 clear -> change to release, resolve fail
        c(owner_flags64=0, flags74=0, resolve_ret=0),
        # owner 0x80 clear, bit 1 set, AS event 67 returns 1 -> heal & notify, RTTI fail
        c(owner_flags64=0, flags74=2, as_event_ret=1, resolve_ret=1, rtti_pass=0),
        # owner 0x80 clear, bit 1 set, AS event 67 returns 0, is_valid=0, height diff > 2.5 -> release
        c(owner_flags64=0, flags74=2, as_event_ret=0, resolve_ret=1, rtti_pass=1, is_valid_ret=0, target_y=20.0, actor_y=10.0),
        # owner 0x80 set, AS event 69 returns 1 -> set bit 0, full normal dynamic params (is_valid=0, |dy|<=2.5)
        c(owner_flags64=0x80, as_event_ret=1, resolve_ret=1, rtti_pass=1, is_valid_ret=0, target_y=11.0, actor_y=10.0),
        # owner 0x80 set, AS event 69 returns 0, bit 0 set, held == 0 -> release & return
        c(owner_flags64=0x80, as_event_ret=0, flags74=1, held_actor_ret=0),
        # owner 0x80 set, AS event 69 returns 0, bit 0 set, held != 0, fan-out children!
        c(owner_flags64=0x80, as_event_ret=0, flags74=1, held_actor_ret=1, resolve_ret=1, rtti_pass=1, is_valid_ret=0, fan_out_children=True),
        # Timer active, ack received & owner 0x100 set (does NOT cancel) -> eat path
        c(time_up=60.0, timer_after_tick=30.0, flags74=4, owner_flags64=0x180, as_event_ret=0, resolve_ret=0),
        # owner 0x80 clear, bit 1 clear, bit 0 set (already eating -> AS event 67)
        c(owner_flags64=0, flags74=1, as_event_ret=1, resolve_ret=1, rtti_pass=1, init_rtti=True, null_link_ptr=True),
        # Timer expires with bit 0 set (skip timer release), walk second child in setDynamicParamImpl
        c(time_up=60.0, timer_after_tick=0.0, flags74=1, owner_flags64=0x80, as_event_ret=0, held_actor_ret=1, resolve_ret=1, rtti_pass=1, is_valid_ret=0, target_y=11.0, actor_y=10.0, walk_second_child=True),
        # is_valid=1 with small |dy| -> still releases!
        c(owner_flags64=0x80, as_event_ret=0, resolve_ret=1, rtti_pass=1, is_valid_ret=1, target_y=10.0, actor_y=10.0),
        # Finished, not banana child -> setFinished
        c(child_finished=1, is_banana_child=0, flags74=0),
    ]


def _banana_mode_enter_case(
    *,
    link_valid: int = 1,
    link_idx: int = 0,
    resolve_ret: int = 1,
    rtti_pass: int = 1,
    owner_nonnull: int = 1,
    sender_ok: int = 1,
    time_up: float = 60.0,
    linked: bool = True,
) -> TraceCase:
    self_addr = 0x88040000
    owner_addr = 0x88041000
    resolved_addr = 0x88042000
    resolved_vt = 0x88042200
    lock_addr = 0x88042400
    mtx_addr = 0x88042600
    sender_id_addr = 0x88042800
    time_up_addr = 0x88042A00
    fn_rtti = 0x02000810

    patches = [
        TraceMemPatch(0x10485CD8, _be32(1)),
        TraceMemPatch(0x10485CDC, _be32(0x1013BBC8)),
        TraceMemPatch(0x1013BC18, _bef32(0.0)),
        TraceMemPatch(self_addr + 0x0B, b"\x00"),
        TraceMemPatch(self_addr + 0x38, _be32(0)),
        TraceMemPatch(self_addr + 0x3C, _be32(0)),
        TraceMemPatch(self_addr + 0x54, _be32(time_up_addr)),
        TraceMemPatch(time_up_addr, _bef32(time_up)),
        TraceMemPatch(owner_addr + 0x18, _be32(0x88041100)),
        TraceMemPatch(owner_addr + 0x1C, _be32(link_idx)),
        TraceMemPatch(resolved_addr + 0xE8, _be32(resolved_vt)),
        TraceMemPatch(resolved_vt + 0x0C, _be32(fn_rtti)),
        TraceMemPatch(
            mtx_addr,
            struct.pack(">12f", 1.0, 0.0, 0.0, 1.5, 0.0, 1.0, 0.0, 2.5, 0.0, 0.0, 1.0, 3.5),
        ),
        TraceMemPatch(sender_id_addr, struct.pack(">4I", 11, 22, 33, 44)),
    ]

    calls: list[TraceCallMock] = [
        TraceCallMock(target=0x027FE888, ret_r3=owner_addr),
        TraceCallMock(target=0x0378DA88, ret_r3=link_valid),
    ]
    if link_valid:
        calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr))
        if link_idx == -1:
            calls.append(TraceCallMock(target=0x031F9DC0))
        else:
            calls.append(TraceCallMock(target=0x0378D87C, ret_r3=lock_addr))
            calls.append(TraceCallMock(target=0x0378D8DC, ret_r3=resolved_addr if resolve_ret else 0))
            if resolve_ret:
                calls.append(TraceCallMock(target=fn_rtti, ret_r3=rtti_pass))
                calls.append(TraceCallMock(target=0x031F9DC0))
            calls.append(TraceCallMock(target=0x030BB69C))
        calls.append(TraceCallMock(target=0x030E3A9C, ret_r3=mtx_addr))
        calls.append(TraceCallMock(target=0x031F9D20 if linked else 0x031F9D70))

    if not linked:
        calls.append(TraceCallMock(target=0x0420CBD8))
    calls.append(TraceCallMock(target=0x030EC7DC))
    calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr))
    calls.append(TraceCallMock(target=0x030EC8D0))
    calls.append(TraceCallMock(target=0x037B8284))

    calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr if owner_nonnull else 0))
    if owner_nonnull:
        calls.append(TraceCallMock(target=0x027FE888, ret_r3=owner_addr))
        calls.append(TraceCallMock(target=0x02B480A8, ret_r3=sender_ok))
        if sender_ok:
            calls.append(TraceCallMock(target=0x030E0414, ret_r3=sender_id_addr))

    calls.append(TraceCallMock(target=0x04005140))
    calls.append(TraceCallMock(target=0x031F9D20 if linked else 0x031F9D70))
    if linked:
        calls.extend([TraceCallMock(target=0x0378DA14)] * 32)
    else:
        calls.append(TraceCallMock(target=0x0420CD64))

    return TraceCase(entry_addr=0x0280D1AC, gpr=[self_addr, 0], mem_patches=patches, calls=calls)


def _banana_mode_enter_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _banana_mode_enter_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        c(link_valid=0, owner_nonnull=0, time_up=0.0),
        c(link_valid=1, link_idx=-1, owner_nonnull=1, sender_ok=0, time_up=60.0),
        c(link_valid=1, link_idx=0, resolve_ret=0, owner_nonnull=1, sender_ok=1, time_up=30.0),
        c(link_valid=1, link_idx=0, resolve_ret=1, rtti_pass=0, owner_nonnull=1, sender_ok=1),
        c(link_valid=1, link_idx=0, resolve_ret=1, rtti_pass=1, owner_nonnull=1, sender_ok=1),
    ]


def _banana_mode_leave_cases(linked: bool) -> list[TraceCase]:
    self_addr = 0x88040000
    ret_flag_addr = 0x88040400
    patches = [
        TraceMemPatch(self_addr + 0x38, _be32(2)),
        TraceMemPatch(self_addr + 0x3C, _be32(0)),
        TraceMemPatch(self_addr + 0x58, _be32(ret_flag_addr)),
        TraceMemPatch(ret_flag_addr, b"\x00"),
    ]
    calls: list[TraceCallMock] = []
    if not linked:
        calls.append(TraceCallMock(target=0x027FEA38))
    calls.extend(
        [
            TraceCallMock(target=0x04005140),
            TraceCallMock(target=0x02B38984),
            TraceCallMock(target=0x0280D4C4),
        ]
    )
    return [TraceCase(entry_addr=0x0280DFD8, gpr=[self_addr], mem_patches=patches, calls=calls)]


def cases(linked: bool = True) -> list[TraceCase]:
    return [
        *_enter_cases(linked),
        *_calc_cases(linked),
        *_item_amiibo_root_enter_cases(linked),
        *_banana_mode_enter_cases(linked),
        *_banana_mode_calc_cases(linked),
        *_banana_mode_leave_cases(linked),
    ]
