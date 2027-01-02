"""Actor types, distances and intervals chosen by the constructor of LodState.

Mocks are consumed by position. Walk follows the decisions of the constructor for a scenario and
collects the answers of the external calls, either for the linked library, where exported callees
run for real, or for isolated verification, where they are mocked too.
"""

import struct
from dataclasses import dataclass

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

CONSTRUCT = 0x0384D5B0
PLACEMENT_MGR_INSTANCE = 0x1047C318
STRING_VTABLE = 0x10263910

SELF = 0x88001000
HEAP = 0x88001800
FLAGS = 0x88001900
ACTOR = 0x88002000
PARAM = 0x88003000
MAP_OBJECT = 0x88003800
LOD = 0x88004000
PLACEMENT_MGR = 0x88005000
PRE_ACTOR_MGR = 0x88006000
AREA_MGR = 0x88007000
CYLINDER = 0x88008000
NAME = 0x88009000
PROFILE = 0x88009100

OCCLUSION_QUERY_FLAG = 1 << 25  # flag 57 of the actor

ONE_HIT_CHALLENGE = b"\x00\x00\x01\x00"
FINAL_TRIAL = b"\x80\x00\x00\x00"
ELSEWHERE = b"\x7f\xff\x00\x00"

# Conditions on the actor name in the order in which they are tested. The last character tells how:
# "=" equality, "^" prefix, "*" substring. A leading "!" marks a comparison that is inlined.
RUINS = """SignalFireWood= DgnObj_EntranceShutter_A_01= DgnObj_WarpPoint_A_01=
DgnObj_EntranceTerminal_A_01= DgnObj_DungeonEntrance_A_01^ DgnObj_RemainsLithograph_A^
DgnObj_RemainsLithogragh_A^ GreatFairyBeforeRevival= TwnObj_FairySpringClose_A_01=
TwnObj_FairySpring_A_01= Rito_BrosRock_Relief= TwnObj_HyruleCastleSealCover_A_01=
FldObj_DownloadTerminalBody_A_01= FldObj_DownloadTerminal_A_01= FldObj_MapTowerWingBefore_A_01=
FldObj_MapTower_A_01= Item_CookSet^ DgnObj_WarpPointSP= DgnObj_EntranceTerminalSP=
DgnObj_EntranceShutterSP= DgnObj_EntranceElevatorSP= DgnObj_DLC_ChampionsDungeonEntrance_A_01=
FldObj_DLC_HeroMapRelief_Mark_A^ FldObj_DLC_HeroMap_^ FldObj_DLC_HeroMapRelief_A_01=""".split()
CONSTRUCTED_ROCKS = "Bros_Rock_01= Bros_Rock_02= Bros_Rock_03=".split()
LATER_NAMES = """Bros_Rock_04= Bros_Rock_05= TwnObj_GanonGrudgeSolid_Eyeball_A_01=
TwnObj_HyruleCastleObject* TwnObj_HyruleCastle_GateBridgeDoor* WallCrack= Obj_RockBroken_A_02=
!TwnObj_HyruleCastleSealCover_A_01= TwnObj_HyruleCastleMap_BossModel_A_01=""".split()
MERGED_GRUDGE = "MergedGrudge^"
LAST_NAMES = """FldObj_GoronCannonSwitch_A_01= FldObj_GoronCannon_A_01= !Mannequin_^
!KorokAnswerResponce^ FldObj_AreaStopClimbing^""".split()
ONE_HIT_NAMES = """!FldObj_FlagLarge_A_01= FldObj_SoilRock_MapTower_A_01=
TwnObj_HunterHouseLamp_A_02= TwnObj_GoddesStatue_A_01= FireWoodDie= FenceWoodDamage*
!FldObj_Damage^ ShieldFence*""".split()
FINAL_TRIAL_NAMES = """!DgnObj_DLC_IbutsuEx_Candle_A_01= TBox_Dungeon_Stone=
DgnObj_DLC_SwordLight_A_01= DgnObj_DLC_IbutsuExLava_A_01= DgnObj_DLC_SwitchStep_A_01=
DgnObj_DLC_CapShutter= DgnObj_DLC_IbutsuExD_AncientBallSwitch_A_01= DungeonPit=
!DgnObj_DLC_IbutsuEx_F_GoalSystem_A_01= DgnObj_DLC_GoalShield_A= Npc_DungeonPriestDlc2nd_Boss=
DgnObj_DLC_IbutsuExFloor_A_02= DgnObj_DLC_IbutsuExOutWall_A_01= CylinderWall*
DgnObj_DLC_IbutsuEx_A_01= DgnObj_DLC_IbutsuEx_F_02= DgnObj_RemainsTerminalBody_A=
FldObj_Terminal_A_01= DgnObj_DLC_ShutterFence_A_01= FldObj_DownloadTerminal_A_01= EventTag=
DgnObj_DLC_IbutsuEx_E_Faucet_A_01= DgnObj_DLC_IbutsuEx_E_Faucet_A_02= SwitchTimeLag= !Area=
ActorObserverTag= DgnObj_DLC_ShutterFence_A_01= DgnObj_DLC_ShutterFenceFrame_A_01=
DgnObj_ElectricCable_FinalTrial= DgnObj_SwitchElectric0_FinalTrial=
DgnObj_DLC_IbutsuEx_B_ElectricWire_A_02= DgnObj_DLC_IbutsuEx_B_MagnePoleAcceptor_A_01=
ElectricGenerator= DgnObj_DLC_IbutsuExD_Hole_A_02= DgnObj_AncientBall_B_01=
DgnObj_DLC_IbutsuEXD_FirePillar_A_01= DgnObj_DLC_IbutsuEXD_FirePillar_A_02=
DgnObj_DLC_IbutsuExD_WallSpike_A_01= DgnObj_DLC_IbutsuExD_Cylinder_A_01=
DgnObj_DLC_IbutsuEx_E_WaterPump_A_01= DgnObj_DungeonWater50x50_A_01=
DgnObj_DLC_IbutsuEx_E_WaterPump_A_02= DgnObj_DLC_IbutsuEx_E_WaterPump_A_03=
DgnObj_DLC_IbutsuEx_E_Shaft_A_01= DgnObj_DLC_IbutsuObj_StonePoleAcceptor_A_01=
!DgnObj_DLC_IbutsuEx_E_Scaffold_A_02= DgnObj_DLC_IbutsuEx_E_Scaffold_A_03=""".split()
VILLAGERS = ["Npc_RitoHatago001=", "Npc_TabantaHatago001=", "Npc_FaronWoods001="]
NAMED_ZORA = ["Npc_Zora003=", "Npc_ZoraB001=", "Npc_Zora004="]
AIR_OCTA_PLATFORMS = ["Obj_BoardWood_Square_01", "FldObj_DLC_FlyShield_A_Snow_02"]


