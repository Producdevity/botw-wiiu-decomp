"""Synthetic trace cases for PlayerSideStep, PlayerHangWallCatch, PlayerStepMove, and PlayerDiveMove."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

SIDE_STEP_ENTER = 0x02CD0398
SIDE_STEP_CALC = 0x02CD0AB0
HANG_WALL_ENTER = 0x02C95900
HANG_WALL_CALC = 0x02C95AA8
STEP_MOVE_CALC = 0x02CDD154
DIVE_MOVE_CALC = 0x02C85DE4

ACTION = 0x88001000
PLAYER = 0x88002000
INPUT = 0x88003000
PHYS = 0x88003800
PHYS_SUB = 0x88003C00
ANIM = 0x88004000
FILTER = 0x88004400
LIST = 0x88004800
ENTRIES = 0x88004C00
ENTRY_A = 0x88005000
ENTRY_B = 0x88005080
ENTRY_C = 0x88005100
ENTRY_D = 0x88005180
BODY_A = 0x88005400
BODY_B = 0x88005480
BODY_C = 0x88005500
PARAMS = 0x88005800
TARGET = 0x88005C00
STR_BUF = 0x88006000
STR_DATA = 0x88006100
STR_BUF_2 = 0x88006200
STR_DATA_2 = 0x88006300
PLAYER_VTABLE = 0x88007000
ACTION_VTABLE = 0x88007800
QUERY_VTABLE = 0x88007C00
STR_VTABLE = 0x88008000
LOCK_MGR = 0x88008400
TARGET_MTX = 0x88008800
SUB_OBJ = 0x88008C00
SUB_VTABLE = 0x88008E00

SAFE_STRING_VTBL = 0x10263910
ANGLE_SCALE_ADDR = 0x1058039C
ANGLE_MASK_ADDR = 0x1031C9F4
ZERO_VEC_ADDR = 0x10549DD0
LOCK_MGR_GLOBAL = 0x1046CE48

# Second copies of the objects, which replace the first ones during a call, so that values that are
# read again after the call are told apart from values that were read before it.
PLAYER2 = 0x8800A000
TARGET2 = 0x8800C000
PARAMS2 = 0x8800C400
ANIM2 = 0x8800C800
LIST2 = 0x8800CC00
LIST3 = 0x8800CC40
INPUT2 = 0x8800D000

# Values on the stack are only compared by the oracle if their bytes are a printable string.
ANGLE_TEXT = 0x41424300
CAST_POS_X, CAST_POS_Y, CAST_POS_Z = 0x4147D1E0, 0x4877451B, 0x41439933
VEL_TEXT_X, VEL_TEXT_Y, VEL_TEXT_Z = 0x43E7ED2E, 0x43E153E1, 0x43C1628F

# setFinished and setFailed are never mocked: they are a part of the library for the mutation tests.


def _words(addr, *vals):
    return TraceMemPatch(addr, struct.pack(f">{len(vals)}I", *vals))


def _floats(addr, *vals):
    return TraceMemPatch(addr, struct.pack(f">{len(vals)}f", *vals))


def _bytes(addr, data):
    return TraceMemPatch(addr, data)


def _set_word(addr, *vals):
    """A change that a mocked call makes, to compare what is read again after the call."""
    return TraceOutWrite(1, 0, addr, struct.pack(f">{len(vals)}I", *vals))


def _write_arg(arg, offset, *vals):
    """Words that a mocked call writes to one of its arguments."""
    return TraceOutWrite(0, arg, offset, struct.pack(f">{len(vals)}I", *vals))


def _side_step_enter_cases(linked):
    params = [
        _floats(PARAMS + 0x00, 4.0),  # SpeedF
        _floats(PARAMS + 0x04, 2.5),  # Height
        _floats(PARAMS + 0x08, 6.0),  # FSpeedF
        _floats(PARAMS + 0x0C, 3.0),  # FHeight
        _floats(PARAMS + 0x10, 1.5),  # UHeight
        _floats(PARAMS + 0x14, 0.5),  # NoDamageTime
        _floats(PARAMS + 0x18, 0.25),  # JustAvoidTime
        _floats(PARAMS + 0x1C, 1.25),  # ForceSlowTime
        _floats(PARAMS + 0x20, 0.75),  # MySlowStartFrame
    ]
    action_base = [
        _words(
            ACTION,
            PLAYER,
            0,
            0,
            ACTION_VTABLE,
            0,
            PARAMS + 0x00,
            PARAMS + 0x04,
            PARAMS + 0x08,
            PARAMS + 0x0C,
            PARAMS + 0x10,
            PARAMS + 0x14,
            PARAMS + 0x18,
            PARAMS + 0x1C,
            PARAMS + 0x20,
        ),
    ]
    globals_patch = [
        _floats(ANGLE_SCALE_ADDR, 0.001),
        _words(ANGLE_MASK_ADDR, 0xFFFFFFFF),
        _words(STR_VTABLE + 0x1C, 0x04F0001C),
        _words(PLAYER_VTABLE + 0x63C, 0x04F0063C),
        _words(SAFE_STRING_VTBL + 0x1C, 0x04F0001C),
    ]

    scenarios = [
        # (mode, phys, saved_flag, val_1ac4, flag_840, flag_901, stick_x, stick_y, da1f18, cur_anim)
        (0, 0, 0, 0.0, 0x0, 0, 0.0, 0.0, 0, b"Wait\x00"),
        (0, PHYS, 0, 0.0, 0x0, 0, 0.0, 0.0, 1, b"HorseCall\x00"),
        (0, PHYS, 0, 0.25, 0x100, 1, 0.6, 0.8, 0, b"CallComeon\x00"),
        (0, PHYS, 1, 0.0, 0x100, 0, 1.0, 0.0, 1, b"CallStay\x00"),
        (2, PHYS, 0, 0.0, 0x100, 1, 0.0, 1.0, 0, b"Run\x00"),
        (3, PHYS, 0, 0.0, 0x0, 1, -0.5, 0.5, 1, b"Idle\x00"),
        (1, PHYS, 0, 0.0, 0x100, 1, 0.25, -0.75, 0, b"Step\x00"),
    ]

    for (
        mode,
        phys,
        saved_flag,
        val_1ac4,
        flag_840,
        flag_901,
        stick_x,
        stick_y,
        da1f18,
        cur_anim,
    ) in scenarios:
        # Set bit 23 in mFlags8e4 so calcPlayerMoveSpeedScale returns 1.0f cleanly when linked.
        flag_8e4 = 0x00800000 | (0x2 if saved_flag else 0)
        patches = (
            action_base
            + params
            + globals_patch
            + [
                _words(PLAYER + 0xE8, PLAYER_VTABLE),
                _words(PLAYER + 0xFC, 0),
                _words(PLAYER + 0x394, ANIM),
                _words(PLAYER + 0x4FC, 0),
                _words(PLAYER + 0x83C, 0x300),
                _words(PLAYER + 0x840, flag_840),
                _words(PLAYER + 0x854, 0),
                _words(PLAYER + 0x8DC, 0),
                _words(PLAYER + 0x8E0, 0),
                _words(PLAYER + 0x8E4, flag_8e4),
                _bytes(PLAYER + 0x901, bytes([flag_901])),
                _bytes(PLAYER + 0x90C, bytes([mode])),
                _words(PLAYER + 0x1298, INPUT),
                _words(PLAYER + 0x12EC, 0x10000000),
                _floats(PLAYER + 0x1AC4, val_1ac4),
                _floats(INPUT + 0x11C, stick_x, stick_y),
                _words(STR_BUF, STR_DATA, STR_VTABLE),
                _bytes(STR_DATA, cur_anim),
            ]
        )

        calls = []
        if not linked:
            calls.append(TraceCallMock(0x02C64378, 0))
        else:
            calls.append(TraceCallMock(0x04004FD8, 0))
            calls.append(TraceCallMock(0x02D5A5A4, 0))
        calls.append(TraceCallMock(0x02DA1F18, da1f18))
        if not linked:
            calls.append(TraceCallMock(0x02D5A5D8, 0, out_writes=[_write_arg(1, 0, 0x20000000)]))
        calls.append(TraceCallMock(0x037966A8, phys))
        if phys:
            calls.append(TraceCallMock(0x0344A3E8, 0))
            if not linked:
                calls.append(TraceCallMock(0x02D5FE98, ret_f1=1.5))
                calls.append(TraceCallMock(0x0344E840, 0))
        calls.extend(
            [
                TraceCallMock(0x037CD5AC, 45),
                TraceCallMock(0x03713060, 0),
                TraceCallMock(0x037130A8, 0),
                TraceCallMock(0x02D4AD40, 0),
            ]
        )
        matched = False
        for target_name in (b"HorseCall\x00", b"CallComeon\x00", b"CallStay\x00"):
            calls.append(TraceCallMock(0x0370E458, STR_BUF))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            if cur_anim == target_name:
                matched = True
                break
        if matched:
            if not linked:
                calls.append(TraceCallMock(0x02D4B3D4, 0))
            else:
                calls.append(TraceCallMock(0x03712D8C, 0))

        yield TraceCase(
            SIDE_STEP_ENTER,
            [ACTION, 0],
            mem_patches=patches,
            calls=calls,
        )

    if linked:
        return

    # The actor and the values of the parameters are read again after the calls, but the pointers to
    # the heights are read before the scale. The angle is negative, and the stick and the speeds
    # have unusual values.
    nan = float("nan")
    for mode, val_1ac4, stick_x, stick_y, anim_name in (
        (0, 0.25, nan, 1.0, b"CallStay\x00"),
        (0, 0.0, float("inf"), 1.0, b"HorseCal\x00"),
        (0, nan, 1e-30, 1e-30, b"HorseCalls\x00"),
        (0, 0.05000000074505806, 1.0, 1.0, b"HorseCall\x00"),
        (1, 0.0, 3.0, -4.0, b"CallStay\x00"),
        (2, 0.0, -0.3, 0.7, b"CallComeon\x00"),
        (3, 0.0, 5.0, 12.0, b"\x00"),
    ):
        patches = action_base + params + globals_patch
        for i, player in enumerate((PLAYER, PLAYER2)):
            patches = patches + [
                _words(player + 0xE8, PLAYER_VTABLE),
                _words(player + 0x394, ANIM2 if i else ANIM),
                _words(player + 0x83C, 0xFFFFFFFF),
                _words(player + 0x840, 0x100),
                _bytes(player + 0x90C, bytes([mode])),
                _words(player + 0x1298, INPUT2 if i else INPUT),
                _words(player + 0x12EC, 0x10000000 * (i + 1)),
                _floats(player + 0x1AC4, val_1ac4),
                _words(player + 0x1AE4, 0x11111111 * (i + 1)),
            ]
        patches += [
            _words(PLAYER + 0x8E4, 0x2 if val_1ac4 != val_1ac4 else 0xFFFFFFFD),
            _floats(INPUT + 0x11C, 9.0, 9.0),
            _floats(INPUT2 + 0x11C, stick_x, stick_y),
            _words(STR_BUF, STR_DATA, STR_VTABLE),
            _bytes(STR_DATA, anim_name),
            _words(ANGLE_MASK_ADDR, 0xFFFF0000),
            # Signalling NaN, which has to be copied as it is.
            _words(PARAMS + 0x08, 0x7FA00001),
            _floats(PARAMS2, 7.0, 8.0, 9.0),
        ]
        to_2, to_1 = _set_word(ACTION, PLAYER2), _set_word(ACTION, PLAYER)
        # The same pointers, but with new values behind them.
        heights = _set_word(PARAMS + 0x04, 0x3FC00000)
        heights_f = _set_word(PARAMS + 0x0C, 0x40500000, 0x40900000)
        pointers = _set_word(ACTION + 0x18, PARAMS2, PARAMS + 0x08, PARAMS2 + 4, PARAMS2 + 8)
        speed = _set_word(PARAMS, 0x7FA00002)
        calls = [
            TraceCallMock(0x02C64378, out_writes=[to_2]),
            TraceCallMock(0x02DA1F18, 1, out_writes=[to_1]),
            TraceCallMock(0x02D5A5D8, out_writes=[_write_arg(1, 0, 0x20008000), to_2]),
            TraceCallMock(0x037966A8, PHYS, out_writes=[to_1]),
            TraceCallMock(0x0344A3E8, out_writes=[to_2]),
            TraceCallMock(0x02D5FE98, ret_f1=1.5, out_writes=[heights, heights_f, pointers, to_1]),
            TraceCallMock(0x0344E840, out_writes=[speed, to_2]),
            TraceCallMock(0x037CD5AC, 0xFFFFFFD3, out_writes=[to_1]),
            TraceCallMock(0x03713060, out_writes=[to_2]),
            TraceCallMock(0x037130A8, out_writes=[to_1]),
            TraceCallMock(0x02D4AD40, out_writes=[to_2]),
        ]
        for name in (b"HorseCall\x00", b"CallComeon\x00", b"CallStay\x00"):
            # The animation controller of the actor that was read before the first comparison.
            calls.append(TraceCallMock(0x0370E458, STR_BUF, out_writes=[to_1]))
            calls.extend([TraceCallMock(0x04F0001C)] * 3)
            if name == anim_name:
                calls.append(TraceCallMock(0x02D4B3D4, out_writes=[to_2]))
                break
        yield TraceCase(SIDE_STEP_ENTER, [ACTION, 0], mem_patches=patches, calls=calls)


def _side_step_calc_cases(linked):
    def make_case(
        timer_12fc,
        timer_179c,
        lock_on,
        pos_x,
        pos_y,
        pos_z,
        tx,
        tz,
        height_1b80,
        actor_name,
        target_name,
        flag_83c,
    ):
        patches = [
            _words(ACTION, PLAYER, 0, 0, ACTION_VTABLE),
            _words(LOCK_MGR_GLOBAL, LOCK_MGR),
            _words(ANGLE_MASK_ADDR, 0xFFFFFFFF),
            _words(ZERO_VEC_ADDR, 0, 0, 0),
            _words(PLAYER + 0xE8, PLAYER_VTABLE),
            _words(PLAYER_VTABLE + 0x3FC, 0x04F303FC),
            _words(PLAYER_VTABLE + 0x594, 0x04F30594),
            _words(PLAYER_VTABLE + 0x59C, 0x04F3059C),
            _words(PLAYER_VTABLE + 0x654, 0x04F30654),
            _words(SUB_OBJ + 0x1C, SUB_VTABLE),
            _words(SUB_VTABLE + 0x0C, 0x04F4000C),
            _words(PLAYER + 0x83C, flag_83c),
            _words(PLAYER + 0x840, 0),
            _words(PLAYER + 0x848, 0),
            _words(PLAYER + 0x850, 0),
            _bytes(PLAYER + 0x900, bytes([lock_on, 0])),
            _words(PLAYER + 0x91C, STR_DATA, STR_VTABLE),
            _bytes(STR_DATA, actor_name),
            _words(STR_BUF_2, STR_DATA_2, STR_VTABLE),
            _words(0x10523770, STR_DATA_2, STR_VTABLE),
            _bytes(STR_DATA_2, target_name),
            _words(STR_VTABLE + 0x1C, 0x04F0001C),
            _words(PLAYER + 0x1298, INPUT),
            _bytes(PLAYER + 0x12A8, bytes([lock_on, 0])),
            _words(PLAYER + 0x12EC, 0),
            _words(PLAYER2 + 0x12EC, 0x01000000),
            _floats(PLAYER + 0x1238, pos_x, pos_y, pos_z),
            _floats(PLAYER + 0x12FC, timer_12fc),
            _floats(PLAYER + 0x179C, timer_179c),
            _floats(PLAYER + 0x1B80, height_1b80),
            _floats(TARGET_MTX + 0x0C, tx),
            _floats(TARGET_MTX + 0x1C, 0.0),
            _floats(TARGET_MTX + 0x2C, tz),
        ]
        calls = []
        if timer_12fc > 1.1920928955078125e-07:
            calls.append(TraceCallMock(0x037924B4, 0))
        if not (timer_179c > 0.0):
            calls.append(TraceCallMock(0x02D88658, 0))
        if lock_on:
            calls.append(TraceCallMock(0x031726FC, 0))
            calls.append(TraceCallMock(0x031727E4, 1))
            calls.append(TraceCallMock(0x030E3A9C, TARGET_MTX))
            calls.append(TraceCallMock(0x04210E90, ret_f1=1.0))
            # The low half of the 64-bit result is the angle.
            calls.append(TraceCallMock(0x0421184C, 0x10000000, ANGLE_TEXT))
            # The angle is stored in the actor that was read before the second call, but the offset
            # is read from the actor after it.
            calls.append(TraceCallMock(0x02D66930, 0))
            calls.append(
                TraceCallMock(0x02D5A5D8, 0, out_writes=[_set_word(ACTION, PLAYER2)])
            )
            calls.append(TraceCallMock(0x031F9D70, 0, out_writes=[_set_word(ACTION, PLAYER)]))
        calls.append(TraceCallMock(0x02DA2328, 0))
        calls.append(TraceCallMock(0x02DE4280, 0))
        calls.append(TraceCallMock(0x02D8A680, 0))
        if pos_y < height_1b80 - 1.0:
            calls.append(TraceCallMock(0x02D6B514, 0))
            return TraceCase(SIDE_STEP_CALC, [ACTION], mem_patches=patches, calls=calls)
        calls.append(TraceCallMock(0x04F303FC, 0))
        calls.append(TraceCallMock(0x02D33CBC, 0))
        calls.append(TraceCallMock(0x02DA383C, 0))
        calls.append(TraceCallMock(0x02D33CBC, 0))
        if actor_name == target_name:
            calls.append(TraceCallMock(0x04F3059C, 1))
            calls.append(TraceCallMock(0x02D8BA7C, 0))
            if not linked:
                calls.append(TraceCallMock(0x02D331B4, STR_BUF_2))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            calls.append(TraceCallMock(0x04F0001C, 0))
            if (flag_83c & 0x8) == 0:
                return TraceCase(SIDE_STEP_CALC, [ACTION], mem_patches=patches, calls=calls)
            calls.append(TraceCallMock(0x02D8A680, 0))
        else:
            calls.append(TraceCallMock(0x04F3059C, 0))
        calls.append(TraceCallMock(0x02D6B514, 0))
        return TraceCase(SIDE_STEP_CALC, [ACTION], mem_patches=patches, calls=calls)

    if not linked:
        # Case A: timer_12fc=FLT_EPSILON (> vs >=) and pos_y=19.0f == height_1b80-1.0f (< vs <=).
        yield make_case(
            0.0,
            1.0,
            0,
            2.0,
            19.0,
            3.0,
            5.0,
            7.0,
            20.0,
            b"Step\x00",
            b"Wait\x00",
            0x0,
        )
        # Case B: timer_12fc > FLT_EPSILON, pos_y < height_limit -> early fail.
        yield make_case(1.0, 0.0, 0, 0.0, 1.0, 0.0, 0.0, 0.0, 20.0, b"Step\x00", b"Wait\x00", 0x0)
        # Case C: timer_12fc == FLT_EPSILON, matching name with flag_83c bit 3 set (kills :254 and :466).
        yield make_case(
            1.1920928955078125e-07,
            1.0,
            0,
            2.0,
            19.0,
            3.0,
            5.0,
            7.0,
            20.0,
            b"Step\x00",
            b"Step\x00",
            0x8,
        )
        # Case D: turns to the target. Case E: the same name without bit 3 finishes the action.
        yield make_case(0.0, 1.0, 1, 2.0, 19.0, 3.0, 5.0, 7.0, 20.0, b"Step\x00", b"Wait\x00", 0x0)
        yield make_case(0.0, 1.0, 0, 2.0, 19.0, 3.0, 5.0, 7.0, 20.0, b"Step\x00", b"Step\x00", 0x0)


def _moving_floor_calc_cases(entry):
    base_globals = [
        _floats(ZERO_VEC_ADDR, 0.0, 0.0, 0.0),
        _words(ACTION, PLAYER, 0, 0, ACTION_VTABLE),
        _words(ACTION_VTABLE + 0x104, 0x04F10104),
        _words(QUERY_VTABLE + 0x1C, 0x04F2001C),
        _words(FILTER + 0x08, LIST),
        _words(FILTER + 0x0C, 0, 0, 0xFFFFFFFF, 0xFFFFFFFF),
        _floats(PLAYER + 0x1238, 1.5, 2.5, 3.5),
    ]

    # Case 1: zero forward vector, word_idx=1 on layer 0, no hit.
    yield TraceCase(
        entry,
        [ACTION],
        mem_patches=base_globals
        + [
            _floats(PLAYER + 0x1570, 0.0),
            _floats(PLAYER + 0x1580, 0.0),
            _floats(PLAYER + 0x1590, 0.0),
        ],
        calls=[
            TraceCallMock(
                0x034D1B60,
                0,
                out_writes=[
                    TraceOutWrite(0, 0, 0x04, struct.pack(">I", FILTER)),
                    TraceOutWrite(0, 0, 0x3C, struct.pack(">I", QUERY_VTABLE)),
                ],
            ),
            TraceCallMock(0x0332EC0C, 1),
            TraceCallMock(0x0332EBE4, 1),
            TraceCallMock(0x0332EC0C, 4),
            TraceCallMock(0x0332EBE4, 0),
            TraceCallMock(0x034D0170, 0),
            TraceCallMock(0x04F2001C, 0, out_writes=[TraceOutWrite(0, 0, 0x30, b"\x00")]),
            TraceCallMock(0x02D7AF44, 0),
            TraceCallMock(0x04F10104, 0),
            TraceCallMock(0x034D1DD0, 0),
        ],
    )

    # Case 2: nonzero forward vector, hit with empty iterator.
    yield TraceCase(
        entry,
        [ACTION],
        mem_patches=base_globals
        + [
            _floats(PLAYER + 0x1570, 0.0),
            _floats(PLAYER + 0x1580, 0.0),
            _floats(PLAYER + 0x1590, 2.0),
        ],
        calls=[
            TraceCallMock(
                0x034D1B60,
                0,
                out_writes=[
                    TraceOutWrite(0, 0, 0x04, struct.pack(">I", FILTER)),
                    TraceOutWrite(0, 0, 0x3C, struct.pack(">I", QUERY_VTABLE)),
                ],
            ),
            TraceCallMock(0x0332EC0C, 1),
            TraceCallMock(0x0332EBE4, 0),
            TraceCallMock(0x0332EC0C, 4),
            TraceCallMock(0x0332EBE4, 1),
            TraceCallMock(0x034D0170, 0),
            TraceCallMock(0x04F2001C, 0, out_writes=[TraceOutWrite(0, 0, 0x30, b"\x01")]),
            TraceCallMock(
                0x034CEFAC,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, ENTRIES))],
            ),
            TraceCallMock(
                0x034CF0B4,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">I", ENTRIES))],
            ),
            TraceCallMock(0x02D7AF44, 0),
            TraceCallMock(0x04F10104, 0),
            TraceCallMock(0x034D1DD0, 0),
        ],
    )

    # Case 3+: 4 entries (null, flag-skipped, BODY_B, BODY_C) so found=true vs found=false changes call count.
    scenarios = [
        # (player_pos, fwd_x, fwd_y, fwd_z, vel, body_pos, body_type, expect_found)
        ((1.5, 2.5, 3.5), 0.0, 0.0, 1.0, (3.0, 6.0, -3.0), (1.5, 2.5, 7.5), 2, True),
        ((1.5, 2.5, 3.5), 0.0, 0.0, 1.0, (0.0, 0.0, 3.0), (1.5, 2.5, -1.0), 1, False),
        ((1.5, 2.5, 3.5), 0.6, 0.8, 0.0, (1.0, 2.0, 0.0), (2.5, 1.5, 3.5), 1, False),
        ((1.5, 2.5, 3.5), 0.6, 0.8, 0.0, (1.0, 2.0, 0.0), (2.5, 3.5, 3.5), 2, True),
        # rel_sq underflows to 0.0f so invSqrt only runs on fwd (kills flip_minus in invSqrt).
        ((0.0, 2.5, 3.5), 1.0, 0.0, 0.0, (1.0, 0.0, 0.0), (1e-25, 2.5, 3.5), 2, True),
        # Symmetric: fwd_sq underflows to 0.0f so invSqrt only runs on rel.
        ((1.5, 2.5, 3.5), 1e-25, 0.0, 0.0, (1.0, 0.0, 0.0), (2.5, 2.5, 3.5), 2, True),
    ]
    for ppos, fx, fy, fz, vel, bpos, body_type, expect_found in scenarios:
        entries_mem = [
            _words(ENTRIES, ENTRY_A, ENTRY_B, ENTRY_C, ENTRY_D),
            _words(ENTRY_A + 0x04, 0),
            _bytes(ENTRY_A + 0x44, b"\x00"),
            _words(ENTRY_B + 0x04, BODY_A),
            _bytes(ENTRY_B + 0x44, b"\x01"),
            _words(ENTRY_C + 0x04, BODY_B),
            _bytes(ENTRY_C + 0x44, b"\x00"),
            _words(ENTRY_D + 0x04, BODY_C),
            _bytes(ENTRY_D + 0x44, b"\x00"),
        ]
        end_ptr = ENTRIES + 16
        calls = [
            TraceCallMock(
                0x034D1B60,
                0,
                out_writes=[
                    TraceOutWrite(0, 0, 0x04, struct.pack(">I", FILTER)),
                    TraceOutWrite(0, 0, 0x3C, struct.pack(">I", QUERY_VTABLE)),
                ],
            ),
            TraceCallMock(0x0332EC0C, 1),
            TraceCallMock(0x0332EBE4, 0),
            TraceCallMock(0x0332EC0C, 4),
            TraceCallMock(0x0332EBE4, 1),
            TraceCallMock(0x034D0170, 0),
            TraceCallMock(0x04F2001C, 0, out_writes=[TraceOutWrite(0, 0, 0x30, b"\x01")]),
            TraceCallMock(
                0x034CEFAC,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, end_ptr))],
            ),
            TraceCallMock(
                0x034CF0B4,
                0,
                out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">I", end_ptr))],
            ),
            TraceCallMock(
                0x03488AEC,
                0,
                out_writes=[TraceOutWrite(0, 1, 0x00, struct.pack(">fff", *vel))],
            ),
            TraceCallMock(
                0x0348957C,
                0,
                out_writes=[TraceOutWrite(0, 1, 0x00, struct.pack(">fff", *bpos))],
            ),
            TraceCallMock(0x0348609C, body_type),
        ]
        if not expect_found:
            # ENTRY_D has zero velocity so loop finishes cleanly.
            calls.append(
                TraceCallMock(
                    0x03488AEC,
                    0,
                    out_writes=[TraceOutWrite(0, 1, 0x00, struct.pack(">fff", 0.0, 0.0, 0.0))],
                )
            )
        calls.extend(
            [
                TraceCallMock(0x02D7AF44, 0),
                TraceCallMock(0x04F10104, 0),
                TraceCallMock(0x034D1DD0, 0),
            ]
        )
        yield TraceCase(
            entry,
            [ACTION],
            mem_patches=base_globals
            + entries_mem
            + [
                _floats(PLAYER + 0x1238, *ppos),
                _floats(PLAYER + 0x1570, fx),
                _floats(PLAYER + 0x1580, fy),
                _floats(PLAYER + 0x1590, fz),
            ],
            calls=calls,
        )


    yield from _moving_floor_reload_cases(entry, base_globals)


def _moving_floor_reload_cases(entry, base_globals):
    """Values that are read again after calls, and the vectors on the stack.

    The start and the end of the cast and the movement are printable strings, so that they are
    compared: the forward vector is (2, 3, 6) / 7, the radius is 0.35 and the height is 1.35.
    """
    nan, inf = float("nan"), float("inf")
    to_2, to_1 = _set_word(ACTION, PLAYER2), _set_word(ACTION, PLAYER)
    vel_text = (VEL_TEXT_X, VEL_TEXT_Y, VEL_TEXT_Z)
    one = 0x3F800000
    for forward, word_idx, vel, rel, body_type, found in (
        ((2.0, 3.0, 6.0), 0, vel_text, (1.0, 1.0, 1.0), 2, True),
        ((2.0, 3.0, 6.0), 1, vel_text, (1.0, 1.0, 1.0), 0, True),
        # Only the sign of the direction matters. A direction that is not a number is ignored.
        ((2.0, 3.0, 6.0), 2, vel_text, (-3.0, 2.0, 0.0), 2, False),
        ((2.0, 3.0, 6.0), 0xFFFFFFFF, vel_text, (-3.0, 2.5, 0.0), 2, True),
        ((2.0, 3.0, 6.0), 0, vel_text, (nan, 1.0, 1.0), 2, False),
        ((2.0, 3.0, 6.0), 0, vel_text, (inf, 1.0, 1.0), 2, False),
        ((nan, 3.0, 6.0), 0, vel_text, (1.0, 1.0, 1.0), 2, False),
        ((inf, 3.0, 6.0), 0, vel_text, (1.0, 1.0, 1.0), 2, False),
        # Each component of the velocity is checked.
        ((2.0, 3.0, 6.0), 0, (one, 0, 0), (1.0, 1.0, 1.0), 2, True),
        ((2.0, 3.0, 6.0), 0, (0, one, 0), (1.0, 1.0, 1.0), 2, True),
        ((2.0, 3.0, 6.0), 0, (0x80000000, 0, one), (1.0, 1.0, 1.0), 2, True),
        ((2.0, 3.0, 6.0), 0, (0x7FC00000, 0, 0), (1.0, 1.0, 1.0), 2, True),
    ):
        end_ptr = ENTRIES + 12
        calls = [
            TraceCallMock(
                0x034D1B60,
                out_writes=[_write_arg(0, 0x04, FILTER), _write_arg(0, 0x3C, QUERY_VTABLE)],
            ),
            TraceCallMock(0x0332EC0C, 0x11),
            TraceCallMock(0x0332EBE4, word_idx),
            TraceCallMock(0x0332EC0C, 0x22),
            # The position is read after the layers, but the forward vector before the query.
            TraceCallMock(0x0332EBE4, word_idx ^ 1, out_writes=[to_2]),
            TraceCallMock(0x034D0170),
            TraceCallMock(0x04F2001C, out_writes=[TraceOutWrite(0, 0, 0x30, b"\x80")]),
            TraceCallMock(
                0x034CEFAC,
                out_writes=[
                    _write_arg(0, 0, ENTRIES, 0, end_ptr),
                    _set_word(FILTER + 0x08, LIST2),
                ],
            ),
            # The last entry of the list is not a part of the range.
            TraceCallMock(0x034CF0B4, out_writes=[_write_arg(0, 0, ENTRIES + 8)]),
            TraceCallMock(0x03488AEC, out_writes=[_write_arg(1, 0, *vel)]),
            TraceCallMock(
                0x0348957C,
                out_writes=[
                    TraceOutWrite(0, 1, 0, struct.pack(">3f", *(1.0 + c for c in rel))),
                    to_1,
                ],
            ),
            TraceCallMock(0x0348609C, body_type, out_writes=[to_2]),
        ]
        if not found:
            calls.append(TraceCallMock(0x03488AEC, out_writes=[_write_arg(1, 0, 0, 0x80000000, 0)]))
        calls.extend(
            [
                TraceCallMock(0x02D7AF44),
                TraceCallMock(0x04F10104),
                TraceCallMock(0x034D1DD0),
            ]
        )
        yield TraceCase(
            entry,
            [ACTION],
            mem_patches=base_globals
            + [
                _bytes(ZERO_VEC_ADDR, b"ZeroVector.\x00"),
                _words(FILTER + 0x0C, 0x5F, 0xAF, 0xFFFFFFFF, 0xFFFFFFFF),
                _words(ENTRIES, ENTRY_A, ENTRY_B, ENTRY_C),
                _words(ENTRY_A + 0x04, BODY_A),
                _words(ENTRY_B + 0x04, BODY_B),
                _words(ENTRY_C + 0x04, BODY_C),
                _floats(PLAYER + 0x1238, 1.0, 1.0, 1.0),
                _floats(PLAYER + 0x1570, forward[0]),
                _floats(PLAYER + 0x1580, forward[1]),
                _floats(PLAYER + 0x1590, forward[2]),
                _words(PLAYER2 + 0x1238, CAST_POS_X, CAST_POS_Y, CAST_POS_Z),
                _floats(PLAYER2 + 0x1570, 9.0),
            ],
            calls=calls,
        )


def _hang_wall_enter_cases(linked):
    """The actor is read again after each call; the height is limited to the range from 0 to 0.5."""
    to_2, to_1 = _set_word(ACTION, PLAYER2), _set_word(ACTION, PLAYER)
    for wall_y, pos_y, phys, hanging in (
        (4.0, 2.5, PHYS, 0),
        (4.0, 3.0, PHYS, 1),
        (9.0, 3.0, 0, 0),
        (float("nan"), 3.0, 0, 1),
        (1.399999976158142, 0.0, PHYS, 0),
        (1.899999976158142, 0.0, PHYS, 0),
        (4.8, 3.0, 0, 0),
    ):
        patches = [
            _words(ACTION, PLAYER, 0, 0, ACTION_VTABLE),
            _words(ANGLE_MASK_ADDR, 0xFFFFFF00),
        ]
        for player, anim, angle in ((PLAYER, ANIM, 0xC1424344), (PLAYER2, ANIM2, 0xC5464748)):
            patches += [
                _words(player + 0x394, anim),
                _words(player + 0x16B0, angle),
                _words(player + 0x1AE4, 1, 2),
                _floats(player + 0x123C, pos_y),
                _floats(player + 0x1B8C, wall_y),
            ]
        if linked:
            calls = [TraceCallMock(0x04004FD8), TraceCallMock(0x02D5A5A4, out_writes=[to_2])]
        else:
            calls = [TraceCallMock(0x02C64378, out_writes=[to_2])]
        calls += [
            TraceCallMock(0x03713060, out_writes=[to_1]),
            TraceCallMock(0x02D4AD40),
            TraceCallMock(0x03C6FE5C if linked else 0x02D66930, out_writes=[to_2]),
            TraceCallMock(0x037966A8, phys, out_writes=[to_1]),
        ]
        if phys:
            calls.append(TraceCallMock(0x0344A898, out_writes=[to_1]))
        # The last call gets the actor that is read after the check.
        calls.append(
            TraceCallMock(0x02D963AC, hanging, out_writes=[to_2] if wall_y == 4.0 else [])
        )
        if not hanging:
            calls.append(TraceCallMock(0x02D97C40))
        yield TraceCase(HANG_WALL_ENTER, [ACTION, 0], mem_patches=patches, calls=calls)


def _dive_move_calc_cases(linked):
    def make_case(
        state,
        px,
        pz,
        tx,
        tz,
        turn_res=1,
        finish_dist=1.0,
        anim_done=0,
        phys=0,
        mgr=0,
        lst=0,
        entries=None,
        body_types=(),
        atan=0x10000000,
    ):
        patches = [
            _words(
                ACTION,
                PLAYER,
                0,
                0,
                ACTION_VTABLE,
                0,
                PARAMS + 0x00,
                PARAMS + 0x04,
                TARGET,
                state,
            ),
            _floats(PARAMS + 0x00, 2.0, finish_dist),
            _floats(PLAYER + 0x1238, px, 0.0, pz),
            _floats(PLAYER + 0x12B8, 0.5),
            _floats(PLAYER + 0x1AE4, 4.0, 4.0),
            _words(PLAYER + 0x394, ANIM),
            _floats(TARGET, tx, 0.0, tz),
        ]
        if phys and linked:
            patches.append(_words(PHYS + 0x04, PHYS_SUB))
            patches.append(_words(PHYS_SUB + 0x64, mgr))
        if mgr:
            patches.append(_words(mgr + 0x08, lst))

        calls = []
        if state == 0:
            dx = tx - px
            dz = tz - pz
            if not linked and not (dx == 0.0 and dz == 0.0):
                calls.append(TraceCallMock(0x030AB9A0, atan & 0xFFFFFFFF))
            calls.append(TraceCallMock(0x02D4DB2C, turn_res))
            if turn_res:
                calls.append(TraceCallMock(0x02D4AD40, 0))
            calls.append(TraceCallMock(0x02D6B514, 0))
        elif state == 1:
            calls.append(TraceCallMock(0x02D7A7D4, 0))
            calls.append(TraceCallMock(0x02D6B514, 0))
            dist_sq = (tx - px) ** 2 + (tz - pz) ** 2
            if dist_sq**0.5 > finish_dist:
                calls.append(TraceCallMock(0x0370E3BC, anim_done))

        calls.append(TraceCallMock(0x037966A8, phys))
        if phys:
            if not linked:
                calls.append(TraceCallMock(0x0344E750, mgr))
            if mgr and lst:
                if entries is None:
                    calls.append(
                        TraceCallMock(
                            0x034CEFAC,
                            0,
                            out_writes=[
                                TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, ENTRIES))
                            ],
                        )
                    )
                else:
                    end_ptr = ENTRIES + 4 * len(entries)
                    patches.append(_words(ENTRIES, *[e[0] for e in entries]))
                    for addr, body, flags in entries:
                        patches.append(_words(addr + 0x04, body))
                        patches.append(_bytes(addr + 0x44, bytes([flags])))
                    calls.append(
                        TraceCallMock(
                            0x034CEFAC,
                            0,
                            out_writes=[
                                TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, end_ptr))
                            ],
                        )
                    )
                    calls.append(
                        TraceCallMock(
                            0x034CEFAC,
                            0,
                            out_writes=[
                                TraceOutWrite(0, 0, 0x00, struct.pack(">III", ENTRIES, 0, end_ptr))
                            ],
                        )
                    )
                    calls.append(
                        TraceCallMock(
                            0x034CF0B4,
                            0,
                            out_writes=[TraceOutWrite(0, 0, 0x00, struct.pack(">I", end_ptr))],
                        )
                    )
                    for btype in body_types:
                        if btype == 0:
                            calls.append(TraceCallMock(0x03487148, 0))
                        elif btype == 2:
                            calls.append(TraceCallMock(0x03487148, 2))
                            calls.append(TraceCallMock(0x03487148, 2))
                        else:
                            calls.append(TraceCallMock(0x03487148, btype))
                            calls.append(TraceCallMock(0x03487148, btype))
                            calls.append(TraceCallMock(0x03487148, btype))

        return TraceCase(DIVE_MOVE_CALC, [ACTION], mem_patches=patches, calls=calls)

    # All 9 quadrants + axis boundary (dx=0, dz=2) of surfaceYaw(dx, dz) in state 0, plus turn_res=0.
    yield make_case(0, 1.0, 1.0, 1.0, 1.0, turn_res=1, phys=0)
    # The result of the arc tangent is chosen so that each angle is ANGLE_TEXT, which is compared.
    for dx, dz, atan in (
        (0.0, 2.0, ANGLE_TEXT),
        (1.0, 2.0, ANGLE_TEXT),
        (3.0, 1.0, 0x40000000 - ANGLE_TEXT),
        (-1.0, 3.0, -ANGLE_TEXT),
        (-3.0, 1.0, ANGLE_TEXT - 0xC0000000),
        (1.0, -3.0, 0x80000000 - ANGLE_TEXT),
        (3.0, -1.0, ANGLE_TEXT - 0x40000000),
        (-1.0, -3.0, ANGLE_TEXT - 0x80000000),
        (-3.0, -1.0, 0xC0000000 - ANGLE_TEXT),
        # Equal distances, a zero of the other sign and values that are not numbers.
        (2.0, 2.0, ANGLE_TEXT),
        (-2.0, 2.0, -ANGLE_TEXT),
        (2.0, -2.0, 0x80000000 - ANGLE_TEXT),
        (-2.0, -2.0, ANGLE_TEXT - 0x80000000),
        (2.0, 0.0, 0x40000000 - ANGLE_TEXT),
        (-2.0, 0.0, ANGLE_TEXT - 0xC0000000),
        (0.0, -2.0, 0x80000000 - ANGLE_TEXT),
    ):
        yield make_case(0, 0.0, 0.0, dx, dz, turn_res=1, phys=0, atan=atan)
    yield make_case(0, 0.0, 0.0, 2.0, 2.0, turn_res=0, phys=0)

    # State 1: non-zero px/pz so dx = target.x - actor.x distinguishes - from +.
    yield make_case(1, 2.0, 1.0, 2.0, 1.0, finish_dist=1.0, phys=0)
    yield make_case(1, 1.0, 0.0, 1.5, 0.0, finish_dist=1.0, phys=PHYS, mgr=0)
    yield make_case(1, 1.0, 0.0, 4.0, 4.0, finish_dist=1.0, anim_done=0, phys=PHYS, mgr=FILTER, lst=0)
    yield make_case(1, 1.0, 0.0, 4.0, 4.0, finish_dist=1.0, anim_done=1, phys=PHYS, mgr=FILTER, lst=LIST)

    # State 2: contact checks (null body, skip flag, types 0, 2, 5, 12).
    yield make_case(
        2,
        0.0,
        0.0,
        0.0,
        0.0,
        phys=PHYS,
        mgr=FILTER,
        lst=LIST,
        entries=[
            (ENTRY_A, 0, 0),
            (ENTRY_B, BODY_A, 1),
            (ENTRY_C, BODY_B, 0),
        ],
        body_types=(12,),
    )
    yield make_case(
        2,
        0.0,
        0.0,
        0.0,
        0.0,
        phys=PHYS,
        mgr=FILTER,
        lst=LIST,
        entries=[(ENTRY_A, BODY_A, 0), (ENTRY_B, BODY_B, 0)],
        body_types=(0, 2),
    )
    yield make_case(
        2,
        0.0,
        0.0,
        0.0,
        0.0,
        phys=PHYS,
        mgr=FILTER,
        lst=LIST,
        entries=[(ENTRY_A, BODY_A, 0)],
        body_types=(5,),
    )


    yield from _dive_move_reload_cases(linked)


def _dive_move_reload_cases(linked):
    """Values that are read again after calls: the actor, the target, the parameters and the list."""
    to_2, to_1 = _set_word(ACTION, PLAYER2), _set_word(ACTION, PLAYER)
    nan, inf = float("nan"), float("inf")

    def patches(state, target=(4.0, 0.0, 5.0)):
        return [
            _words(ACTION, PLAYER, 0, 0, ACTION_VTABLE, 0, PARAMS, PARAMS + 4, TARGET, state),
            _floats(PARAMS, 2.0, 1.0),
            _floats(PARAMS2, 3.0, 2.0),
            _floats(TARGET, *target),
            _floats(TARGET2, *target),
            _floats(PLAYER + 0x1238, 1.0, 0.0, 2.0),
            _floats(PLAYER2 + 0x1238, 2.0, 0.0, 3.0),
            _floats(PLAYER + 0x12B8, 0.5),
            _floats(PLAYER2 + 0x12B8, 0.25),
            _floats(PLAYER + 0x1AE4, 4.0, 5.0),
            _floats(PLAYER2 + 0x1AE4, 6.0, 7.0),
            _words(PLAYER + 0x394, ANIM),
            _words(PLAYER2 + 0x394, ANIM2),
            _words(FILTER + 0x08, LIST),
            _words(PHYS + 0x04, PHYS_SUB),
            _words(PHYS_SUB + 0x64, FILTER),
        ]

    # The turn and the start of the movement.
    for target in ((4.0, 0.0, 5.0), (nan, 0.0, 5.0), (4.0, 0.0, nan), (inf, 0.0, 5.0)):
        calls = []
        first, second = to_2, to_1
        if not linked:
            calls.append(TraceCallMock(0x030AB9A0, 0x1000, out_writes=[to_2]))
            first, second = to_1, to_2
        calls += [
            TraceCallMock(0x02D4DB2C, 1, out_writes=[first, _set_word(ACTION + 0x14, PARAMS2)]),
            TraceCallMock(0x02D4AD40, out_writes=[second]),
            TraceCallMock(0x02D6B514, out_writes=[first]),
            TraceCallMock(0x037966A8, 0),
        ]
        yield TraceCase(DIVE_MOVE_CALC, [ACTION], mem_patches=patches(0, target), calls=calls)

    # The movement. The distance to a target that is not a number finishes the action.
    for target, is_far in (
        ((4.0, 0.0, 5.0), True),
        ((2.0, 0.0, 2.5), False),
        ((nan, 0.0, 5.0), False),
        ((inf, 0.0, 5.0), False),
    ):
        calls = [
            TraceCallMock(0x02D7A7D4, out_writes=[to_2]),
            TraceCallMock(
                0x02D6B514, out_writes=[to_1, _set_word(ACTION + 0x18, PARAMS2 + 4, TARGET2)]
            ),
        ]
        if is_far:
            calls.append(TraceCallMock(0x0370E3BC, 1, out_writes=[to_2]))
        calls.append(TraceCallMock(0x037966A8, 0))
        yield TraceCase(
            DIVE_MOVE_CALC,
            [ACTION],
            mem_patches=patches(1, target) + [_floats(TARGET, 1.0, 0.0, 2.0)],
            calls=calls,
        )

    # The list and the types of the bodies. The last entry of the list is not a part of the range.
    for types in ((1, 2), (1, 1, 12), (1, 1, 0), (2, 1, 1), (1, 12, 1)):
        end_ptr = ENTRIES + 8
        calls = [TraceCallMock(0x037966A8, PHYS)]
        if not linked:
            calls.append(TraceCallMock(0x0344E750, FILTER))
        calls += [
            TraceCallMock(
                0x034CEFAC,
                out_writes=[
                    _write_arg(0, 0, ENTRIES, 0, end_ptr),
                    _set_word(FILTER + 0x08, LIST2),
                ],
            ),
            TraceCallMock(
                0x034CEFAC,
                out_writes=[
                    _write_arg(0, 0, ENTRIES, 0, end_ptr),
                    _set_word(FILTER + 0x08, LIST3),
                ],
            ),
            TraceCallMock(0x034CF0B4, out_writes=[_write_arg(0, 0, ENTRIES + 4)]),
            *(TraceCallMock(0x03487148, body_type) for body_type in types),
        ]
        yield TraceCase(
            DIVE_MOVE_CALC,
            [ACTION],
            mem_patches=patches(2)
            + [
                _words(ENTRIES, ENTRY_A, ENTRY_B),
                _words(ENTRY_A + 0x04, BODY_A),
                _words(ENTRY_B + 0x04, BODY_B),
            ],
            calls=calls,
        )


def cases(linked=True):
    yield from _side_step_enter_cases(linked)
    yield from _side_step_calc_cases(linked)
    yield from _hang_wall_enter_cases(linked)
    yield from _moving_floor_calc_cases(HANG_WALL_CALC)
    yield from _moving_floor_calc_cases(STEP_MOVE_CALC)
    yield from _dive_move_calc_cases(linked)
