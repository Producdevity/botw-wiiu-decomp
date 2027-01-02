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

    def will_ball_operated():
        wb = 0x88001000
        wb_actor = 0x88002000
        wb_vt = 0x88006000
        wb_child = 0x88007000
        wb_sub = 0x88007800
        wb_cvt = 0x88008000
        wb_svt = 0x88008800
        wb_params = 0x8800A000
        wb_target = 0x8800B000
        wb_lock = 0x8800B400
        wb_mtx = 0x8800B800
        wb_base = 0x8800BC00

        # The names of the child actions are Japanese, and diff_runner compares printable strings
        # only. With these names in their place, a check for the wrong child action is a mismatch.
        wb_names = [
            TraceMemPatch(addr, name + bytes(1))
            for addr, name in (
                (0x1017290C, b"Wait"),
                (0x10172914, b"Omen"),
                (0x1017291C, b"Attack"),
                (0x10172924, b"Warp"),
                (0x10172948, b"Lift"),
                (0x10172958, b"ThrowAttack"),
            )
        ]

        def make_wb(
            *,
            flag5c=0,
            state=0,
            timer=0.0,
            time_affect=0,
            change_dist=5.0,
            actor_ptr=wb_actor,
            child_flags=0,
            slot_id=-1,
            actor_pos=(1.0, 2.0, 3.0),
            calls=(),
            extra_patches=(),
        ):
            patches = [
                TraceMemPatch(
                    wb,
                    struct.pack(">III", actor_ptr, 0, 0) + struct.pack(">I", wb_vt),
                ),
                TraceMemPatch(wb + 0x20, struct.pack(">III", wb_params, wb_params + 4, wb_params + 8)),
                TraceMemPatch(wb + 0x34, struct.pack(">II", wb_base, wb_base + 0x20)),
                TraceMemPatch(wb + 0x3C, struct.pack(">f", timer)),
                TraceMemPatch(wb + 0x40, bytes(0x20)),
                TraceMemPatch(wb + 0x5C, bytes([flag5c])),
                TraceMemPatch(wb + 0x60, struct.pack(">I", wb_vt)),
                TraceMemPatch(wb + 0xA0, struct.pack(">II", 0, state)),
                TraceMemPatch(wb_params + 4, struct.pack(">f", change_dist)),
                TraceMemPatch(wb_params + 8, bytes([time_affect])),
                TraceMemPatch(wb_base, struct.pack(">fff", 10.0, 20.0, 30.0)),
                TraceMemPatch(wb_base + 0x20, struct.pack(">IiBxxx", 1, -1, 0)),
                TraceMemPatch(wb_vt + 0x1C, struct.pack(">I", 0x0500001C)),
                TraceMemPatch(wb_vt + 0xD4, struct.pack(">I", 0x050000D4)),
                TraceMemPatch(wb_actor + 0xE8, struct.pack(">I", wb_vt)),
                TraceMemPatch(wb_vt + 0x0C, struct.pack(">I", 0x0500000C)),
                TraceMemPatch(wb_actor + 0x204, struct.pack(">f", actor_pos[0])),
                TraceMemPatch(wb_actor + 0x214, struct.pack(">f", actor_pos[1])),
                TraceMemPatch(wb_actor + 0x224, struct.pack(">f", actor_pos[2])),
                TraceMemPatch(wb_actor + 0x364, struct.pack(">I", 0)),
                TraceMemPatch(wb_actor + 0x7D8, struct.pack(">IiBxxx", 1, slot_id, 2)),
                TraceMemPatch(wb_child + 0x04, struct.pack(">I", 0)),
                TraceMemPatch(wb_child + 0x0B, bytes([child_flags])),
                TraceMemPatch(wb_child + 0x0C, struct.pack(">I", wb_cvt)),
                TraceMemPatch(wb_cvt + 0x24, struct.pack(">I", 0x05000024)),
                TraceMemPatch(wb_cvt + 0x2C, struct.pack(">I", 0x0500002C)),
                TraceMemPatch(wb_cvt + 0x34, struct.pack(">I", 0x05000034)),
                TraceMemPatch(wb_cvt + 0xC4, struct.pack(">I", 0x050000C4)),
                TraceMemPatch(wb_cvt + 0xD4, struct.pack(">I", 0x050000D4)),
                TraceMemPatch(wb_cvt + 0xF4, struct.pack(">I", 0x050000F4)),
                TraceMemPatch(wb_sub + 0x04, struct.pack(">I", 0)),
                TraceMemPatch(wb_sub + 0x0B, bytes([0])),
                TraceMemPatch(wb_sub + 0x0C, struct.pack(">I", wb_svt)),
                TraceMemPatch(wb_svt + 0xD4, struct.pack(">I", 0x050001D4)),
                TraceMemPatch(wb_target + 0xE8, struct.pack(">I", wb_vt)),
                TraceMemPatch(wb_mtx + 0x0C, struct.pack(">f", 10.0)),
                TraceMemPatch(wb_mtx + 0x2C, struct.pack(">f", 20.0)),
                TraceMemPatch(0x10549864 + 0x0C, struct.pack(">f", 0.0)),
                TraceMemPatch(0x10549864 + 0x2C, struct.pack(">f", 0.0)),
                TraceMemPatch(0x104864C8, struct.pack(">II", 0, 0)),
                TraceMemPatch(0x10485CD8, struct.pack(">II", 0, 0)),
            ] + wb_names + list(extra_patches)
            return TraceCase(0x02977BC4, [wb], mem_patches=patches, calls=list(calls))

        def call_change_child(addr, *, target=True, params=1):
            """A linked helper looks the target up, adds parameters and changes the child action."""
            if not linked:
                return [TraceCallMock(addr, 0)]
            return (
                [TraceCallMock(0x031F9DC0, 0), TraceCallMock(0x031F9D20, 0)] * target
                + [TraceCallMock(0x030EC7DC, 0)] * params
                + [TraceCallMock(0x037B8284, 0)]
                + [TraceCallMock(0x0378DA14, 0)] * 32
            )

        def call_wait():
            return call_change_child(0x02977348)

        def call_disappear():
            return [TraceCallMock(0x037B8284 if linked else 0x02977798, 0)]

        def call_lift():
            return call_change_child(0x02977960, target=False)

        def call_warp():
            return call_change_child(0x029778A8, target=False)

        def call_attack():
            return call_change_child(0x0297740C, params=2)

        def call_throw_attack():
            return call_change_child(0x029774FC, params=3)

        def call_omen():
            return call_change_child(0x029777B8)

        def call_drop():
            return call_change_child(0x02977610)

        def call_lost():
            return call_change_child(0x029776D4)

        def call_release_link():
            return [TraceCallMock(0x031F9D20 if linked else 0x031F9D70, 0)]

        def call_reset():
            return [TraceCallMock(0x0378DA14, 0), TraceCallMock(0x0500001C, 0)]

        def call_update_target(child_flags=0):
            if linked:
                out = [TraceCallMock(0x031F9DC0, 0), TraceCallMock(0x031F9D20, 0)]
            else:
                out = [TraceCallMock(0x029771FC, 0)]
            if child_flags & 0x80:
                out += [
                    TraceCallMock(0x050000C4, 1),
                    TraceCallMock(0x050000F4, wb_sub),
                    TraceCallMock(0x030EB970 if linked else 0x02979870, 0),
                ]
                return out
            out.append(TraceCallMock(0x030EB970 if linked else 0x02979208, 0))
            if child_flags & 0x10:
                out.append(TraceCallMock(0x050000D4, 0))
            return out

        def set_state(state):
            """State 7 leaves calc_ at once, so the command arrives during an earlier call."""
            return [TraceOutWrite(1, 0, wb + 0xA4, struct.pack(">I", state))]

        def prefix(s4=0, s3=0, s5=0):
            cs = [TraceCallMock(0x050000D4, wb_child), TraceCallMock(0x0500002C, s4)]
            if not s4:
                cs.append(TraceCallMock(0x05000024, s3))
            if not (s4 or s3):
                cs.append(TraceCallMock(0x05000034, s5))
            return cs

        # Early exit: mFlag5c != 0 && mStateA4 == 7.
        yield make_wb(flag5c=1, state=7, calls=call_disappear())

        # Finished/failed child branches.
        yield make_wb(
            calls=prefix(s4=1)
            + [TraceCallMock(0x037B82E8, 1), TraceCallMock(0x05000024, 1)]
            + call_warp()
        )
        yield make_wb(
            calls=prefix(s4=1)
            + [TraceCallMock(0x037B82E8, 1), TraceCallMock(0x05000024, 0)]
            + call_wait()
        )
        yield make_wb(
            calls=prefix(s3=1)
            + [TraceCallMock(0x037B82E8, 0), TraceCallMock(0x037B82E8, 1)]
            + call_wait()
        )
        yield make_wb(
            calls=prefix(s4=1)
            + [
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 1),
            ]
            + ([] if linked else [TraceCallMock(0x030EA2CC, 0)])
        )

        # slot5 == 1 timeout switch cases (0..9, including inner checks for 0 and 8).
        state_calls = {
            0: (call_lift, 0),
            1: (call_lift, None),
            2: (call_attack, None),
            3: (call_throw_attack, None),
            4: (call_lift, None),
            5: (call_drop, None),
            6: (call_lost, None),
            7: (call_disappear, None),
            8: (call_omen, 0),
            9: (call_lift, None),
        }
        for st, (fn, extra_match) in state_calls.items():
            cs = (
                prefix(s5=1)
                + [TraceCallMock(0x037B82E8, 1), TraceCallMock(0x0379241C, 0, out_writes=set_state(st))]
            )
            if extra_match is not None:
                cs.append(TraceCallMock(0x037B82E8, extra_match))
            cs += fn() + call_reset()
            yield make_wb(flag5c=1, state=0, timer=0.0, calls=cs)

        for st in (0, 8):
            yield make_wb(
                flag5c=1,
                state=st,
                timer=0.0,
                calls=prefix(s5=1)
                + [
                    TraceCallMock(0x037B82E8, 0),
                    TraceCallMock(0x037B82E8, 1),
                    TraceCallMock(0x0379241C, 0),
                    TraceCallMock(0x037B82E8, 1),
                ]
                + call_reset(),
            )

        # slot5 == 1 with timer still positive (falls through to throw/attack).
        yield make_wb(
            flag5c=1,
            state=0,
            timer=5.0,
            calls=prefix(s5=1)
            + [
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0379241C, 0),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 1),
            ]
            + call_wait()
            + call_reset()
            + call_update_target(0x10),
            child_flags=0x10,
        )

        # Throw/attack branch with mFlag5c == 1 for states 0..4, 7, 8.
        for st, body in (
            (0, call_wait),
            (1, lambda: [TraceCallMock(0x0383E968, 0)] + call_lift()),
            (2, lambda: []),
            (3, lambda: []),
            (4, lambda: [TraceCallMock(0x0383E968, 0)] + call_lift()),
            (7, call_disappear),
            (8, lambda: [TraceCallMock(0x0383E968, 0)] + call_lift()),
        ):
            yield make_wb(
                flag5c=1,
                state=0,
                calls=prefix(s5=0)
                + [TraceCallMock(0x037B82E8, 1, out_writes=set_state(st))]
                + body()
                + call_reset()
                + call_update_target(0),
            )

        # Throw/attack branch with states 5 and 6 (timer, actor RTTI, distance checks).
        yield make_wb(
            flag5c=1,
            state=6,
            timer=0.0,
            change_dist=0.0,
            slot_id=-1,
            actor_pos=(10.0, 2.0, 20.0),
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0500000C, 1),
                TraceCallMock(0x031F9DC0, 0),
            ]
            + ([] if linked else [TraceCallMock(0x030E3A9C, wb_mtx)])
            + call_release_link()
            + call_reset()
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=1,
            state=6,
            timer=0.0,
            change_dist=5.0,
            slot_id=3,
            actor_pos=(15.0, 2.0, 20.0),
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0500000C, 1),
                TraceCallMock(0x0378D87C, wb_lock),
                TraceCallMock(0x0378D8DC, wb_target),
                TraceCallMock(0x0500000C, 1),
                TraceCallMock(0x031F9DC0, 0),
                TraceCallMock(0x030BB69C, 0),
            ]
            + ([] if linked else [TraceCallMock(0x030E3A9C, wb_mtx)])
            + call_release_link()
            + call_reset()
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=1,
            state=6,
            timer=0.0,
            actor_ptr=0,
            calls=prefix(s5=0)
            + [TraceCallMock(0x037B82E8, 1)]
            + call_reset()
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=1,
            state=6,
            timer=0.0,
            change_dist=5.0,
            slot_id=3,
            actor_pos=(10.0, 2.0, 20.0),
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0500000C, 1),
                TraceCallMock(0x0378D87C, 0),
                TraceCallMock(0x0378D8DC, 0),
            ]
            + ([] if linked else [TraceCallMock(0x030E3A9C, wb_mtx)])
            + call_release_link()
            + call_reset()
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=1,
            state=5,
            timer=0.0,
            calls=prefix(s5=0)
            + [TraceCallMock(0x037B82E8, 1), TraceCallMock(0x037B82E8, 0)]
            + call_reset()
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=1,
            state=5,
            timer=5.0,
            time_affect=1,
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0379241C, 0),
            ]
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=1,
            state=6,
            timer=0.0,
            change_dist=-1.0,
            calls=prefix(s5=0)
            + [TraceCallMock(0x037B82E8, 1), TraceCallMock(0x0500000C, 1)]
            + call_lost()
            + call_reset()
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=1,
            state=6,
            timer=0.0,
            change_dist=5.0,
            slot_id=-1,
            actor_pos=(10.0, 2.0, 20.0),
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0500000C, 1),
                TraceCallMock(0x031F9DC0, 0),
            ]
            + ([] if linked else [TraceCallMock(0x030E3A9C, wb_mtx)])
            + call_release_link()
            + call_reset()
            + call_update_target(0),
        )
        for tgt_ok, near_target in ((0, False), (1, True), (1, False)):
            # Without an actor in the link, the linked lookup returns a matrix at the origin.
            pos = (10.0, 2.0, 20.0) if near_target != linked else (1.0, 2.0, 3.0)
            calls = (
                prefix(s5=0)
                + [
                    TraceCallMock(0x037B82E8, 1),
                    TraceCallMock(0x0500000C, 1),
                    TraceCallMock(0x0378D87C, wb_lock),
                    TraceCallMock(0x0378D8DC, wb_target),
                    TraceCallMock(0x0500000C, tgt_ok),
                    TraceCallMock(0x031F9DC0, 0),
                    TraceCallMock(0x030BB69C, 0),
                ]
                + ([] if linked else [TraceCallMock(0x030E3A9C, wb_mtx)])
                + (call_lost() if near_target else [])
                + call_release_link()
                + call_reset()
                + call_update_target(0)
            )
            yield make_wb(
                flag5c=1,
                state=6,
                timer=0.0,
                change_dist=5.0,
                slot_id=3,
                actor_pos=pos,
                calls=calls,
            )

        # The timer holds the command back only while attacks are slowed down with time.
        for st in (5, 6):
            yield make_wb(
                flag5c=1,
                state=st,
                timer=5.0,
                time_affect=0,
                change_dist=-1.0,
                calls=prefix(s5=0)
                + [TraceCallMock(0x037B82E8, 1)] * (2 if st == 5 else 1)
                + [TraceCallMock(0x0500000C, 1)]
                + call_lost()
                + call_reset()
                + call_update_target(0),
            )
        # The distance limit is read again after the position of the target was looked up.
        yield make_wb(
            flag5c=1,
            state=6,
            timer=0.0,
            change_dist=0.0,
            slot_id=3,
            actor_pos=(10.0, 2.0, 20.0),
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 1),
                TraceCallMock(0x0500000C, 1),
                TraceCallMock(
                    0x0378D87C,
                    wb_lock,
                    out_writes=[TraceOutWrite(1, 0, wb_params + 4, struct.pack(">f", 1000.0))],
                ),
                TraceCallMock(0x0378D8DC, wb_target),
                TraceCallMock(0x0500000C, 1),
                TraceCallMock(0x031F9DC0, 0),
                TraceCallMock(0x030BB69C, 0),
            ]
            + ([] if linked else [TraceCallMock(0x030E3A9C, wb_mtx)])
            + call_lost()
            + call_release_link()
            + call_reset()
            + call_update_target(0),
        )
        # The child flags are read again after the target position was stored.
        update = call_update_target(0x10)
        update[-2].out_writes = [TraceOutWrite(1, 0, wb_child + 0x0B, bytes([0x10]))]
        yield make_wb(
            flag5c=0,
            child_flags=0,
            calls=prefix(s5=0) + [TraceCallMock(0x037B82E8, 1)] + update,
        )

        # Throw/attack false -> wait/omen target update (with Flag_80 and plain).
        yield make_wb(
            flag5c=0,
            child_flags=0x80,
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 1),
            ]
            + call_update_target(0x80),
        )
        yield make_wb(
            flag5c=0,
            child_flags=0,
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 1),
            ]
            + call_update_target(0),
        )
        yield make_wb(
            flag5c=0,
            child_flags=0,
            calls=prefix(s5=0)
            + [
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
                TraceCallMock(0x037B82E8, 0),
            ],
        )

    def korok_goal_timer():
        ai = 0x88001000
        k_actor = 0x88002000
        t_mgr = 0x88003000
        w_mgr = 0x88004000
        f_ptr = 0x88005000
        p_pos = 0x88006000
        event = 0x88007000

        def make_korok(
            *,
            flags=(0, 0, 0, 0, 0, 1, 0, 0),
            flag188=0,
            goal_timer=10.0,
            elapsed=0.0,
            state=0,
            dist=20.0,
            speed=2.0,
            seg_scale=0.5,
            seg_fade=0.5,
            y_off=1.0,
            fade_limit=1.0,
            scale_limit=1.0,
            actor_pos=(0.0, 0.0, 0.0),
            sign_event=0,
            calls=(),
        ):
            f13c, f13d, f13e, f13f, f140, f141, f142, fpad = flags
            segs = bytearray()
            for _ in range(10):
                segs += struct.pack(">fff", seg_scale, seg_fade, 0.0) + bytes(0x10)
            patches = [
                TraceMemPatch(ai, struct.pack(">I", k_actor)),
                TraceMemPatch(ai + 0x24, bytes(segs)),
                TraceMemPatch(
                    ai + 0x13C, bytes([f13c, f13d, f13e, f13f, f140, f141, f142, fpad])
                ),
                TraceMemPatch(
                    ai + 0x144,
                    struct.pack(">fffffI", goal_timer, elapsed, 0.0, 0.0, 0.0, state),
                ),
                TraceMemPatch(
                    ai + 0x15C,
                    struct.pack(
                        ">fffffffffff",
                        1.0,
                        2.0,
                        3.0,
                        4.0,
                        5.0,
                        6.0,
                        0.0,
                        0.0,
                        0.0,
                        dist,
                        speed,
                    ),
                ),
                TraceMemPatch(ai + 0x188, bytes([flag188])),
                TraceMemPatch(ai + 0x18C, struct.pack(">II", sign_event, 7) + bytes(0x28)),
                TraceMemPatch(k_actor + 0x204, struct.pack(">f", actor_pos[0])),
                TraceMemPatch(k_actor + 0x214, struct.pack(">f", actor_pos[1])),
                TraceMemPatch(k_actor + 0x224, struct.pack(">f", actor_pos[2])),
                TraceMemPatch(0x1046D3AC, struct.pack(">I", t_mgr)),
                TraceMemPatch(0x1047C258, struct.pack(">I", w_mgr)),
                TraceMemPatch(
                    w_mgr + 0xC0,
                    struct.pack(">IIII", f_ptr, f_ptr + 4, f_ptr + 8, f_ptr + 12),
                ),
                TraceMemPatch(f_ptr, struct.pack(">ffff", 1.0, 2.0, 3.0, 4.0)),
                TraceMemPatch(0x1054ABA0, struct.pack(">IIII", 0, 1, 2, 3)),
                TraceMemPatch(0x104DF408, struct.pack(">fff", y_off, fade_limit, scale_limit)),
                TraceMemPatch(p_pos, struct.pack(">fff", 10.0, 2.0, 5.0)),
            ]
            if sign_event:
                patches.append(
                    TraceMemPatch(sign_event, struct.pack(">IIIIII", 0, 0, 0, 7, t_mgr, f_ptr))
                )
            if linked:
                patches.append(TraceMemPatch(0x10463F38, struct.pack(">I", 0)))
                patches.append(TraceMemPatch(0x10549DD0, struct.pack(">fff", 10.0, 2.0, 5.0)))
            return TraceCase(0x026EB68C, [ai], mem_patches=patches, calls=list(calls))

        def call_reset_handle():
            return [] if linked else [TraceCallMock(0x0383F67C, 0)]

        def call_reset_all():
            return [] if linked else [TraceCallMock(0x0383F67C, 0) for _ in range(10)]

        def call_player_pos():
            return [] if linked else [TraceCallMock(0x02B62A40, p_pos)]

        def call_apply_color():
            return [] if linked else [TraceCallMock(0x0383F3D8, 0)]

        def call_expire():
            if linked:
                return [TraceCallMock(0x0383E968, 0), TraceCallMock(0x0383E968, 0)]
            return [TraceCallMock(0x026EAEE0, 0)]

        def call_dt(core=0):
            return [TraceCallMock(0x04005070, core)]

        def inactive_time():
            """While time is active, flag188 is set and calc_ skips everything with flag141 == 0."""
            return [
                TraceCallMock(0x031CA674, 0),
                TraceCallMock(0x031CB284, 0),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ]

        # Block A: active/inactive time toggles.
        yield make_korok(
            flags=(0, 0, 0, 0, 0, 0, 0, 0),
            flag188=0,
            calls=[TraceCallMock(0x031CA674, 1)]
            + call_reset_handle()
            + [TraceCallMock(0x0339A0D0, 0), TraceCallMock(0x0339A268, 0)],
        )
        yield make_korok(
            flags=(0, 0, 0, 0, 0, 0, 0, 0),
            flag188=1,
            state=0,
            calls=[
                TraceCallMock(0x031CA674, 0),
                TraceCallMock(0x031CB284, 0),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ],
        )
        yield make_korok(
            flags=(0, 0, 0, 0, 0, 0, 0, 0),
            flag188=1,
            state=2,
            calls=[
                TraceCallMock(0x031CA674, 0),
                TraceCallMock(0x031CB284, 0),
                TraceCallMock(0x0383E968, 0),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ],
        )

        # Block B: activation signal triggering Korog_Sign_toGoal.
        yield make_korok(
            flags=(0, 0, 0, 0, 0, 1, 0, 0),
            goal_timer=10.0,
            elapsed=0.0,
            calls=[
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 1),
                TraceCallMock(0x0339A250, 0),
                TraceCallMock(0x0383E968, 0),
                TraceCallMock(0x0339A268, 0),
            ]
            + call_player_pos()
            + call_dt()
            + [TraceCallMock(0x020077E4, 0)]
            + call_apply_color()
            + [TraceCallMock(0x03C6FCF0, ret_f1=1.0)],
        )

        # Block C: mFlag13D == 1 countdown (elapsed > 0 and elapsed <= 0).
        for el, core in ((1.0, 1), (0.0, 0)):
            yield make_korok(
                flags=(0, 1, 0, 0, 0, 1, 0, 0),
                elapsed=el,
                calls=[
                    TraceCallMock(0x031CA674, 1),
                    TraceCallMock(0x0339A0D0, 0),
                    TraceCallMock(0x0339A268, 0),
                ]
                + call_dt(core)
                + [TraceCallMock(0x02034490, 0)]
                + (call_reset_all() + call_reset_handle() if el <= 0.0 else [])
                + [TraceCallMock(0x026EAF70, 0)],
            )

        # Block D1: player too far resets remaining segments (state 5, 10, 12).
        for st in (5, 10, 12):
            n = 10 - st if 10 - st >= 0 else 0
            loop_len = 10 - (10 - st)
            resets = [] if linked else [TraceCallMock(0x0383F67C, 0) for _ in range(loop_len)]
            xlinks = [TraceCallMock(0x0383E968, 0) for _ in range(loop_len)]
            d1_calls = [
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ] + call_player_pos() + [TraceCallMock(0x03C6FCF0, ret_f1=100.0)]
            if not linked:
                for _ in range(loop_len):
                    d1_calls += [TraceCallMock(0x0383F67C, 0), TraceCallMock(0x0383E968, 0)]
            else:
                d1_calls += xlinks
            yield make_korok(
                flags=(0, 0, 0, 0, 0, 1, 0, 0),
                elapsed=1.0,
                state=st,
                dist=20.0,
                calls=d1_calls,
            )

        # Block D2: segment countdown (count > 1 above/below threshold, count == 1, count == 0).
        for st, el, gt, extra in (
            (5, 8.0, 10.0, []),
            (5, 2.0, 10.0, call_expire()),
            (10, 8.0, 10.0, []),
            (10, 2.0, 10.0, call_expire()),
            (12, 2.0, 10.0, call_expire()),
            (1, 5.0, 10.0, []),
            (1, 0.0, 10.0, call_expire()),
            (
                0,
                -20.0,
                10.0,
                [TraceCallMock(0x0339A0C4, 0)] + call_reset_handle() + call_reset_all(),
            ),
            (0, -10.0, 10.0, []),
        ):
            d2_calls = [
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ]
            if el > 0.0:
                d2_calls += call_player_pos() + [TraceCallMock(0x03C6FCF0, ret_f1=1.0)]
            d2_calls += call_dt() + [TraceCallMock(0x02034490, 0)] + extra
            yield make_korok(
                flags=(0, 0, 1, 0, 0, 1, 0, 0),
                goal_timer=gt,
                elapsed=el,
                state=st,
                calls=d2_calls,
            )

        # Block E: goal chase (not reached close/far, reached with flag141=1, reached with flag141=0).
        for reached, f141, st, travel in (
            (0, 0, 0, 1.0),
            (0, 0, 0, 20.0),
            (1, 1, 0, 1.0),
            (1, 1, 0, 20.0),
            (1, 0, 0, 20.0),
            (1, 0, 1, 1.0),
            (1, 0, 10, 20.0),
        ):
            cs = inactive_time() + call_player_pos() + call_dt() + [TraceCallMock(0x020077E4, reached)]
            if reached:
                cs.append(TraceCallMock(0x0383E968, 0))
                if f141:
                    cs += [TraceCallMock(0x0339A080, 0), TraceCallMock(0x0383E968, 0)]
                elif st == 0:
                    cs += call_reset_handle() + [TraceCallMock(0x0383E968, 0)]
            cs += call_apply_color() + [TraceCallMock(0x03C6FCF0, ret_f1=travel)]
            if not (travel < 20.0 * 0.875):
                # A linked reset of the live sign effect logs twice and stops it.
                live = f141 and linked
                cs += (
                    [TraceCallMock(addr, 0) for addr in (0x03B9F470, 0x03BA12A8, 0x03B95AD8)]
                    if live
                    else call_reset_handle()
                )
            if reached and f141:
                cs += call_dt() + [TraceCallMock(0x02034490, 0), TraceCallMock(0x026EAF70, 0)]
            yield make_korok(
                flags=(0, 0, 0, 1, 0, f141, 0, 0),
                elapsed=0.0,
                state=st,
                dist=20.0,
                sign_event=event if f141 else 0,
                calls=cs,
            )

        # Block F1: flag141 == 1, elapsed >= 0 (F1b) and elapsed < 0 (spawn + fade paths).
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 1, 0, 0),
            elapsed=1.0,
            calls=[
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ]
            + call_player_pos()
            + [TraceCallMock(0x03C6FCF0, ret_f1=1.0)]
            + call_dt()
            + [TraceCallMock(0x02034490, 0), TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 1, 1, 0),
            elapsed=-1.0,
            fade_limit=1.0,
            calls=[
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ]
            + [TraceCallMock(0x0383E968, 0) for _ in range(10)]
            + [TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 1, 0, 0),
            elapsed=-1.0,
            seg_fade=0.2,
            fade_limit=1.0,
            calls=[
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ]
            + [
                c
                for _ in range(10)
                for c in (
                    TraceCallMock(0x04005070, 0),
                    TraceCallMock(0x0421067C, ret_f1=0.5),
                )
            ]
            + [TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 1, 1, 0),
            elapsed=-1.0,
            fade_limit=0.0,
            calls=[
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ]
            + [
                c
                for _ in range(10)
                for c in (TraceCallMock(0x0383E968, 0), TraceCallMock(0x0339A25C, 0))
            ]
            + [TraceCallMock(0x0383E968, 0), TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 1, 0, 0),
            elapsed=-1.0,
            seg_fade=1.4,
            fade_limit=1.0,
            calls=[
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
            ]
            + [
                c
                for _ in range(10)
                for c in (
                    TraceCallMock(0x04005070, 0),
                    TraceCallMock(0x0421067C, ret_f1=0.5),
                    TraceCallMock(0x0339A25C, 0),
                )
            ]
            + [TraceCallMock(0x0383E968, 0), TraceCallMock(0x026EAF70, 0)],
        )

        # The fade limit is read again for every segment.
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 1, 0, 0),
            elapsed=-1.0,
            seg_fade=0.2,
            fade_limit=1.0,
            calls=[
                TraceCallMock(0x031CA674, 1),
                TraceCallMock(0x0339A0D0, 0),
                TraceCallMock(0x0339A268, 0),
                TraceCallMock(0x04005070, 0),
                TraceCallMock(
                    0x0421067C,
                    ret_f1=0.5,
                    out_writes=[TraceOutWrite(1, 0, 0x104DF40C, struct.pack(">f", 0.0))],
                ),
                TraceCallMock(0x0339A25C, 0),
            ]
            + [
                c
                for _ in range(9)
                for c in (
                    TraceCallMock(0x04005070, 0),
                    TraceCallMock(0x0421067C, ret_f1=0.5),
                    TraceCallMock(0x0339A25C, 0),
                )
            ]
            + [TraceCallMock(0x0383E968, 0), TraceCallMock(0x026EAF70, 0)],
        )
        # The number of segments is read again after the segment has grown.
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 0, 0, 0),
            state=5,
            seg_scale=1.4,
            scale_limit=1.0,
            calls=inactive_time()
            + call_dt()
            + [
                TraceCallMock(
                    0x0421067C,
                    ret_f1=0.5,
                    out_writes=[TraceOutWrite(1, 0, ai + 0x158, struct.pack(">I", 7))],
                )
            ]
            + call_reset_handle()
            + [TraceCallMock(0x0383E968, 0), TraceCallMock(0x026EAF70, 0)],
        )

        # Block F2: flag141 == 0 (growing segment: below limit, complete at 10, advance < 10).
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 0, 0, 0),
            state=10,
            seg_scale=0.3,
            scale_limit=2.0,
            calls=inactive_time()
            + call_dt()
            + [TraceCallMock(0x0421067C, ret_f1=0.5), TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 0, 0, 0),
            state=12,
            seg_scale=1.4,
            scale_limit=1.0,
            calls=inactive_time()
            + call_dt()
            + [TraceCallMock(0x0421067C, ret_f1=0.5)]
            + call_reset_handle()
            + [TraceCallMock(0x0383E968, 0), TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 0, 0, 0),
            state=9,
            seg_scale=1.4,
            scale_limit=1.0,
            calls=inactive_time()
            + call_dt()
            + [TraceCallMock(0x0421067C, ret_f1=0.5)]
            + call_reset_handle()
            + [TraceCallMock(0x0383E968, 0), TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 0, 0, 0),
            state=5,
            seg_scale=0.3,
            scale_limit=2.0,
            calls=inactive_time()
            + call_dt()
            + [TraceCallMock(0x0421067C, ret_f1=0.5), TraceCallMock(0x026EAF70, 0)],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 0, 0, 0),
            state=10,
            seg_scale=1.4,
            scale_limit=1.0,
            calls=inactive_time()
            + call_dt()
            + [
                TraceCallMock(0x0421067C, ret_f1=0.5),
                TraceCallMock(0x0339A25C, 0),
                TraceCallMock(0x026EAF70, 0),
            ],
        )
        yield make_korok(
            flags=(0, 0, 1, 1, 1, 0, 0, 0),
            state=5,
            seg_scale=1.4,
            scale_limit=1.0,
            calls=inactive_time()
            + call_dt()
            + [TraceCallMock(0x0421067C, ret_f1=0.5)]
            + call_reset_handle()
            + [TraceCallMock(0x0383E968, 0), TraceCallMock(0x026EAF70, 0)],
        )

    yield from remains_blow()
    yield from fall_impacts()
    yield from attention()
    yield from wait()
    yield from climb()
    yield from ladder()
    yield from ladder_motion()
    yield from will_ball_operated()
    yield from korok_goal_timer()
    if linked:
        yield from fall()
        yield from back_jump()
        yield from horse_jump()
        yield from slide()