def matches(name, condition):
    text, kind = condition.lstrip("!")[:-1], condition[-1]
    return {"=": name == text, "^": name.startswith(text), "*": text in name}[kind]


def sample(condition):
    """A name that fulfils a condition."""
    text, kind = condition.lstrip("!")[:-1], condition[-1]
    return {"=": text, "^": text + "_7", "*": "Old" + text + "B"}[kind]


@dataclass
class Scenario:
    name: str = "Obj_Plain"
    profile: str = "MapDynamic"
    allocate: bool = False  # the object does not exist yet
    memory_left: bool = True
    map_object: bool = False
    flagged: bool = False  # answer of the actor flag that asks for an occlusion query
    door: bool = False
    flagged_npc: bool = False
    lod: tuple | None = None
    area: bytes | None = None
    pre_actor_mgr: bool = True
    parameter: int | None = None  # FieldBodyGroup or HashId of the map object
    flags: int = 0x00840010


class Walk:
    def __init__(self, scenario, linked):
        self.scenario = scenario
        self.linked = linked
        self.calls = []
        self.construct()

    def answer(self, ret=0, **kwargs):
        self.calls.append(TraceCallMock(ret_r3=int(ret), **kwargs))
        return ret

    def exported(self, ret=0, **kwargs):
        if not self.linked:
            self.answer(ret, **kwargs)
        return ret

    def test(self, condition, name=None):
        result = matches(name or self.scenario.name, condition)
        if condition[0] == "!":
            return result
        return self.exported(result) if condition[-1] == "=" else self.answer(result)

    def any_of(self, conditions):
        return any(self.test(c) for c in conditions)

    def profile_has(self, *parts):
        for part in parts:
            self.answer(PROFILE)
            if part in self.scenario.profile:
                return True
        return False

    def any_temporary(self, conditions):
        result = False
        count = 0
        for condition in conditions:
            self.construct_string()
            count += 1
            result = self.test(condition)
            if result:
                break
        for _ in range(count):
            self.exported()
        return result

    def construct_string(self):
        self.exported(NAME)

    def read_parameter(self):
        value = self.scenario.parameter
        if self.linked:
            self.answer(1)
        if value is None:
            return self.answer(0)
        data = struct.pack(">I", value & 0xFFFFFFFF)
        return self.answer(1, out_writes=[TraceOutWrite(0, 1, 0, data)])

    def construct(self):
        s = self.scenario
        if s.allocate:
            self.answer(SELF if s.memory_left else 0)
            if not s.memory_left:
                return
        self.answer()  # initFlags
        self.profile_has("Enemy", "Swarm", "EnemySwarm")
        self.profile_has("NPC")
        if s.map_object:
            self.answer(ret_f1=123.5)
        platform = self.exported(s.name in AIR_OCTA_PLATFORMS)
        wanted = self.exported(s.flagged)
        if wanted:
            self.answer(PROFILE)
            wanted = not s.profile.startswith("Guardian")
        if wanted or platform:
            if self.answer(CYLINDER if s.memory_left else 0):
                self.exported(CYLINDER)
            self.answer()
        self.determine_type()
        if not self.answer(s.door):
            self.default_interval(platform)
        if s.area and s.pre_actor_mgr:
            if s.area[2]:
                self.any_of(ONE_HIT_NAMES)
            elif s.area[0] & 0x80:
                self.any_of(FINAL_TRIAL_NAMES)
        self.test("Enemy_Lynel^")
        self.any_of(VILLAGERS)
        if s.name.startswith("Npc_Zora"):
            self.any_of(NAMED_ZORA)
        self.answer(s.flagged_npc)

    def determine_type(self):
        name = self.scenario.name
        if self.profile_has("Giant", "Guardian") or self.profile_has("Enemy", "Swarm", "EnemySwarm"):
            return
        self.answer(PROFILE)
        if self.scenario.profile == "NPC" or self.profile_has("Horse") or "Insect" in name:
            return
        self.exported()  # string of the comparison with "Fish"
        if "Fish" not in name and not self.any_temporary(["Weapon*"]):
            self.any_temporary(["Animal*"])

    def default_interval(self, platform):
        if self.any_temporary(RUINS):
            return
        for condition in CONSTRUCTED_ROCKS:
            self.construct_string()
            if self.test(condition):
                return
        if self.any_of(LATER_NAMES):
            return
        if self.test(MERGED_GRUDGE) and self.scenario.map_object:
            self.read_parameter()
        elif not self.any_of(LAST_NAMES) and platform:
            self.read_parameter()


