"""Synthetic traces for uking::query::CheckActorAction{,13,14_2}::doQuery."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

QUERY = 0x88001000
ACTOR = 0x88002000
ACTOR_VT = 0x88003000
ROOT_AI = 0x88004000
ROOT_VT = 0x88004100
INFO = 0x88005000
SUB_NAME = 0x88005100
CUSTOM_NAME = 0x88005200
OVR_NAME = 0x88006000
ACT_NAME = 0x88006100
TMP_STR = 0x88006200

FN_ACTOR_RTTI = 0x04009000
FN_GET_ACTION = 0x04009004
FN_GET_DEMO_ACTION = 0x04009008
FN_BLOCK_MOVE = 0x04004FD0
FN_REPLACE_IMPL = 0x030B1314
FN_ASSURE_TERM = 0x030B0FBC
FN_SS_ASSURE = 0x030B0C38
FN_IS_DEMO_ROOT_AI = 0x0315AEB8
FN_SS_INCLUDE = 0x02A46764
FN_SS_REPLACE = 0x02A46920
FN_SS_CTOR = 0x02A46714
FN_SS_DTOR = 0x02A46700
FN_FIXED_DTOR = 0x02A46A08
FN_MATCH_ACTION = 0x02B40070
FN_CHECK_ARRIVAL = 0x02B40524

SS_VTABLE = 0x10263910
RTTI_GUARD = 0x104868F4

STR_TRANSITION = "/遷移待機".encode("utf-8")
STR_WAKE_UP = "/身体を起こす".encode("utf-8")
STR_MEETING = b"Meeting"
STR_MEETING_ARRIVE = "Meeting/到着".encode("utf-8")
STR_MEETING_TURN = "Meeting/振り返る".encode("utf-8")
STR_MEETING_PLAIN = "Meeting/Idle".encode("utf-8")
STR_SLEEP_LIT = b"Sleep"
STR_TERROR_LIT = b"Terror"
STR_SLEEP = "Root/Sleep".encode("utf-8")
STR_WANDER = "/Root/Timeline/Wander/Wait".encode("utf-8")
STR_WANDER2 = "/Root/Timeline/Wander2/Wait".encode("utf-8")
STR_WANDER_PREFIX = b"/Root/Timeline/Wander/"
STR_WANDER2_PREFIX = b"/Root/Timeline/Wander2/"
STR_MOVE = "移動".encode("utf-8")
STR_ARRIVE = "到着".encode("utf-8")
STR_SLASH_ARRIVE = "/到着".encode("utf-8")
STR_SLASH_TURN = "/振り返る".encode("utf-8")
STR_REPL_WAIT = "X/到着".encode("utf-8")
STR_REPL_MOVE = "Custom/移動".encode("utf-8")
STR_TRANSITION_PARTIAL = "/遷X".encode("utf-8")

# Long filler with partial prefixes to exercise loop advances, byte mismatches, and misses.
STR_LONG_MISS = "/Root/Timeline/WanderX/MeetX/SleX/TerrX/遷移X/身体X".encode("utf-8")
STR_LONG_PARTIAL = "Z/遷移X/身体X/MeetX/到X/振りX/SleX/TerrX".encode("utf-8")
STR_PARTIAL_PREFIX = "/選/遷移/身体/到/振り/Meet/Slee/Terr/Root/Timeline/W".encode("utf-8")
STR_REPL_MEETING_ARRIVE = "Custom/到X/到着".encode("utf-8")
STR_REPL_MEETING_TURN = "Custom/振X/振り返る".encode("utf-8")
STR_REPL_MEETING_MISS = "Custom/到X/振X/Idle/ExtraPaddingText".encode("utf-8")


def _words(at, *values):
    return TraceMemPatch(at, struct.pack(f">{len(values)}I", *values))


def _cstr(at, text):
    data = text if isinstance(text, bytes) else text.encode("utf-8")
    return TraceMemPatch(at, data + b"\x00")


def _copy_mock(data):
    clipped = data[:63]
    return TraceCallMock(
        FN_BLOCK_MOVE, out_writes=[TraceOutWrite(0, 0, 0, clipped)] if clipped else []
    )


def _replace_mock(data):
    return TraceCallMock(
        FN_REPLACE_IMPL, out_writes=[TraceOutWrite(0, 0, 0, data + b"\x00")]
    )


def _contains_calls(haystack, needle, linked):
    idx = haystack.find(needle)
    if linked:
        return [], (idx >= 0)
    calls = [TraceCallMock(FN_ASSURE_TERM), TraceCallMock(FN_SS_ASSURE)]
    max_pos = len(haystack) - len(needle)
    if max_pos >= 0:
        steps = (idx + 1) if idx >= 0 else (max_pos + 1)
        calls.extend([TraceCallMock(FN_SS_ASSURE)] * (steps * 3))
    return calls, (idx >= 0)


def _contains_fixed_calls(haystack, needle, linked):
    idx = haystack.find(needle)
    if linked:
        return [], (idx >= 0)
    calls = [TraceCallMock(FN_ASSURE_TERM), TraceCallMock(FN_ASSURE_TERM), TraceCallMock(FN_SS_ASSURE)]
    max_pos = len(haystack) - len(needle)
    if max_pos >= 0:
        steps = (idx + 1) if idx >= 0 else (max_pos + 1)
        calls.extend([TraceCallMock(FN_SS_ASSURE)] * (steps * 3))
    return calls, (idx >= 0)


def _replace_calls(new_data, linked):
    calls = []
    if not linked:
        calls.extend([TraceCallMock(FN_ASSURE_TERM), TraceCallMock(FN_ASSURE_TERM)])
    calls.append(_replace_mock(new_data))
    return calls


def _base_patches(
    *,
    actor=ACTOR,
    action_name=b"",
    override=b"",
    flags=0,
    sub_state=0,
    is_demo=False,
    info=INFO,
    sub_name=b"Meeting",
    custom_name=b"",
    guard=1,
    rtti_val=0,
):
    patches = [
        _words(RTTI_GUARD, guard, rtti_val),
        _words(QUERY, actor),
        _words(QUERY + 0x10, ACT_NAME, SS_VTABLE),
        _cstr(ACT_NAME, action_name),
        _words(ACTOR + 0x0E8, ACTOR_VT),
        _words(ACTOR_VT + 0x0C, FN_ACTOR_RTTI),
        _words(ACTOR + 0x390, ROOT_AI),
        _words(ROOT_AI + 0x0C, ROOT_VT),
        _words(ROOT_AI + 0x18, 0 if is_demo else 1),
        _words(ROOT_VT + 0xAC, FN_GET_ACTION),
        _words(ROOT_VT + 0xFC, FN_GET_DEMO_ACTION),
        _words(ACTOR + 0x404, info),
        _words(ACTOR + 0x714, OVR_NAME, SS_VTABLE),
        _cstr(OVR_NAME, override),
        _words(ACTOR + 0x8E8, sub_state & 0xFFFFFFFF),
        _words(ACTOR + 0xB34, flags & 0xFFFFFFFF),
    ]
    if info:
        patches.extend(
            [
                _words(INFO + 0x50, SUB_NAME, SS_VTABLE),
                _cstr(SUB_NAME, sub_name),
                _words(INFO + 0x60, CUSTOM_NAME),
                _cstr(CUSTOM_NAME, custom_name),
            ]
        )
    return patches


def _action_read_calls(override, is_demo, linked):
    calls = []
    if override:
        if not linked:
            calls.extend([TraceCallMock(FN_SS_ASSURE), TraceCallMock(FN_SS_ASSURE)])
        calls.append(_copy_mock(override))
        return calls
    if not linked:
        calls.append(TraceCallMock(FN_IS_DEMO_ROOT_AI, 1 if is_demo else 0))
    calls.append(TraceCallMock(FN_GET_DEMO_ACTION if is_demo else FN_GET_ACTION))
    return calls


def _check_actor_action_cases(linked=True):
    entry = 0x02A44894

    def table_calls(n_pairs, hit_idx):
        out = []
        for i in range(n_pairs):
            if not linked:
                out.append(TraceCallMock(FN_SS_CTOR, TMP_STR))
                out.append(TraceCallMock(FN_SS_CTOR, TMP_STR + 8))
            out.append(TraceCallMock(FN_SS_REPLACE))
            if not linked:
                out.append(TraceCallMock(FN_SS_DTOR))
                out.append(TraceCallMock(FN_SS_DTOR))
            out.append(TraceCallMock(FN_SS_INCLUDE, 1 if i == hit_idx else 0))
            if i == hit_idx:
                break
        return out

    def arrive_probe(hit):
        out = []
        if not linked:
            out.append(TraceCallMock(FN_SS_CTOR, TMP_STR))
        out.append(TraceCallMock(FN_SS_INCLUDE, 1 if hit else 0))
        if not linked:
            out.append(TraceCallMock(FN_SS_DTOR))
        return out

    def make_case(
        action_name=b"Idle",
        override=b"Idle",
        flags=0,
        sub_state=0,
        is_demo=False,
        info=INFO,
        sub_name=b"Meeting",
        rtti_ok=1,
        guard=1,
        actor=ACTOR,
        repl_wait=STR_REPL_WAIT,
        repl_meeting=b"",
        repl_meeting2=b"",
        move_hit=-1,
        arrive_hit=-1,
    ):
        calls = []
        if not linked:
            calls.extend([TraceCallMock(FN_ASSURE_TERM), TraceCallMock(FN_SS_ASSURE)])
        if action_name:
            if not linked:
                calls.append(TraceCallMock(FN_SS_ASSURE))
            calls.append(_copy_mock(action_name))
        if actor:
            calls.append(TraceCallMock(FN_ACTOR_RTTI, rtti_ok))
        if not actor or not rtti_ok:
            if not linked:
                calls.append(TraceCallMock(FN_FIXED_DTOR))
        else:
            if not linked:
                calls.append(TraceCallMock(FN_ASSURE_TERM))
            calls.extend(_action_read_calls(override, is_demo, linked))
            cur = override[:63]
            act = action_name[:63]
            if flags & 0x00100000:
                c, hit = _contains_calls(cur, STR_TRANSITION, linked)
                calls.extend(c)
                if hit:
                    calls.extend(_replace_calls(repl_wait, linked))
                    cur = repl_wait
                else:
                    c, hit = _contains_calls(cur, STR_WAKE_UP, linked)
                    calls.extend(c)
                    if hit:
                        calls.extend(_replace_calls(repl_wait, linked))
                        cur = repl_wait
            c, hit = _contains_calls(cur, STR_MEETING, linked)
            calls.extend(c)
            if hit and info:
                if not linked:
                    calls.extend([TraceCallMock(FN_SS_ASSURE)] * 3)
                if sub_name != STR_MEETING:
                    calls.extend(_replace_calls(repl_meeting, linked))
                    cur = repl_meeting
                    c, hit = _contains_calls(cur, STR_SLASH_ARRIVE, linked)
                    calls.extend(c)
                    if hit:
                        calls.extend(_replace_calls(repl_meeting2, linked))
                        cur = repl_meeting2
                    else:
                        c, hit = _contains_calls(cur, STR_SLASH_TURN, linked)
                        calls.extend(c)
                        if hit:
                            calls.extend(_replace_calls(repl_meeting2, linked))
                            cur = repl_meeting2
            done = False
            if flags & 0x00080000:
                c, hit = _contains_calls(cur, STR_SLEEP_LIT, linked)
                calls.extend(c)
                if not hit:
                    done = True
            if not done:
                c, hit = _contains_calls(act, STR_TERROR_LIT, linked)
                calls.extend(c)
                if hit and sub_state > 0:
                    done = True
            if not done:
                c, hit = _contains_fixed_calls(cur, act, linked)
                calls.extend(c)
                if not hit:
                    c, hit_move = _contains_calls(act, STR_MOVE, linked)
                    calls.extend(c)
                    if not linked:
                        calls.append(TraceCallMock(FN_SS_DTOR))
                    if hit_move:
                        calls.extend(table_calls(6, move_hit))
                    else:
                        hit_arr = STR_ARRIVE in act
                        calls.extend(arrive_probe(hit_arr))
                        if hit_arr:
                            calls.extend(table_calls(3, arrive_hit))
                if not linked:
                    calls.extend([TraceCallMock(FN_FIXED_DTOR), TraceCallMock(FN_FIXED_DTOR)])
        return TraceCase(
            entry,
            [QUERY],
            mem_patches=_base_patches(
                actor=actor,
                action_name=action_name,
                override=override,
                flags=flags,
                sub_state=sub_state,
                is_demo=is_demo,
                info=info,
                sub_name=sub_name,
                guard=guard,
            ),
            calls=calls,
        )

    yield make_case(actor=0, guard=0, action_name=b"", override=b"")
    yield make_case(rtti_ok=0)
    yield make_case(action_name=b"Idle", override=b"Idle")
    yield make_case(action_name=b"Idle", override=b"A" * 68)
    yield make_case(action_name=b"A" * 68, override=b"Idle")
    yield make_case(action_name=b"Idle", override=b"", is_demo=True)
    yield make_case(action_name=b"Idle", override=b"", is_demo=False)

    yield make_case(override=b"P" + STR_TRANSITION, flags=0x00100000)
    yield make_case(override=STR_TRANSITION_PARTIAL + STR_WAKE_UP, flags=0x00100000)
    yield make_case(override=STR_LONG_MISS, flags=0x00100000)

    yield make_case(override=b"X" + STR_MEETING_PLAIN, info=0)
    yield make_case(override=b"X" + STR_MEETING_PLAIN, sub_name=b"Meeting")
    yield make_case(
        override=b"X/M" + STR_MEETING_ARRIVE,
        sub_name=b"Custom",
        repl_meeting=STR_REPL_MEETING_ARRIVE,
        repl_meeting2=STR_REPL_MOVE,
    )
    yield make_case(
        override=b"X/M" + STR_MEETING_TURN,
        sub_name=b"Custom",
        repl_meeting=STR_REPL_MEETING_TURN,
        repl_meeting2=STR_REPL_MOVE,
    )
    yield make_case(
        override=b"X/M" + STR_MEETING_PLAIN,
        sub_name=b"Custom",
        repl_meeting=STR_REPL_MEETING_MISS,
    )
    yield make_case(override=STR_PARTIAL_PREFIX)

    yield make_case(override=STR_LONG_MISS, flags=0x00080000)
    yield make_case(override=STR_PARTIAL_PREFIX, flags=0x00080000)
    yield make_case(action_name=b"Sleep", override=b"SlX/" + STR_SLEEP, flags=0x00080000)

    yield make_case(action_name=b"TeX/Terror", override=STR_LONG_MISS, sub_state=1)
    yield make_case(action_name=b"TeX/Terror", override=STR_LONG_MISS, sub_state=0)
    yield make_case(action_name=b"Walk", override=b"WaX/Root/Walk")

    yield make_case(action_name=b"X" + STR_MOVE, override=STR_LONG_MISS, move_hit=0)
    yield make_case(action_name=b"X" + STR_MOVE, override=STR_LONG_MISS, move_hit=5)
    yield make_case(action_name=b"X" + STR_MOVE, override=STR_LONG_MISS, move_hit=-1)
    yield make_case(
        action_name=b"X" + STR_ARRIVE, override=STR_LONG_MISS, sub_state=2, arrive_hit=0
    )
    yield make_case(
        action_name=b"X" + STR_ARRIVE, override=STR_LONG_MISS, sub_state=3, arrive_hit=2
    )
    yield make_case(action_name=b"X" + STR_ARRIVE, override=STR_LONG_MISS, arrive_hit=-1)
    yield make_case(action_name=STR_PARTIAL_PREFIX, override=b"Other")


def _numbered_cases(entry, has_transition_wait, linked=True):
    def make_case(
        override=b"Idle",
        flags=0,
        sub_state=0,
        is_demo=False,
        info=INFO,
        sub_name=b"Meeting",
        custom_name=b"",
        rtti_ok=1,
        guard=1,
        actor=ACTOR,
        repl_wait=STR_REPL_WAIT,
        repl_meeting=b"",
        repl_meeting2=b"",
        label_match=0,
        label_arrival=-1,
    ):
        calls = []
        if actor:
            calls.append(TraceCallMock(FN_ACTOR_RTTI, rtti_ok))
        if actor and rtti_ok:
            if not linked:
                calls.append(TraceCallMock(FN_ASSURE_TERM))
            calls.extend(_action_read_calls(override, is_demo, linked))
            cur = override[:63]
            done = False
            if flags & 0x00080000:
                c, hit = _contains_calls(cur, STR_SLEEP_LIT, linked)
                calls.extend(c)
                if not hit:
                    done = True
            if not done:
                if flags & 0x00100000:
                    if has_transition_wait:
                        c, hit = _contains_calls(cur, STR_TRANSITION, linked)
                        calls.extend(c)
                        if hit:
                            calls.extend(_replace_calls(repl_wait, linked))
                            cur = repl_wait
                        else:
                            c, hit = _contains_calls(cur, STR_WAKE_UP, linked)
                            calls.extend(c)
                            if hit:
                                calls.extend(_replace_calls(repl_wait, linked))
                                cur = repl_wait
                    else:
                        c, hit = _contains_calls(cur, STR_WAKE_UP, linked)
                        calls.extend(c)
                        if hit:
                            calls.extend(_replace_calls(repl_wait, linked))
                            cur = repl_wait
                        else:
                            # Wii U v208 repeats the wake-up check on the miss path.
                            c, hit = _contains_calls(cur, STR_WAKE_UP, linked)
                            calls.extend(c)
                            if hit:
                                calls.extend(_replace_calls(repl_wait, linked))
                                cur = repl_wait
                c, hit = _contains_calls(cur, STR_MEETING, linked)
                calls.extend(c)
                if hit and info:
                    if not linked:
                        calls.extend([TraceCallMock(FN_SS_ASSURE)] * 3)
                    if sub_name != STR_MEETING:
                        calls.extend(_replace_calls(repl_meeting, linked))
                        cur = repl_meeting
                        c, hit = _contains_calls(cur, STR_SLASH_ARRIVE, linked)
                        calls.extend(c)
                        if hit:
                            calls.extend(_replace_calls(repl_meeting2, linked))
                            cur = repl_meeting2
                        else:
                            c, hit = _contains_calls(cur, STR_SLASH_TURN, linked)
                            calls.extend(c)
                            if hit:
                                calls.extend(_replace_calls(repl_meeting2, linked))
                                cur = repl_meeting2
                matched = False
                for i in range(6):
                    if i == label_match:
                        calls.append(TraceCallMock(FN_MATCH_ACTION, 1))
                        matched = True
                        break
                    calls.append(TraceCallMock(FN_MATCH_ACTION, 0))
                    if i == label_arrival:
                        calls.append(TraceCallMock(FN_CHECK_ARRIVAL, 1))
                        matched = True
                        break
                    calls.append(TraceCallMock(FN_CHECK_ARRIVAL, 0))
                if not matched:
                    prefix = STR_WANDER_PREFIX if has_transition_wait else STR_WANDER2_PREFIX
                    c, _ = _contains_calls(cur, prefix, linked)
                    calls.extend(c)
        return TraceCase(
            entry,
            [QUERY],
            mem_patches=_base_patches(
                actor=actor,
                override=override,
                flags=flags,
                sub_state=sub_state,
                is_demo=is_demo,
                info=info,
                sub_name=sub_name,
                custom_name=custom_name,
                guard=guard,
            ),
            calls=calls,
        )

    yield make_case(actor=0, guard=0, override=b"")
    yield make_case(rtti_ok=0)
    yield make_case(override=b"Idle")
    yield make_case(override=b"A" * 68)
    yield make_case(override=b"", is_demo=True)
    yield make_case(override=b"", is_demo=False)
    yield make_case(override=STR_LONG_MISS, flags=0x00080000)
    yield make_case(override=STR_PARTIAL_PREFIX, flags=0x00080000)
    yield make_case(override=b"SlX/" + STR_SLEEP, flags=0x00080000)
    if has_transition_wait:
        yield make_case(override=b"P" + STR_TRANSITION, flags=0x00100000)
    yield make_case(override=STR_TRANSITION_PARTIAL + STR_WAKE_UP, flags=0x00100000)
    yield make_case(override=STR_LONG_MISS, flags=0x00100000)
    yield make_case(override=b"X/M" + STR_MEETING_PLAIN, info=0)
    yield make_case(override=b"X/M" + STR_MEETING_PLAIN, sub_name=b"Meeting")
    yield make_case(
        override=b"X/M" + STR_MEETING_ARRIVE,
        sub_name=b"Custom",
        custom_name=b"X",
        repl_meeting=STR_REPL_MEETING_ARRIVE,
        repl_meeting2=STR_REPL_MOVE,
    )
    yield make_case(
        override=b"X/M" + STR_MEETING_TURN,
        sub_name=b"Custom",
        repl_meeting=STR_REPL_MEETING_TURN,
        repl_meeting2=STR_REPL_MOVE,
    )
    yield make_case(
        override=b"X/M" + STR_MEETING_PLAIN,
        sub_name=b"Custom",
        repl_meeting=STR_REPL_MEETING_MISS,
    )
    yield make_case(override=STR_PARTIAL_PREFIX)

    for hit in range(6):
        yield make_case(override=b"Other", label_match=hit)
        for sub_state in (2, 3):
            yield make_case(
                override=b"Other", sub_state=sub_state, label_match=-1, label_arrival=hit
            )

    wander = (b"X" + STR_WANDER) if has_transition_wait else (b"X" + STR_WANDER2)
    yield make_case(override=wander, label_match=-1)
    yield make_case(override=STR_LONG_MISS, label_match=-1)
    yield make_case(override=STR_LONG_PARTIAL, label_match=-1)


def _check_player_state_cases(linked=True):
    entry = 0x02A70A10
    q = 0x88011000
    state_ptr = 0x88011100
    mgr = 0x88012000
    sub_mgr = 0x88012400
    sub_vt = 0x88012500
    sub_a = 0x88012600
    sub_b = 0x88012700
    player = 0x88013000
    player_vt = 0x88013100
    as_list = 0x88013200
    as_str = 0x88013300
    str_buf = 0x88013400
    mounted = 0x88014000
    mounted_vt = 0x88014100
    lock = 0x88015000
    base_handle = 0x88015100
    obj = 0x88015200

    fn_player_rtti = 0x04009100
    fn_sub_rtti = 0x04009104
    fn_mounted_rtti = 0x04009108
    fn_acquire = 0x02D41C94
    fn_get_player = 0x02D49824
    fn_get_sub_mgr = 0x02D49828
    fn_get_as_name = 0x0370E458
    fn_get_mounted = 0x0378AF4C
    fn_get_actor_proc = 0x030E13C4
    fn_check16 = 0x0351A774
    fn_dual_flag = 0x02C1B7BC
    fn_lock = 0x0378D87C
    fn_resolve = 0x0378D8DC
    fn_unlock = 0x030BB69C
    fn_set_proc = 0x031F9DC0
    fn_access_dtor = 0x031F9D70
    fn_access_release = 0x031F9D20
    fn_st9 = 0x02D41258
    fn_st10 = 0x02D41160
    fn_st4 = 0x02D3BE6C
    fn_st21_flag = 0x02D3EC34

    ro_pre = 0x10193ABC
    ro_eq_a = 0x10193AC4
    ro_eq_b = 0x10193ADC
    ro_eq_23 = 0x10193AD0
    ro_sub_26 = 0x10193AEC

    def base_patches(state, *, mgr_val=0, world_val=0):
        return [
            _words(q + 0x10, state_ptr),
            _words(state_ptr, state & 0xFFFFFFFF),
            _words(0x10463F38, mgr_val),
            _words(0x1046378C, world_val),
            _words(0x10485CD8, 1, 0x101938C0),
            _words(0x10486D90, 1, 0x101C078C),
        ]

    def access_dtor_calls():
        return [TraceCallMock(fn_access_release if linked else fn_access_dtor, 0)]

    def acquire_null_calls():
        return [] if linked else [TraceCallMock(fn_acquire, 0)]

    def make_flag_case(state, fn_target, ret=0):
        if linked:
            return TraceCase(entry, [q], mem_patches=base_patches(state, mgr_val=0), calls=access_dtor_calls())
        return TraceCase(
            entry,
            [q],
            mem_patches=base_patches(state, mgr_val=0),
            calls=[TraceCallMock(fn_acquire, 0), TraceCallMock(fn_target, ret), *access_dtor_calls()],
        )

    # Out of range switch values.
    yield TraceCase(entry, [q], mem_patches=base_patches(-1), calls=[])
    yield TraceCase(entry, [q], mem_patches=base_patches(29), calls=[])

    # Simple state checks (0..10, 12..15, 17..20, 24, 25).
    simple_targets = {
        0: 0x02D3E248,
        1: 0x02D3E344,
        2: 0x02D3F130,
        3: 0x02D40F64,
        4: 0x02D3BE6C,
        5: 0x02D3EF30,
        6: 0x02D40D64,
        7: 0x02D40E60,
        8: 0x02D41068,
        9: fn_st9,
        10: fn_st10,
        12: 0x02D3E838,
        13: 0x02D3DA10,
        14: 0x02D3F434,
        15: 0x02D3FA64,
        17: 0x02D3C8A0,
        18: 0x02D3E14C,
        19: 0x02D3C4F8,
        20: 0x02D3F748,
        24: 0x02D3E440,
        25: 0x02D3C62C,
    }
    for st, target in simple_targets.items():
        if linked and st in (8, 9, 10):
            for ret in (0, 1):
                yield TraceCase(
                    entry,
                    [q],
                    mem_patches=base_patches(st, mgr_val=0),
                    calls=[TraceCallMock(target, ret), *access_dtor_calls()],
                )
        else:
            yield make_flag_case(st, target, 0)
            if not linked:
                yield make_flag_case(st, target, 1)

    # Case 11: state9 || state10.
    for r9, r10 in ((1, 0), (0, 1), (0, 0)):
        calls = []
        if not linked:
            calls.append(TraceCallMock(fn_acquire, 0))
        calls.append(TraceCallMock(fn_st9, r9))
        calls.extend(access_dtor_calls())
        if not r9:
            if not linked:
                calls.append(TraceCallMock(fn_acquire, 0))
            calls.append(TraceCallMock(fn_st10, r10))
            calls.extend(access_dtor_calls())
        yield TraceCase(entry, [q], mem_patches=base_patches(11, mgr_val=0), calls=calls)

    # Case 16: world state manager check.
    yield TraceCase(entry, [q], mem_patches=base_patches(16, world_val=0xFFFFFFEC), calls=[])
    for ret in (0, 1):
        yield TraceCase(
            entry,
            [q],
            mem_patches=base_patches(16, world_val=mgr),
            calls=[TraceCallMock(fn_check16, ret)],
        )

    # Case 21: player flag or AS name prefix/equality checks.
    def case21_patches(text=None, as_ptr=None):
        patches = base_patches(21, mgr_val=0) + [
            _cstr(ro_pre, b"Pre"),
            _cstr(ro_eq_a, b"EqA"),
            _cstr(ro_eq_b, b"EqB"),
            _words(player + 0x394, as_list),
            _words(as_str, as_ptr if as_ptr is not None else str_buf, SS_VTABLE),
        ]
        if text is not None:
            patches.append(_cstr(str_buf, text))
        return patches

    def case21_calls(player_ret=player, include_assure=0):
        calls = acquire_null_calls()
        if not linked:
            calls.append(TraceCallMock(fn_st21_flag, 0))
        calls.extend(access_dtor_calls())
        calls.append(TraceCallMock(fn_get_player, player_ret))
        if player_ret:
            calls.append(TraceCallMock(fn_get_as_name, as_str))
            if not linked:
                calls.extend([TraceCallMock(FN_SS_ASSURE)] * include_assure)
        return calls

    yield TraceCase(entry, [q], mem_patches=case21_patches(b"Other"), calls=case21_calls(0))
    for text, assure_n in (
        (b"Pre", 0),
        (b"PreLong", 0),
        (b"PrX", 6),
        (b"EqA", 3),
        (b"EqX", 6),
        (b"Z", 6),
        (b"EqB", 6),
    ):
        yield TraceCase(entry, [q], mem_patches=case21_patches(text), calls=case21_calls(player, assure_n))
    yield TraceCase(entry, [q], mem_patches=case21_patches(as_ptr=ro_eq_a), calls=case21_calls(player, 3))
    yield TraceCase(entry, [q], mem_patches=case21_patches(as_ptr=ro_eq_b), calls=case21_calls(player, 6))

    # Case 22: mounted actor link resolution and bit-2 check.
    def case22_test(link_id, lock_ret=0, proc_ret=0, rtti_ok=0, obj_ret=0, obj_flags=0):
        patches = base_patches(22, mgr_val=mgr) + [
            _words(mgr + 0x40, base_handle, link_id & 0xFFFFFFFF, 0),
            _words(mounted + 0xE8, mounted_vt),
            _words(mounted_vt + 0x0C, fn_mounted_rtti),
            _words(obj, obj_flags & 0xFFFFFFFF),
        ]
        calls = []
        if link_id == -1:
            calls.append(TraceCallMock(fn_set_proc, 0))
        else:
            calls.append(TraceCallMock(fn_lock, lock_ret))
            calls.append(TraceCallMock(fn_resolve, proc_ret))
            if proc_ret:
                calls.append(TraceCallMock(fn_mounted_rtti, rtti_ok))
                calls.append(TraceCallMock(fn_set_proc, 0))
            if lock_ret:
                calls.append(TraceCallMock(fn_unlock, 0))
        calls.append(TraceCallMock(fn_get_actor_proc, obj_ret))
        calls.extend(access_dtor_calls())
        return TraceCase(entry, [q], mem_patches=patches, calls=calls)

    yield case22_test(-1, obj_ret=0)
    yield case22_test(1, lock_ret=0, proc_ret=0, obj_ret=0)
    yield case22_test(1, lock_ret=lock, proc_ret=mounted, rtti_ok=0, obj_ret=0)
    for flags in (0x0, 0x4, 0x8, 0xFFFFFFFF):
        yield case22_test(1, lock_ret=lock, proc_ret=mounted, rtti_ok=1, obj_ret=obj, obj_flags=flags)

    # Case 23: player AS name equality check.
    def case23_patches(text=None, as_ptr=None):
        patches = base_patches(23, mgr_val=mgr) + [
            _cstr(ro_eq_23, b"Eq23"),
            _words(player + 0x394, as_list),
            _words(as_str, as_ptr if as_ptr is not None else str_buf, SS_VTABLE),
        ]
        if text is not None:
            patches.append(_cstr(str_buf, text))
        return patches

    yield TraceCase(entry, [q], mem_patches=case23_patches(b"Eq23"), calls=[TraceCallMock(fn_get_player, 0)])
    for text in (b"Eq23", b"Eq2X", b"Nope"):
        calls = [TraceCallMock(fn_get_player, player), TraceCallMock(fn_get_as_name, as_str)]
        if not linked:
            calls.extend([TraceCallMock(FN_SS_ASSURE)] * 3)
        yield TraceCase(entry, [q], mem_patches=case23_patches(text), calls=calls)
    calls = [TraceCallMock(fn_get_player, player), TraceCallMock(fn_get_as_name, as_str)]
    if not linked:
        calls.extend([TraceCallMock(FN_SS_ASSURE)] * 3)
    yield TraceCase(entry, [q], mem_patches=case23_patches(as_ptr=ro_eq_23), calls=calls)

    # Case 26: mounted actor name substring search.
    def case26_test(player_ret=player, mounted_ret=mounted, rtti_ok=1, text=b"Sub", as_ptr=None):
        patches = base_patches(26, mgr_val=mgr) + [
            _cstr(ro_sub_26, b"Sub"),
            _words(mounted + 0xE8, mounted_vt),
            _words(mounted_vt + 0x0C, fn_mounted_rtti),
            _words(mounted + 0x04, as_ptr if as_ptr is not None else str_buf, SS_VTABLE),
            _cstr(str_buf, text),
        ]
        calls = [TraceCallMock(fn_get_player, player_ret)]
        if player_ret:
            calls.append(TraceCallMock(fn_get_mounted, mounted_ret))
            if mounted_ret:
                calls.append(TraceCallMock(fn_mounted_rtti, rtti_ok))
                if rtti_ok and not linked:
                    calls.extend([TraceCallMock(FN_SS_ASSURE)] * 20)
        return TraceCase(entry, [q], mem_patches=patches, calls=calls)

    yield case26_test(player_ret=0)
    yield case26_test(mounted_ret=0)
    yield case26_test(rtti_ok=0)
    for text in (b"Su", b"Sub", b"xxSuXSub", b"SuXSuY", b"None"):
        yield case26_test(text=text)
    yield case26_test(as_ptr=ro_sub_26)

    # Cases 27 and 28: dual-parts flag check or fallback to state 4.
    for st, req_both in ((27, 0), (28, 1)):
        # sub_mgr == 0 falls back to checkPlayerFlag(state 4).
        yield TraceCase(
            entry,
            [q],
            mem_patches=base_patches(st, mgr_val=0),
            calls=[
                TraceCallMock(fn_get_sub_mgr, 0),
                *([] if linked else [TraceCallMock(fn_acquire, 0), TraceCallMock(fn_st4, 0)]),
                *access_dtor_calls(),
            ],
        )
        # sub_mgr != 0 calls checkActorDualPartsFlag (0x02c1b7bc).
        for fa, fb in ((0, 0), (1, 0), (0, 1), (1, 1)):
            patches = base_patches(st, mgr_val=mgr) + [
                _words(sub_mgr + 0xE8, sub_vt),
                _words(sub_vt + 0x0C, fn_sub_rtti),
                _words(sub_mgr + 0x9DC, sub_a, sub_b),
                TraceMemPatch(sub_a + 0x129, bytes([fa])),
                TraceMemPatch(sub_b + 0x129, bytes([fb])),
            ]
            calls = [TraceCallMock(fn_get_sub_mgr, sub_mgr)]
            if linked:
                calls.append(TraceCallMock(fn_sub_rtti, 1))
            else:
                calls.append(TraceCallMock(fn_dual_flag, 1 if (fa and fb if req_both else (fa or fb)) else 0))
            yield TraceCase(entry, [q], mem_patches=patches, calls=calls)


def _ganon_throw_multi_destroy_cases(linked=True):
    entry = 0x02649994
    self_addr = 0x88021000
    actor = 0x88022000
    actor_vt = 0x88022100
    child = 0x88023000
    child_vt = 0x88023100
    link_base = 0x88024000
    link_data = 0x88024100
    lock = 0x88025000
    part_buf = 0x88026000

    fn_actor_rtti = 0x04009200
    fn_child_rtti = 0x04009204
    fn_find_link = 0x031271F0
    fn_lock = 0x0378D87C
    fn_resolve = 0x0378D8DC
    fn_unlock = 0x030BB69C
    fn_set_proc = 0x031F9DC0
    fn_release_part = 0x030E0984
    fn_unregister = 0x03126CB0
    fn_access_dtor = 0x031F9D70
    fn_access_release = 0x031F9D20
    fn_base_destroy = 0x02647460
    fn_ai_dtor = 0x037B7D90
    fn_op_delete = 0x0308E6D0

    def part_patches(mask):
        patches = []
        for i in range(8):
            addr = part_buf + i * 16
            name = f"Part{i + 1}".encode("ascii") if (mask & (1 << i)) else b""
            patches.append(_words(self_addr + 0x58 + i * 8, addr, SS_VTABLE))
            patches.append(_cstr(addr, name))
        return patches

    def make_case(
        *,
        self_ptr=self_addr,
        flags=0,
        actor_ptr=actor,
        actor_rtti=1,
        mask=0,
        link_idx=-1,
        lock_ret=lock,
        resolve_ret=child,
        child_rtti=1,
        set_nonzero=False,
    ):
        patches = [
            _words(0x104867BC, 1, 0x100FF410),
            _words(0x10485CD8, 1, 0x100FF3E0),
            _words(self_addr, actor_ptr),
            _words(self_addr + 0x44, 0x10263A00, SS_VTABLE),
            _words(actor + 0xE8, actor_vt),
            _words(actor_vt + 0x0C, fn_actor_rtti),
            _words(child + 0xE8, child_vt),
            _words(child_vt + 0x0C, fn_child_rtti),
            _words(link_data, link_base, link_idx & 0xFFFFFFFF, 0),
            *part_patches(mask),
        ]
        calls = []

        def emit_unregister():
            """Resolve one part's actor, release it, and drop its registration."""
            calls.append(TraceCallMock(fn_find_link, link_data))
            held = False
            if link_idx != -1:
                calls.append(TraceCallMock(fn_lock, lock_ret))
                calls.append(TraceCallMock(fn_resolve, resolve_ret))
                if resolve_ret:
                    calls.append(TraceCallMock(fn_child_rtti, child_rtti))
                    held = bool(set_nonzero and child_rtti)
                    # The access handle in r3 keeps its actor at +4.
                    writes = [TraceOutWrite(0, 0, 4, struct.pack(">I", child))] if held else []
                    calls.append(TraceCallMock(fn_set_proc, 0, out_writes=writes))
                if lock_ret:
                    calls.append(TraceCallMock(fn_unlock, 0))
            else:
                calls.append(TraceCallMock(fn_set_proc, 0))
            if held:
                if linked:
                    calls.append(TraceCallMock(fn_child_rtti, 1))
                    calls.append(TraceCallMock(0x0378A374, 0))
                else:
                    calls.append(TraceCallMock(fn_release_part, 0))
            calls.append(TraceCallMock(fn_unregister, 0))
            calls.append(TraceCallMock(fn_access_release if linked else fn_access_dtor, 0))

        if self_ptr:
            if actor_ptr:
                calls.append(TraceCallMock(fn_actor_rtti, actor_rtti))
            for i in range(8):
                if mask & (1 << i):
                    emit_unregister()
            if linked:
                # The base destructor runs for real and unregisters its own part.
                if actor_ptr:
                    calls.append(TraceCallMock(fn_actor_rtti, actor_rtti))
                    if actor_rtti:
                        emit_unregister()
                calls.append(TraceCallMock(fn_ai_dtor, 0))
            else:
                calls.append(TraceCallMock(fn_base_destroy, 0))
            if flags & 1:
                calls.append(TraceCallMock(fn_op_delete, 0))
        return TraceCase(entry, [self_ptr, flags], mem_patches=patches, calls=calls)

    yield make_case(self_ptr=0)
    yield make_case(actor_ptr=0, mask=0, flags=0)
    yield make_case(actor_ptr=0, mask=0, flags=1)
    yield make_case(actor_rtti=0, mask=0)
    yield make_case(mask=0)
    yield make_case(mask=0xFF, link_idx=-1)
    yield make_case(mask=0xFF, link_idx=2, lock_ret=0, resolve_ret=0, child_rtti=0)
    yield make_case(mask=0xFF, link_idx=2, lock_ret=lock, resolve_ret=child, child_rtti=0)
    yield make_case(mask=0xFF, link_idx=2, lock_ret=lock, resolve_ret=child, child_rtti=1, set_nonzero=False)
    yield make_case(mask=0xFF, link_idx=2, lock_ret=lock, resolve_ret=child, child_rtti=1, set_nonzero=True, flags=1)
    yield make_case(mask=0x55, link_idx=-1, flags=1)
    # No lock to give back while an actor is held.
    yield make_case(mask=0xFF, link_idx=2, lock_ret=0, set_nonzero=True)
    # Parts are still unregistered when the actor is missing or of another type.
    yield make_case(actor_ptr=0, mask=0xFF, link_idx=2, set_nonzero=True)
    yield make_case(actor_rtti=0, mask=0xFF, link_idx=-1)


