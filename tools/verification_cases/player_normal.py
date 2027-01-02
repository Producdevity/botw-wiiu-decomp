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


def zora_ride_cases(linked):
    as_ctrl = 0x88024000
    other = 0x8802A000
    other_as_ctrl = 0x8802D000
    params = 0x88026000
    ret_ss = 0x88027000
    base_str = 0x88028000
    copy_str = 0x88028200
    alt_str = 0x88028400
    entry = 0x02CFC8B0

    def mock(target, ret=0, out_writes=None):
        return TraceCallMock(target, ret, out_writes=out_writes or [])

    def write_word(addr, val):
        return TraceOutWrite(1, 0, addr, struct.pack(">I", val))

    def compare_pair(calls, last_writes=None):
        calls.append(mock(0x04F00000))
        calls.append(mock(0x04F00000))
        calls.append(mock(0x04F00000, out_writes=last_writes))

    def make_case(
        *,
        fc4=0,
        anim_c="none",
        c_ready=0,
        anim_a="none",
        trig_b=1,
        v59c=1,
        disabled=0,
        flags_840=0x100,
        flags_83c=0,
        flag_901=0,
        aim_active=0,
        yaw_idx=0,
        base_yaw=0,
        timer_val=0.0,
        lower_state="none",
        lower_how="ptr",
        lower_ready=1,
        tag_a=0,
        sub0=0,
        sub6=0,
        sub1=0,
        trig_b_2d=0,
        hold=0,
        spec_a=0,
        spec_b=0,
        trig_c=0,
        trig_d=0,
        as11_ready=0,
        sensor=0,
        tail_eq=0,
        scale=1.0,
        swap_in_sub0=0,
        swap_in_tail=0,
    ):
        case = TraceCase(entry, [AI])
        set_word(case, AI, PLAYER)
        set_word(case, AI + 0x14, params)
        set_word(case, AI + 0x18, params + 4)
        set_word(case, AI + 0x1C, params + 8)
        set_word(case, AI + 0x20, params + 12)
        case.mem_patches.append(
            TraceMemPatch(params, struct.pack(">ffff", 1.5, 0.25, 0.5, 0.75))
        )
        set_word(case, AI + 0x24, aim_active << 24)
        case.mem_patches.append(
            TraceMemPatch(AI + 0x28, struct.pack(">fff", timer_val, 0.0, -1.0))
        )

        set_word(case, PLAYER + 0x394, as_ctrl)
        set_word(case, PLAYER + 0xE8, VTABLE)
        set_word(case, VTABLE + 0x0C, 0x04F0000C)
        set_word(case, VTABLE + 0x1C, 0x04F00000)
        set_word(case, VTABLE + 0x59C, 0x04F0059C)
        set_word(case, 0x10263910 + 0x1C, 0x04F00000)
        set_word(case, PLAYER + 0xFC4, fc4 << 24)
        set_word(case, PLAYER + 0x840, flags_840)
        set_word(case, PLAYER + 0x83C, flags_83c)
        set_word(case, PLAYER + 0x901, flag_901 << 24)
        set_word(case, PLAYER + 0x844, 0x100)
        set_word(case, PLAYER + 0x8E0, 0)
        set_word(case, PLAYER + 0x8E4, 0x10)

        set_word(case, 0x1031C9F4, 0xFFFFFFFF)
        case.mem_patches.append(TraceMemPatch(0x1058039C, struct.pack(">f", scale)))
        set_word(case, 0x10467E08, 0)
        set_word(case, 0x10580390, base_yaw & 0xFFFFFFFF)

        case.mem_patches.append(TraceMemPatch(base_str, b"Alpha\0"))
        case.mem_patches.append(TraceMemPatch(copy_str, b"Alpha\0"))
        case.mem_patches.append(TraceMemPatch(alt_str, b"Alpine\0"))
        set_string(case, PLAYER + 0x91C, base_str)
        set_string(case, 0x10523770 + 0 * 8, base_str if sub0 == 1 else copy_str if sub0 == 2 else alt_str)
        set_string(case, 0x10523770 + 1 * 8, base_str if sub1 == 1 else copy_str if sub1 == 2 else alt_str)
        set_string(case, 0x10523770 + 6 * 8, base_str if sub6 == 1 else copy_str if sub6 == 2 else alt_str)

        # The runner compares printable text behind a stack pointer, so the event keys are text.
        for addr, keys in [
            (0x101DDD98, b"EventsA\0"),
            (0x101DDDA0, b"EventsB\0"),
            (0x101DDDA8, b"EventsC\0"),
            (0x101DDDB0, b"EventsD\0"),
        ]:
            case.mem_patches.append(TraceMemPatch(addr, keys))

        # A second actor for the calls that replace the one the action holds.
        set_word(case, other + 0x394, other_as_ctrl)
        set_word(case, other + 0xE8, VTABLE)
        set_word(case, other + 0x83C, 8)
        set_word(case, other + 0x844, 0x100)
        set_word(case, other + 0x8E4, 0x10)
        set_string(case, other + 0x91C, base_str)

        calls = case.calls
        str_idx = 0

        def next_ret_ss(ptr):
            nonlocal str_idx
            addr = ret_ss + str_idx * 8
            str_idx += 1
            set_string(case, addr, ptr)
            return addr

        def lower_mode(state):
            return lower_how if lower_state == state else "none"

        def check_anim(target_addr, mode):
            # "ptr" shares the text, "copy" has equal text elsewhere, and "moved" gets its
            # equal text while the other string is terminated.
            ptr = {"ptr": target_addr, "copy": copy_str}.get(mode, alt_str)
            ss = next_ret_ss(ptr)
            if mode == "copy":
                case.mem_patches.append(TraceMemPatch(target_addr, b"Alpha\0"))
            calls.append(mock(0x0370E458, ss))
            compare_pair(calls, [write_word(ss, target_addr)] if mode == "moved" else None)
            return mode in ("ptr", "copy", "moved")

        def check_sub(idx, mode, last_writes=None):
            if not linked:
                ss = 0x10523770 + idx * 8
                calls.append(mock(0x02D331B4, ss))
            if mode == 3:
                last_writes = [write_word(PLAYER + 0x91C, alt_str)]
            compare_pair(calls, last_writes)
            return mode in (1, 2, 3)

        def read_angle():
            if not linked:
                calls.append(
                    mock(
                        0x02D5A5D8,
                        out_writes=[TraceOutWrite(0, 1, 0, struct.pack(">I", yaw_idx & 0xFFFFFFFF))],
                    )
                )
                calls.append(
                    mock(
                        0x02E65D74,
                        out_writes=[TraceOutWrite(0, 0, 0, struct.pack(">I", base_yaw & 0xFFFFFFFF))],
                    )
                )
            calls.append(mock(0x037CD5AC, (yaw_idx - base_yaw) & 0xFFFFFFFF))

        def check_tail():
            calls.append(mock(0x03712D8C, tag_a))
            if tag_a == 1:
                if not linked:
                    calls.append(
                        mock(
                            0x02CFE78C,
                            ret_ss + 0x70,
                            [write_word(AI, other)] if swap_in_tail else None,
                        )
                    )
                ptr = 0x101DDE48 if tail_eq else alt_str
                ss = next_ret_ss(ptr)
                calls.append(mock(0x0370E458, ss))
                if not linked:
                    calls.append(mock(0x02CFE6A4, 1 if tail_eq else 0))
                    calls.append(mock(0x02CFE690))
                else:
                    compare_pair(calls)
                if tail_eq:
                    calls.append(mock(0x0370E3BC, as11_ready))
                    if as11_ready:
                        if not linked:
                            calls.append(mock(0x02D4B3D4))
                        else:
                            calls.append(mock(0x03712D8C, 0))

        # 1. fc4 clear
        if fc4:
            check_anim(0x101DDE50, anim_a)

        # 2. anim_c check
        if check_anim(0x101DDE7C, anim_c):
            calls.append(mock(0x0370E3BC, c_ready))
            if not c_ready:
                return case
            calls.append(mock(0x02D4AD40))

        # 3. anim_a check
        in_state_a = check_anim(0x101DDE50, anim_a)
        skip_sub6 = False
        if in_state_a:
            calls.append(mock(0x0370F324, trig_b))
            if trig_b == 0:
                skip_sub6 = True

        # 4. v59c + lower state machine
        if not skip_sub6:
            calls.append(mock(0x04F0059C, v59c))
            if v59c:
                calls.append(mock(0x02D8BA7C))
            calls.append(mock(0x04F0059C, v59c))
            if v59c:
                calls.append(mock(0x02D8A680, disabled))
                use_aim = bool(disabled) or (
                    bool((flags_840 >> 8) & 1) and flag_901 == 0
                )
                if use_aim:
                    read_angle()
                    angle = (yaw_idx - base_yaw) * scale
                    if not aim_active:
                        if angle < -180.0 or angle > 70.0:
                            if check_anim(0x101DDE8C, lower_mode("d")):
                                calls.append(mock(0x02D4B63C))
                            calls.append(mock(0x03713060))
                            calls.append(mock(0x02D4B4F8))
                        else:
                            ready = True
                            if check_anim(0x101DDEA0, lower_mode("e")):
                                calls.append(mock(0x0370E3BC, lower_ready))
                                ready = bool(lower_ready)
                            if ready:
                                calls.append(mock(0x0370E50C))
                                calls.append(mock(0x02D4B4F8))
                    else:
                        if -110.0 < angle < 0.0:
                            if check_anim(0x101DDEA0, lower_mode("e")):
                                calls.append(mock(0x02D4B63C))
                            calls.append(mock(0x03713060))
                            calls.append(mock(0x02D4B4F8))
                        else:
                            ready = True
                            if check_anim(0x101DDE8C, lower_mode("d")):
                                calls.append(mock(0x0370E3BC, lower_ready))
                                ready = bool(lower_ready)
                            if ready:
                                calls.append(mock(0x0370E50C))
                                calls.append(mock(0x02D4B4F8))
                else:
                    calls.append(mock(0x037924B4))
                    if check_anim(0x101DDEB4, lower_mode("f")):
                        if not (timer_val > 1.1920928955078125e-7):
                            calls.append(mock(0x02D4B63C))
                    elif check_anim(0x101DDEC4, lower_mode("g")):
                        calls.append(mock(0x02D4B4F8))
                    elif check_anim(0x101DDED4, lower_mode("h")):
                        if not (timer_val > 1.1920928955078125e-7):
                            calls.append(mock(0x02D4B4F8))
                    elif check_anim(0x101DDE68, lower_mode("b")):
                        calls.append(mock(0x0370E3BC, lower_ready))
                        if lower_ready:
                            calls.append(mock(0x02D4B63C))
            else:
                calls.append(mock(0x03712D8C, tag_a))
                if tag_a == 1:
                    if check_anim(0x101DDEB4, lower_mode("f")):
                        calls.append(mock(0x02D4B63C))
                    elif check_anim(0x101DDEC4, lower_mode("g")) or check_anim(
                        0x101DDED4, lower_mode("h")
                    ):
                        swap = [write_word(AI, other)] if swap_in_sub0 else None
                        if check_sub(0, sub0, swap) and ((flags_83c >> 3) & 1) == 0:
                            calls.append(mock(0x02D4B4F8))
                        else:
                            read_angle()
                            calls.append(mock(0x03713060))
                            calls.append(mock(0x02D4B4F8))
                    elif check_anim(0x101DDE68, lower_mode("b")) or check_anim(
                        0x101DDEA0, lower_mode("e")
                    ):
                        calls.append(mock(0x0370E3BC, lower_ready))
                        if lower_ready:
                            calls.append(mock(0x02D4B63C))

            if check_sub(6, sub6):
                calls.append(mock(0x02D9E5A4))

        # 5. sub1 branch
        if check_sub(1, sub1):
            calls.append(mock(0x03712D8C, tag_a))
            skip_enter = False
            if tag_a == 1:
                if not in_state_a:
                    skip_enter = True
                else:
                    calls.append(mock(0x0370F324, trig_b_2d))
                    if not trig_b_2d:
                        skip_enter = True
            if not skip_enter:
                calls.append(mock(0x02DA2328, hold))
                if hold:
                    calls.append(mock(0x02D353E0, spec_a))
                    allowed = bool(spec_a)
                    if not allowed:
                        if not linked:
                            calls.append(mock(0x02D43414, spec_b))
                            allowed = bool(spec_b)
                    if allowed:
                        calls.append(mock(0x02D7F180))
                        calls.append(mock(0x02D4B14C))
                        calls.append(mock(0x02D4B4F8))
            calls.append(mock(0x0370F324, trig_c))
            if trig_c:
                calls.append(mock(0x02DA3470))
                if not linked:
                    calls.append(mock(0x02DA588C, 0))
                calls.append(mock(0x0294D2D4))
            else:
                calls.append(mock(0x0370F324, trig_d))
                if trig_d:
                    if not linked:
                        calls.append(mock(0x02DA588C, 0))
                        calls.append(mock(0x0294CBCC))
                    else:
                        calls.append(mock(0x04F0000C, 0))
                        calls.append(mock(0x04F0000C, 0))
            calls.append(mock(0x02D7F180))
            calls.append(mock(0x0370E3BC, as11_ready))
            if as11_ready:
                if not linked:
                    calls.append(mock(0x02D4B3D4))
                else:
                    calls.append(mock(0x03712D8C, 0))
                calls.append(mock(0x02D4B63C))
            check_tail()
        elif check_anim(0x101DDE50, anim_a):
            if not linked:
                calls.append(mock(0x02D72A38, sensor))
            else:
                calls.append(mock(0x02DA2328, 0))
                calls.append(mock(0x0370F324, sensor))
                if not sensor:
                    calls.append(mock(0x0370E3BC, 0))
            if sensor:
                if not linked:
                    calls.append(mock(0x02D4B3D4))
                else:
                    calls.append(mock(0x03712D8C, 0))
                calls.append(mock(0x02D4B63C))
            check_tail()
        else:
            check_tail()

        return case

    # Early exit and anim_c transition
    yield make_case(fc4=1, anim_c="ptr", c_ready=0, anim_a="none")
    yield make_case(fc4=1, anim_c="ptr", c_ready=1, anim_a="ptr", trig_b=0, sub1=0, tag_a=1, tail_eq=1, as11_ready=1)
    # Use aim angle: aim_active = 1
    yield make_case(aim_active=1, yaw_idx=-200, lower_state="d", sub6=1, sub1=1, tag_a=0, trig_c=1, as11_ready=1)
    yield make_case(aim_active=1, yaw_idx=80, lower_state="none", sub6=2, sub1=2, tag_a=1, trig_d=1, as11_ready=1)
    yield make_case(aim_active=1, yaw_idx=10, lower_state="e", lower_ready=0, sub1=1, tag_a=1, trig_b_2d=1)
    yield make_case(aim_active=1, yaw_idx=10, lower_state="e", lower_ready=1, sub1=1, spec_a=1, spec_b=0, trig_d=1)
    # Use aim angle: aim_active = 0
    yield make_case(aim_active=0, yaw_idx=-50, lower_state="e", sub1=1, hold=1)
    yield make_case(aim_active=0, yaw_idx=-120, lower_state="d", lower_ready=0, sub1=0, anim_a="ptr", sensor=1)
    yield make_case(aim_active=0, yaw_idx=20, lower_state="d", lower_ready=1, sub1=0, anim_a="ptr", sensor=0)
    yield make_case(aim_active=0, yaw_idx=-120, lower_state="none", sub1=0, anim_a="none", tag_a=1, tail_eq=0)
    # use_aim_angle = False
    yield make_case(disabled=0, flags_840=0, timer_val=0.0, lower_state="f", sub1=1, anim_a="ptr", trig_b=1, tag_a=1, trig_b_2d=0, trig_c=0, trig_d=0)
    yield make_case(disabled=0, flags_840=0x100, flag_901=1, timer_val=1.0, lower_state="f")
    yield make_case(disabled=0, flags_840=0, lower_state="g", sub1=0, anim_a="none", tag_a=0)
    yield make_case(disabled=0, flags_840=0, timer_val=0.0, lower_state="h")
    yield make_case(disabled=0, flags_840=0, timer_val=1.0, lower_state="h")
    yield make_case(disabled=0, flags_840=0, lower_state="b", lower_ready=1)
    yield make_case(disabled=0, flags_840=0, lower_state="b", lower_ready=0)
    # v59c = 0 branch
    yield make_case(v59c=0, tag_a=0, sub1=0, anim_a="none")
    yield make_case(v59c=0, tag_a=1, lower_state="f")
    yield make_case(v59c=0, tag_a=1, lower_state="g", sub0=0, flags_83c=8)
    yield make_case(v59c=0, tag_a=1, lower_state="g", sub0=1, flags_83c=8)
    yield make_case(v59c=0, tag_a=1, lower_state="h", sub0=2, flags_83c=8)
    yield make_case(v59c=0, tag_a=1, lower_state="h", sub0=0, flags_83c=0)
    yield make_case(v59c=0, tag_a=1, lower_state="b", lower_ready=1)
    yield make_case(v59c=0, tag_a=1, lower_state="e", lower_ready=0)
    yield make_case(v59c=0, tag_a=1, lower_state="none")
    # disabled = 1 with flags_840 = 0
    yield make_case(disabled=1, flags_840=0, aim_active=0, yaw_idx=10, lower_state="none")
    # Byte-compare miss paths for string equality loops
    yield make_case(fc4=1, anim_c="none", anim_a="none", lower_state="none")
    yield make_case(v59c=0, tag_a=1, lower_state="b", lower_ready=0, sub6=2, sub1=0, anim_a="none", tail_eq=1, as11_ready=0)
    # Aim angle outside and inside both ranges, on their limits, and not a number
    for lower in ["d", "none"]:
        yield make_case(aim_active=0, yaw_idx=71, lower_state=lower)
        yield make_case(aim_active=0, yaw_idx=-181, lower_state=lower)
    for lower in ["e", "none"]:
        yield make_case(aim_active=1, yaw_idx=-50, lower_state=lower)
    for yaw in [70, -180]:
        yield make_case(aim_active=0, yaw_idx=yaw)
    for yaw in [0, -110]:
        yield make_case(aim_active=1, yaw_idx=yaw)
    for active in [0, 1]:
        yield make_case(aim_active=active, yaw_idx=1, scale=float("nan"))
    # The angle difference is printable text, which the runner compares behind the pointer.
    yield make_case(yaw_idx=0x41424301, base_yaw=1)
    yield make_case(
        v59c=0, tag_a=1, lower_state="g", yaw_idx=0x41424301, base_yaw=1
    )
    # The timer on its limit and not a number
    for lower in ["f", "h"]:
        yield make_case(flags_840=0, timer_val=1.1920928955078125e-7, lower_state=lower)
        yield make_case(flags_840=0, timer_val=float("nan"), lower_state=lower)
    # The aim starts while the button is held
    yield make_case(sub1=1, hold=1, spec_a=1, trig_c=1)
    yield make_case(sub1=1, hold=1, spec_b=1, trig_d=1)
    yield make_case(anim_a="ptr", sub1=1, tag_a=1, trig_b_2d=1, hold=1, spec_a=1)
    yield make_case(anim_a="none", sub1=1, tag_a=1, trig_b_2d=1, hold=1, spec_a=1)
    # Strings with equal text in another place, and text that moves during the comparison
    for how in ["copy", "moved"]:
        yield make_case(fc4=1, anim_c=how, c_ready=0, anim_a=how)
        yield make_case(anim_a=how, trig_b=0, sub1=0, sensor=1)
        for lower in "de":
            for active, yaw in [(0, 71), (0, 0), (1, -50), (1, 10)]:
                yield make_case(
                    aim_active=active, yaw_idx=yaw, lower_state=lower, lower_how=how
                )
        for lower in "fghb":
            yield make_case(flags_840=0, lower_state=lower, lower_how=how)
        for lower in "fghbe":
            yield make_case(v59c=0, tag_a=1, lower_state=lower, lower_how=how)
    yield make_case(sub1=3, trig_c=1)
    # The actor is replaced while a string is compared or created
    yield make_case(v59c=0, tag_a=1, lower_state="g", sub0=1, swap_in_sub0=1)
    yield make_case(v59c=0, tag_a=1, lower_state="h", sub0=2, swap_in_sub0=1)
    yield make_case(anim_a="none", tag_a=1, tail_eq=1, as11_ready=1, swap_in_tail=1)
    yield make_case(sub1=1, tag_a=1, tail_eq=1, as11_ready=1, swap_in_tail=1)