def words(addr, *vals):
    return TraceMemPatch(addr, struct.pack(f">{len(vals)}I", *vals))


def text(addr, string):
    """A SafeString followed by its characters."""
    return [words(addr, addr + 8, STRING_VTABLE), TraceMemPatch(addr + 8, string.encode() + b"\0")]


def replay(scenario, linked):
    s = scenario
    placement_mgr = PLACEMENT_MGR if s.area else 0
    patches = [
        words(FLAGS, s.flags),
        words(ACTOR + 0x4, NAME + 8, STRING_VTABLE),
        words(ACTOR + 0x370, OCCLUSION_QUERY_FLAG if s.flagged else 0),
        words(ACTOR + 0x39C, PARAM),
        words(ACTOR + 0x4FC, MAP_OBJECT if s.map_object else 0),
        words(PARAM + 0xB8, LOD if s.lod else 0),
        words(PLACEMENT_MGR_INSTANCE, placement_mgr),
        words(PLACEMENT_MGR + 0x11C, PRE_ACTOR_MGR if s.pre_actor_mgr else 0),
        words(PRE_ACTOR_MGR + 0x88, AREA_MGR),
        TraceMemPatch(AREA_MGR, s.area or b"\0"),
        *text(NAME, s.name),
        *text(PROFILE, s.profile),
    ]
    if s.lod:
        const_actor, scale, rescue = s.lod
        patches += [
            TraceMemPatch(LOD + 0x298, bytes([const_actor])),
            words(LOD + 0x2A8, scale),
            TraceMemPatch(LOD + 0x2C8, bytes([rescue])),
        ]
    gpr = [0 if s.allocate else SELF, HEAP, FLAGS, ACTOR, 4]
    return TraceCase(CONSTRUCT, gpr, [1.5], patches, Walk(s, linked).calls)


