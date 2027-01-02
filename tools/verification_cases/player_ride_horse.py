"""Riding, aiming, cutting and dismounting scenarios of PlayerRideHorse.

A scenario lists the memory and the answers of the calls that differ from an uneventful frame on
a horse. Mocks are consumed by position, so ORDERS records where in the sequence of external calls
each answer is needed, for the linked library and for isolated verification. A letter stands for a
call of REPLIES, a number for that many calls whose answer does not matter. The linked orders depend
on which callees are exported and have to be renewed when that changes.
"""

import re
import struct
from dataclasses import dataclass, field

from trace_io import TraceCallMock, TraceCase, TraceMemPatch

ENTER = 0x02D225F4
CALC = 0x02D24834
LEAVE = 0x02D29AFC

AI = 0x88001000
PLAYER = 0x88002000
HORSE = 0x88006000
OBJECT = 0x88009000
RIDE = 0x8800A000
AS_LIST = 0x8800A800
PARAMS = 0x8800B000
NUMBERS = 0x8800B800
TEXT = 0x8800C000
NAMES = 0x8800D000
VTABLE = 0x88010000
RIDE_VTABLE = 0x88014000
MODE_NAMES = 0x10523770
DEGREES_PER_UNIT = 360.0 / 2**32

METHOD = 0x04F00000
RIDE_METHOD = 0x04F10000

# Answer of a call: letter -> (function, second argument if it tells two calls apart).
REPLIES = {
    "A": (0x037B82E8, None),  # is the current child the waiting one
    "B": (0x0378DBBC, None),  # is the link to the horse broken
    "C": (0x0378DE50, None),  # actor of the link
    "D": (METHOD + 0xC, None),  # is the actor of the asked type
    "E": (METHOD + 0x42C, None),  # ridden unit
    "F": (0x0370F218, None),  # slope below the horse
    "G": (0x037CD5AC, None),  # angle as an integer
    "H": (METHOD + 0x24, None),  # has the child finished
    "I": (METHOD + 0x2C, None),  # has the child failed
    "J": (METHOD + 0x34, None),  # may the child be changed
    "K": (METHOD + 0xD4, None),  # current child
    "L": (0x0370E458, 0),  # animation of the lower body
    "M": (0x0370E458, 1),  # animation of the upper body
    "N": (0x0370E3BC, 0),  # lower body finished
    "O": (0x0370E3BC, 1),  # upper body finished
    "P": (0x03712D8C, 0),  # lower body has a plain animation
    "Q": (0x03712D8C, 1),  # upper body has a plain animation
    "R": (0x0370F324, 0),  # event: charged cut
    "S": (0x0370F324, 2),  # event: may be cancelled
    "T": (0x0370F324, 3),  # event: attack
    "U": (0x0370F324, 45),  # event: may charge
    "V": (0x02DE42BC, 2),  # dismount button
    "W": (0x02DE42BC, 14),  # throw button
    "X": (0x02DE42BC, 25),  # get off button
    "Y": (0x02DE4280, 3),  # attack button held
    "Z": (METHOD + 0x414, None),  # link to the horse
    "a": (METHOD + 0x59C, None),  # aims with a bow
    "b": (METHOD + 0x654, None),  # slot 201
    "c": (METHOD + 0x704, None),  # slot 223
    "d": (METHOD + 0x904, None),  # speed level
    "e": (METHOD + 0x924, None),  # slot 291
    "f": (0x02D8A680, None),  # bow drawn
    "g": (0x0209BE14, None),  # horse moves by itself
    "h": (0x0209BFCC, None),
    "i": (0x0209C12C, None),
    "j": (0x0294D88C, None),
    "k": (0x02D22D18, None),
    "l": (0x02D23038, None),  # room to dismount
    "m": (0x02D231C4, None),  # room to get off
    "n": (0x02D33CBC, None),  # slow motion
    "o": (0x02DA2328, None),
    "p": (0x02D353E0, None),
    "q": (0x02DA30B8, None),
    "r": (0x02D95CC8, None),
    "s": (0x0378D8DC, None),
    "t": (0x030E7E5C, None),  # type of the horse
    "u": (0x030E1470, None),
    "v": (0x030E13C4, None),
    "w": (0x037966A8, None),
    "x": (METHOD + 0x83C, None),  # slot 262
    "y": (0x031CB9EC, None),
    "z": (METHOD + 0x2BC, None),  # life of the player
    "!": (0x02D33698, None),
    "#": (0x0331D954, None),  # bone name
    "$": (0x04210E90, None),  # arc tangent
    "%": (0x04210D48, None),  # cosine
    "&": (0x0378D87C, None),
    "*": (0x037B7CAC, None),
    "+": (METHOD + 0x44, None),
    "-": (0x02D72A38, None),
    "=": (0x02E1AE6C, None),
    "@": (RIDE_METHOD + 0x24, None),
    "~": (0x02A32E08, None),
    "^": (0x03985F28, None),
    "?": (METHOD + 0xBBC, None),  # slot 374
    "(": (0x02D331B4, 0),  # name of a mode
    ")": (0x02D331B4, 1),
    "[": (0x02D331B4, 3),
}