def zora_ride_enter_cases(linked):
    as_ctrl = 0x88024000
    as_state = 0x88025000
    matrix = 0x88026000

    def make_case(*, busy=0, found=1, angles=(0.0, 0.0)):
        case = TraceCase(0x02CFC63C, [AI, NAME])
        set_word(case, AI, PLAYER)
        set_word(case, PLAYER + 0xE8, VTABLE)
        set_word(case, VTABLE + 0x9A4, 0x04F009A4)
        set_word(case, PLAYER + 0x390, as_state)
        set_word(case, PLAYER + 0x394, as_ctrl)
        set_word(case, PLAYER + 0x8E0, 0)
        set_word(case, as_state + 0xD0, busy << 23)
        for offset, value in [(0x204, 7.5), (0x214, 1.0), (0x224, -3.25)]:
            case.mem_patches.append(
                TraceMemPatch(PLAYER + offset, struct.pack(">f", value))
            )
        for offset, value in [(0x08, 0.5), (0x0C, 2.25), (0x28, 0.25), (0x2C, 4.0)]:
            case.mem_patches.append(
                TraceMemPatch(matrix + offset, struct.pack(">f", value))
            )
        base_enter = [0x04004FD8, 0x02D5A5A4] if linked else [0x02C64378]
        case.calls = [TraceCallMock(target) for target in base_enter]
        if busy:
            case.calls.append(TraceCallMock(0x02D4AD40))
            return case
        case.calls.append(TraceCallMock(0x03172CC0, found))
        if found:
            for angle in angles:
                if not linked:
                    case.calls.append(TraceCallMock(0x030E3A9C, matrix))
                case.calls.append(TraceCallMock(0x04210E90, ret_f1=angle))
        case.calls += [
            TraceCallMock(0x03713060),
            TraceCallMock(0x02D4AD40),
            TraceCallMock(0x04F009A4),
            TraceCallMock(0x031F9D20 if linked else 0x031F9D70),
        ]
        return case

    yield make_case(busy=1)
    yield make_case(found=0)
    # The product is not rounded before the subtraction.
    for angles in [
        (0.5, 0.75),
        (1.100000023841858, -2.299999952316284),
        (1.0, 1.0000001192092896),
    ]:
        yield make_case(angles=angles)