def scenarios():
    yield Scenario()
    yield Scenario(allocate=True)
    yield Scenario(allocate=True, memory_left=False)
    yield Scenario(area=FINAL_TRIAL, pre_actor_mgr=False)
    for profile in """Enemy Swarm EnemySwarm LastEnemy Giant EnemyGiant Guardian GuardianComponent
        OldGuardian NPC NPCX Horse HorseObject Ene E""".split():
        yield Scenario(profile=profile)
        yield Scenario(profile=profile, flagged=True, flagged_npc=True, map_object=True)
    for name in """GameRomHorseBone GameRomHorseBones Animal_Insect_A Item_FishGet_A Weapon_Sword_001
        Animal_Fox_A Enemy_Lynel_Dark Npc_Zora Npc_Zora001 FldObj_FlagLarge_A_02 Npc_Zor Fis""".split():
        yield Scenario(name=name)
        yield Scenario(name=name, door=True)
    for name in [*VILLAGERS, *NAMED_ZORA]:
        yield Scenario(name=sample(name), door=True)
    for lod in [(1, 0x3F000000, 0), (0, 0x40200000, 1), (1, 0x7F812345, 1), (0, 0, 0)]:
        yield Scenario(lod=lod, door=True, flags=0)
    for name in [*RUINS, *CONSTRUCTED_ROCKS, *LATER_NAMES, *LAST_NAMES]:
        yield Scenario(name=sample(name))
    for name in ["Mannequi", "KorokAnswerResponcX", "FldObj_Damag"]:
        yield Scenario(name=name, area=ONE_HIT_CHALLENGE)
    for group in (None, 0, 5, -1, -7):
        yield Scenario(name="MergedGrudge_A", map_object=True, parameter=group)
    yield Scenario(name="MergedGrudge_A")
    for name in AIR_OCTA_PLATFORMS:
        for parameter in (None, 0x57F2CB61, 0x8F7A380B, 0x57F2CB60, 0x8F7A380A):
            yield Scenario(name=name, parameter=parameter, flagged=parameter is None)
    yield Scenario(name=AIR_OCTA_PLATFORMS[0], memory_left=False)
    for area in (ONE_HIT_CHALLENGE, FINAL_TRIAL, ELSEWHERE):
        yield Scenario(area=area)
    for name in ONE_HIT_NAMES:
        yield Scenario(name=sample(name), area=ONE_HIT_CHALLENGE, door=True)
    for name in FINAL_TRIAL_NAMES:
        yield Scenario(name=sample(name), area=FINAL_TRIAL, door=True)


def cases():
    for scenario in scenarios():
        for linked in (True, False):
            yield replay(scenario, linked)
