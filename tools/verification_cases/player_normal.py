"""PlayerNormal entry, rune, movement and message scenarios."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

AI = 0x88001000
PLAYER = 0x88005000
VTABLE = 0x88010000
RUNE = 0x88012000
TEXT = 0x88014000
NAME = 0x88016000


def set_word(case, addr, val):
    case.mem_patches.append(TraceMemPatch(addr, struct.pack(">I", val)))


def set_string(case, addr, text):
    set_word(case, addr, text)
    set_word(case, addr + 4, VTABLE)


def player_case(entry):
    case = TraceCase(entry, [AI, NAME])
    set_word(case, AI, PLAYER)
    set_word(case, PLAYER + 0xE8, VTABLE)
    set_word(case, VTABLE + 0x1C, 0x04F00000)
    case.mem_patches.append(TraceMemPatch(NAME, b"PlayerTest\0"))
    return case


def transitions():
    for entry in [0x02D0A544, 0x02D0C484, 0x02D0CC80]:
        for idx, (left, right, flags, controls) in enumerate(
            [
                (0, 0, 0, 0),
                (1, 1, 0, 0),
                (2, 2, 0, 0),
                (0, 1, 1 << 25, 0),
                (0, 2, 1 << 30, 0),
                (1, 0, 0, 1 << 27),
                (2, 0, 4, 0),
                (1, 1, 0, 1 << 26),
            ]
        ):
            case = player_case(entry)
            set_word(case, PLAYER + 0x8E0, flags)
            set_word(case, PLAYER + 0x854, controls)
            set_word(case, PLAYER + 0x83C, 8 if idx == 3 else 0)
            set_word(case, PLAYER + 0x1E7C, 0x80000 if idx % 2 else 0)
            set_word(case, PLAYER + 0x900, idx % 2)
            case.mem_patches.append(
                TraceMemPatch(TEXT, b"First\0\0\0First\0\0\0Other\0\0\0")
            )
            set_string(case, RUNE, TEXT)
            set_string(case, PLAYER + 0x91C, TEXT + 8 * left)
            set_string(case, PLAYER + 0x948, TEXT + 8 * right)
            set_word(case, PLAYER + 0x950, 4 if idx == 2 else 8)
            for i in [0, 1, 3, 4]:
                set_string(case, 0x10523770 + 8 * i, TEXT)
            case.calls = [
                TraceCallMock(target=0x02D331B4, ret_r3=RUNE) for _ in range(32)
            ]
            yield case


def message_and_horse_cases():
    for message in [
        0x03000007,
        0x03000008,
        0x08000016,
        0x08000025,
        0x08000026,
        0x0800002A,
    ]:
        case = player_case(0x02D20780)
        set_word(case, NAME, VTABLE)
        set_word(case, VTABLE + 0x24, 0x04F00004)
        set_word(case, TEXT, message)
        set_word(case, PLAYER + 0x8E0, 4)
        set_word(case, PLAYER + 0x900, 1 << 16)
        case.calls = [TraceCallMock(0x037B82E8, 1)] + [
            TraceCallMock(0x04F00004, TEXT) for _ in range(5)
        ]
        case.calls.extend(
            [
                TraceCallMock(0x02B3777C, 1),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
            ]
        )
        yield case
    for entry in [0x02D21CE0, 0x02D22344]:
        for label in [0x101E1674, 0x101E1684, 0x101E162C, TEXT]:
            case = player_case(entry)
            child, ride, horse, status, anim, cut = (
                0x88020000,
                0x88021000,
                0x88022000,
                0x88023000,
                0x88024000,
                0x88025000,
            )
            for addr in [AI + 0xC, child + 0xC, horse + 0xE8]:
                set_word(case, addr, VTABLE)
            for off in [0xD4, 0x2C, 0x24, 0x34, 0x414, 0xC, 0x41C]:
                set_word(case, VTABLE + off, 0x04F01000 + off)
            set_word(case, AI + 0x20, cut)
            set_word(case, cut, 2)
            set_word(case, status + 0x100, 1 << 10)
            set_word(case, PLAYER + 0x394, anim)
            set_string(case, RUNE, label)
            case.mem_patches.append(TraceMemPatch(TEXT, b"Other\0"))

            def virtual_reply(off, ret):
                return TraceCallMock(0x04F01000 + off, ret)

            case.calls = [virtual_reply(0xD4, child)]
            case.calls += (
                [virtual_reply(0x2C, 0), virtual_reply(0x24, 0)]
                if entry == 0x02D21CE0
                else [virtual_reply(0x34, 1)]
            )
            case.calls += [
                virtual_reply(0x414, ride),
                TraceCallMock(0x0378DE50, horse),
                virtual_reply(0xC, 1),
                virtual_reply(0x41C, status),
                TraceCallMock(0x0331E3D0, 8),
                TraceCallMock(0x0370E458, RUNE),
            ]
            case.calls.extend(TraceCallMock(0x0370E458, RUNE) for _ in range(6))
            yield case


def entry_cases(linked):
    component = 0x88028000
    manager = 0x88029000
    body = 0x8802A000
    timer = 0x8802B000
    link = 0x8802C000
    target = 0x8802D000
    flag = 0x8802E000
    for route in [
        "crouch",
        "air",
        "grounded",
        "swim",
        "ride",
        "board",
        "pending",
        "reset",
        "grab",
        "damage",
        "glide",
        "death",
        "equipment",
        "climb",
        "second_grab",
        "slate",
    ]:
        case = player_case(0x02D0A9A8)
        set_word(case, AI + 0x60, timer)
        set_word(case, timer, 0x40100000)
        set_word(case, AI + 0x154, 0xBF800000 if route == "grab" else 0x40B00000)
        set_word(case, PLAYER + 0x1E88, VTABLE)
        set_word(case, component + 0x1C, VTABLE)
        set_word(case, component + 0x14, PLAYER)
        set_word(case, link + 0xE8, VTABLE)
        set_word(case, 0x10463798, manager)
        set_word(case, 0x1046D224, manager)
        set_word(case, 0x10463F38, manager)
        set_word(case, PLAYER + 0x394, component)
        set_word(case, PLAYER + 0x8E0, 4)
        set_word(case, PLAYER + 0x840, 0x18000)
        set_word(
            case,
            PLAYER + 0x844,
            0x400000 if route == "pending" else 0x10000 if route == "board" else 0,
        )
        set_word(case, PLAYER + 0x848, 0 if route == "pending" else 0x42010)
        set_word(case, PLAYER + 0x8E4, 2 if route == "climb" else 0)
        if route == "grounded":
            set_word(case, PLAYER + 0x8EC, 1)
            case.mem_patches.append(
                TraceMemPatch(PLAYER + 0x1238, struct.pack(">fff", 2.5, 6.25, -4.5))
            )
        set_word(case, PLAYER + 0xEC0, 0x1000000 if route == "glide" else 0)
        set_word(case, manager + 0x4C, 0x20 if route == "reset" else 0)
        if route == "equipment":
            set_word(case, component + 0x70, target)
            set_word(case, target + 0x44, 1 << 16)
        set_word(case, component + 0xC, 0 if route == "equipment" else 0x01000000)
        for off in [
            0x30C,
            0x6C,
            0xC,
            0x83C,
            0xB54,
            0x314,
            0x3FC,
            0x5C,
            0x2BC,
            0x614,
            0x58C,
            0x414,
            0x5E4,
            0x63C,
        ]:
            set_word(case, VTABLE + off, 0x04F01000 + off)
        set_string(
            case, link + 4, 0x101E0188 if route in ["grab", "second_grab"] else NAME
        )
        set_string(case, PLAYER + 0x91C, NAME)
        set_string(case, 0x10523778, TEXT)
        set_string(case, RUNE, TEXT)
        set_string(
            case,
            TEXT + 0x80,
            0x101E0224
            if route == "damage"
            else 0x101E0150
            if route == "death"
            else NAME,
        )
        case.mem_patches.append(TraceMemPatch(TEXT, b"Other\0"))

        def call(target, ret=0, fp=0.0, calls=case.calls):
            calls.append(TraceCallMock(target, ret, ret_f1=fp))

        def virtual_call(off, ret=0):
            call(0x04F01000 + off, ret)

        def compare():
            call(0x04F00000)
            call(0x04F00000)

        def linked_actor(hit):
            call(0x0378AF6C, link if hit else 0)
            if hit:
                call(0x0378AF6C, link)
                virtual_call(0xC, 1)
                compare()

        call(0x02D68CEC)
        virtual_call(0x30C, component)
        for _ in range(12):
            virtual_call(0x6C)
        virtual_call(0x30C, component)
        if linked:
            shape = 0x8802F000
            set_word(case, component + 0x10, shape)
            set_word(case, component + 8, 0x100)
            set_word(case, PLAYER + 0x19C, 0x800)
            set_word(case, shape, VTABLE)
            set_word(case, VTABLE + 0xD4, 0x04F010D4)
            set_word(case, VTABLE + 0xBC, 0x04F010BC)
            call(0x031A3FBC)
            call(0x04F010D4, 0, 2.0)
            call(0x0421067C, 0, 1.0)
            call(0x04F010BC, 0, 1.0)
            for effect in [0x031958D4, 0x031959AC, 0x03195A74, 0x03195A10, 0x03195AC0]:
                call(effect)
        else:
            call(0x03195B04)
        virtual_call(0x30C, component)
        call(0x037966A8, body)
        call(0x0344A064)
        if route != "glide":
            call(0x0378DE50, link)
            virtual_call(0xC, 1)
            call(0x0378A24C)
        if route != "board":
            virtual_call(0x83C, component)
        if route == "equipment":
            reset = (
                [0x03364320, 0x0348CD68, 0x0348CE64, 0x03485F68, 0x0344A898]
                if linked
                else [0x03364334]
            )
            for key in reset + [0x0378B19C, 0x02D68CEC, 0x02D976EC]:
                call(key)
        if route == "reset":
            call(0x0370E458, TEXT + 0x80)
            compare()
            call(0x02D4B14C)
            call(0x03712CFC, 0, 0.875)
            call(0x0370E720)
        else:
            call(0x02E19634)
            call(0x02C3E5F8)
        call(0x02C3E5F8)
        virtual_call(0xB54)
        virtual_call(0x314, component)
        if route == "equipment":
            if not linked:
                call(0x02D331B4, RUNE)
            compare()
            call(0x04F00000)
            call(0x02D9B938)
        virtual_call(0x3FC, component)
        virtual_call(0xC, 1)
        call(0x02AE7960)
        for _ in range(3):
            virtual_call(0x5C)
        call(0x02C1B484)
        call(0x0294F720)
        call(0x037B7CAC, 1)
        call(0x037B7E9C)
        linked_actor(route in ["grab", "equipment"])
        virtual_call(0x2BC, flag)
        call(0x0370E458, TEXT + 0x80)
        compare()
        virtual_call(0x614)
        call(0x02E19634, int(route == "slate"))
        call(0x0370E458, TEXT + 0x80)
        compare()
        virtual_call(0x58C, int(route == "ride"))
        if route == "ride":
            virtual_call(0x414, component)
        virtual_call(0x5E4, int(route == "swim"))
        linked_actor(route == "second_grab")
        ray_hit = route not in ("air", "grounded")
        call(0x02B678A8 if linked else 0x02D85374, int(ray_hit))
        if not ray_hit and not linked:
            call(0x02D82148, int(route == "grounded"))
        if route == "air":
            call(0x037966A8, body)
        else:
            virtual_call(0x63C, int(route == "crouch"))
        yield case


def caller_cases(linked):
    component = 0x88028000
    manager = 0x88029000
    body = 0x8802A000
    timer = 0x8802B000

    def active_player(entry):
        case = player_case(entry)
        set_word(case, AI + 0x68, timer)
        set_word(case, AI + 0x74, timer)
        set_word(case, PLAYER + 0x394, component)
        set_word(case, PLAYER + 0x1298, component)
        set_word(case, 0x1046CE48, manager)
        set_word(case, PLAYER + 0x8E0, 4)
        set_word(case, VTABLE + 0x1C, 0x030B0C38)
        for off in [
            0x714,
            0x704,
            0x70C,
            0x654,
            0x594,
            0x83C,
            0x614,
            0x5E4,
            0x5D4,
            0x58C,
        ]:
            set_word(case, VTABLE + off, 0x04F01000 + off)
        case.mem_patches.append(TraceMemPatch(TEXT, b"Other\0"))
        for mode in [0, 1, 2, 3, 4, 6]:
            set_string(case, 0x10523770 + 8 * mode, TEXT)
        set_string(case, PLAYER + 0x91C, NAME)
        set_string(case, PLAYER + 0x948, NAME)
        set_string(case, RUNE, NAME)
        return case

    def mock(ret=0):
        return TraceCallMock(ret_r3=ret)

    def responses(*values):
        return [mock(value) for value in values]

    if not linked:
        for switched in [0, 1]:
            case = active_player(0x02D1649C)
            case.calls = responses(switched, 0)
            yield case
    for entry in [0x02D1649C, 0x02D149A0] if linked else [0x02D149A0]:
        for state, side, enabled in [
            (2, 0, 1),
            (3, 0, 0),
            (4, 0, 1),
            (6, 0, 0),
            (7, 0, 1),
            (13, 0, 0),
            (2, 2, 0),
            (2, 2, 1),
            (9, 2, 0),
            (13, 2, 0),
            (14, 2, 0),
            (4, 2, 0),
        ]:
            case = active_player(entry)
            set_word(case, PLAYER + 0x16E8, state << 24)
            set_word(case, PLAYER + 0x840, 1 << 25)
            set_word(case, PLAYER + 0x8DC, side)
            set_word(case, PLAYER + 0x1AC4, 0x40800000)
            set_word(case, PLAYER + 0x1AE4, 0x40800000)
            set_word(case, PLAYER + 0x1784, 0x40800000)
            set_word(case, PLAYER + 0x260, 0xBF800000)
            set_word(case, PLAYER + 0x17FC, 0xBF800000)
            set_word(case, component + 0x74, body)
            set_word(case, component + 0x68, body)
            case.calls = responses(body, 0, 0)

            def angle(calls=case.calls):
                if not linked:
                    calls.extend(responses(0, 0))
                    return
                calls.extend(
                    [
                        TraceCallMock(0x037CD5BC, 0, 0),
                        TraceCallMock(0x037CD5BC, 0, 0x20000000),
                        TraceCallMock(0x037CD5BC, 0, 0x60000000),
                    ]
                )

            angle()
            if side:
                case.calls.append(mock(component))
                if state == 2:
                    case.calls += responses(0, enabled, 0, 0, component)
            if state != 7:
                angle()
                angle()
            case.calls += [mock() for _ in range(12)]
            yield case

    def action_calls(action):
        if linked:
            return responses(1, 0) + (
                responses(0, 0, 0, 0, 0, 0, RUNE) if action == 0x17 else []
            )
        calls = responses(1, 0x105237A0, 0, 0, 0, 0)
        if action == 0x17:
            calls += responses(0, 0, 0, 0, 0, 0, 0, RUNE, 0, 0, 0, 0)
        return calls

    for action in [0x17, 0x18, 0x20, 0x22, 0x1A, 0x1B, 0x30, 0x4F]:
        case = active_player(0x02D0C5A4)
        set_word(case, PLAYER + 0x16DC, action)
        set_word(case, PLAYER + 0x850, 0x20)
        case.calls = action_calls(action)
        case.calls.extend([mock() for _ in range(20)])
        yield case
    for mode in [0, 1, 2]:
        case = active_player(0x02D0C5A4)
        set_word(case, PLAYER + 0x16DC, 0x17)
        set_word(case, PLAYER + 0x850, 0x20)
        set_word(case, body + 0xE8, VTABLE)
        set_word(case, VTABLE + 0xC, 0x04F0100C)
        set_word(case, body + 0x938, mode)
        case.calls = action_calls(0x17)
        link = TraceOutWrite(0, 1, 0, struct.pack(">II", component, 7))
        access = TraceOutWrite(0, 0, 4, struct.pack(">I", body))
        case.calls.extend(
            [
                TraceCallMock(0x03172C48, 0, out_writes=[link]),
                TraceCallMock(0x0378D87C, component),
                TraceCallMock(0x0378D8DC, body),
                mock(1),
                TraceCallMock(0x031F9DC0, 0, out_writes=[access]),
                mock(),
                mock(1),
                mock(1),
            ]
        )
        yield case
    if not linked:
        for route in [
            "target",
            "miss",
            "input",
            "disabled",
            "reset",
            "clear",
            "sensor",
            "finish",
            "inactive",
            "attack",
            "animation",
            "variant",
            "stance",
        ]:
            case = active_player(0x02D11D2C)
            set_word(case, PLAYER + 0x16DC, 0x45)
            clear = route in ("clear", "attack", "animation", "variant")
            set_word(case, PLAYER + 0x83C, 0 if clear else 8)
            set_word(
                case,
                PLAYER + 0x840,
                0x400
                if route in ("target", "miss")
                else 0x100
                if route == "stance"
                else 0,
            )
            set_word(case, PLAYER + 0x8DC, 0x10000002)
            if route == "inactive":
                set_word(case, PLAYER + 0x900, 1 << 16)
            if route == "sensor":
                set_string(case, RUNE, 0x101E0594)
            if route == "animation":
                set_string(case, RUNE, 0x101E05B0)
            if route == "attack":
                set_string(case, 0x10523778, NAME)
            if clear:
                set_string(case, 0x10523780, NAME)

            def compare(string):
                return responses(string, 0, 0, 0)

            case.calls = [mock(1)] + compare(0x10523788) + compare(0x10523778)
            case.calls += responses(int(route != "reset"), int(route == "disabled"))
            if route in ("reset", "disabled", "inactive"):
                case.calls.extend(responses(0, 0))
            else:
                if route in ("target", "miss"):
                    case.calls += responses(0, 0, 1, int(route == "target"))
                    if route == "miss":
                        case.calls.append(mock())
                    case.calls.extend(responses(0, 1))
                if clear:
                    case.calls += responses(1, 0, 0) + compare(RUNE)
                    if route != "animation":
                        case.calls += compare(RUNE) + responses(1, 0)
                if clear or route == "stance":
                    case.calls.append(mock())
                else:
                    case.calls += [mock()] + compare(RUNE) + responses(1, 0)
                    if route == "finish":
                        case.calls.extend(responses(0, 0))
                    else:
                        case.calls.extend(responses(1, 0, 0, 1, 0, 0, 1, 0, 0))
            if clear:
                case.calls += compare(0x10523780)
            case.calls += (
                compare(0x10523778) + [mock(1)] + compare(RUNE) + responses(0, 0)
            )
            yield case
        return
    for route in ["target", "input", "disabled", "reset", "clear", "sensor", "finish"]:
        case = active_player(0x02D11D2C)
        clear = route == "clear"
        set_word(case, PLAYER + 0x16DC, 0x45)
        set_word(case, PLAYER + 0x83C, 0 if clear else 8)
        set_word(case, PLAYER + 0x840, 0x400 if route == "target" else 0)
        set_word(case, PLAYER + 0x8DC, 1 << 28)
        if clear:
            set_string(case, PLAYER + 0x948, TEXT)
        if route == "sensor":
            set_string(case, RUNE, 0x101E0594)
        case.calls = [mock(1), mock(0 if route == "reset" else 1)]
        if route != "reset":
            case.calls.append(mock(1 if route == "disabled" else 0))
            if route != "disabled":
                if route == "target":
                    case.calls.extend(responses(0, 0, 0, 0))
                elif clear:
                    case.calls.extend(responses(1, 0, 0, RUNE, RUNE, 1, 0, 0))
                if not clear:
                    case.calls.extend(responses(0, RUNE, 1))
                    if route == "finish":
                        case.calls.append(mock())
                    else:
                        case.calls.extend(responses(1, 0, 0, 1, 0, 0, 1, 0))
        case.calls += [mock(1), mock(RUNE)] + [mock(RUNE) for _ in range(12)]
        yield case

    for mode in [
        "target_miss",
        "inactive",
        "attacking",
        "blocked",
        "animation",
        "variant",
        "stance",
        "pending",
    ]:
        case = active_player(0x02D11D2C)
        set_word(case, PLAYER + 0x8DC, 0x10000002)
        set_word(case, PLAYER + 0x16DC, 0x45)
        if mode == "target_miss":
            set_word(case, PLAYER + 0x840, 0x400)
            set_word(case, PLAYER + 0x83C, 8)
            case.calls = responses(1, 1, 0, 0, 1, 0, 1, 0, RUNE, 0, 0)
        elif mode == "inactive":
            set_word(case, PLAYER + 0x900, 1 << 16)
            case.calls = responses(1, 1, 0)
        elif mode in ("attacking", "blocked"):
            set_string(case, 0x10523778, NAME)
            set_word(case, PLAYER + 0x914, 1 if mode == "blocked" else 0)
            case.calls = responses(1, 1, 0, 1, 0, 0, RUNE, RUNE, 0, 1)
        elif mode in ("animation", "variant"):
            set_string(case, 0x10523780, NAME)
            if mode == "animation":
                set_string(case, RUNE, 0x101E05B0)
            case.calls = responses(1, 1, 0, 1, 0, 0, RUNE, RUNE, 0, 1)
        else:
            set_word(case, PLAYER + 0x83C, 8)
            set_word(case, PLAYER + 0x840, 0x100 if mode == "stance" else 0)
            case.calls = responses(1, 1, 0, 0, RUNE, 0, 1, 0, 0, 1, 0, 0, 1, 0)
        case.calls.extend(mock(RUNE) for _ in range(10))
        yield case
    for route in ["forward", "empty", "selected", "alternate", "off_axis", "special"]:
        case = active_player(0x02D0E20C)
        for offset in [0x78, 0x7C, 0x80]:
            set_word(case, AI + offset, timer)
        set_word(case, timer, 0x3F800000)
        set_word(case, PLAYER + 0x1238, 0x3F800000)
        set_word(case, PLAYER + 0x123C, 0x40000000)
        set_word(case, PLAYER + 0x1240, 0x40400000)
        set_word(case, PLAYER + 0x16DC, 0x54 if route == "special" else 0x16)
        set_word(
            case, PLAYER + 0x1AC4, 0x40000000 if route in ["forward", "off_axis"] else 0
        )
        set_word(case, PLAYER + 0x900, 0x01000000 if route == "selected" else 0)
        if route == "special":
            case.calls = [mock(1), mock()]
        case.calls.extend(
            [
                mock(int(route == "alternate")),
                mock(1),
                mock(int(route in ["empty", "alternate"])),
            ]
        )
        if route in ["forward", "off_axis"]:
            case.calls.extend([mock(1), mock(), mock(1 if route == "off_axis" else 0)])
        elif route in ["empty", "alternate"]:
            case.calls.append(mock(int(route == "alternate")))
        case.calls.extend([mock() for _ in range(15)])
        yield case


def cases(linked=True):
    yield from entry_cases(linked)
    yield from transitions()
    yield from message_and_horse_cases()
    yield from caller_cases(linked)