def word(val):
    return struct.pack(">f" if isinstance(val, float) else ">I", val)


@dataclass
class Scenario:
    entry: int
    replies: dict = field(default_factory=dict)
    player: dict = field(default_factory=dict)
    ai: dict = field(default_factory=dict)
    horse: dict = field(default_factory=dict)
    upper: str = "Idle"
    lower: str = "Idle"
    modes: tuple = ("", "")
    globals: dict = field(default_factory=dict)

    def memory(self):
        words = {
            0x1046CE48: OBJECT,
            0x10463F38: OBJECT,
            0x1046D3AC: OBJECT,
            0x104637C0: 0,
            0x1058039C: DEGREES_PER_UNIT,
            0x105803A0: DEGREES_PER_UNIT * 0.0174532925,
            AI: PLAYER,
            AI + 0xC: VTABLE,
            PLAYER + 0xE8: VTABLE,
            PLAYER + 0x388: OBJECT,
            PLAYER + 0x394: AS_LIST,
            PLAYER + 0x39C: OBJECT,
            PLAYER + 0x3A0: OBJECT,
            PLAYER + 0x1298: OBJECT,
            OBJECT: VTABLE,
            OBJECT + 0x4: VTABLE,
            OBJECT + 0xC: VTABLE,
            OBJECT + 0x40: OBJECT,
            OBJECT + 0x44: 7,
            OBJECT + 0x74: RIDE_VTABLE,
            OBJECT + 0x78: OBJECT + 0x100,
            OBJECT + 0x1C: 1,
            OBJECT + 0x24: OBJECT + 0x28,
            OBJECT + 0x28: RIDE,
            OBJECT + 0x340: 22,
            OBJECT + 0x344: OBJECT + 0x400,
            OBJECT + 0x400 + 0x54: OBJECT + 0x500,
            OBJECT + 0x500 + 0x28C: 2.0,
            HORSE + 0xE8: VTABLE,
            HORSE + 0x394: AS_LIST,
            HORSE + 0x330: OBJECT,
            RIDE: OBJECT,
            RIDE + 0x24: RIDE_VTABLE,
            RIDE + 0x74: RIDE_VTABLE,
            NUMBERS: 0.25,
            NUMBERS + 4: 1.0,
            NUMBERS + 8: -0.5,
        }
        words.update({AI + off: PARAMS + off for off in range(0x20, 0x58, 4)})
        words.update({PARAMS + off: off / 16 for off in range(0x20, 0x54, 4)})
        words.update({VTABLE + off: METHOD + off for off in range(4, 0xC00, 8)})
        words.update({RIDE_VTABLE + off: RIDE_METHOD + off for off in range(4, 0x80, 8)})
        names = ["Normal", "Ride", "Two", "Blocked", "Four", self.upper, self.lower]
        names += [*self.modes, "DarkWoods", "EntryPoint0"]
        strings = [*(MODE_NAMES + 8 * i for i in range(5)), TEXT, TEXT + 8]
        strings += [PLAYER + 0x91C, PLAYER + 0x948, NAMES + 8, NAMES + 0x54]
        for i, addr in enumerate(strings):
            words.update({addr: TEXT + 0x100 + 0x20 * i, addr + 4: VTABLE})
        for base, edits in [(AI, self.ai), (PLAYER, self.player), (HORSE, self.horse)]:
            words.update({base + off: val for off, val in edits.items()})
        words.update(self.globals)
        patches = [TraceMemPatch(addr, word(val)) for addr, val in words.items()]
        for i, name in enumerate(names):
            patches.append(TraceMemPatch(TEXT + 0x100 + 0x20 * i, name.encode() + b"\0"))
        return patches

    def answers(self):
        """Answers of each call in turn; the last one is repeated."""
        defaults = {"J": 1, "K": OBJECT, "Z": OBJECT, "C": HORSE, "D": 1, "E": RIDE}
        defaults |= {"F": NUMBERS, "L": TEXT + 8, "M": TEXT, "P": 1, "Q": 1, "+": OBJECT}
        defaults |= {"$": [1.0, 0.5], "%": 0.5}
        defaults |= {"(": MODE_NAMES, ")": MODE_NAMES + 8, "[": MODE_NAMES + 24}
        merged = defaults | self.replies
        return {key: val if isinstance(val, list) else [val] for key, val in merged.items()}


