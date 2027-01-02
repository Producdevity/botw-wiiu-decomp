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


def cases(linked=True):
    yield from _check_actor_action_cases(linked=linked)
    yield from _numbered_cases(0x02A46CF4, has_transition_wait=True, linked=linked)
    yield from _numbered_cases(0x02A48A90, has_transition_wait=False, linked=linked)
