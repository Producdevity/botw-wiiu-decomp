// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Resource/Actor/resResourceLod.h"

namespace ksys::act {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kLodStateVtable = 0x103276f8u;
constexpr u32 kPlacementMgrInstance = 0x1047c318u;
#endif
constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kOperatorNewWithHeap = 0x0308e5a0u;
constexpr u32 kOcclusionQueryCylinderCtor = 0x038bf14cu;
constexpr u32 kOcclusionQueryCylinderInit = 0x038bf22cu;
constexpr u32 kOcclusionQueryCylinderSize = 0x28u;
constexpr u32 kLodStateInitFlags = 0x0384d4d4u;
constexpr u32 kGetProfile = 0x03798bf0u;
constexpr u32 kCheckActorFlag = 0x03797790u;
constexpr u32 kHasTag = 0x03394870u;
constexpr u32 kIsAirOctaPlatform = 0x033989dcu;
constexpr u32 kIsFlaggedNpc = 0x03853650u;
constexpr u32 kGetDispDistance = 0x03137f38u;
constexpr u32 kTryGetParamIntByKey = 0x03420b1cu;
constexpr u32 kSafeStringCtor = 0x03852f04u;
constexpr u32 kSafeStringDtor = 0x03852ef0u;
constexpr u32 kSafeStringInclude = 0x03852f54u;
constexpr u32 kSafeStringEquals = 0x03853110u;
constexpr u32 kSafeStringStartsWith = 0x038531f8u;

constexpr u32 kTagDoor = 0x2ad7fb13u;
constexpr u32 kActorFlag39 = 57u;
constexpr u32 kDeletingDtorNoFree = 2u;

struct LodPlacementAreaMgr {
    static constexpr u16 kFinalTrial = 0x8000u;

    sead::BitFlag16 mFlags;
    u8 mIsOneHitChallengeActive;
};
BOTW_CHECK_OFFSET(LodPlacementAreaMgr, mIsOneHitChallengeActive, 0x02);

struct LodPreActorMgr {
    BOTW_PAD(0x00, 0x88);
    gptr<LodPlacementAreaMgr> mAreaMgr;
};
BOTW_CHECK_OFFSET(LodPreActorMgr, mAreaMgr, 0x88);

struct LodPlacementMgr {
    BOTW_PAD(0x00, 0x11c);
    gptr<LodPreActorMgr> mPreActorMgr;
};
BOTW_CHECK_OFFSET(LodPlacementMgr, mPreActorMgr, 0x11c);

const LodPlacementAreaMgr* getPlacementAreaMgr() {
#if BOTW_GUEST_LAYOUT
    const LodPlacementMgr* const mgr =
        *botw::guest_to_host<gptr<LodPlacementMgr>>(kPlacementMgrInstance);
#else
    const LodPlacementMgr* const mgr = nullptr;
#endif
    if (!mgr)
        return nullptr;
    const LodPreActorMgr* const pre_actor_mgr = mgr->mPreActorMgr;
    if (!pre_actor_mgr)
        return nullptr;
    return pre_actor_mgr->mAreaMgr;
}

// A string literal that is turned into a SafeString in place.
class InlineString {
  public:
    InlineString(const char* str) : mStr(botw::guest_rodata_cstr(str)) {}

    operator const sead::SafeString&() const { return *mStr; }

  private:
    botw::GuestLocal<sead::SafeString> mStr;
};

// A string literal whose SafeString constructor is called out of line.
class ConstructedString {
  public:
    ConstructedString(const char* str) : mStr(sead::SafeString::NoInitTag{}) {
        mResult = botw::abi::call<sead::SafeString*>(kSafeStringCtor, mStr.ptr(),
                                                     botw::guest_rodata_cstr(str));
    }

    // The object as returned by the constructor.
    const sead::SafeString& result() const { return *mResult; }
    operator const sead::SafeString&() const { return *mStr; }

  protected:
    botw::GuestLocal<sead::SafeString> mStr;
    sead::SafeString* mResult;
};

void destroyString(const sead::SafeString& str) {
    botw::abi::call<void>(kSafeStringDtor, &str, kDeletingDtorNoFree);
}

// Like ConstructedString, but the destructor is called as well.
class TemporaryString : public ConstructedString {
  public:
    TemporaryString(const char* str) : ConstructedString(str) {}
    ~TemporaryString() { destroyString(*mStr); }

