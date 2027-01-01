"""Synthetic Player action states for linked and per-unit verification."""

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite


def cases(linked=True):
    action = 0x88001000
    actor = 0x88002000
    vt = 0x88006000
    asctrl = 0x88008000
    params = 0x8800A000
    name = 0x8800C000
    chars = 0x8800D000

    def pack(value):
        return (
            struct.pack(">f", value)
            if isinstance(value, float)
            else struct.pack(">I", value & 0xFFFFFFFF)
        )

    def out(target, *values):
        return TraceCallMock(
            target=target,
            ret_r3=1,
            out_writes=[TraceOutWrite(0, 1, 0, b"".join(pack(v) for v in values))],
        )

    class PlayerCase(TraceCase):
        def __init__(self, addr):
            super().__init__(addr, [action, params])

            self.write(action, actor)
            self.write(actor + 0xE8, vt)
            self.write(actor + 0x394, asctrl)
            self.write(actor + 0x39C, params)
            self.write(params + 0x78, params)
            self.write(params + 0x240, 30, params)
            self.write(params + 0x54, params)
            self.write(params, params)
            self.write(params + 0x80C, 3.0)
            self.write(actor + 0x1298, params)
            self.write(actor + 0x91C, chars, 0x10263910, 32)
            self.write(name, chars, 0x10263910)
            self.write(chars, b"Ability\0")
            self.write(chars + 32, b"Absent\0")
            for i in (1, 3, 6):
                self.write(0x10523770 + 8 * i, chars, 0x10263910)
            self.write(action + 0x14, params + 0x10)
            self.write(params + 0x10, 0.5)

        def write(self, addr, *values):
            self.mem_patches.append(
                TraceMemPatch(
                    addr,
                    b"".join(
                        pack(v) if not isinstance(v, bytes) else v for v in values
                    ),
                )
            )

        def call(self, *returns):
            for value in returns:
                if isinstance(value, TraceCallMock):
                    self.calls.append(value)
                elif isinstance(value, float):
                    self.calls.append(TraceCallMock(ret_f1=value))
                else:
                    self.calls.append(TraceCallMock(ret_r3=value))

        def turning(self, yaw, reverse):
            if linked:
                deviation = 0x80000000 if reverse else 0
                self.write(actor + 0x16A0, deviation)
                for distance in (deviation, 0x20000000, 0x60000000):
                    self.call(TraceCallMock(0x037CD5BC, ret_r4=distance))
            else:
                self.call(out(0x02D5A5D8, yaw), reverse)

        def ground_normal(self):
            self.call(
                TraceCallMock(0x037966A8, params),
                out(0x0344A538, 0.2, 0.75, -1.0),
                0,
                0,
            )

    def wait():
        for i in range(16):
            case = PlayerCase(0x02CF006C)
            for off in (0x654, 0xB3C, 0x59C, 0x974):
                case.write(vt + off, 0x05000000 + off)
            case.write(actor + 0x8EC, i & 1)
            case.write(actor + 0x840, 0x100, 0x80)
            case.write(actor + 0x12AA, bytes([i & 1]))
            case.write(actor + 0x12FC, 20.0 if i & 2 else 0.0)
            case.write(actor + 0x1AC4, 20.0 if i & 4 else 0.0)
            if i & 8:
                case.write(name, chars + 32, 0x10263910)
                case.write(0x10523788, chars + 32, 0x10263910)
            case.call(0)
            if not linked:
                case.call(name, 0, 0, 0)
            if not i & 8:
                case.call(0, 0, 1, 0)
            if not linked:
                case.call(name, 0, 0, 0)
            if linked or not i & 8:
                case.call(0)
            case.call(0)
            if not linked:
                case.call(1)
            if not linked or i & 1:
                case.call(0)
            case.call(i & 1)
            if i & 1:
                if not linked:
                    case.call(0)
                case.call(0)
            angle = 0.15 if i == 8 else (0.0, 0.0, 50.0, -0.5)[i % 4]
            case.call(0, angle, 1, 0)
            if i & 2:
                case.call(0, 0)
            if i & 4:
                case.turning(0x08000000, i & 1)
            case.ground_normal()
            yield case

    def climb():
        if not linked:
            for slot in (5, 6):
                case = PlayerCase(0x02C69664)
                case.write(params + 0xE8, vt)
                for off in (0xC, 0x314, 0x524):
                    case.write(vt + off, 0x05000000 + off)
                case.write(params + 0xC, b"\x01")
                case.write(params + 0xC + slot * 16, b"\x01")
                case.call(1, params, 1, 1, 0, slot, 0, slot, params, 0, 0, 0)
                yield case
                for resting in (False, True):
                    case = PlayerCase(0x02C68DE8)
                    case.write(vt + 0x314, 0x05000314)
                    case.write(name, 0x101C9950 if resting else 0x101C9938)
                    flag = bytes([not resting])
                    case.write(params + 0xC, flag)
                    case.write(params + 0xC + slot * 16, flag)
                    case.call(0, name)
                    if resting:
                        case.call(name, 0, 0, 1, slot, params, 0, 0)
                    else:
                        case.call(1, slot, params, 0, 0, 0, 1)
                    yield case
        for i in range(12):
            case = PlayerCase(0x02C68DE8)
            case.write(actor + 0x12A9, bytes([i % 2]))
            case.write(actor + 0x8DC, 0x200, 0x200, 0x10)
            case.write(params + 0xE8, vt)
            case.write(params + 0xC, b"\x01")
            case.write(params + 0x6C, b"\x01")
            case.write(vt + 0x314, 0x05000314)
            case.write(vt + 0xC, 0x0500000C)
            case.write(name, [0x101C9938, 0x101C9950, chars][i % 3], 0x10263910)
            case.call(0, name, 0, 0, 0)
            if i % 3 == 0:
                case.call(1, i % 8, params, 1, 2, 0, 3, params, 0, 1)
                if not i % 2:
                    case.call(0)
                if i % 2:
                    case.call(params, 1, 1, chars, 0, 0)
                case.call(i % 2, 0)
            elif i % 3 == 1:
                case.call(name, 0, 0, 0, 0, 1, 3, params, i % 2, 0, params, 0, 1)
            else:
                case.call(name, 0, 0, 0, 1, params, 1, 1, i % 2)
                if i % 2:
                    case.call(0, params)
                else:
                    case.call(3, 0, 2, params)
                case.call(1, 0, 1)
            yield case

    def ladder():
        for flag in (0, 1):
            for height, depth in ((0.75, 2.0), (-1.0, 2.0), (0.25, 4.0)):
                case = PlayerCase(0x02CA4DA8)
                case.write(vt + 0x5E4, 0x050005E4)
                case.write(actor + 0x1238, 1.0, 0.0, 2.0)
                case.write(actor + 0x1CFC, 1.0, height, depth)
                case.write(actor + 0x1B28, 10.0)
                case.write(actor + 0x1578, 1.0)
                case.write(actor + 0x1588, 0.125)
                case.write(actor + 0x260, 0.125)
                case.write(0x101E5FA0, 1.0)
                case.write(0x101D26BC, 0.125)
                case.call(flag, 0, 0, 0, 0, name, 0, 0)
                yield case
        for i in range(6):
            case = PlayerCase(0x02CA5350)
            case.write(0x101D2708, 0.25)
            case.write(actor + 0x12C8, 1.0)
            case.write(actor + 0x1238, 1.25)
            case.write(0x1047C258, params)
            case.write(0x1054ABA0, 0, 1, 2)
            case.write(params + 0xC0, params + 0x200, params + 0x204, params + 0x208)
            case.write(params + 0x200, 1.0, 2.0, 0.5)
            case.write(actor + 0x12A8, bytes([i % 2]))
            if i % 3 == 1:
                case.write(name, 0x101D270C, 0x10263910)
            case.call(i % 3, 0, 0, name, 0, 0, 0)
            if i % 3 != 1:
                case.call(1, 0)
            if not i % 2:
                case.call(1 if i == 4 else 0, 0.25 if i == 2 else 0.0)
            case.call(params, 0, 0)
            yield case

    def attention():
        for animation in (0x101C8518, 0x101C852C):
            case = PlayerCase(0x02C60F68)
            case.write(name, animation, 0x10263910)
            case.call(name)
            if not linked:
                case.call(0, 0, 0)
            if animation == 0x101C852C:
                case.call(0)
            case.call(name, 0, 0, 0, 0)
            yield case
        for addr in [0x02C60B24, 0x02C61724]:
            for i in range(32):
                case = PlayerCase(addr)
                for off in (0x654, 0xB3C, 0x59C, 0x594):
                    case.write(vt + off, 0x05000000 + off)
                stage = i % 8
                if i & 8:
                    case.write(chars + 64, b"Ability\0")
                    case.write(actor + 0x91C, chars + 64)
                case.write(actor + 0x8EC, i & 1)
                case.write(actor + 0x1898, 20.0 if stage != 0 else 0.0)
                case.write(actor + 0x900, bytes([int(stage == 6), 0]))
                case.write(actor + 0x840, 0x100 if stage == 3 else 0)
                case.write(actor + 0x8E0, 0x400 if i & 1 else 0)
                depth = 0.05 if i == 0 else (20.0 if i & 2 else 0.0)
                case.write(actor + 0x1AC4, depth)
                case.write(actor + 0x12AA, bytes([int(bool(i & 8))]))
                if stage:
                    case.call(0, 0, int(stage == 1))
                    if stage > 1:
                        case.call(int(stage == 2))
                    if stage > 3:
                        case.call(1, int(stage == 4))
                    if stage > 4:
                        case.call(int(stage == 5))
                    if stage == 7:
                        case.call(0)
                if addr == 0x02C60B24 and i & 2:
                    case.turning(0x18000000, i & 1)
                case.call(0)
                for idx in (3, 6):
                    match = i & (1 if idx == 3 else 16)
                    rune = name + 16 * idx
                    case.write(rune, chars if match else chars + 32, 0x10263910)
                    case.write(
                        0x10523770 + 8 * idx, chars if match else chars + 32, 0x10263910
                    )
                    if not linked:
                        case.call(rune, 0, 0, 0)
                    if match:
                        case.call(0)
                if addr == 0x02C61724:
                    case.call(i & 1)
                case.call(0)
                if not linked:
                    case.call(i & 2)
                if i & (1 if linked else 2):
                    case.call(0)
                if addr == 0x02C61724:
                    if not i & 8:
                        case.call(1, 0, 0)
                    angle = 0.25 if stage == 6 else [0.0, -50.0, 2.0, 0.25][i % 4]
                    case.call(angle, 0)
                case.ground_normal()
                yield case

    def ladder_motion():
        for addr in [0x02CA735C, 0x02CA3AC8]:
            for i in range(12):
                case = PlayerCase(addr)
                case.write(action + 0xC, vt)
                case.write(vt + 0x104, 0x05000104)
                case.write(0x1047C258, params)
                case.write(0x1054ABA0, 0, 1, 2)
                case.write(
                    params + 0xC0, params + 0x200, params + 0x204, params + 0x208
                )
                case.write(params + 0x200, 1.0, 2.0, 0.5)
                case.write(actor + 0x12A8, bytes([i % 2]))
                case.write(actor + 0x12D4, 0.5, 0.75, 0.125)
                case.write(actor + 0x1CFC, 0.75, 10.0, 3.0)
                case.write(actor + 0x1570, 1.3 if i & 2 else 0.0)
                case.write(actor + 0x1580, 0.1 if i & 4 else 0.0)
                case.write(actor + 0x1590, -0.75 if i & 8 else 0.0)
                case.write(params + 0x300, -2.0, 0.5, 1.0)
                if addr == 0x02CA735C or i % 2:
                    case.call(0.75, params + 0x300, 0, i % 3)
                else:
                    case.call(i % 3, int(bool(i & 2)))
                    if i & 2:
                        case.call(0)
                case.call(0)
                if addr == 0x02CA3AC8:
                    case.call(params + 0x300, 0, out(0x02D5A5D8, 0x12340000))
                case.call(0)
                yield case

    def remains_blow():
        for dx, dz in [
            (1.0, 0.0),
            (-1.0, 0.0),
            (1.0, 1.0),
            (-1.0, 1.0),
            (1.0, -1.0),
            (-1.0, -1.0),
            (1.0, 2.0),
            (2.0, 1.0),
            (-1.0, 2.0),
            (-2.0, 1.0),
            (1.0, -2.0),
            (2.0, -1.0),
            (-1.0, -2.0),
            (-2.0, -1.0),
            (0.0, 0.0),
        ]:
            case = PlayerCase(0x02CC1724)
            damage = params + 0x400
            case.write(damage + 0x1C, vt)
            case.write(vt + 0x104, 0x05000104)
            case.write(vt + 0xF4, 0x050000F4)
            case.write(action + 0x18, params + 0x14)
            case.write(params + 0x14, 0.75)
            if linked:
                case.call(0, 0, damage, 0, 0)
            else:
                case.call(0, damage, 1, 1.0, 0)
            case.call(out(0x050000F4, dx, 0.0, dz))
            if not linked:
                if dx or dz:
                    # Keep the lookup result fixed to test octant selection independently.
                    case.call(TraceCallMock(0x030AB9A0, 0x12E4051E))
                case.call(out(0x02D5A5D8, 0x18000000), 1, 0x20000000, 0, 0, 0)
            yield case

    def fall():
        for selected in (False, True):
            for lock in (0, 1):
                case = PlayerCase(0x02C6DFA0)
                case.write(actor + 0x914, lock)
                case.write(0x10523778, chars if selected else chars + 32, 0x10263910)
                case.write(vt + 0xC, 0x0500000C)
                case.call(0, 0, 1, 0, 0, 0)
                yield case
                for equipped, sword in ((False, False), (True, False), (True, True)):
                    case = PlayerCase(0x02C6D58C)
                    case.write(vt + 0x314, 0x05000314)
                    case.write(vt + 0xC, 0x0500000C)
                    case.write(name + 0xE8, vt)
                    case.write(0x10486440, int(equipped))
                    case.write(0x104864A4, 0x101CA270 if equipped else 0)
                    case.write(actor + 0x16DC, 0x54 if lock else 0)
                    case.write(
                        0x10523778, chars if selected else chars + 32, 0x10263910
                    )
                    case.call(0, 0)
                    if lock:
                        case.call(0)
                    if not selected:
                        case.call(0)
                    case.call(params, name if equipped else 0)
                    if equipped:
                        case.call(int(sword))
                        if sword:
                            case.call(chars, 0)
                    case.call(0)
                    yield case

    def fall_impacts():
        for height, material, life, sword in (
            (-1.0, 0, 0, 0),
            (2.0, 0, 1, 1),
            (20.0, 0, 1, 0),
            (5.0, 15, 1, 1),
            (7.5, 0, 1, 0),
            (11.5, 0, 1, 0),
            (20.0, 15, 1, 0),
        ):
            case = PlayerCase(0x02C6D7F8)
            for off in (0x2BC, 0x3FC, 0x3C):
                case.write(vt + off, 0x05000000 + off)
            case.write(actor + 0x8EC, 1)
            case.write(actor + 0x914, sword)
            attack_timer = 2.0**-23 if life else 0.0
            case.write(actor + 0xFD4, 1.0 if sword else attack_timer)
            case.write(actor + 0x1AF8, height)
            case.write(actor + 0x123C, 0.5)
            case.write(params + 0x1C, vt)
            case.write(params + 0x700, life)
            for index, value in enumerate((1.0, 1.0, 6.0, 0.5, 0.25, 4.0, 1, 0.1, 0.9)):
                param = params + 0x300 + 4 * index
                case.write(action + 0x18 + 4 * index, param)
                case.write(param, value)
            case.call(0)
            if not linked:
                case.call(1, 1)
            case.call(params + 0x700)
            if life and not sword:
                case.call(1, 0)
            case.call(0, params, material)
            if linked:
                case.call(0, 0, 0, 0, 1)
            else:
                case.write(params + 0x240, 21 if sword else 22)
                case.write(params + 0x54, params + 0x1000)
                case.write(params + 0x61C, 0.5)
                case.write(params + 0x64C, 1.25)
                case.write(params + 0x161C, 1.5)
                case.write(params + 0x164C, 2.25)
                case.call(0)
                if height >= 7.5 and material != 15:
                    case.call(0)
                case.call(0, 0, 0, 1, 0, 0)
            yield case
        for landed in (False, True):
            for finished in (False, True):
                case = PlayerCase(0x02C6D7F8)
                case.write(actor + 0x12A8, bytes([landed]))
                case.write(actor + 0x8EC, 0)
                case.write(actor + 0x12FC, 20.0 if finished else 0.0)
                case.call(0)
                if finished or not linked:
                    case.call(0)
                if landed:
                    case.call(int(finished))
                elif not linked:
                    case.call(0)
                case.call(1, 1, 0, 1, 0, 1)
                yield case

    def back_jump():
        for phase in ("air", "landed", "slow", "delayed", "sword", "attacking", "fall"):
            case = PlayerCase(0x02C628A4)
            for off in (0xC, 0x3FC, 0x654, 0x594, 0x59C):
                case.write(vt + off, 0x05000000 + off)
            grounded = phase in ("landed", "slow", "delayed")
            sword = phase in ("sword", "attacking")
            case.write(0x10523770, chars, 0x10263910)
            case.write(actor + 0x8EC, int(grounded))
            case.write(actor + 0x848, 0x100)
            case.write(actor + 0x3A0, params)
            case.write(action + 0x2C, params + 0x100)
            case.write(params + 0x100, bytes([sword]))
            case.write(params + 0x1C, vt)
            case.write(actor + 0x179C, 0.0 if phase == "sword" else 2.0)
            case.write(actor + 0x173C, 1.0 if grounded else 0.0)
            case.write(actor + 0x1314, 2.0 if phase == "slow" else 0.0)
            case.write(actor + 0x1308, 2.0 if phase == "delayed" else 0.0)
            if phase == "fall":
                case.write(actor + 0x1B80, 1000.0)
            if phase == "sword":
                case.call(0)
            if sword:
                if phase == "attacking":
                    case.write(actor + 0x16DC, 0x54)
                    case.write(0x10523778, chars + 32, 0x10263910)
                case.call(1, 1)
                if phase == "attacking":
                    case.call(0, 0, 1, 0)
                else:
                    case.call(0)
            case.call(0, 0, params, 1, int(grounded))
            if grounded:
                case.call(0, 10.0, 9.5, 0)
                if phase != "landed":
                    case.call(0)
                case.call(0)
            if phase != "sword":
                case.call(0)
            case.call(int(grounded), 1, 1, 0, 0, 0, 0)
            yield case

    def horse_jump():
        for height, life in ((0.0, 0), (3.0, 1), (12.0, 2), (25.0, 1)):
            case = PlayerCase(0x02C6EA20)
            for off in (0xC, 0x2BC):
                case.write(vt + off, 0x05000000 + off)
            case.write(actor + 0x8EC, 1)
            case.write(actor + 0x16EB, bytes([1]))
            case.write(actor + 0x914, int(life == 1))
            case.write(actor + 0x1AF8, height)
            case.write(params + 0x700, life)
            for index, value in enumerate(
                (1.0, 1.0, 6.0, 0.5, 0.25, 2.0, 4.0, 1, 0.1, 0.9)
            ):
                param = params + 0x300 + 4 * index
                case.write(action + 0x18 + 4 * index, param)
                case.write(param, value)
            case.call(0, params + 0x700, 0)
            if height > 1:
                case.call(out(0x02DA4C3C, 1.0, 0.0, 2.0))
                if height > 10:
                    case.call(0)
                case.call(0, 0, 0)
            case.call(0, 0)
            yield case

    def slide():
        for phase in ("start", "switch", "reverse", "stop", "drop", "turn", "brake"):
            case = PlayerCase(0x02CD4F44)
            grounded = phase not in ("stop", "brake")
            case.write(actor + 0x8EC, int(grounded))
            case.write(actor + 0x12A8, bytes([phase == "reverse", phase == "turn"]))
            case.write(actor + 0x1AC4, 8.0 if phase in ("switch", "reverse") else 0.0)
            case.write(actor + 0x260, 100.0 if phase in ("drop", "brake") else -1.0)
            case.write(actor + 0x1314, 2.0 if phase == "brake" else 0.0)
            case.write(action + 0x30, params + 0x100)
            case.write(params + 0x100, 8.0)
            case.write(params + 0x24, params)
            case.write(params + 0xE8, 0x100)
            if grounded:
                case.call(TraceCallMock(0x031ABB78, params, 5))
            elif phase == "stop":
                case.write(action + 0x34, params, 5)
                case.write(params + 0xC, 5, asctrl, name)
                case.call(0, 0, 0)
            if phase in ("switch", "reverse", "turn"):
                case.call(1, 0)
                if phase != "turn":
                    case.turning(0, phase == "reverse")
                case.call(0)
            else:
                case.call(0)
                if grounded:
                    case.call(0, params, out(0x0344F17C, 0.0, 0.0, 0.0))
            case.call(0, 0, 0)
            yield case

    yield from remains_blow()
    yield from fall_impacts()
    yield from attention()
    yield from wait()
    yield from climb()
    yield from ladder()
    yield from ladder_motion()
    if linked:
        yield from fall()
        yield from back_jump()
        yield from horse_jump()
        yield from slide()