def _ganon_throw_multi_init_cases(linked=True):
    entry = 0x0264A264
    self_addr = 0x88031000
    heap = 0x88031800
    actor = 0x88032000
    actor_vt = 0x88032100
    existing = 0x88032800
    part_buf = 0x88033000
    spawned = 0x88034000

    fn_actor_rtti = 0x04009300
    fn_base_init = 0x02647C58
    fn_is_skipped = 0x0294BA8C
    fn_reg_entry = 0x03126AF4
    fn_find_entry = 0x03126A74
    fn_create_part = 0x0264772C
    fn_bind_part = 0x03126E5C

    def make_case(
        *,
        actor_ptr=actor,
        actor_rtti=1,
        skip_init=0,
        mask=0xFF,
        fail_slot=0,
        base_skip=0,
    ):
        patches = [
            _words(0x104867BC, 1, 0x100FF410),
            _words(self_addr, actor_ptr),
            _words(self_addr + 0x44, 0x10263A00, SS_VTABLE),
            _words(actor + 0xE8, actor_vt),
            _words(actor_vt + 0x0C, fn_actor_rtti),
            _words(existing + 0x1C, 0),
        ]
        for i in range(8):
            addr = part_buf + i * 16
            name = f"Part{i + 1}".encode("ascii") if (mask & (1 << i)) else b""
            patches.append(_words(self_addr + 0x58 + i * 8, addr, SS_VTABLE))
            patches.append(_cstr(addr, name))

        calls = []
        if linked:
            if actor_ptr:
                calls.append(TraceCallMock(fn_actor_rtti, actor_rtti))
            if not actor_ptr or not actor_rtti:
                return TraceCase(entry, [self_addr, heap], mem_patches=patches, calls=calls)
            calls.append(TraceCallMock(fn_is_skipped, base_skip))
            if not base_skip:
                calls.append(TraceCallMock(fn_find_entry, existing))
                calls.append(TraceCallMock(fn_create_part, 0 if fail_slot == -1 else spawned))
                if fail_slot == -1:
                    return TraceCase(entry, [self_addr, heap], mem_patches=patches, calls=calls)
                calls.append(TraceCallMock(fn_find_entry, 0))
        else:
            calls.append(TraceCallMock(fn_base_init, 0 if fail_slot == -2 else 1))
            if fail_slot == -2:
                return TraceCase(entry, [self_addr, heap], mem_patches=patches, calls=calls)

        if actor_ptr:
            calls.append(TraceCallMock(fn_actor_rtti, actor_rtti))
        if not actor_ptr or not actor_rtti:
            return TraceCase(entry, [self_addr, heap], mem_patches=patches, calls=calls)
        calls.append(TraceCallMock(fn_is_skipped, skip_init))
        if skip_init:
            return TraceCase(entry, [self_addr, heap], mem_patches=patches, calls=calls)
        for i in range(8):
            if not (mask & (1 << i)):
                continue
            calls.append(TraceCallMock(fn_find_entry if linked else fn_reg_entry, existing if linked else 1))
            if fail_slot == i + 1:
                calls.append(TraceCallMock(fn_create_part, 0))
                return TraceCase(entry, [self_addr, heap], mem_patches=patches, calls=calls)
            calls.append(TraceCallMock(fn_create_part, spawned))
            calls.append(TraceCallMock(fn_find_entry if linked else fn_bind_part, 0))
        return TraceCase(entry, [self_addr, heap], mem_patches=patches, calls=calls)

    yield make_case(actor_ptr=0)
    yield make_case(actor_rtti=0)
    yield make_case(base_skip=1, skip_init=1)
    yield make_case(base_skip=1, skip_init=0, mask=0)
    yield make_case(skip_init=0, mask=0xFF)
    yield make_case(skip_init=0, mask=0xAA)
    yield make_case(skip_init=0, mask=0x55)
    for slot in range(1, 9):
        yield make_case(skip_init=0, mask=0xFF, fail_slot=slot)
    if linked:
        yield make_case(fail_slot=-1)
    else:
        yield make_case(fail_slot=-2)


def cases(linked=True):
    yield from _check_actor_action_cases(linked=linked)
    yield from _numbered_cases(0x02A46CF4, has_transition_wait=True, linked=linked)
    yield from _numbered_cases(0x02A48A90, has_transition_wait=False, linked=linked)
    yield from _check_player_state_cases(linked=linked)
    yield from _ganon_throw_multi_destroy_cases(linked=linked)
    yield from _ganon_throw_multi_init_cases(linked=linked)