    TemporaryString(const TemporaryString&) = delete;
    TemporaryString& operator=(const TemporaryString&) = delete;
};

bool equals(const sead::SafeString& str, const sead::SafeString& other) {
    return botw::abi::call<bool>(kSafeStringEquals, &str, &other);
}

bool include(const sead::SafeString& str, const sead::SafeString& other) {
    return botw::abi::call<bool>(kSafeStringInclude, &str, &other);
}

bool startsWith(const sead::SafeString& str, const sead::SafeString& prefix) {
    return botw::abi::call<bool>(kSafeStringStartsWith, &str, &prefix);
}

// Inlined variants of the three functions above.
bool equalsInline(const sead::SafeString& str, const InlineString& other) {
    return str.isEqual(other);
}

bool includeInline(const sead::SafeString& str, const InlineString& other) {
    return str.findIndex(other) != -1;
}

bool startsWithInline(const sead::SafeString& str, const char* prefix) {
    const char* const chars = str.cstr();
    for (s32 i = 0; prefix[i] != '\0'; ++i) {
        if (chars[i] != prefix[i])
            return false;
    }
    return true;
}

const sead::SafeString& getProfile(const Actor* actor) {
    return *botw::abi::call<const sead::SafeString*>(kGetProfile, actor);
}

bool isEnemyOrSwarm(const gptr<Actor>& actor) {
    return includeInline(getProfile(actor), "Enemy") || includeInline(getProfile(actor), "Swarm") ||
           includeInline(getProfile(actor), "EnemySwarm");
}

bool isFish(const sead::SafeString& name) {
    const InlineString fish("Fish");
    const bool result = includeInline(name, fish);
    destroyString(fish);
    return result;
}

} // namespace

LodState* LodState::construct(LodState* self, sead::Heap* heap, const sead::BitFlag32& flags,
                              Actor* actor, s32 disable_calc_skip_frame, f32 x) {
    const u32 initial_flags = flags.getDirect();
    if (!self) {
        self = botw::abi::call<LodState*>(kOperatorNew, static_cast<u32>(sizeof(LodState)));
        if (!self)
            return nullptr;
    }
    self->init(heap, initial_flags, actor, disable_calc_skip_frame, x);
    return self;
}

void LodState::initFlags() { botw::abi::call<void>(kLodStateInitFlags, this); }

void LodState::createOcclusionQueryCylinder(sead::Heap* heap) {
    auto* cylinder = botw::abi::call<OcclusionQueryCylinder*>(kOperatorNewWithHeap,
                                                              kOcclusionQueryCylinderSize, heap, 4);
    if (cylinder)
        cylinder = botw::abi::call<OcclusionQueryCylinder*>(kOcclusionQueryCylinderCtor, cylinder);
    mOcclusionQueryCylinder = cylinder;
    botw::abi::call<void>(kOcclusionQueryCylinderInit, cylinder, heap);
}

LodState::ActorType LodState::determineActorType() const {
    if (includeInline(getProfile(mActor), "Giant") || includeInline(getProfile(mActor), "Guardian"))
        return ActorType::GiantOrGuardian;
    if (isEnemyOrSwarm(mActor))
        return ActorType::Enemy;
    if (equalsInline(getProfile(mActor), "NPC"))
        return ActorType::NPC;
    if (includeInline(getProfile(mActor), "Horse"))
        return ActorType::Horse;
    if (includeInline(mActor->mName, "Insect"))
        return ActorType::Insect;
    if (isFish(mActor->mName))
        return ActorType::Fish;
    if (include(mActor->mName, TemporaryString("Weapon").result()))
        return ActorType::Weapon;
    if (include(mActor->mName, TemporaryString("Animal").result()))
        return ActorType::Animal;
    return ActorType::Other;
}