def ai_zora_ride_calc_cases(linked):
    entry = 0x02D30F5C
    mgr = 0x88022000
    child = 0x88023000
    g_3798 = 0x88024000
    sub_1298 = 0x88025000
    as_ctrl = 0x88026000
    base_str = 0x88028000
    alt_str = 0x88028400
    copy_str = 0x88028200

    def mock(target, ret=0, out_writes=None):
        return TraceCallMock(target, ret, out_writes=out_writes or [])

    def make_case(
        *,
        init_done=0,
        mgr_valid=1,
        rtti_ok=1,
        early_ret=0,
        c2c=0,
        c24=0,
        key_a=0,
        flag_844=0,
        trig_2=1,
        sub_ret=0,
        has_g=1,
        sub6=0,
        sub5=0,
        de42=0,
        a2d9=0,
        key_b=0,
        flag_91=0,
        final_mgr=0,
    ):
        case = TraceCase(entry, [AI])
        set_word(case, AI, PLAYER)
        set_word(case, AI + 0xC, VTABLE)
        set_word(case, AI + 0x34, VTABLE)
        set_word(case, AI + 0x90, init_done << 24)
        set_word(case, AI + 0x91, flag_91 << 24)
        set_word(case, child + 0xC, VTABLE)
        set_word(case, mgr + 0xE8, VTABLE)
        set_word(case, VTABLE + 0x0C, 0x04F0000C)
        set_word(case, VTABLE + 0x1C, 0x04F00000)
        set_word(case, VTABLE + 0x24, 0x04F00024)
        set_word(case, VTABLE + 0x2C, 0x04F0002C)
        set_word(case, VTABLE + 0x34, 0x04F00034)
        set_word(case, VTABLE + 0x54, 0x04F00054)
        set_word(case, VTABLE + 0xD4, 0x04F000D4)
        set_word(case, 0x10263910 + 0x1C, 0x04F00000)
        set_word(case, 0x10485CD8, 0)
        set_word(case, 0x10463798, g_3798 if has_g else 0)
        set_word(case, PLAYER + 0x394, as_ctrl)
        set_word(case, PLAYER + 0x844, flag_844)
        set_word(case, PLAYER + 0x8E0, 0)
        set_word(case, PLAYER + 0x1298, sub_1298)
        case.mem_patches.append(TraceMemPatch(0x101E2638, b"EventsE\0"))
        case.mem_patches.append(TraceMemPatch(base_str, b"Alpha\0"))
        case.mem_patches.append(TraceMemPatch(copy_str, b"Alpha\0"))
        case.mem_patches.append(TraceMemPatch(alt_str, b"Alpine\0"))
        set_string(case, PLAYER + 0x91C, base_str)
        set_string(
            case,
            0x10523770 + 6 * 8,
            base_str if sub6 == 1 else copy_str if sub6 == 2 else alt_str,
        )
        set_string(
            case,
            0x10523770 + 5 * 8,
            base_str if sub5 == 1 else copy_str if sub5 == 2 else alt_str,
        )

        calls = case.calls

        def check_sub(idx, mode):
            if not linked:
                calls.append(mock(0x02D331B4, 0x10523770 + idx * 8))
            # Mode 3 moves the left text while the right string is terminated.
            move = [TraceOutWrite(1, 0, PLAYER + 0x91C, struct.pack(">I", alt_str))]
            calls.extend([mock(0x04F00000), mock(0x04F00000)])
            calls.append(mock(0x04F00000, out_writes=move if mode == 3 else None))
            return mode in (1, 2, 3)

        if not init_done:
            calls.append(mock(0x0378AF6C, mgr if mgr_valid else 0))
            if mgr_valid:
                calls.append(mock(0x04F0000C, rtti_ok))
                if rtti_ok:
                    calls.append(mock(0x0378DCE8))
                    calls.append(mock(0x04F00054))
                    calls.append(mock(0x03C6FE5C))
                    calls.append(mock(0x03798804))
        calls.append(mock(0x037B84EC, early_ret))
        if early_ret:
            return case
        calls.append(mock(0x04F000D4, child))
        calls.append(mock(0x04F00034))
        calls.append(mock(0x04F000D4, child))
        calls.append(mock(0x04F0002C, c2c))
        if not c2c:
            calls.append(mock(0x04F00024, c24))
        if c2c or c24:
            calls.append(mock(0x037B82E8, key_a))
            if key_a:
                calls.append(mock(0x02D30B00))
                return case
        do_sub = False
        if (flag_844 >> 8) & 1:
            calls.append(mock(0x0370F324, trig_2))
            if trig_2 == 0:
                do_sub = True
        if not do_sub:
            calls.append(mock(0x02D30BC8, sub_ret))
            if sub_ret:
                return case
        if has_g and check_sub(6, sub6):
            calls.append(mock(0x02DE42BC, de42))
            if de42:
                calls.append(mock(0x02A2CBF4))
                calls.append(mock(0x02A2D920, a2d9))
                if a2d9:
                    calls.append(mock(0x02D9B938))
                else:
                    calls.append(mock(0x02D9E74C))
        if check_sub(5, sub5):
            calls.append(mock(0x037B82E8, key_b))
            if key_b != 1:
                calls.append(mock(0x02D30B00))
                return case
        if flag_91:
            return case
        calls.append(mock(0x0378AF6C, mgr if final_mgr else 0))
        if not final_mgr:
            if not linked:
                calls.append(mock(0x030EA2E0))
        return case

    yield make_case(init_done=0, mgr_valid=1, rtti_ok=1, early_ret=1)
    yield make_case(init_done=1, c2c=1, key_a=1)
    yield make_case(init_done=1, c2c=0, c24=1, key_a=0, flag_844=0x100, trig_2=0, has_g=1, sub6=1, de42=1, a2d9=1, sub5=1, key_b=0)
    yield make_case(init_done=1, flag_844=0x100, trig_2=1, sub_ret=0, has_g=1, sub6=2, de42=1, a2d9=0, sub5=2, key_b=1, flag_91=1)
    yield make_case(init_done=1, flag_844=0, sub_ret=0, has_g=1, sub6=0, sub5=0, flag_91=0, final_mgr=0)
    yield make_case(init_done=1, flag_844=0, sub_ret=1)
    yield make_case(init_done=1, has_g=0, sub5=1, key_b=1, final_mgr=1)
    yield make_case(init_done=1, has_g=0, sub5=3, key_b=0)
    yield make_case(init_done=1, has_g=1, sub6=0, sub5=3, key_b=0)


def cases(linked=True):
    yield from entry_cases(linked)
    yield from transitions()
    yield from message_and_horse_cases()
    yield from caller_cases(linked)
    yield from zora_ride_cases(linked)
    yield from zora_ride_enter_cases(linked)
    yield from ai_zora_ride_calc_cases(linked)