def angle(degrees):
    """Answers for the slope and for the angle between the camera and the body."""
    return [0x10000000, int(degrees / DEGREES_PER_UNIT) & 0xFFFFFFFF]


CUT, CHARGE, WAIT = "CutHorseRide", "CutChargeHorseRide", "CutChargeWaitHorseRide"
BOW_END = "HorseBowEndUpper"
FRONT, BACK, BACK_WAIT = "AimHorseLowerF", "AimHorseLowerB", "AimHorseLowerWaitB"
TURN_BACK, TURN_FRONT = "AimHorseLowerTurnF", "AimHorseLowerTurnB"
BACK_TO_FRONT = "AimHorseLowerBtoF"
RIDING = ("Ride", "Normal")
AIMING_BACK = 0x00010000
AIM_BUTTON = {0x840: 0x100}
# Rotation of the player, in rows of four words.
TURNED = [0.36, 0.48, -0.8, 0.0, -0.8, 0.6, 0.0, 0.0, 0.48, 0.64, 0.6]

SCENARIOS = {
    "slow frame": Scenario(CALC, {"c": 0, "r": 1}, {0xFC0: 0, 0xFC4: 0x01000000, 0x894: 1 << 12}),
    "waiting for an event": Scenario(CALC, {"I": 1, "A": 1}),
    "horse runs away": Scenario(
        CALC,
        {"f": 1, "g": [1, 1, 1], "j": 1, "k": 1, "G": angle(-90)},
        horse={0xA54: 1.0},
    ),
    "horse stops running": Scenario(CALC, {"g": 0, "G": angle(20)}, ai={0x58: 1}),
    "horse blocks the way": Scenario(
        CALC, {"h": 1.0, "G": angle(20)}, horse={0xB7C: 6}, modes=RIDING, upper=CUT, lower=FRONT
    ),
    "way is free": Scenario(CALC, {"i": 0.0, "G": angle(20)}, horse={0xB7C: 0x4000}, ai={0x58: 2}),
    "still blocked": Scenario(
        CALC, {"e": [0, 0, 1], "i": 1.0}, horse={0xB7C: 0x4002, 0xB0C: 4}, ai={0x58: 2}
    ),
    "blocked while aiming": Scenario(
        CALC, {"e": [1, 1, 1], "g": 1, "j": 1}, horse={0xB7C: 6}, modes=RIDING, ai={0x58: 1}
    ),
    "forced dismount from a blocked horse": Scenario(
        CALC, {"e": 1, "l": 1, "h": 1.0}, horse={0xB7C: 6}
    ),
    "forced dismount": Scenario(CALC, {"e": 1, "l": 1}),
    "forced dismount without room": Scenario(CALC, {"e": 1, "l": 0}, {0x83C: 0x80000000}),
    "dismount": Scenario(CALC, {"V": 1, "l": 1}),
    "dismount with the bow drawn": Scenario(CALC, {"V": 1, "l": 1, "f": 1, "j": 1}),
    "get off": Scenario(
        CALC, {"X": 1, "m": 1}, modes=("Normal", ""), globals={0x104637C0: OBJECT}
    ),
    "get off while the horse is fast": Scenario(
        CALC, {"X": 1, "m": 1, "G": angle(20)}, horse={0xA54: -0.8}, modes=("Normal", "")
    ),
    "aim to the front": Scenario(
        CALC, {"f": 1, "a": 1, "n": 1, "G": angle(20)}, {0x8E4: 1 << 17}, lower=FRONT
    ),
    "aim turns to the back": Scenario(CALC, {"f": 1, "G": angle(90)}, AIM_BUTTON, lower=TURN_BACK),
    "aim straight to the back": Scenario(CALC, {"f": 1, "G": angle(-180)}, AIM_BUTTON, lower=FRONT),
    "aim straight to the front": Scenario(
        CALC, {"f": 1, "G": 0}, AIM_BUTTON, {0x58: AIMING_BACK}, lower=BACK
    ),
    "aim with the first time scale": Scenario(
        CALC,
        {"f": 1, "a": 1, "n": 1, "G": angle(20)},
        {0x8E4: 1 << 17},
        lower=FRONT,
        globals={OBJECT + 0x340: 21, OBJECT + 0x400: OBJECT + 0x600, OBJECT + 0x88C: 4.0},
    ),
    "aim to the back": Scenario(
        CALC, {"a": 1, "G": angle(90)}, AIM_BUTTON, {0x58: AIMING_BACK}, lower=BACK
    ),
    "aim to the back left": Scenario(
        CALC, {"a": 1, "G": angle(-120)}, AIM_BUTTON, {0x58: AIMING_BACK}, lower=BACK
    ),
    "aim turns to the front": Scenario(
        CALC, {"a": 1, "G": angle(-45)}, AIM_BUTTON, {0x58: AIMING_BACK}, lower=TURN_FRONT
    ),
    "start the turn to the back": Scenario(CALC, {"f": 1, "G": angle(90)}, AIM_BUTTON, lower=FRONT),
    "start the turn to the front": Scenario(
        CALC, {"f": 1, "G": angle(-45)}, AIM_BUTTON, {0x58: AIMING_BACK}, lower=BACK
    ),
    "turn to the front is done": Scenario(
        CALC, {"f": 1, "N": 1, "G": angle(30)}, AIM_BUTTON, lower=TURN_FRONT
    ),
    "turn to the back is done": Scenario(
        CALC, {"f": 1, "N": 1, "G": angle(100)}, AIM_BUTTON, {0x58: AIMING_BACK}, lower=TURN_BACK
    ),
    "lower the bow": Scenario(CALC, {"a": 1}, lower=FRONT),
    "bow is lowered": Scenario(CALC, {"a": 1}, ai={0x5C: 2.0**-23}, lower=FRONT, upper=BOW_END),
    "keep the pose": Scenario(CALC, {"a": 1}, ai={0x5C: 3.0}, lower=FRONT, upper=BOW_END),
    "lower the bow at the back": Scenario(CALC, {"a": 1}, {0x19B4: 5}, lower=BACK),
    "bow is lowered at the back": Scenario(CALC, {"a": 1}, lower=BACK, upper=BOW_END),
    "aim ends at the front": Scenario(CALC, {"a": 1, "N": 1}, lower=BACK_TO_FRONT),
    "aim ends after a turn to the back": Scenario(
        CALC, {"a": 1, "N": 1, "G": angle(100)}, lower=TURN_BACK
    ),
    "aim ends after a turn to the front": Scenario(
        CALC, {"a": 1, "N": 1, "G": angle(-30)}, lower=TURN_FRONT
    ),
    "reset from the front": Scenario(CALC, {"G": angle(20)}, lower=FRONT, upper=BOW_END),
    "reset from the back": Scenario(
        CALC, {"G": angle(120)}, lower=BACK_WAIT, modes=("Normal", "")
    ),
    "reset by a turn": Scenario(CALC, {"G": angle(120)}, lower=BACK),
    "reset by a turn while waiting": Scenario(
        CALC, {"G": angle(120)}, lower=BACK_WAIT, upper=BOW_END
    ),
    "reset after a turn to the front": Scenario(
        CALC, {"G": angle(20), "N": 1}, lower=TURN_FRONT
    ),
    "reset after the way to the front": Scenario(
        CALC, {"G": angle(20), "N": 1}, lower=BACK_TO_FRONT
    ),
    "reset after a turn to the back": Scenario(
        CALC, {"G": angle(-100), "N": 1}, lower=TURN_BACK
    ),
    "start to charge": Scenario(CALC, {"Q": 0, "o": 1, "p": 1, "c": 1}, modes=RIDING),
    "no charge without a weapon": Scenario(CALC, {"Q": 0, "o": 1}, modes=RIDING),
    "cut": Scenario(CALC, {"q": 1, "U": 1, "R": 0, "Y": 0, "c": 1}, modes=RIDING, upper=WAIT),
    "charged cut": Scenario(
        CALC,
        {"q": 1, "U": 1, "R": 1, "S": 1, "T": 1, "O": 1, "d": 3, "c": 1, "W": 1},
        modes=RIDING,
        upper=WAIT,
        horse={0xA54: 7.0},
    ),
    "cut at a gallop": Scenario(
        CALC, {"T": 1, "d": 2}, modes=RIDING, upper=CUT, horse={0xA54: 8.0}
    ),
    "cut at the limit of a gallop": Scenario(
        CALC, {"T": 1, "d": 2}, modes=RIDING, upper=CUT, horse={0xA54: 7.0}
    ),
    "attack of a cut": Scenario(
        CALC, {"T": [0, 1], "q": 1, "Y": 1}, modes=RIDING, upper=CHARGE
    ),
    "cut goes on": Scenario(CALC, {"c": 1, "D": [1, 0], "d": 1}, AIM_BUTTON, modes=RIDING),
    "cut in another mode": Scenario(CALC, {"-": 1}, upper=CUT),
    "damage pose ends": Scenario(
        CALC, {"b": 1, "O": 1, "F": NUMBERS + 0x20}, {0x1F8C: 0x00080000}, upper="DamageS"
    ),
    "throw ends": Scenario(CALC, {"b": 1, "O": 1, "$": [2.5, 0.5]}, upper="WeaponThrow"),
    "player has turned": Scenario(
        CALC, player={0x1568 + 4 * i: val for i, val in enumerate(TURNED)}, lower=FRONT
    ),
    "horse is not ready": Scenario(CALC, {"@": 1}),
    "mount a horse": Scenario(ENTER, {"s": PLAYER, "&": 1, "t": 1, "u": RIDE, "@": 1, "v": OBJECT}),
    "mount a lynel": Scenario(ENTER, {"s": PLAYER, "t": 8, "*": 1, "w": OBJECT, "x": OBJECT}),
    "mount an unknown animal": Scenario(ENTER, {"s": PLAYER, "t": 12}),
    "fall off": Scenario(
        LEAVE,
        {"y": NAMES, "z": PARAMS, "w": OBJECT, "#": TEXT, "x": OBJECT, "H": 1},
        {0x1F8C: 0x00010000},
        upper="WeaponThrow",
        modes=RIDING,
        ai={0x70: 0x00010000},
    ),
    "leave for an event": Scenario(
        LEAVE,
        {"y": 0, "!": 1, "z": OBJECT + 0x600, "w": OBJECT, "#": TEXT},
        {0x1F8C: 0x00010000},
        upper=WAIT,
    ),
    "leave without life": Scenario(
        LEAVE,
        {"z": 0, "w": OBJECT, "#": TEXT, "^": 0x00010002, "x": OBJECT},
        {0x1F8C: 0x00010000},
        globals={OBJECT + 0x1C: 2, OBJECT + 0x28: 0, OBJECT + 0x2C: RIDE},
    ),
    "thrown off": Scenario(
        LEAVE,
        {"z": PARAMS, "~": 1, "w": OBJECT, "#": TEXT},
        {0x1F8C: 0x00010000},
        globals={0x104637C0: OBJECT, OBJECT + 0xFC: 1},
    ),
    "leave": Scenario(LEAVE, {"w": OBJECT}),
}


