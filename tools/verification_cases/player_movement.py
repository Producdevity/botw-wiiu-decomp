import struct
from itertools import product

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def _words(address, *values):
    return TraceMemPatch(address, struct.pack(f">{len(values)}I", *values))


def _floats(address, *values):
    return TraceMemPatch(address, struct.pack(f">{len(values)}f", *values))


def _speed_cases(player, linked):
    resources, table, entries, params = 0x88004200, 0x88005000, 0x88006000, 0x88007000
    clock, delta = 0x88008000, 0x88009000
    state = [
        _words(player + 0x39C, resources),
        _words(player + 0x8EC, 1),
        _floats(player + 0x123C, 1.0),
        _floats(player + 0x1AC4, 0.75),
        _floats(player + 0x1AF0, 2.0),
        _words(resources + 0x78, table),
        _floats(params + 0x31C, 0.25),
    ]
    if linked:
        state.extend(
            [
                _words(0x1047C258, clock),
                _words(0x1054ABA0, 0),
                _words(clock + 0xC0, delta),
                _floats(delta, 1.0),
            ]
        )
    changes = [(0.5, 0.0), (1.0, 0.125), (10.0, 0.125)]
    alternate = params + 0x400
    for count, depth, penalty, (speed, acceleration) in product(
        (1, 21, 22), (0.125, 0.25, 0.75, 1.25), (0.5, -0.5), changes
    ):
        first, player_params = (
            (alternate, params) if count > 21 else (params, alternate)
        )
        yield TraceCase(
            0x02D69ED8,
            [player],
            [acceleration, 30.0],
            mem_patches=state
            + [
                _floats(player + 0x1AE4, speed),
                _floats(player + 0x1AFC, 1.0 + depth),
                _words(table + 0x240, count, entries),
                _words(entries, first),
                _words(entries + 21 * 4, player_params),
                _floats(alternate + 0x31C, 2.0),
                _floats(params + 0x30C, penalty),
            ],
            calls=[TraceCallMock(0x04005070, 0)] if linked else [],
        )


def _turn_cases(player):
    angle, threshold = 0x88003000, 0x88003004
    half_turn = 1 << 31
    for window in (0, 1 << 29):
        for offset in (-1, 0, 1):
            direction = half_turn - window + offset
            deviation = min(direction, (1 << 32) - direction)
            yield TraceCase(
                0x02D69D4C,
                [player, angle, threshold],
                mem_patches=[_words(angle, direction, window)],
                calls=[
                    TraceCallMock(0x037CD5BC, ret_r4=distance)
                    for distance in (deviation, window, half_turn - window)
                ],
            )

    angles = 0x88004000
    for scale in (-half_turn - 256, -half_turn, -half_turn + 128):
        yield TraceCase(
            0x02D681F0,
            [player, angles],
            mem_patches=[
                _floats(player + 0x1B18, scale),
                _words(angles, 1, 3, 5),
            ],
        )


def _orientation_cases(player):
    output = 0x88003000
    for x, y, z in [
        (0, 1, 0),
        (0, -1, 0),
        (0, 0, 0),
        (1, 0, 0),
        (0, 0, 1),
        (-1, 0, -1),
        (-1, 0, 1),
        (1, 0, -1),
        (1, 0, 1),
    ]:
        yield TraceCase(
            0x02D5A5D8,
            [player, output],
            mem_patches=[_floats(player + 0x1568, 1, 0, x, 1, 0, 0, y, 2, 0, -1, z, 3)],
        )

    angles = 0x88004000
    for offset in (0, 4, 8, 12, 16, 24, 32, 40, 64):
        position = output + offset
        yield TraceCase(
            0x02D7A680,
            [output, angles, position],
            mem_patches=[
                _words(angles, 0x39000000, 0x614F0E2B, 0xBEEFFACE),
                _words(position, 0x7F800001, 0x80000000, 0xFF800029),
            ],
        )

    rotation = struct.pack(">9f", 1, 0, 0, 0, 0, -1, 0, 1, 0)
    for entry in (0x02D683F4, 0x02D68564, 0x02D6859C):
        calls = [TraceCallMock(0x04210E90, ret_f1=-1.0)] if entry == 0x02D6859C else []
        calls.append(
            TraceCallMock(0x020344EC, out_writes=[TraceOutWrite(0, 0, 0, rotation)])
        )
        yield TraceCase(
            entry,
            [player, angles] if entry == 0x02D683F4 else [player],
            [] if entry == 0x02D683F4 else [1.0],
            mem_patches=[
                _floats(player + 0x1568, 1, 0, 0, 1, 0, 1, 0, 2, 0, 0, 1, 3),
                _floats(player + 0x1B18, 0.5),
                _floats(angles, 0, 1, 0),
            ],
            calls=calls,
        )