void LodState::applyDefaultInterval(const Actor& actor, bool is_air_octa_platform,
                                    Interval* interval) {
    if (equals(mActor->mName, TemporaryString("SignalFireWood").result()) ||
        equals(mActor->mName, TemporaryString("DgnObj_EntranceShutter_A_01")) ||
        equals(mActor->mName, TemporaryString("DgnObj_WarpPoint_A_01")) ||
        equals(mActor->mName, TemporaryString("DgnObj_EntranceTerminal_A_01")) ||
        startsWith(mActor->mName, TemporaryString("DgnObj_DungeonEntrance_A_01")) ||
        startsWith(mActor->mName, TemporaryString("DgnObj_RemainsLithograph_A")) ||
        startsWith(mActor->mName, TemporaryString("DgnObj_RemainsLithogragh_A")) ||
        equals(mActor->mName, TemporaryString("GreatFairyBeforeRevival")) ||
        equals(mActor->mName, TemporaryString("TwnObj_FairySpringClose_A_01")) ||
        equals(mActor->mName, TemporaryString("TwnObj_FairySpring_A_01")) ||
        equals(mActor->mName, TemporaryString("Rito_BrosRock_Relief")) ||
        equals(mActor->mName, TemporaryString("TwnObj_HyruleCastleSealCover_A_01")) ||
        equals(mActor->mName, TemporaryString("FldObj_DownloadTerminalBody_A_01")) ||
        equals(mActor->mName, TemporaryString("FldObj_DownloadTerminal_A_01")) ||
        equals(mActor->mName, TemporaryString("FldObj_MapTowerWingBefore_A_01")) ||
        equals(mActor->mName, TemporaryString("FldObj_MapTower_A_01")) ||
        startsWith(mActor->mName, TemporaryString("Item_CookSet")) ||
        equals(mActor->mName, TemporaryString("DgnObj_WarpPointSP")) ||
        equals(mActor->mName, TemporaryString("DgnObj_EntranceTerminalSP")) ||
        equals(mActor->mName, TemporaryString("DgnObj_EntranceShutterSP")) ||
        equals(mActor->mName, TemporaryString("DgnObj_EntranceElevatorSP")) ||
        equals(mActor->mName, TemporaryString("DgnObj_DLC_ChampionsDungeonEntrance_A_01")) ||
        startsWith(mActor->mName, TemporaryString("FldObj_DLC_HeroMapRelief_Mark_A")) ||
        startsWith(mActor->mName, TemporaryString("FldObj_DLC_HeroMap_")) ||
        equals(mActor->mName, TemporaryString("FldObj_DLC_HeroMapRelief_A_01"))) {
        *interval = {60, 10.0f};
    } else if (equals(mActor->mName, ConstructedString("Bros_Rock_01").result()) ||
               equals(mActor->mName, ConstructedString("Bros_Rock_02")) ||
               equals(mActor->mName, ConstructedString("Bros_Rock_03")) ||
               equals(mActor->mName, InlineString("Bros_Rock_04")) ||
               equals(mActor->mName, InlineString("Bros_Rock_05"))) {
        *interval = {60, 30.0f};
    } else if (equals(mActor->mName, InlineString("TwnObj_GanonGrudgeSolid_Eyeball_A_01"))) {
        *interval = {60, 110.0f};
    } else if (include(mActor->mName, InlineString("TwnObj_HyruleCastleObject")) ||
               include(mActor->mName, InlineString("TwnObj_HyruleCastle_GateBridgeDoor"))) {
        *interval = {60, 50.0f};
    } else if (equals(mActor->mName, InlineString("WallCrack")) ||
               equals(mActor->mName, InlineString("Obj_RockBroken_A_02")) ||
               equalsInline(mActor->mName, "TwnObj_HyruleCastleSealCover_A_01") ||
               equals(mActor->mName, InlineString("TwnObj_HyruleCastleMap_BossModel_A_01"))) {
        *interval = {120, 100.0f};
    } else if (startsWith(mActor->mName, InlineString("MergedGrudge")) && mActor->getMapObject()) {
        const botw::GuestLocal<be<s32>> field_body_group(-1);
        const InlineString key("FieldBodyGroup");
        const sead::SafeString& key_str = key;
        botw::abi::call<bool>(kTryGetParamIntByKey, &mActor->getMapObject()->mMubinIter,
                              field_body_group.ptr(), &key_str);
        if (*field_body_group < 0)
            *interval = {60, 10.0f};
    } else if (equals(mActor->mName, InlineString("FldObj_GoronCannonSwitch_A_01")) ||
               equals(mActor->mName, InlineString("FldObj_GoronCannon_A_01"))) {
        *interval = {120, 50.0f};
    } else if (startsWithInline(mActor->mName, "Mannequin_")) {
        *interval = {120, 5.0f};
    } else if (startsWithInline(mActor->mName, "KorokAnswerResponce") ||
               startsWith(mActor->mName, InlineString("FldObj_AreaStopClimbing"))) {
        *interval = {900, 0.0f};
    } else if (is_air_octa_platform) {
        _24 = 0;
        const botw::GuestLocal<be<u32>> hash_id(0u);
        const InlineString key("HashId");
        const sead::SafeString& key_str = key;
        if (!botw::abi::call<bool>(map::MubinIter::kTryGetParamUIntByKey, &actor.getMapObjIter(),
                                   hash_id.ptr(), &key_str) ||
            (*hash_id != 0x57f2cb61u && *hash_id != 0x8f7a380bu)) {
            _6c = 85.0f;
            mFlags26.set(0x30);
        }
    }
}