def write_mock(target, val):
    if isinstance(val, float):
        return TraceCallMock(target, ret_f1=val)
    return TraceCallMock(target, val)


def replay(scenario, order):
    answers = {key: iter(vals) for key, vals in scenario.answers().items()}
    last = {}
    calls = []
    for token in re.findall(r"\d+|\D", order):
        if token.isdigit():
            calls.extend(TraceCallMock() for _ in range(int(token)))
            continue
        last[token] = next(answers[token], last.get(token))
        calls.append(write_mock(REPLIES[token][0], last[token]))
    return TraceCase(scenario.entry, [AI, OBJECT], mem_patches=scenario.memory(), calls=calls)


def cases(linked=True):
    for name, scenario in SCENARIOS.items():
        yield replay(scenario, ORDERS[name][0 if linked else 1])


ORDERS = {
    "slow frame": (
        "4KJM2M3Q4D1Z1CDEF$$3K3M2M2M2D11M2M3+11PL2L2L2L2L2L2L2M6M2M2QM2M2r",
        "5KJM2M7Z1CDEF$$3%K3M2M2M2D2)3[6M2M3+12PL2L2L2L2L2L2L2M3)3M2M2QM2M2r",
    ),
    "waiting for an event": (
        "4KJZ1CDEF$$3KIA4",
        "5KJZ1CDEF$$3%KIA4",
    ),
    "horse runs away": (
        "4KJZ1CDEF$$fGK3M2M2M2Dfg7f1D3jD2gkM2M3+8GPL2L2L2L2L2L2L2M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$f1G%K3M2M2M2Dfg)3[4f4j4gkM2M3+9GPL2L2L2L2L2L2L2M3)3M2M2QM2M3Q2",
    ),
    "horse stops running": (
        "4KJZ1CDEF$$2GK3M2M2M2D12M2M3+10GPL2L2L2L2L2L2L2M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D3)3[6M2M3+11GPL2L2L2L2L2L2L2M3)3M2M2QM2M3Q2",
    ),
    "horse blocks the way": (
        "4KJZ1CDEF$$2GK3M2D2h9M2+11Q4Z1CDD1Q2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2D2h)3)6M2+5)3(3Q5Q2QM2M3Q2",
    ),
    "way is free": (
        "4KJZ1CDEF$$2GK3M2M2M2D12M2M3+10GPL2L2L2L2L2L2L2M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D3)3[6M2M3+11GPL2L2L2L2L2L2L2M3)3M2M2QM2M3Q2",
    ),
    "still blocked": (
        "4KJZ1CDEF$$3K3M2M2M2D1e6e8M2M3+1e",
        "5KJZ1CDEF$$3%K3M2M2M2D1e)3[3e)3[5M2M3+1e",
    ),
    "blocked while aiming": (
        "4KJZ1CDEF$$3K3M2M2M2D1eg5g1M2M3+1e",
        "5KJZ1CDEF$$3%K3M2M2M2D1eg1)4g1M2M3+1e",
    ),
    "forced dismount from a blocked horse": (
        "4KJZ1CDEF$$3K3M2M2M2D1e1h6e8M2M3+1e",
        "5KJZ1CDEF$$3%K3M2M2M2D1e1h)3[3e)3[5M2M3+1e",
    ),
    "forced dismount": (
        "4KJZ1CDEF$$3K3M2M2M2D1e7e2M2M3+1e1l1",
        "5KJZ1CDEF$$3%K3M2M2M2D1e1)3[3e2M2M3+1e1l1",
    ),
    "forced dismount without room": (
        "4KJZ1CDEF$$3K3M2M2M2D1e7e2M2M3+1e2",
        "5KJZ1CDEF$$3%K3M2M2M2D1e1)3[3e2M2M3+1e2",
    ),
    "dismount": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+2Vl1Q4",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+2Vl3",
    ),
    "dismount with the bow drawn": (
        "4KJZ1CDEF$$f1K3M2M2M2Df10M2M3+2Vlf1jD3",
        "5KJZ1CDEF$$f2%K3M2M2M2Df1)3[6M2M3+2Vlf2j5",
    ),
    "get off": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+3X6mQ5",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+3X(6m3",
    ),
    "get off while the horse is fast": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+3X11GPL2L2L2L2L2L2L2M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+3X(12GPL2L2L2L2L2L2L2M3)3M2M2QM2M3Q2",
    ),
    "aim to the front": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+7a1anf1GL10M2M2QM2M3Qa",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+7a1anf2GL7)3M2M2QM2M3Qa",
    ),
    "aim turns to the back": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+10f1GL11M2M2QM2M3Q2",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+10f2GL8)3M2M2QM2M3Q2",
    ),
    "aim straight to the back": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+10f1GL10M2M2QM2M3Q2",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+10f2GL7)3M2M2QM2M3Q2",
    ),
    "aim straight to the front": (
        "4KJZ1CDEF$$f1K3M2M2M2Df10M2M3+10f2L10M2M2QM2M3Q2",
        "5KJZ1CDEF$$f2%K3M2M2M2Df1)3[6M2M3+10f3L7)3M2M2QM2M3Q2",
    ),
    "aim with the first time scale": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+7a1anf1GL10M2M2QM2M3Qa",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+7a1anf2GL7)3M2M2QM2M3Qa",
    ),
    "aim to the back": (
        "4KJZ1CDEF$$1GK3M2M2M2D11M2M3+7a1a3GL10M2M2QM2M3Qa",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+7a1a4GL7)3M2M2QM2M3Qa",
    ),
    "aim to the back left": (
        "4KJZ1CDEF$$1GK3M2M2M2D11M2M3+7a1a3GL10M2M2QM2M3Qa",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+7a1a4GL7)3M2M2QM2M3Qa",
    ),
    "aim turns to the front": (
        "4KJZ1CDEF$$1GK3M2M2M2D11M2M3+7a1a3GL11M2M2QM2M3Qa",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+7a1a4GL8)3M2M2QM2M3Qa",
    ),
    "start the turn to the back": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+10f1GL10M2M2QM2M3Q2",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+10f2GL7)3M2M2QM2M3Q2",
    ),
    "start the turn to the front": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+10f1GL10M2M2QM2M3Q2",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+10f2GL7)3M2M2QM2M3Q2",
    ),
    "turn to the front is done": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+10f1GL2N8M2M2QM2M3Q2",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+10f2GL2N5)3M2M2QM2M3Q2",
    ),
    "turn to the back is done": (
        "4KJZ1CDEF$$fGK3M2M2M2Df10M2M3+10f1GL2N8M2M2QM2M3Q2",
        "5KJZ1CDEF$$f1G%K3M2M2M2Df1)3[6M2M3+10f2GL2N5)3M2M2QM2M3Q2",
    ),
    "lower the bow": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+7a1a3L2M9M2M2QM2M3Qa",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+7a1a3L2M6)3M2M2QM2M3Qa",
    ),
    "bow is lowered": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+7a1a3L2M2Q10M2M2QM2M3Qa",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+7a1a3L2M7)3M2M2QM2M3Qa",
    ),
    "keep the pose": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+7a1a3L2M8M2M2QM2M3Qa",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+7a1a3L2M5)3M2M2QM2M3Qa",
    ),
    "lower the bow at the back": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+7a1a3L2L2M8M2M2QM2M3Qa",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+7a1a3L2L2M5)3M2M2QM2M3Qa",
    ),
    "bow is lowered at the back": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+7a1a3L2L2M2Q10M2M2QM2M3Qa",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+7a1a3L2L2M7)3M2M2QM2M3Qa",
    ),
    "aim ends at the front": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+7a1a3L2L2L2N7M2M2QM2M3Qa",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+7a1a3L2L2L2N4)3M2M2QM2M3Qa",
    ),
    "aim ends after a turn to the back": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+7a1a3L2L2L2L2N1G8M2M2QM2M3Qa",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+7a1a3L2L2L2L2N2G5)3M2M2QM2M3Qa",
    ),
    "aim ends after a turn to the front": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+7a1a3L2L2L2L2L2N1G8M2M2QM2M3Qa",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+7a1a3L2L2L2L2L2N2G5)3M2M2QM2M3Qa",
    ),
    "reset from the front": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+10GPL3M2Q7M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+11GPL3M4)3M2M2QM2M3Q2",
    ),
    "reset from the back": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+10GPL2L2L6M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+11GPL2L2L2(4M3)3M2M2QM2M3Q2",
    ),
    "reset by a turn": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+10GPL2L7M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+11GPL2L2(5M3)3M2M2QM2M3Q2",
    ),
    "reset by a turn while waiting": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+10GPL2L2L7M2Q7M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+11GPL2L2L2(5M4)3M2M2QM2M3Q2",
    ),
    "reset after a turn to the front": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+10GPL2L2L2L2L2N1M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+11GPL2L2L2L2L2N1M3)3M2M2QM2M3Q2",
    ),
    "reset after the way to the front": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+10GPL2L2L2L2N1M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+11GPL2L2L2L2N1M3)3M2M2QM2M3Q2",
    ),
    "reset after a turn to the back": (
        "4KJZ1CDEF$$2GK3M2M2M2D11M2M3+10GPL2L2L2L2L2L2N2M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$2G%K3M2M2M2D2)3[6M2M3+11GPL2L2L2L2L2L2N2M3)3M2M2QM2M3Q2",
    ),
    "start to charge": (
        "4KJZ1CDEF$$3K3M2M2M2D7M2M3+11PL2L2L2L2L2L2L2M10op6Z1CDD2c1M2M2M6",
        "5KJZ1CDEF$$3%K3M2M2M2D2)5M2M3+12PL2L2L2L2L2L2L2M3)3(4op8c1M2M2M6",
    ),
    "no charge without a weapon": (
        "4KJZ1CDEF$$3K3M2M2M2D7M2M3+11PL2L2L2L2L2L2L2M10o4Z1CDD6",
        "5KJZ1CDEF$$3%K3M2M2M2D2)5M2M3+12PL2L2L2L2L2L2L2M3)3(4o11",
    ),
    "cut": (
        "4KJZ1CDEF$$3K3M2M2D7M2M3+11QU1q1UZ1CDD6Z1CDD1Q1c1M2M2M2QM2M3Q1c",
        "5KJZ1CDEF$$3%K3M2M2D2)5M2M3+5)3(3QU1q1U7Q1c1M2M2M2QM2M3Q1c",
    ),
    "charged cut": (
        "4KJZ1CDEF$$3K3M2M2D7M2M2d+3S8PL2L2L2L2L2L2L2M9QU1q1UZ1CDD1R2T1d1Z1CDD1QOQ4cWq1QM2M3Q"
        "1c",
        "5KJZ1CDEF$$3%K3M2M2D2)5M2M2d+3S9PL2L2L2L2L2L2L2M3)3(3QU1q1U1R2T1d3QO2cWq1QM2M3Q1c",
    ),
    "cut at a gallop": (
        "4KJZ1CDEF$$3K3M2D7M2+11Q2T1d1Z1CDD1Q2QM2M3Q2",
        "5KJZ1CDEF$$3%K3M2D2)5M2+5)3(3Q2T1d3Q2QM2M3Q2",
    ),
    "cut at the limit of a gallop": (
        "4KJZ1CDEF$$3K3M2D7M2+11Q2T1d1Z1CDD1Q2QM2M3Q2",
        "5KJZ1CDEF$$3%K3M2D2)5M2+5)3(3Q2T1d3Q2QM2M3Q2",
    ),
    "attack of a cut": (
        "4KJZ1CDEF$$3K3M2M2M2D7M2M2+11Q1qYTTD1Z1CDD1Q2QM2M3Q2",
        "5KJZ1CDEF$$3%K3M2M2M2D2)5M2M2+5)3(3Q1qYTT3Q2QM2M3Q2",
    ),
    "cut goes on": (
        "4KJZ1CDEF$$2K3M2M2M2DM2M2d+13L13Q3Z1CD1Q1c1M2M2M2QM2M3Q1c",
        "5KJZ1CDEF$$3%K3M2M2M2DM2M2d+14L7)3(3Q4Q1c1M2M2M2QM2M3Q1c",
    ),
    "cut in another mode": (
        "4KJZ1CDEF$$3K3M2D11M2+8M5QM2M3Q2",
        "5KJZ1CDEF$$3%K3M2D2)3[6M2+5)3M2-2QM2M3Q2",
    ),
    "damage pose ends": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+11PL2L2L2L2L2L2L2M2bQM2OQ6Q2",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+12PL2L2L2L2L2L2L2M2bQM2O4Q2",
    ),
    "throw ends": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+11PL2L2L2L2L2L2L2M2bQM2M2OQ4Q2",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+12PL2L2L2L2L2L2L2M2bQM2M2O2Q2",
    ),
    "player has turned": (
        "4KJZ1CDEF$$3K3M2M2M2D11M2M3+11PL3M6M2M2QM2M3Q2",
        "5KJZ1CDEF$$3%K3M2M2M2D2)3[6M2M3+12PL3M3)3M2M2QM2M3Q2",
    ),
    "horse is not ready": (
        "4KJZ1CDEF$$3K2@1",
        "5KJZ1CDEF$$3%K2@1",
    ),
    "mount a horse": (
        "1Z2&sD2t7u@v3Z8",
        "5&sD2t6u@v3Z8",
    ),
    "mount a lynel": (
        "1Z3sD1t9*1w2x2",
        "6sD1t8*1w2x2",
    ),
    "mount an unknown animal": (
        "1Z3sD1t4Z8",
        "6sD1t4Z8",
    ),
    "fall off": (
        "2D1QM2M2Q4z1Z1CDE#3y5w8xH1",
        "4QM2M4z1Z1CDE#3y5w3)5xH1",
    ),
    "leave for an event": (
        "2D1QM2M2M2M2M2Q4z1Z1CDE#4!1CDE1zw3",
        "4QM2M2M2M2M4z1Z1CDE#4!1CDE1zw3",
    ),
    "leave without life": (
        "2D1QM2M2M2M2M3Z1CDE#1^5w7x1",
        "4QM2M2M2M2M3Z1CDE#1^5w3)4x1",
    ),
    "thrown off": (
        "2D1QM2M2M2M2M2z1Z1CDE#4~1w9",
        "4QM2M2M2M2M2z1Z1CDE#4~1w4)5",
    ),
    "leave": (
        "2D1QM2M2M2M2M2w3",
        "4QM2M2M2M2M2w3",
    ),
}