def _cstr(address, text):
    return TraceMemPatch(address, text.encode("utf-8") + b"\x00")


def _motorcycle_calc_cases(linked):
    # Shared guest heap layout for uking::ai::MotorcycleRoot::calc_ (0x02770a14).
    self_ptr = 0x88001000
    actor = 0x88002000
    param = 0x88002800
    aiprog = 0x88002900
    ai_def = 0x88002A00
    ai_vt = 0x88003000
    actor_vt = 0x88003200
    child_vt = 0x88003800
    state_vt = 0x88003A00
    p_water = 0x88004000
    p_dist = 0x88004004
    p_fog = 0x88004008
    p_warp = 0x8800400C
    p_dt = 0x88004010
    p_noise_open = 0x88004014
    p_noise_close = 0x88004018
    p_noise_nr = 0x8800401C
    p_noise_empty = 0x88004020
    as_ctrl = 0x88005000
    wheel_a = 0x88005200
    wheel_b = 0x88005400
    child = 0x88006000
    state_obj = 0x88007000
    mgr = 0x88008000
    player_holder = 0x88008200
    world_mgr = 0x88008400
    world_sub = 0x88008600
    fog_mgr = 0x88008800
    vfr = 0x88008A00
    player_pos = 0x88008C00
    carry_mgr = 0x88008E00
    cur_as_ss = 0x8800B100
    ss_vt = 0x10263910

    fn_rtti = 0x88009000
    fn_get_state = 0x88009010
    fn_get_child = 0x88009020
    fn_child_failed = 0x88009030
    fn_child_finished = 0x88009040
    fn_child_changeable = 0x88009050
    fn_child_type = 0x88009060
    fn_state_reset = 0x88009070
    fn_actor_slot84 = 0x88009080
    fn_ss_assure = 0x88009090

    s_disappear = 0x8800B000
    s_fall = 0x8800B020
    s_appear = 0x8800B040
    s_riding = 0x8800B060
    s_not_ridden = 0x8800B0A0
    s_open = 0x8800B0C0
    s_close = 0x8800B0D0
    s_other = 0x8800B0E0
    s_empty = 0x8800B0F0

    strings = [
        _cstr(s_disappear, "消失"),
        _cstr(s_fall, "転倒"),
        _cstr(s_appear, "出現"),
        _cstr(s_riding, "プレイヤー騎乗"),
        _cstr(s_not_ridden, "騎乗無し"),
        _cstr(s_open, "Open"),
        _cstr(s_close, "Close"),
        _cstr(s_other, "Other"),
        _cstr(s_empty, ""),
        _words(0x104E39B0, s_empty, ss_vt),
        _words(0x104E39B8, s_empty, ss_vt),
        _words(0x104E39C0, s_empty, ss_vt),
    ]
    # Keep SafeString vtable entries usable when linked=True follows 0x027700c0.
    handle_buf = 0x8800B200
    base_mem = strings + [
        # Globals
        _words(0x10486D90, 1, 0x10129AB0),
        _words(0x104637C0, mgr),
        _words(0x10463F38, player_holder),
        _words(0x1047BE88, world_mgr),
        _words(0x1047C258, vfr),
        _words(0x1054ABA0, 0, 1, 2),
        _words(0x1046CE48, carry_mgr),
        # Vtables
        _words(ai_vt + 0xD4, fn_get_child),
        _words(actor_vt + 0x0C, fn_rtti),
        _words(actor_vt + 0x2AC, fn_actor_slot84),
        _words(actor_vt + 0x42C, fn_get_state),
        _words(child_vt + 0x24, fn_child_failed),
        _words(child_vt + 0x2C, fn_child_finished),
        _words(child_vt + 0x34, fn_child_changeable),
        _words(child_vt + 0xDC, fn_child_type),
        _words(state_vt + 0x3C, fn_state_reset),
        # Params & float tables
        _floats(p_water, 0.5),
        _floats(p_dist, 10.0),
        _floats(p_fog, 0.5),
        _floats(p_warp, 4.0),
        _floats(p_dt, 1.0),
        _floats(p_noise_open, 1.0),
        _floats(p_noise_close, 1.0),
        _floats(p_noise_nr, 1.0),
        _floats(p_noise_empty, 1.0),
        # MotorcycleRoot (self)
        _words(self_ptr + 0x00, actor),
        _words(self_ptr + 0x0C, ai_vt),
        _words(self_ptr + 0x20, p_water, p_dist, p_noise_empty, p_noise_nr),
        _words(self_ptr + 0x30, p_noise_close, p_noise_open, p_fog, 0),
        _words(self_ptr + 0x40, 0, 0),
        # Actor + AIProgram chain so ActionBase::getName works when linked=True.
        _words(actor + 0xE8, actor_vt),
        _floats(actor + 0x204, 0.0),
        _floats(actor + 0x214, 0.0),
        _floats(actor + 0x224, 0.0),
        _floats(actor + 0x340, 0.0),
        _words(actor + 0x394, as_ctrl),
        _words(actor + 0x39C, param),
        _words(actor + 0x3D0, 0),
        _floats(actor + 0x478, 0.0),
        _words(actor + 0x9DC, wheel_a, wheel_b),
        _words(actor + 0xB78, 0, 0),
        _words(param + 0x74, aiprog),
        _words(aiprog + 0x24C, 1, ai_def, 1, ai_def),
        _words(ai_def + 0x28, s_other),
        # Child
        _words(child + 0x00, actor),
        _words(child + 0x08, 0, child_vt),
        # State object
        _words(state_obj + 0x00, 0, 0, 0),
        _words(state_obj + 0x24, state_vt),
        # Managers
        _floats(mgr + 0x20, 100.0),
        _words(mgr + 0xFC, 0, 0),
        _words(world_mgr + 0x45C, 0, 0, world_sub),
        _words(world_sub + 0x18, fog_mgr),
        _floats(fog_mgr + 0x3CE8C, 0.25),
        _words(vfr + 0xC0, p_dt, p_dt, p_dt),
        _words(player_holder + 0x38, 0xFFFFFFFF),
        _floats(player_pos, 0.0, 0.0, 0.0),
        _words(cur_as_ss, s_close, ss_vt),
        _words(handle_buf, 0, 0, 0),
        _words(wheel_a + 0x128, 0),
        _words(wheel_b + 0x128, 0),
    ]

    def make_case(
        child_name_addr=s_other,
        *,
        rtti=1,
        state_ret=state_obj,
        child_ret=child,
        m_state=0,
        m_flags=0,
        state_f0=0,
        state_f8=0,
        mgr_ptr=mgr,
        mgr_f20=100.0,
        mgr_f100=0,
        mgr_check=0,
        mgr_check_seq=None,
        warp_ptr=0,
        warp_alpha=0.0,
        core_id=0,
        slot0=0,
        child_finished=0,
        child_failed=0,
        child_changeable=0,
        f_02770274=0,
        water_rate=0.0,
        f_02a329a0=1,
        actor_x=0.0,
        actor_z=0.0,
        player_x=0.0,
        player_z=0.0,
        f_027702d4=0,
        f_0209c874=0,
        flags_b78=0,
        flags_b7c=0,
        world_ptr=world_mgr,
        world_45c=0,
        fog_ptr=fog_mgr,
        fog_val=0.25,
        wheel_a_flag=0,
        wheel_b_flag=0,
        carried=0,
        cur_as_addr=s_close,
        as_ctrl_ptr=as_ctrl,
        pending_msg=0,
        extra_mem=(),
    ):
        mem = list(base_mem) + [
            _words(ai_def + 0x28, child_name_addr),
            _words(self_ptr + 0x3C, warp_ptr, pending_msg),
            TraceMemPatch(self_ptr + 0x44, bytes((m_state, m_flags))),
            _words(state_obj + 0x00, state_f0),
            _words(state_obj + 0x08, state_f8),
            _words(0x104637C0, mgr_ptr),
            _floats(mgr + 0x20, mgr_f20),
            TraceMemPatch(mgr + 0x100, bytes((mgr_f100,))),
            _floats(actor + 0x204, actor_x),
            _floats(actor + 0x224, actor_z),
            _floats(actor + 0x340, warp_alpha),
            _words(actor + 0x394, as_ctrl_ptr),
            _floats(actor + 0x478, water_rate),
            _words(actor + 0xB78, flags_b78, flags_b7c),
            _words(0x1047BE88, world_ptr),
            _words(world_mgr + 0x45C, world_45c),
            _words(world_sub + 0x18, fog_ptr),
            _floats(fog_mgr + 0x3CE8C, fog_val),
            _words(0x1054ABA0, slot0, 1, 2),
            _floats(player_pos, player_x, 0.0, player_z),
            _floats(player_holder + 0x4C, player_x, 0.0, player_z),
            _words(cur_as_ss, cur_as_addr, ss_vt),
            TraceMemPatch(wheel_a + 0x129, bytes((wheel_a_flag,))),
            TraceMemPatch(wheel_b + 0x129, bytes((wheel_b_flag,))),
        ] + list(extra_mem)

        def emit_is_equal():
            if not linked:
                calls.extend(TraceCallMock(0x030B0C38, 0) for _ in range(3))

        def emit_disappear(mgr_ret_in_helper=mgr_check):
            if not linked:
                calls.append(TraceCallMock(0x027700C0, 0))
            else:
                calls.append(TraceCallMock(0x037B8284, 0))
                calls.append(TraceCallMock(0x0339BD70, 0))
                if mgr_ptr:
                    calls.append(TraceCallMock(0x02A33EBC, mgr_ret_in_helper))
                # The parameter pack destroys its 32 entries.
                calls.extend(TraceCallMock(0x0378DA14, 0) for _ in range(32))

        def emit_0276fa44():
            if not linked:
                calls.append(TraceCallMock(0x0276FA44, 0))
            else:
                if pending_msg:
                    calls.append(TraceCallMock(fn_actor_slot84, 0))
                calls.append(TraceCallMock(0x037B8284, 0))
                calls.append(TraceCallMock(0x0339BD70, 0))

        def emit_02770390():
            if not linked:
                calls.append(TraceCallMock(0x02770390, 0))
            else:
                calls.append(TraceCallMock(0x037B8284, 0))
                calls.append(TraceCallMock(0x0339BD70, 0))

        def emit_0277021c():
            if not linked:
                calls.append(TraceCallMock(0x0277021C, 0))

        def emit_026c0b58():
            if not linked:
                calls.append(TraceCallMock(0x026C0B58, 0))
            else:
                calls.append(TraceCallMock(fn_get_state, 0))
                calls.append(TraceCallMock(0x037B82E8, 1))

        def emit_0276fd5c():
            if not linked:
                calls.append(TraceCallMock(0x0276FD5C, carried))
            else:
                held = [TraceOutWrite(0, 1, 4, struct.pack(">I", actor))] if carried else []
                calls.append(TraceCallMock(0x03172CC0, carried, out_writes=held))
                if carried:
                    calls.append(TraceCallMock(0x03172D3C, 0x01800027))
                calls.append(TraceCallMock(0x031F9D20, 0))

        def emit_02d49f40():
            if not linked:
                calls.append(TraceCallMock(0x02D49F40, player_pos))
            else:
                calls.append(TraceCallMock(0x031F9DC0, 0))
                calls.append(TraceCallMock(0x031F9D20, 0))

        def emit_02770404():
            if not linked:
                calls.append(TraceCallMock(0x02770404, 0))
            else:
                if (not mgr_ptr or mgr_f20 > 0.0) and (state_f0 & 0xFF):
                    calls.append(TraceCallMock(0x0209C230, 0))
                calls.append(TraceCallMock(0x0294E104, 0))

        def emit_0277090c():
            calls.append(TraceCallMock(0x0339BD70 if linked else 0x0277090C, 0))

        calls = []
        seq_mgr = list(mgr_check_seq) if mgr_check_seq is not None else None

        def next_mgr():
            if seq_mgr:
                return seq_mgr.pop(0)
            return mgr_check

        calls.append(TraceCallMock(fn_rtti, rtti))
        calls.append(TraceCallMock(fn_get_state, state_ret))
        calls.append(TraceCallMock(0x0276F870, 0))
        calls.append(TraceCallMock(fn_get_child, child_ret))
        if not (rtti and state_ret and child_ret):
            calls.append(TraceCallMock(0x026C0D14, 0))
            return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
        if m_flags & 0x04:
            return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
        if not (m_flags & 0x01) and (state_f8 & 0x40):
            calls.append(TraceCallMock(0x0209C964, 0))
            if not linked:
                calls.append(TraceCallMock(0x0209C2A0, 0))
        calls.append(TraceCallMock(0x0276FE24, 0))
        if not linked:
            calls.append(TraceCallMock(0x030EA5E4, child_name_addr))
        else:
            calls.append(TraceCallMock(fn_child_type, 1))
        if mgr_ptr:
            calls.append(TraceCallMock(0x02A33EBC, next_mgr()))

        # "消失"
        emit_is_equal()
        if child_name_addr == s_disappear:
            calls.append(TraceCallMock(fn_child_finished, child_finished))
            done = bool(child_finished)
            if not done:
                calls.append(TraceCallMock(fn_child_failed, child_failed))
                done = bool(child_failed)
            if done:
                if m_state == 2:
                    emit_0276fa44()
                else:
                    calls.append(TraceCallMock(0x03797A04, 0))
            return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)

        # ModelWarpEffectFrames countdown
        if warp_ptr:
            calls.append(TraceCallMock(0x04005070, core_id))
            calls.append(TraceCallMock(0x037B13C8, 0))

        # "転倒"
        emit_is_equal()
        if child_name_addr == s_fall:
            calls.append(TraceCallMock(fn_child_finished, child_finished))
            done = bool(child_finished)
            if not done:
                calls.append(TraceCallMock(fn_child_failed, child_failed))
                done = bool(child_failed)
            if done:
                emit_disappear()
            return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)

        # "出現"
        emit_is_equal()
        if child_name_addr == s_appear:
            calls.append(TraceCallMock(fn_child_finished, child_finished))
            done = bool(child_finished)
            if not done:
                calls.append(TraceCallMock(fn_child_failed, child_failed))
                done = bool(child_failed)
            if done:
                if warp_alpha > 0.0:
                    calls.append(TraceCallMock(0x030E9BE0, 0))
                emit_0277021c()
                calls.append(TraceCallMock(0x0331E264, 0))
                emit_026c0b58()
            return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)

        # "プレイヤー騎乗"
        emit_is_equal()
        is_riding = child_name_addr == s_riding
        if mgr_ptr:
            if is_riding and (state_f8 & 0x08):
                hit = next_mgr()
                calls.append(TraceCallMock(0x02A33EBC, hit))
                if hit:
                    calls.append(TraceCallMock(0x02770274, f_02770274))
                    if f_02770274:
                        emit_disappear()
                        calls.append(TraceCallMock(fn_state_reset, 0))
                        calls.append(TraceCallMock(0x0209BD28, 0))
                        return TraceCase(
                            0x02770A14, [self_ptr], mem_patches=mem, calls=calls
                        )
            hit2 = next_mgr()
            calls.append(TraceCallMock(0x02A33EBC, hit2))
            if hit2 and mgr_f100:
                emit_disappear()
                calls.append(TraceCallMock(fn_state_reset, 0))
                calls.append(TraceCallMock(0x0209BD28, 0))
                return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)

        # aiIsChildChangeable
        calls.append(TraceCallMock(fn_child_changeable, child_changeable))
        cur_state = m_state
        if child_changeable:
            if water_rate > 0.5:
                emit_disappear()
                return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
            if mgr_ptr:
                calls.append(TraceCallMock(0x02A329A0, f_02a329a0))
                if not f_02a329a0:
                    emit_disappear()
                    return TraceCase(
                        0x02770A14, [self_ptr], mem_patches=mem, calls=calls
                    )
            emit_02d49f40()
            dx, dz = actor_x - player_x, actor_z - player_z
            if dx * dx + dz * dz > 100.0:
                emit_disappear()
                return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
            if not linked:
                calls.append(TraceCallMock(0x027702D4, f_027702d4))
                if f_027702d4:
                    emit_disappear()
                    return TraceCase(
                        0x02770A14, [self_ptr], mem_patches=mem, calls=calls
                    )
            else:
                calls.append(TraceCallMock(0x0209C1D4, f_027702d4))
                if not f_027702d4:
                    calls.append(TraceCallMock(0x0209C1D4, 0))
                if f_027702d4:
                    emit_disappear()
                    return TraceCase(
                        0x02770A14, [self_ptr], mem_patches=mem, calls=calls
                    )
            calls.append(TraceCallMock(0x0209C874, f_0209c874))
            if f_0209c874:
                emit_disappear()
                return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
            if flags_b78 & 0x08:
                emit_disappear()
                return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
            if ((flags_b78 & 0x04) and (state_f0 & 0xFF) == 0) or (flags_b78 & 0x10):
                emit_disappear()
                return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
            if world_ptr and world_45c > 6 and fog_ptr and fog_val > 0.5:
                emit_disappear()
                return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)
            if (flags_b7c & 0x300) and (state_f0 & 0xFF) == 0:
                emit_is_equal()
                if child_name_addr != s_fall:
                    emit_02770390()
                    return TraceCase(
                        0x02770A14, [self_ptr], mem_patches=mem, calls=calls
                    )
            calls.append(TraceCallMock(fn_child_failed, child_failed))
            rd_failed = False
            if child_failed:
                emit_is_equal()
                rd_failed = child_name_addr == s_riding
            if rd_failed or (m_flags & 0x02):
                if wheel_a_flag or wheel_b_flag or (flags_b78 & 0x01) or water_rate > 0.0:
                    emit_disappear()
            if cur_state == 1:
                emit_disappear()
                cur_state = 2
                if mgr_ptr:
                    calls.append(TraceCallMock(0x02A33EBC, next_mgr()))
            elif cur_state == 3:
                emit_0276fa44()
                cur_state = 4

        # Open/Close AS transition
        emit_0276fd5c()
        target_as = s_open if ((not mgr_ptr or mgr_f20 < 1000.0) and carried) else s_close
        calls.append(TraceCallMock(0x0370E458, cur_as_ss))
        emit_is_equal()
        if cur_as_addr != target_as:
            calls.append(TraceCallMock(0x0370DBDC if linked else 0x0370DCF8, 0))
        emit_02770404()
        calls.append(TraceCallMock(0x027704E0, 0))
        if cur_state == 0:
            emit_is_equal()
            if child_name_addr == s_not_ridden:
                emit_0277090c()
        calls.append(TraceCallMock(0x026C0D14, 0))
        return TraceCase(0x02770A14, [self_ptr], mem_patches=mem, calls=calls)

    # 1. Early null guards and demo-requested flag.
    yield make_case(rtti=0)
    yield make_case(state_ret=0)
    yield make_case(child_ret=0)
    yield make_case(m_flags=0x04)

    # 2. Init state (bit 0x01 clear, state[0x08] & 0x40).
    yield make_case(m_flags=0x00, state_f8=0x40, mgr_check=1)
    yield make_case(m_flags=0x01, state_f8=0x40, mgr_check=0)

    # 3. Disappear child ("消失").
    yield make_case(s_disappear, child_finished=0, child_failed=0, mgr_check=1)
    yield make_case(s_disappear, child_finished=1, m_state=2, mgr_check=1, pending_msg=0x1234)
    yield make_case(s_disappear, child_failed=1, m_state=2, mgr_check=1)
    yield make_case(s_disappear, child_finished=1, m_state=0, mgr_check=1)

    # 4. Warp effect frame countdown (positive, zero, negative, slots 0..3).
    yield make_case(s_fall, warp_ptr=p_warp, warp_alpha=1.0, slot0=0)
    yield make_case(s_fall, warp_ptr=p_warp, warp_alpha=0.25, slot0=1)
    yield make_case(s_fall, warp_ptr=p_warp, warp_alpha=0.1, slot0=2)
    yield make_case(s_fall, warp_ptr=p_warp, warp_alpha=0.5, slot0=3)

    # 5. Fall child ("転倒").
    yield make_case(s_fall, child_finished=0, child_failed=0, mgr_check=1)
    yield make_case(s_fall, child_finished=1, mgr_check=1)
    yield make_case(s_fall, child_failed=1, mgr_check=1)

    # 6. Appear child ("出現").
    yield make_case(s_appear, child_finished=0, child_failed=0)
    yield make_case(s_appear, child_finished=1, m_state=4, warp_alpha=0.5)
    yield make_case(s_appear, child_finished=1, m_state=0, warp_alpha=0.0)
    yield make_case(s_appear, child_failed=1, m_state=4, warp_alpha=0.0)

    # 7. Riding child ("プレイヤー騎乗") and mgr->mField100 checks.
    yield make_case(s_riding, state_f8=0x08, mgr_check=1, f_02770274=1)
    yield make_case(s_riding, state_f8=0x08, mgr_check_seq=[0, 1, 1, 1], f_02770274=0, mgr_f100=1)
    yield make_case(s_riding, state_f8=0x00, mgr_check=1, mgr_f100=1)
    yield make_case(s_riding, state_f8=0x08, mgr_check=0, mgr_f100=1)
    yield make_case(s_other, mgr_check=1, mgr_f100=1)
    yield make_case(s_other, mgr_ptr=0)

    # 8. aiIsChildChangeable paths.
    yield make_case(s_other, child_changeable=1, water_rate=0.6)
    yield make_case(s_other, child_changeable=1, water_rate=0.5, f_02a329a0=0)
    yield make_case(s_other, child_changeable=1, mgr_ptr=0, actor_x=11.0, player_x=0.0)
    yield make_case(s_other, child_changeable=1, actor_z=11.0, player_z=0.0)
    yield make_case(s_other, child_changeable=1, actor_x=10.0, player_x=0.0)
    yield make_case(s_other, child_changeable=1, f_027702d4=1)
    yield make_case(s_other, child_changeable=1, f_0209c874=1)
    yield make_case(s_other, child_changeable=1, flags_b78=0x08)
    yield make_case(s_other, child_changeable=1, flags_b78=0x04, state_f0=0)
    yield make_case(s_other, child_changeable=1, flags_b78=0x14, state_f0=1)
    yield make_case(s_other, child_changeable=1, flags_b78=0x10, state_f0=0)
    yield make_case(s_other, child_changeable=1, flags_b78=0x10, state_f0=1)
    yield make_case(s_other, child_changeable=1, flags_b78=0x04, state_f0=1)

    # 9. Forest fog check.
    yield make_case(s_other, child_changeable=1, world_ptr=0)
    yield make_case(s_other, child_changeable=1, world_45c=6, fog_val=0.9)
    yield make_case(s_other, child_changeable=1, world_45c=7, fog_ptr=0)
    yield make_case(s_other, child_changeable=1, world_45c=7, fog_val=0.5)
    yield make_case(s_other, child_changeable=1, world_45c=7, fog_val=0.6)

    # 10. Tipped over (flags_b7c & 0x300) and riding failed (mFlags & 0x02).
    yield make_case(s_other, child_changeable=1, flags_b7c=0x100, state_f0=0)
    yield make_case(s_other, child_changeable=1, flags_b7c=0x200, state_f0=1)
    yield make_case(s_riding, child_changeable=1, child_failed=1)
    yield make_case(s_not_ridden, child_changeable=1, child_failed=1)
    yield make_case(s_other, child_changeable=1, child_failed=1)
    yield make_case(s_other, child_changeable=1, m_flags=0x02, wheel_a_flag=1)
    yield make_case(s_other, child_changeable=1, m_flags=0x02, wheel_b_flag=1)
    yield make_case(s_other, child_changeable=1, m_flags=0x02, flags_b78=0x01)
    yield make_case(s_other, child_changeable=1, m_flags=0x02, water_rate=0.1)
    yield make_case(s_other, child_changeable=1, m_flags=0x02)

    # 11. switch (mState) inside changeable block.
    yield make_case(s_other, child_changeable=1, m_state=1, mgr_check=1)
    yield make_case(s_other, child_changeable=1, m_state=1, mgr_check=0)
    yield make_case(s_other, child_changeable=1, m_state=1, mgr_ptr=0)
    yield make_case(s_other, child_changeable=1, m_state=3)

    # 12. Open/Close animation selection and tail mState == 0 ("騎乗無し").
    yield make_case(s_other, mgr_ptr=0, carried=1, cur_as_addr=s_close)
    yield make_case(s_other, mgr_ptr=0, carried=1, cur_as_addr=s_open)
    yield make_case(s_other, mgr_ptr=0, carried=0, cur_as_addr=s_open)
    yield make_case(s_other, mgr_f20=999.0, carried=1, cur_as_addr=s_close)
    yield make_case(s_other, mgr_f20=1000.0, carried=1, cur_as_addr=s_open)
    yield make_case(s_other, mgr_f20=1000.0, carried=0, cur_as_addr=s_close)
    yield make_case(s_not_ridden, m_state=0, cur_as_addr=s_close, carried=0)
    yield make_case(s_not_ridden, m_state=4, cur_as_addr=s_close, carried=0)
    yield make_case(s_other, m_state=0, cur_as_addr=s_close, carried=0)