void LodState::applyOneHitChallengeInterval(const Actor& actor, Interval* interval) {
    const sead::SafeString& name = actor.mName;
    if (equalsInline(name, "FldObj_FlagLarge_A_01")) {
        *interval = {120, 70.0f};
    } else if (equals(name, InlineString("FldObj_SoilRock_MapTower_A_01")) ||
               equals(name, InlineString("TwnObj_HunterHouseLamp_A_02"))) {
        *interval = {900, 0.0f};
    } else if (equals(name, InlineString("TwnObj_GoddesStatue_A_01")) ||
               equals(name, InlineString("FireWoodDie"))) {
        *interval = {120, 50.0f};
    } else if (include(name, InlineString("FenceWoodDamage")) ||
               startsWithInline(name, "FldObj_Damage")) {
        *interval = {30, 13.0f};
    } else if (include(name, InlineString("ShieldFence"))) {
        *interval = {30, 30.0f};
    }
}

void LodState::applyFinalTrialInterval(const Actor& actor, Interval* interval) {
    const sead::SafeString& name = actor.mName;
    if (equalsInline(name, "DgnObj_DLC_IbutsuEx_Candle_A_01") ||
        equals(name, InlineString("TBox_Dungeon_Stone")) ||
        equals(name, InlineString("DgnObj_DLC_SwordLight_A_01"))) {
        *interval = {240, 10.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuExLava_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_SwitchStep_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_CapShutter")) ||
               equals(name, InlineString("DgnObj_DLC_IbutsuExD_AncientBallSwitch_A_01")) ||
               equals(name, InlineString("DungeonPit"))) {
        *interval = {120, 50.0f};
    } else if (equalsInline(name, "DgnObj_DLC_IbutsuEx_F_GoalSystem_A_01") ||
               equals(name, InlineString("DgnObj_DLC_GoalShield_A")) ||
               equals(name, InlineString("Npc_DungeonPriestDlc2nd_Boss")) ||
               equals(name, InlineString("DgnObj_DLC_IbutsuExFloor_A_02"))) {
        *interval = {15, 30.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuExOutWall_A_01"))) {
        *interval = {240, 0.0f};
    } else if (include(name, InlineString("CylinderWall"))) {
        *interval = {240, 65.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_A_01"))) {
        *interval = {240, 125.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_F_02")) ||
               equals(name, InlineString("DgnObj_RemainsTerminalBody_A")) ||
               equals(name, InlineString("FldObj_Terminal_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_ShutterFence_A_01")) ||
               equals(name, InlineString("FldObj_DownloadTerminal_A_01")) ||
               equals(name, InlineString("EventTag"))) {
        *interval = {60, 30.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_E_Faucet_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_IbutsuEx_E_Faucet_A_02")) ||
               equals(name, InlineString("SwitchTimeLag")) || equalsInline(name, "Area") ||
               equals(name, InlineString("ActorObserverTag"))) {
        *interval = {60, 80.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_ShutterFence_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_ShutterFenceFrame_A_01"))) {
        *interval = {60, 120.0f};
    } else if (equals(name, InlineString("DgnObj_ElectricCable_FinalTrial")) ||
               equals(name, InlineString("DgnObj_SwitchElectric0_FinalTrial")) ||
               equals(name, InlineString("DgnObj_DLC_IbutsuEx_B_ElectricWire_A_02"))) {
        *interval = {60, 90.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_B_MagnePoleAcceptor_A_01"))) {
        *interval = {60, 75.0f};
    } else if (equals(name, InlineString("ElectricGenerator"))) {
        *interval = {60, 35.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuExD_Hole_A_02"))) {
        *interval = {60, 100.0f};
    } else if (equals(name, InlineString("DgnObj_AncientBall_B_01"))) {
        *interval = {60, 90.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEXD_FirePillar_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_IbutsuEXD_FirePillar_A_02"))) {
        *interval = {60, 75.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuExD_WallSpike_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_IbutsuExD_Cylinder_A_01"))) {
        *interval = {60, 60.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_E_WaterPump_A_01")) ||
               equals(name, InlineString("DgnObj_DungeonWater50x50_A_01"))) {
        *interval = {60, 100.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_E_WaterPump_A_02"))) {
        *interval = {60, 140.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_E_WaterPump_A_03"))) {
        *interval = {60, 75.0f};
    } else if (equals(name, InlineString("DgnObj_DLC_IbutsuEx_E_Shaft_A_01")) ||
               equals(name, InlineString("DgnObj_DLC_IbutsuObj_StonePoleAcceptor_A_01"))) {
        *interval = {60, 50.0f};
    } else if (equalsInline(name, "DgnObj_DLC_IbutsuEx_E_Scaffold_A_02") ||
               equals(name, InlineString("DgnObj_DLC_IbutsuEx_E_Scaffold_A_03"))) {
        *interval = {60, 60.0f};
    }
}

void LodState::init(sead::Heap* heap, u32 flags, Actor* actor, s32 disable_calc_skip_frame, f32 x) {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kLodStateVtable);
#endif
    mFlags8.makeAllZero();
    mFlags10.makeAllZero();
    mFlags14.setDirect(flags);
    mFlags18.makeAllZero();
    _1c = 4u;
    mActorType = ActorType::Invalid;
    _24 = 0xff;
    mFlags26.makeAllZero();
    _28 = 1.0f;
    mActor = actor;
    mOcclusionQueryCylinder = nullptr;
    _34 = 0.0f;
    _38 = x;
    _3c = 0.0f;
    mDistanceScale = 1.0f;
    _44 = 1.0f;
    mDispDistance = 0.0f;
    _4c = -1.0f;
    mDisableCalcSkipFrame = disable_calc_skip_frame;
    _54 = 0u;
    _58 = -3;
    _6c = 0.0f;
    initFlags();

    if (isEnemyOrSwarm(mActor))
        _24 = 0;
    if (includeInline(getProfile(mActor), "NPC"))
        _24 = 1;
    if (equalsInline(mActor->mName, "GameRomHorseBone"))
        _24 = 1;
    _25 = _24;

    if (mActor->getMapObject())
        mDispDistance = botw::abi::call<f32>(kGetDispDistance, mActor->getMapObject(), 0, 0);

    const bool is_air_octa_platform = botw::abi::call<bool>(kIsAirOctaPlatform, &mActor->mName);
    const bool needs_cylinder = botw::abi::call<bool>(kCheckActorFlag, &*mActor, kActorFlag39) &&
                                !startsWithInline(getProfile(mActor), "Guardian");
    if (needs_cylinder || is_air_octa_platform)
        createOcclusionQueryCylinder(heap);
    if (is_air_octa_platform)
        mFlags26.set(0x40);

    if (const res::Lod* const lod = mActor->getParam()->getRes().mLod) {
        if (lod->mDisableConstActor.mValue)
            mFlags14.set(0x1000000);
        mDistanceScale = lod->mDistanceScale.mValue;
        if (lod->mDisableCalcRescueDistLimit.mValue)
            mFlags14.set(0x4000000);
    }

    mActorType = determineActorType();

    Interval interval{60, 500.0f};
    if (!botw::abi::call<bool>(kHasTag, &*mActor, kTagDoor))
        applyDefaultInterval(*actor, is_air_octa_platform, &interval);

    if (const LodPlacementAreaMgr* const area_mgr = getPlacementAreaMgr()) {
        if (area_mgr->mIsOneHitChallengeActive != 0)
            applyOneHitChallengeInterval(*actor, &interval);
        else if (area_mgr->mFlags.isOn(LodPlacementAreaMgr::kFinalTrial))
            applyFinalTrialInterval(*actor, &interval);
    }
    mCheckInterval = interval.frames;
    mCheckDistanceSq = interval.distance * interval.distance;

    _5c = startsWith(mActor->mName, InlineString("Enemy_Lynel")) ? 2.0f : 1.0f;

    if (equals(actor->mName, InlineString("Npc_RitoHatago001")) ||
        equals(actor->mName, InlineString("Npc_TabantaHatago001")) ||
        equals(actor->mName, InlineString("Npc_FaronWoods001"))) {
        mFlags8.set(0x1'00000000);
    }

    if (startsWithInline(actor->mName, "Npc_Zora") &&
        !equals(actor->mName, InlineString("Npc_Zora003")) &&
        !equals(actor->mName, InlineString("Npc_ZoraB001")) &&
        !equals(actor->mName, InlineString("Npc_Zora004"))) {
        mFlags8.set(0x2'00000000);
    }

    _68 = 0.0f;
    if (botw::abi::call<bool>(kIsFlaggedNpc, actor))
        _68 = 900.0f;

    if (startsWithInline(actor->mName, "FldObj_FlagLarge"))
        _44 = 3.0f;
}

BOTW_EXPORT(0x0384d5b0, &LodState::construct);

} // namespace ksys::act