def _motorcycle_disappear_cases(linked):
    self_ptr = 0x88001000
    actor = 0x88002000
    result = 0x88003000
    name = 0x88003100
    name_vt = 0x88003200
    mgr = 0x88004000
    other_mgr = 0x88005000
    fn_assure = 0x88009000

    def make_case(mgr_ptr, can_clear=0, query_writes=()):
        mem = [
            _words(self_ptr, actor),
            _words(self_ptr + 0x3C, 0x12345678, 0x9ABCDEF0, 0xA5408000),
            _words(result, 0xFFFFFFFF),
            _words(name, 0x88003300, name_vt),
            _words(name_vt + 0x1C, fn_assure),
            _cstr(0x88003300, "Name"),
            TraceMemPatch(mgr + 0xFE, b"\x5a"),
            TraceMemPatch(other_mgr + 0xFE, b"\x5a"),
            _words(0x104637C0, mgr_ptr),
        ]
        calls = [] if linked else [TraceCallMock(0x0420CBD8, 0)]
        calls.append(TraceCallMock(fn_assure, 0))
        if not linked:
            calls.append(TraceCallMock(0x030EC604, 0))
        calls.append(TraceCallMock(0x037B8284, 0))
        calls.append(TraceCallMock(0x0339BD70, 0))
        if mgr_ptr:
            calls.append(TraceCallMock(0x02A33EBC, can_clear, out_writes=list(query_writes)))
        if linked:
            calls.extend(TraceCallMock(0x0378DA14, 0) for _ in range(32))
        else:
            calls.append(TraceCallMock(0x0420CD64, 0))
        return TraceCase(0x027700C0, [self_ptr, result, name], mem_patches=mem, calls=calls)

    yield make_case(0)
    yield make_case(mgr)
    yield make_case(mgr, can_clear=1)
    # The query sets the flag that keeps the manager's byte.
    yield make_case(mgr, can_clear=1, query_writes=[TraceOutWrite(1, 0, self_ptr + 0x44, b"\x01")])
    # The query replaces or clears the global; the first manager is still the one updated.
    for value in (other_mgr, 0):
        yield make_case(
            mgr,
            can_clear=1,
            query_writes=[TraceOutWrite(1, 0, 0x104637C0, struct.pack(">I", value))],
        )


def cases(linked=True):
    player = 0x88001000
    yield from _speed_cases(player, linked)
    yield from _turn_cases(player)
    yield from _orientation_cases(player)
    yield from _motorcycle_calc_cases(linked)
    yield from _motorcycle_disappear_cases(linked)
