// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerRideHorse.h"

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

using RideHorseTargetType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101e12e8u>;
using RideHorseMountType = sead::RuntimeTypeInfo::TypeNode<0x10486d90u, 0x10486d94u, 0x101e1318u>;

// Animation slots of the rider.
constexpr u32 kLowerBody = 0;
constexpr u32 kUpperBody = 1;

// Animations whose sequence has one of these element types.
constexpr u32 kAsElementIdle = 0x101e1270u;
constexpr u32 kAsElementSpeed = 0x101e1278u;
constexpr u32 kAsElementCancel = 0x101e1280u;
constexpr u32 kAsElementAttackName = 0x101e1288u;
constexpr u32 kAsElementAttack = 0x101e1290u;

constexpr u32 kAsEventCancel = 2;
constexpr u32 kAsEventAttack = 3;
constexpr u32 kAsEventCharge = 45;

// Offsets of the names of the player's current and next mode.
constexpr u32 kCurrentModeName = 0x91cu;
constexpr u32 kNextModeName = 0x948u;

constexpr f32 kDefaultBlend = -1.0f;
// The lower body covers the aiming angles up to this one; the rest is done by turning around.
constexpr f32 kAimFrontAngleMax = 70.0f;
constexpr f32 kAimAngleRange = 250.0f;

enum HorseControlFlag : u8 {
    HorseControlFlag_Moving = 1,
    HorseControlFlag_Blocking = 2,
};

struct RideHorseActionParams {
    be<u32> field0{};
    be<u32> field4{};
    be<u32> field8{};
    be<u32> fieldC{};
    be<s32> field10{};
    u8 flag14{};
    u8 pad15[3]{};
    be<u32> field18{};
    be<u32> field1C{};
    be<u32> field20{};
    be<u32> field24{};
    u8 flag28{};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(RideHorseActionParams, 0x2c);

struct RideHorseMountParams {
    be<s32> type{};
    be<u32> field4{};
    std::array<be<f32>, 6> offsets{};
    LocalStorage<0xc> link{};
    be<f32> scale{};
    be<f32> speed{};
    be<s32> field34{};
    u8 field38{};
    be<u32> field3C{};
};
BOTW_CHECK_SIZE(RideHorseMountParams, 0x40);
BOTW_CHECK_OFFSET(RideHorseMountParams, link, 0x20);
BOTW_CHECK_OFFSET(RideHorseMountParams, scale, 0x2c);
BOTW_CHECK_OFFSET(RideHorseMountParams, field3C, 0x3c);

struct RideHorseActorAccess {
    u8 mAcquired{};
    gptr<void> mActor{};
    u8 mFlag{};
};
BOTW_CHECK_SIZE(RideHorseActorAccess, 0x0c);

struct RideHorsePlayerLink {
    gptr<void> mUnit{};
    be<s32> mId{};
    u8 mFlag{};
};
BOTW_CHECK_SIZE(RideHorsePlayerLink, 0x0c);

struct RideHorseMatrix33 {
    std::array<std::array<be<u32>, 3>, 3> m{};
};
BOTW_CHECK_SIZE(RideHorseMatrix33, 0x24);

struct RideHorseMatrix34 {
    be<u32> m[3][4]{};
};
BOTW_CHECK_SIZE(RideHorseMatrix34, 0x30);

void atomicOrFlagWord(be<u32>& target, u32 bits) {
    static_assert(sizeof(target) == sizeof(u32));
    static_assert(alignof(be<u32>) >= std::atomic_ref<u32>::required_alignment);
    const u32 bits_be = std::bit_cast<u32>(be<u32>(bits));
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(&target))
        .fetch_or(bits_be, std::memory_order_acq_rel);
}

void setBits(void* object, u32 offset, u32 bits) { fieldAt<be<u32>>(object, offset) |= bits; }

void clearBits(void* object, u32 offset, u32 bits) { fieldAt<be<u32>>(object, offset) &= ~bits; }

bool isBitOn(const void* object, u32 offset, u32 bit) {
    return ((static_cast<u32>(fieldAt<be<u32>>(object, offset)) >> bit) & 1u) != 0u;
}

void* asList(const void* player) { return rawPtr(fieldAt<gptr<void>>(player, 0x394u)); }

template <u32 ElementType> ksys::act::ai::GhsPmf& asElementType() {
    return botw::global_at<ksys::act::ai::GhsPmf, ElementType>();
}

bool isPlayingAs(const void* player, u32 slot, const char* name) {
    botw::GuestLocal<sead::SafeString> expected(name);
    const auto* current =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, asList(player), slot, 1u);
    return current->isEqual(*expected);
}

bool isAsFinished(const void* player, u32 slot) {
    return botw::abi::call<u32>(0x0370e3bcu, asList(player), slot, 1u) != 0u;
}

template <u32 ElementType> bool hasAsElement(const void* player, u32 slot) {
    botw::GuestLocal<ksys::act::ai::GhsPmf> type(asElementType<ElementType>());
    const u32 result = botw::abi::call<u32>(0x03712d8cu, asList(player), slot, 1u, type.ptr());
    return (result & 0xffu) == 1u;
}

template <u32 ElementType>
bool hasAsEvent(const void* player, u32 event, const sead::SafeString* name) {
    botw::GuestLocal<ksys::act::ai::GhsPmf> type(asElementType<ElementType>());
    return botw::abi::call<u32>(0x0370f324u, asList(player), event, name, 1u, 1u, type.ptr(), 1u) !=
           0u;
}

void stopUpperBody(void* player) { botw::abi::call<void>(0x02d4b3d4u, player, 1u); }

void playRideLowerBody(void* player) { botw::abi::call<void>(0x02d4b63cu, player, kDefaultBlend); }

void setMountedAction(void* player) {
    const u32 action = botw::abi::call<u32>(0x02da588cu, player);
    botw::GuestLocal<RideHorseActionParams> params{};
    params->field0 = 1u;
    params->field8 = std::bit_cast<u32>(1.0f);
    params->fieldC = std::bit_cast<u32>(1.0f);
    params->field10 = -1;
    params->field18 = 1u;
    params->field1C = 1u;
    params->field24 = 1u;
    botw::abi::call<void>(0x0294cbccu, player, action, params.ptr());
}

bool isButtonTriggered(const void* player, u32 button) {
    return botw::abi::call<u32>(0x02de42bcu, rawPtr(fieldAt<gptr<void>>(player, 0x1298u)),
                                button) != 0u;
}

// The player holds the aim button and nothing else keeps the upper body busy.
bool isAimHeld(const void* player) {
    return isBitOn(player, 0x840u, 8u) && fieldAt<u8>(player, 0x901u) == 0u;
}

f32 halfTurnTowards(f32 angle) { return angle <= 0.0f ? -180.0f : 180.0f; }

s32 angleToInt(const be<u32>* angle) { return botw::abi::call<s32>(0x037cd5acu, angle); }

f32 degreesPerAngleUnit() { return botw::global_at<be<f32>, 0x1058039cu>(); }

f32 radiansPerAngleUnit() { return botw::global_at<be<f32>, 0x105803a0u>(); }

// Angle from the camera to the direction the player faces, in the game's integer unit.
f32 aimAngleUnits(const void* player) {
    botw::GuestLocal<be<u32>> body;
    botw::abi::call<void>(0x02d5a5d8u, player, body.ptr());
    botw::GuestLocal<be<u32>> camera;
    botw::abi::call<void>(0x02e65d74u, camera.ptr());
    const u32 mask = botw::global_at<be<u32>, 0x1031c9f4u>();
    botw::GuestLocal<be<u32>> difference((static_cast<u32>(*body) - static_cast<u32>(*camera)) &
                                         mask);
    return static_cast<f32>(angleToInt(difference.ptr()));
}

f32 aimAngle(const void* player) { return aimAngleUnits(player) * degreesPerAngleUnit(); }

// Speed-up of the rider's animations while the time is slowed down for aiming.
f32 aimTimeScale(const void* player) {
    if (botw::abi::call<u32>(0x02d33cbcu, player) == 0u || !isBitOn(player, 0x8e4u, 17u))
        return 1.0f;
    const void* param = rawPtr(fieldAt<gptr<void>>(player, 0x39cu));
    const void* lists = rawPtr(fieldAt<gptr<void>>(param, 0x78u));
    const void* entry = rawPtr(fieldAt<gptr<void>>(lists, 0x244u));
    if (static_cast<u32>(fieldAt<be<u32>>(lists, 0x240u)) > 21u)
        entry = static_cast<const u8*>(entry) + 21u * sizeof(u32);
    return fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(entry, 0u)), 0x28cu);
}

#if BOTW_GUEST_LAYOUT
// Names of the horse types, split from one string when they are needed for the first time.
const gptr<const char>* horseTypeNames() {
    constexpr u32 kNamesAddr = 0x1049123cu;
    auto& names = botw::global_at<gptr<const gptr<const char>>, 0x10491270u>();
    if (names == nullptr) {
        void* lock = botw::abi::call<void*>(0x030ac724u);
        botw::abi::call<void>(0x030bb668u, lock);
        if (names == nullptr) {
            auto& is_initialized = botw::global_at<be<u32>, 0x104862e8u>();
            auto& text = botw::global_at<sead::FixedSafeString<0x6b>, 0x104911c4u>();
            if (is_initialized == 0u) {
                botw::GuestLocal<sead::SafeString> source(rodataStr<0x101e14a4u>(
                    "Others, Horse, DecoyHorse, ZeldaHorse, Epona, BoneHorse, LargeHorse, "
                    "Donkey, Lynel, Nushi, Bear, NonAnimal"));
                text.mStringTop = text.mBuffer;
                text.mVtable = gptr<const void>::from_raw(0x10263950u);
                is_initialized = 1u;
                text.mBufferSize = sizeof(text.mBuffer);
                botw::abi::call<void>(0x030b0fbcu, &text);
                text.mVtable = gptr<const void>::from_raw(0x101e1348u);
                text.assignCopy(*source);
                text.mVtable = gptr<const void>::from_raw(0x101e1378u);
                botw::abi::call<void>(0x0420ce6cu, botw::global_ptr_at<u8, 0x10463f2cu>());
            }
            if (text.calcLength() == static_cast<s32>(sizeof(text.mBuffer)) - 1) {
                text.callAssureTermination();
                botw::abi::call<void>(0x030ac648u, kNamesAddr, text.cstr(), 12u);
            }
            names = gptr<const gptr<const char>>::from_raw(kNamesAddr);
        }
        botw::abi::call<void>(0x030bb69cu, lock);
    }
    return names;
}
#endif

const char* horseTypeName(u32 type) {
    if (type >= 12u)
        return nullptr;
#if BOTW_GUEST_LAYOUT
    return horseTypeNames()[type];
#else
    static constexpr std::array<const char*, 12> names{
        "Others",     "Horse",  "DecoyHorse", "ZeldaHorse", "Epona", "BoneHorse",
        "LargeHorse", "Donkey", "Lynel",      "Nushi",      "Bear",  "NonAnimal",
    };
    return names[type];
#endif
}

void acquireRiddenHorse(RideHorseActorAccess* access) {
    const void* player_info = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>());
    const auto& link = fieldAt<RideHorsePlayerLink>(player_info, 0x40u);
    if (link.mId == -1) {
        botw::abi::call<void>(0x031f9dc0u, access, nullptr);
        return;
    }
    void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link.mUnit));
    void* actor = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link.mUnit),
                                         static_cast<s32>(link.mId), static_cast<u32>(link.mFlag));
    if (actor != nullptr) {
        botw::abi::call<void>(0x031f9dc0u, access, dynamicCast<RideHorseTargetType>(actor, 0xe8u));
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

// Parameters for a child AI.
class RideHorseChildParams {
  public:
    RideHorseChildParams() {
        botw::abi::call<void>(0x0420cbd8u, get(), kCount, kParamSize, 0x02d2b574u);
        fieldAt<be<s32>>(get(), 0x680u) = 0;
    }
    ~RideHorseChildParams() {
        botw::abi::call<void>(0x0420cd64u, get(), kCount, kParamSize, 0x02d2b610u, 0u, 0u);
    }
    RideHorseChildParams(const RideHorseChildParams&) = delete;
    RideHorseChildParams& operator=(const RideHorseChildParams&) = delete;

    ksys::act::ai::InlineParamPack* get() {
        return reinterpret_cast<ksys::act::ai::InlineParamPack*>(mStorage.ptr()->data());
    }

    void addBool(u8 value, const char* name) {
        botw::GuestLocal<sead::SafeString> key(name);
        botw::abi::call<void>(ksys::act::ai::InlineParamPack::kAddBool, get(), value, key.ptr(),
                              -1);
    }

  private:
    static constexpr u32 kCount = ksys::act::ai::InlineParamPack::kNumParamsMax;
    static constexpr u32 kParamSize = 0x34u;

    botw::GuestLocal<std::array<u8, sizeof(ksys::act::ai::InlineParamPack)>> mStorage;
};

void changeRideChild(ksys::act::ai::Ai* self, const char* name,
                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02d225f0u, self, name, params);
}

bool matchesAnyRideHorseAsName(const void* player) {
    return isPlayingAs(player, kUpperBody, rodataStr<0x101e18acu>("DamageS")) ||
           isPlayingAs(player, kUpperBody, rodataStr<0x101e18b4u>("WeaponThrow")) ||
           isPlayingAs(player, kUpperBody, rodataStr<0x101e18d8u>("CutHorseRide")) ||
           isPlayingAs(player, kUpperBody, rodataStr<0x101e18e8u>("CutChargeHorseRide")) ||
           isPlayingAs(player, kUpperBody, rodataStr<0x101e18fcu>("CutChargeWaitHorseRide"));
}

bool matchesEventStrings(const void* event_mgr) {
    botw::GuestLocal<sead::SafeString> map_name(rodataStr<0x101e18ccu>("DarkWoods"));
    if (!fieldAt<sead::SafeString>(event_mgr, 0x8u).isEqual(*map_name))
        return false;
    botw::GuestLocal<sead::SafeString> entry_name(rodataStr<0x101e18c0u>("EntryPoint0"));
    return fieldAt<sead::SafeString>(event_mgr, 0x54u).isEqual(*entry_name);
}

void* resolveRideHorseFromLink(const void* link_base) {
    const auto& link_key = fieldAt<be<u32>>(link_base, 0x0u);
    const void* link_slot = static_cast<const u8*>(link_base) + 0x8u;
    if (botw::abi::call<u32>(0x0378dbbcu, link_slot, static_cast<u32>(link_key)) != 0u)
        return nullptr;
    void* obj = botw::abi::call<void*>(0x0378de50u, link_slot, 0u, static_cast<u32>(link_key));
    return dynamicCast<RideHorseTargetType>(obj, 0xe8u);
}

void copyActorPosBits(const void* actor, sead::Vector3f* out_pos) {
    fieldAt<be<u32>>(out_pos, 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
    fieldAt<be<u32>>(out_pos, 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
    fieldAt<be<u32>>(out_pos, 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
}

} // namespace

bool PlayerRideHorse::isAiming() const {
    return botw::abi::call<u32>(0x02d8a680u, rawPtr(mActor)) != 0u || isAimHeld(rawPtr(mActor));
}

bool PlayerRideHorse::matchesMode(u32 name_offset, u32 mode) const {
    const void* player = rawPtr(mActor);
    const auto* mode_name = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, mode);
    return fieldAt<sead::SafeString>(player, name_offset).isEqual(*mode_name);
}

void PlayerRideHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsRidingNonAnimal = 0u;
    botw::abi::call<void>(0x02d35aa0u, rawPtr(mActor));
    botw::abi::call<void>(0x04004fd8u, &fieldAt<u8>(rawPtr(mActor), 0x8dcu), 0u, 0x10u);
    setBits(rawPtr(mActor), 0x8e4u, 0x10u);
    setBits(rawPtr(mActor), 0x8e0u, 0x200u);
    setBits(rawPtr(mActor), 0x8dcu, 0x100000u);
    setBits(rawPtr(mActor), 0x8e4u, 0x80000000u);
    if (botw::abi::call<u32>(0x02d33884u, rawPtr(mActor)) != 0u) {
        setBits(rawPtr(mActor), 0x8e8u, 0x80u);
        mIsRidingNonAnimal = 1u;
    }
    clearBits(rawPtr(mActor), 0x840u, 1u);
    botw::abi::call<void>(0x02d97c40u, rawPtr(mActor), 0u, 0u);
    botw::abi::call<void>(0x03713120u, asList(rawPtr(mActor)), 0x42u, 0x1bu, 0u, 0u);

    botw::GuestLocal<RideHorseActorAccess> horse{};
    acquireRiddenHorse(horse.ptr());
    const u32 horse_type = botw::abi::call<u32>(0x030e7e5cu, horse.ptr());
    void* as_list = asList(rawPtr(mActor));
#if BOTW_GUEST_LAYOUT
    auto& are_names_ready = botw::global_at<be<u32>, 0x104862e4u>();
    if (are_names_ready == 0u) {
        botw::global_at<be<u32>, 0x10491270u>() = 0u;
        are_names_ready = 1u;
    }
#endif
    {
        botw::GuestLocal<sead::SafeString> type_name(horseTypeName(horse_type));
        botw::abi::call<void>(0x0370ee34u, as_list, 0x3du, type_name.ptr(), 0u);
    }
    if (horse_type == 6u || horse_type == 8u)
        botw::abi::call<void>(0x03713120u, asList(rawPtr(mActor)), 0x42u, 0x1bu, 1u, 0u);

    if (const void* unit = botw::abi::call<const void*>(0x030e1470u, horse.ptr())) {
        if ((virtualCall<u32>(unit, 0x24u, 3u) & 0xffu) != 0u) {
            const auto* flags = botw::abi::call<const be<u32>*>(0x030e13c4u, horse.ptr());
            const u32 is_on = flags != nullptr && isBitOn(flags, 0u, 10u) ? 1u : 0u;
            botw::abi::call<void>(0x03713120u, asList(rawPtr(mActor)), 0x42u, 4u, is_on, 0u);
        }
    }

    if (botw::abi::call<u32>(0x037b7cacu, this) == 0u) {
        RideHorseChildParams child_params;
        const void* horse_link = virtualCall<const void*>(rawPtr(mActor), 0xe8u, 129u);
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101e1694u>("Horse"));
            child_params.get()->addActor(fieldAt<ksys::act::BaseProcLink>(horse_link, 0x8u), *key,
                                         -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101e16b8u>("HorseReins"));
            botw::abi::call<void>(0x030ecec8u, child_params.get(), nullptr, key.ptr(), -1);
        }
        child_params.addBool(fieldAt<u8>(rawPtr(mHasToPlayRidingOnAS_d), 0u),
                             rodataStr<0x101e16a4u>("HasToPlayRidingOnAS"));
        changeRideChild(this, rodataStr<0x101e169cu>("騎乗"), child_params.get());
    } else {
        botw::abi::call<void>(0x037b7e9cu, this, static_cast<u32>(mPendingChildIdx), 0u);
    }

    auto& forbid_timer = fieldAt<Timer>(rawPtr(mActor), 0x1724u);
    forbid_timer.value = *mDoForbidTime_s;
    forbid_timer.rate = -1.0f;
    forbid_timer.previous = forbid_timer.value;
    mIsLowerBodyAiming = 0u;
    mHorseControlFlags.makeAllZero();
    if (void* body = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::abi::call<void>(0x0344a078u, body);
        botw::abi::call<void>(0x0344ba50u, body);
    }
    if (void* rider = virtualCall<void*>(rawPtr(mActor), 0xe8u, 262u))
        botw::abi::call<void>(0x0335d6a0u, rider);

    mIsAimingBack = 0u;
    mFlickFlags.makeAllZero();
    mFlickCooldown = 0.0f;
    mFlickTime = 0.0f;
    botw::abi::call<void>(0x031f9d70u, horse.ptr(), 2u);
}

void PlayerRideHorse::updateFacingAngle() {
    const void* player = rawPtr(mActor);
    botw::GuestLocal<RideHorseMatrix33> matrix;
    for (u32 row = 0; row < 3u; ++row) {
        for (u32 column = 0; column < 3u; ++column)
            matrix->m[row][column] = fieldAt<be<u32>>(player, 0x1568u + row * 0x10u + column * 4u);
    }
    botw::GuestLocal<sead::Vector3f> angles;
    botw::abi::call<void>(0x02d69224u, player, matrix.ptr(), angles.ptr());
    botw::GuestLocal<be<u32>> facing(fieldAt<be<u32>>(angles.ptr(), 0x4u));
    botw::abi::call<void>(0x02d66930u, rawPtr(mActor), facing.ptr());
    fieldAt<be<u32>>(rawPtr(mActor), 0x1694u) = *facing;
}

// Goes back to the plain riding animations if another action has interrupted a cut.
void PlayerRideHorse::resetInterruptedCut() {
    if (fieldAt<u8>(rawPtr(mActor), 0xfc4u) != 0u &&
        !isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e17c0u>("CutChargeHorseRide")) &&
        !isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e17d4u>("CutHorseRide"))) {
        fieldAt<u8>(rawPtr(mActor), 0xfc4u) = 0u;
    }
    if (isBitOn(rawPtr(mActor), 0x894u, 12u) || isBitOn(rawPtr(mActor), 0x840u, 22u)) {
        botw::abi::call<void>(0x02da33b0u, rawPtr(mActor));
        stopUpperBody(rawPtr(mActor));
        playRideLowerBody(rawPtr(mActor));
        setMountedAction(rawPtr(mActor));
    }
}

// Leans the upper body against the slope the horse walks on.
void PlayerRideHorse::updateWaistAngle(const void* horse_actor) {
    const auto* up_ptr = botw::abi::call<const sead::Vector3f*>(0x0370f218u, asList(horse_actor));
    const sead::Vector3f up = *up_ptr;
    const f32 x = up.x;
    const f32 z = up.z;
    const f32 sq_length = std::fma(x, x, z * z);
    const f32 length = sq_length > 0.0f ? invSqrt(sq_length) * sq_length : 0.0f * sq_length;
    const f32 pitch =
        botw::abi::call<f32>(0x04210e90u, static_cast<f32>(up.y), length) - 1.57079637f;
    const f32 slope_yaw = botw::abi::call<f32>(0x04210e90u, x, z);

    botw::GuestLocal<be<u32>> facing;
    if (isAiming())
        botw::abi::call<void>(0x02e65d74u, facing.ptr());
    else
        botw::abi::call<void>(0x02d5a5d8u, rawPtr(mActor), facing.ptr());
    const f32 facing_units = static_cast<f32>(angleToInt(facing.ptr()));
    const f32 cosine = botw::abi::call<f32>(
        0x04210d48u, std::fma(facing_units, radiansPerAngleUnit(), -slope_yaw));
    fieldAt<be<f32>>(rawPtr(mActor), 0x19f0u) = -(pitch * cosine);

    auto& waist_angle = fieldAt<be<f32>>(rawPtr(mActor), 0x19f0u);
    if (waist_angle > 0.0f)
        waist_angle = waist_angle * *mWaistAngleApplyRateBack_s;
    else
        waist_angle = waist_angle * *mWaistAngleApplyRateFoward_s;
}

void PlayerRideHorse::updateCutFlag(RideState& state) {
    state.isCutting =
        isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e17d4u>("CutHorseRide")) ||
        isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e1800u>("CutChargeWaitHorseRide")) ||
        isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e17c0u>("CutChargeHorseRide"));
    if (state.isCutting)
        setBits(rawPtr(mActor), 0x844u, 0x100u);
    else
        clearBits(rawPtr(mActor), 0x844u, 0x100u);
}

void PlayerRideHorse::startMountAction() {
    void* player = rawPtr(mActor);
    const u32 checked_action = botw::abi::call<u32>(0x02d8d0e4u, player);
    if (botw::abi::call<u32>(0x0294d88cu, player, checked_action) == 0u)
        return;
    player = rawPtr(mActor);
    const u32 action = botw::abi::call<u32>(0x02d8d0e4u, player);
    botw::GuestLocal<RideHorseMountParams> params{};
    botw::abi::call<void>(0x0378dca0u, &params->link);
    params->type = 5;
    params->scale = 1.0f;
    params->speed = 1.0f;
    params->field34 = -1;
    botw::abi::call<void>(0x0294caa0u, player, action, params.ptr());
    botw::abi::call<void>(0x0378da14u, &params->link);
}

// Checks what the movement of the horse allows its rider to do.
void PlayerRideHorse::updateHorseControl(RideState& state) {
    const void* horse = state.horse;
    const auto is_moving_by_itself = [horse] {
        return botw::abi::call<u32>(0x0209be14u, horse) != 0u;
    };

    const bool may_lose_control = isAiming() || virtualCall<u32>(rawPtr(mActor), 0xe8u, 291u) != 0u;
    if (may_lose_control && is_moving_by_itself()) {
        mHorseControlFlags.set(HorseControlFlag_Moving);
        state.canAim = false;
        state.canDismount = false;
    } else if (mHorseControlFlags.isOn(HorseControlFlag_Moving)) {
        if (is_moving_by_itself()) {
            state.canAim = false;
            state.canDismount = false;
        } else {
            mHorseControlFlags.reset(HorseControlFlag_Moving);
        }
    }

    const auto& motion_flags = fieldAt<be<u32>>(horse, 0xb7cu);
    const bool is_horse_blocking =
        ((motion_flags & 4u) != 0u && (motion_flags & 2u) != 0u &&
         botw::abi::call<f32>(0x0209bfccu, horse) != 0.0f) ||
        ((motion_flags & 2u) != 0u && fieldAt<be<s32>>(horse, 0xb0cu) == 4) ||
        ((motion_flags & 0x4000u) != 0u && botw::abi::call<f32>(0x0209c12cu, horse) != 0.0f);

    const bool may_be_blocked = matchesMode(kCurrentModeName, 1u) ||
                                matchesMode(kCurrentModeName, 3u) ||
                                virtualCall<u32>(rawPtr(mActor), 0xe8u, 291u) != 0u;
    bool is_blocked = false;
    if (may_be_blocked && is_horse_blocking) {
        mHorseControlFlags.set(HorseControlFlag_Blocking);
        is_blocked = true;
    } else if (mHorseControlFlags.isOn(HorseControlFlag_Blocking)) {
        if (is_horse_blocking)
            is_blocked = true;
        else
            mHorseControlFlags.reset(HorseControlFlag_Blocking);
    }

    if (is_blocked) {
        state.canSteer = false;
        state.canDismount = false;
    }
    if (is_blocked && (matchesMode(kCurrentModeName, 1u) || matchesMode(kCurrentModeName, 3u))) {
        botw::abi::call<void>(0x02d97c40u, rawPtr(mActor), 0u, 0u);
        clearBits(rawPtr(mActor), 0x844u, 0x100u);
    } else if (!state.canAim && botw::abi::call<u32>(0x02d8a680u, rawPtr(mActor)) != 0u) {
        botw::abi::call<void>(0x02d8b0a8u, rawPtr(mActor));
        botw::abi::call<void>(0x02d8ae1cu, rawPtr(mActor));
        botw::abi::call<void>(0x02da2460u, rawPtr(mActor));
        startMountAction();
    }

    if (is_moving_by_itself()) {
        setBits(rawPtr(mActor), 0x83cu, 0x40000000u);
        state.isHorseInControl = true;
    }
    if (botw::abi::call<u32>(0x02d22d18u, this) != 0u)
        setBits(rawPtr(mActor), 0x8e0u, 0x200u);
    else
        clearBits(rawPtr(mActor), 0x8e0u, 0x200u);
}

void PlayerRideHorse::updateNoise(const RideState& state) {
    const be<f32>* noise = nullptr;
    if (isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e17d4u>("CutHorseRide")) ||
        isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e17c0u>("CutChargeHorseRide"))) {
        noise = rawPtr(mSwordAttackNoise_s);
    } else if (virtualCall<s32>(rawPtr(mActor), 0xe8u, 287u) > 0 || state.horse != nullptr) {
        noise = rawPtr(mMoveNoise_s);
    }
    if (noise == nullptr)
        return;
    void* awareness = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x388u));
    const f32 level = *noise;
    void* emitter = virtualCall<void*>(awareness, 0x4u, 7u);
    virtualCall<void>(emitter, 0x0u, 8u, 1u, level);
}

// Returns whether nothing else may happen in this frame.
bool PlayerRideHorse::updateDismountRequest(const RideState& state) {
    const auto request_dismount = [this] {
        setBits(rawPtr(mActor), 0x83cu, 0x80000000u);
        setBits(rawPtr(mActor), 0x8dcu, 0x10u);
    };
    const auto has_room = [this] { return botw::abi::call<u32>(0x02d23038u, this) != 0u; };

    if (virtualCall<u32>(rawPtr(mActor), 0xe8u, 291u) != 0u) {
        if (state.canDismount && !isButtonTriggered(rawPtr(mActor), 14u) && has_room() &&
            botw::abi::call<u32>(0x02d6e288u, rawPtr(mActor)) == 0u) {
            request_dismount();
        } else {
            clearBits(rawPtr(mActor), 0x83cu, 0x80000000u);
            clearBits(rawPtr(mActor), 0x8dcu, 0x10u);
        }
        return true;
    }

    if (!isButtonTriggered(rawPtr(mActor), 2u) || !state.canDismount || !has_room())
        return false;
    request_dismount();
    if (botw::abi::call<u32>(0x02d8a680u, rawPtr(mActor)) != 0u) {
        botw::abi::call<void>(0x02d8b0a8u, rawPtr(mActor));
        startMountAction();
    } else {
        stopUpperBody(rawPtr(mActor));
    }
    playRideLowerBody(rawPtr(mActor));
    return true;
}

bool PlayerRideHorse::tryGetOff(const RideState& state) {
    bool can_get_off = isButtonTriggered(rawPtr(mActor), 25u) &&
                       matchesMode(kCurrentModeName, 0u) && !isBitOn(rawPtr(mActor), 0x83cu, 3u) &&
                       virtualCall<u32>(rawPtr(mActor), 0xe8u, 201u) == 0u &&
                       virtualCall<u32>(rawPtr(mActor), 0xe8u, 291u) == 0u;
    if (state.horse != nullptr) {
        if (!(std::fabs(static_cast<f32>(fieldAt<be<f32>>(state.horse, 0xa54u))) < 0.8f))
            can_get_off = false;
        const void* ride_mgr = rawPtr(botw::global_at<gptr<void>, 0x104637c0u>());
        if (ride_mgr != nullptr && !(fieldAt<be<f32>>(ride_mgr, 0x20u) > 0.0f) &&
            botw::abi::call<u32>(0x02e1ae6cu, 0u) != 0u) {
            return false;
        }
    }
    if (!can_get_off || botw::abi::call<u32>(0x02d231c4u, this) == 0u)
        return false;

    stopUpperBody(rawPtr(mActor));
    playRideLowerBody(rawPtr(mActor));
    changeRideChild(this, rodataStr<0x101e17a0u>("降りる"), nullptr);
    if (state.horse != nullptr)
        atomicOrFlagWord(fieldAt<be<u32>>(state.horse, 0x1004u), 1u);
    return true;
}

void PlayerRideHorse::playLowerBody(const char* name, f32 blend) {
    botw::abi::call<void>(0x02d4b4f8u, rawPtr(mActor), name, 0u, blend);
}

void PlayerRideHorse::playLowerBodyAt(const char* name, f32 blend, f32 position) {
    playLowerBody(name, blend);
    botw::abi::call<void>(0x0370e50cu, asList(rawPtr(mActor)), kLowerBody, 1u, position);
}

void PlayerRideHorse::playUpperBody(const char* name) {
    botw::abi::call<void>(0x02d4b14cu, rawPtr(mActor), name, 0u, kDefaultBlend);
}

// Plays the animation that turns the lower body by the angle.
void PlayerRideHorse::turnLowerBody(const char* name, f32 angle, f32 blend) {
    botw::abi::call<void>(0x03713060u, asList(rawPtr(mActor)), 6u, 0u, angle);
    playLowerBody(name, blend);
}

void PlayerRideHorse::setBodyRate(f32 rate) {
    for (const u32 slot : {kUpperBody, kLowerBody}) {
        botw::GuestLocal<ksys::act::ai::GhsPmf> type(asElementType<kAsElementSpeed>());
        botw::abi::call<void>(0x0370e720u, asList(rawPtr(mActor)), slot, 1u, type.ptr(), rate);
    }
}

void PlayerRideHorse::aimLowerBody(f32 rate, f32 blend) {
    const auto is_lower_body_in = [this](const char* name) {
        return isPlayingAs(rawPtr(mActor), kLowerBody, name);
    };
    const auto start_turn = [&](const char* name, f32 angle) {
        if (is_lower_body_in(name))
            playRideLowerBody(rawPtr(mActor));
        turnLowerBody(name, angle, blend);
    };

    const f32 angle = aimAngle(rawPtr(mActor));
    if (mIsAimingBack == 0u) {
        if (angle < -180.0f || angle > kAimFrontAngleMax) {
            mIsAimingBack = 1u;
            start_turn(rodataStr<0x101e1818u>("AimHorseLowerTurnF"), angle);
        } else if (!is_lower_body_in(rodataStr<0x101e182cu>("AimHorseLowerTurnB")) ||
                   isAsFinished(rawPtr(mActor), kLowerBody)) {
            playLowerBodyAt(rodataStr<0x101e1840u>("AimHorseLowerF"), blend,
                            (kAimFrontAngleMax - angle) / kAimAngleRange);
        }
    } else if (angle > kAimFrontAngleMax - 180.0f && angle < 0.0f) {
        mIsAimingBack = 0u;
        start_turn(rodataStr<0x101e182cu>("AimHorseLowerTurnB"), angle);
    } else if (!is_lower_body_in(rodataStr<0x101e1818u>("AimHorseLowerTurnF")) ||
               isAsFinished(rawPtr(mActor), kLowerBody)) {
        playLowerBodyAt(rodataStr<0x101e1850u>("AimHorseLowerB"), blend,
                        ((kAimFrontAngleMax + halfTurnTowards(angle)) - angle) / kAimAngleRange);
    }
    setBodyRate(rate);

    const be<f32>* wait_time = rawPtr(mLowerAngleWaitTime_s);
    mLowerAngleTimer.value = *wait_time;
    mLowerAngleTimer.previous = mLowerAngleTimer.value;
    mLowerAngleTimer.rate = -1.0f;
}

// Lowers the bow. The lower body keeps its pose until the timer has run out.
void PlayerRideHorse::endLowerBodyAim(f32 rate, f32 blend, bool is_horse_in_control) {
    const auto is_lower_body_in = [this](const char* name) {
        return isPlayingAs(rawPtr(mActor), kLowerBody, name);
    };
    const auto is_turn_done = [&](const char* name) {
        return is_lower_body_in(name) && isAsFinished(rawPtr(mActor), kLowerBody);
    };
    const auto is_bow_down = [&] {
        return isPlayingAs(rawPtr(mActor), kUpperBody,
                           rodataStr<0x101e1860u>("HorseBowEndUpper")) ||
               is_horse_in_control;
    };
    const auto lower_bow = [this] {
        if (fieldAt<be<s32>>(rawPtr(mActor), 0x19b4u) != 5)
            playUpperBody(rodataStr<0x101e1860u>("HorseBowEndUpper"));
    };
    const auto is_wait_over = [&] {
        return !(mLowerAngleTimer.value > std::numeric_limits<f32>::epsilon()) ||
               is_horse_in_control;
    };

    botw::abi::call<void>(0x037924b4u, &mLowerAngleTimer);
    if (is_lower_body_in(rodataStr<0x101e1840u>("AimHorseLowerF"))) {
        if (!is_bow_down()) {
            lower_bow();
        } else if (is_wait_over()) {
            stopUpperBody(rawPtr(mActor));
            playRideLowerBody(rawPtr(mActor));
        }
    } else if (is_lower_body_in(rodataStr<0x101e1850u>("AimHorseLowerB"))) {
        if (!is_bow_down()) {
            lower_bow();
        } else if (is_wait_over()) {
            stopUpperBody(rawPtr(mActor));
            playLowerBody(rodataStr<0x101e17acu>("AimHorseLowerBtoF"), kDefaultBlend);
            mIsAimingBack = 0u;
        }
    } else if (is_turn_done(rodataStr<0x101e17acu>("AimHorseLowerBtoF"))) {
        playRideLowerBody(rawPtr(mActor));
        mIsLowerBodyAiming = 0u;
    } else if (is_turn_done(rodataStr<0x101e1818u>("AimHorseLowerTurnF"))) {
        const f32 angle = aimAngle(rawPtr(mActor));
        playLowerBodyAt(rodataStr<0x101e1850u>("AimHorseLowerB"), blend,
                        ((kAimFrontAngleMax + halfTurnTowards(angle)) - angle) / kAimAngleRange);
    } else if (is_turn_done(rodataStr<0x101e182cu>("AimHorseLowerTurnB"))) {
        const f32 units = aimAngleUnits(rawPtr(mActor));
        playLowerBodyAt(rodataStr<0x101e1840u>("AimHorseLowerF"), blend,
                        -std::fma(units, degreesPerAngleUnit(), -kAimFrontAngleMax) /
                            kAimAngleRange);
    }
    setBodyRate(rate);
}

// Brings the lower body back to the front when the player does not aim any more.
void PlayerRideHorse::resetLowerBody() {
    const auto is_lower_body_in = [this](const char* name) {
        return isPlayingAs(rawPtr(mActor), kLowerBody, name);
    };
    const auto is_finished = [this] { return isAsFinished(rawPtr(mActor), kLowerBody); };

    const f32 angle = aimAngle(rawPtr(mActor));
    if (hasAsElement<kAsElementIdle>(rawPtr(mActor), kLowerBody)) {
        if (is_lower_body_in(rodataStr<0x101e1840u>("AimHorseLowerF"))) {
            playRideLowerBody(rawPtr(mActor));
        } else if (is_lower_body_in(rodataStr<0x101e1850u>("AimHorseLowerB")) ||
                   is_lower_body_in(rodataStr<0x101e1874u>("AimHorseLowerWaitB"))) {
            if (matchesMode(kCurrentModeName, 0u) && !isBitOn(rawPtr(mActor), 0x83cu, 3u)) {
                playLowerBody(rodataStr<0x101e17acu>("AimHorseLowerBtoF"), kDefaultBlend);
                mIsAimingBack = 0u;
            } else {
                turnLowerBody(rodataStr<0x101e182cu>("AimHorseLowerTurnB"), angle, kDefaultBlend);
            }
        } else if ((is_lower_body_in(rodataStr<0x101e17acu>("AimHorseLowerBtoF")) ||
                    is_lower_body_in(rodataStr<0x101e182cu>("AimHorseLowerTurnB"))) &&
                   is_finished()) {
            playRideLowerBody(rawPtr(mActor));
        } else if (is_lower_body_in(rodataStr<0x101e1818u>("AimHorseLowerTurnF")) &&
                   is_finished()) {
            playLowerBodyAt(rodataStr<0x101e1850u>("AimHorseLowerB"), kDefaultBlend,
                            ((kAimFrontAngleMax + halfTurnTowards(angle)) - angle) /
                                kAimAngleRange);
        } else if (is_lower_body_in(rodataStr<0x101e182cu>("AimHorseLowerTurnB")) &&
                   is_finished()) {
            playLowerBodyAt(rodataStr<0x101e1840u>("AimHorseLowerF"), kDefaultBlend,
                            (kAimFrontAngleMax - angle) / kAimAngleRange);
        }
    }
    if (isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e1860u>("HorseBowEndUpper")))
        stopUpperBody(rawPtr(mActor));
}

void PlayerRideHorse::updateLowerBody(const RideState& state) {
    if (isAimHeld(rawPtr(mActor)))
        mIsLowerBodyAiming = 1u;
    if (state.canAim && virtualCall<u32>(rawPtr(mActor), 0xe8u, 178u) != 0u)
        botw::abi::call<void>(0x02d8ba7cu, rawPtr(mActor), 0u);

    if (virtualCall<u32>(rawPtr(mActor), 0xe8u, 178u) == 0u && mIsLowerBodyAiming == 0u) {
        resetLowerBody();
        return;
    }
    const f32 rate = aimTimeScale(rawPtr(mActor));
    const f32 blend = rate > 1.0f ? 5.0f / rate : kDefaultBlend;
    if (isAiming())
        aimLowerBody(rate, blend);
    else
        endLowerBodyAim(rate, blend, state.isHorseInControl);
}

void PlayerRideHorse::startCharge() {
    playUpperBody(rodataStr<0x101e1800u>("CutChargeWaitHorseRide"));
    playLowerBody(rodataStr<0x101e1800u>("CutChargeWaitHorseRide"), kDefaultBlend);
    auto& charge_timer = fieldAt<Timer>(rawPtr(mActor), 0x1790u);
    charge_timer.previous = 0.0f;
    charge_timer.rate = 1.0f;
    charge_timer.value = 0.0f;
    fieldAt<be<u32>>(rawPtr(mActor), 0x19b0u) = 3u;
    setBits(rawPtr(mActor), 0x8e4u, 0x10u);
    botw::abi::call<void>(0x02d4b72cu, rawPtr(mActor), kDefaultBlend);
}

void PlayerRideHorse::startCut() {
    botw::abi::call<void>(0x02d24690u, this, 1u);
    const bool is_charged = hasAsEvent<kAsElementCancel>(rawPtr(mActor), 0u, nullptr);
    const char* name = is_charged ? rodataStr<0x101e17c0u>("CutChargeHorseRide")
                                  : rodataStr<0x101e17d4u>("CutHorseRide");
    mIsChargeCut = is_charged ? 1u : 0u;
    playUpperBody(name);
    playLowerBody(name, kDefaultBlend);
    clearBits(rawPtr(mActor), 0x8e4u, 0x10u);
}

// Passes the attack of the current cut on to the weapon and ends the cut with its animation.
void PlayerRideHorse::updateCutAttack(const RideState& state) {
    botw::GuestLocal<sead::SafeString> attack_name(rodataStr<0x10263a00u>(""));
    if (hasAsEvent<kAsElementAttackName>(rawPtr(mActor), kAsEventAttack, attack_name.ptr())) {
        botw::abi::call<void>(0x02da3470u, rawPtr(mActor), attack_name.ptr());
        u32 attack_flags = mIsChargeCut != 0u ? 2u : 0u;
        if (virtualCall<s32>(rawPtr(mActor), 0xe8u, 287u) >= 3)
            attack_flags |= 0x20000u;
        if (state.horse != nullptr && fieldAt<be<f32>>(state.horse, 0xa54u) > 7.0f)
            attack_flags |= 0x20000u;
        void* player = rawPtr(mActor);
        const u32 action = botw::abi::call<u32>(0x02da588cu, player);
        botw::abi::call<void>(0x0294d2d4u, player, action, attack_flags, attack_name.ptr(), 0u, 1u,
                              1.0f, 1.0f);
    } else if (hasAsEvent<kAsElementAttack>(rawPtr(mActor), kAsEventAttack, nullptr)) {
        setMountedAction(rawPtr(mActor));
    }
    botw::abi::call<void>(0x02d24690u, this, 0u);

    if (hasAsElement<kAsElementIdle>(rawPtr(mActor), kUpperBody) &&
        isAsFinished(rawPtr(mActor), kUpperBody)) {
        clearBits(rawPtr(mActor), 0x8e0u, 0x2000000u);
        setBits(rawPtr(mActor), 0x8e4u, 0x10u);
        clearBits(rawPtr(mActor), 0x8e4u, 0x10000u);
        stopUpperBody(rawPtr(mActor));
        playRideLowerBody(rawPtr(mActor));
    }
}

void PlayerRideHorse::updateCut(const RideState& state) {
    const auto is_upper_body_in = [this](const char* name) {
        return isPlayingAs(rawPtr(mActor), kUpperBody, name);
    };

    if (!matchesMode(kCurrentModeName, 1u) || !matchesMode(kNextModeName, 0u)) {
        if ((is_upper_body_in(rodataStr<0x101e17d4u>("CutHorseRide")) ||
             is_upper_body_in(rodataStr<0x101e17c0u>("CutChargeHorseRide"))) &&
            botw::abi::call<u32>(0x02d72a38u, rawPtr(mActor), 1u, 1u) != 0u) {
            stopUpperBody(rawPtr(mActor));
            playRideLowerBody(rawPtr(mActor));
        }
        return;
    }

    const bool can_charge =
        !hasAsElement<kAsElementIdle>(rawPtr(mActor), kUpperBody) ||
        (state.isCutting && hasAsEvent<kAsElementCancel>(rawPtr(mActor), kAsEventCharge, nullptr));
    if (can_charge && botw::abi::call<u32>(0x02da2328u, rawPtr(mActor)) != 0u) {
        const void* player = rawPtr(mActor);
        if (botw::abi::call<u32>(0x02d353e0u, player) != 0u ||
            botw::abi::call<u32>(0x02d43414u, player) != 0u) {
            startCharge();
        }
    }
    if (botw::abi::call<u32>(0x02da30b8u, rawPtr(mActor)) != 0u &&
        botw::abi::call<u32>(0x02de4280u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x1298u)),
                             3u) == 0u &&
        hasAsEvent<kAsElementCancel>(rawPtr(mActor), kAsEventCharge, nullptr)) {
        startCut();
    }
    updateCutAttack(state);

    if (virtualCall<u32>(rawPtr(mActor), 0xe8u, 223u) == 0u)
        return;
    const bool is_released = isButtonTriggered(rawPtr(mActor), 14u) &&
                             botw::abi::call<u32>(0x02da30b8u, rawPtr(mActor)) != 0u;
    if (is_released || (!is_upper_body_in(rodataStr<0x101e17d4u>("CutHorseRide")) &&
                        !is_upper_body_in(rodataStr<0x101e17c0u>("CutChargeHorseRide")) &&
                        !is_upper_body_in(rodataStr<0x101e1800u>("CutChargeWaitHorseRide")) &&
                        !isAimHeld(rawPtr(mActor)))) {
        botw::abi::call<void>(0x02da33b0u, rawPtr(mActor));
    }
}

void PlayerRideHorse::stopDamagePose() {
    if (hasAsElement<kAsElementIdle>(rawPtr(mActor), kUpperBody) &&
        (isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e1770u>("DamageS")) ||
         isPlayingAs(rawPtr(mActor), kUpperBody, rodataStr<0x101e1794u>("WeaponThrow"))) &&
        isAsFinished(rawPtr(mActor), kUpperBody)) {
        stopUpperBody(rawPtr(mActor));
    }
}

void PlayerRideHorse::updateRideFlags() {
    void* player = rawPtr(mActor);
    if (((static_cast<u16>(fieldAt<be<u16>>(player, 0x1f8cu)) >> 3) & 1u) != 0u) {
        void* lock = &fieldAt<u8>(player, 0x858u);
        botw::abi::call<void>(0x030bb668u, lock);
        setBits(player, 0x894u, 0x200000u);
        botw::abi::call<void>(0x030bb69cu, lock);
    }
    if (botw::abi::call<u32>(0x02d95cc8u, rawPtr(mActor)) != 0u ||
        (hasAsElement<kAsElementIdle>(rawPtr(mActor), kUpperBody) &&
         virtualCall<u32>(rawPtr(mActor), 0xe8u, 178u) == 0u &&
         virtualCall<u32>(rawPtr(mActor), 0xe8u, 223u) == 0u && !isAimHeld(rawPtr(mActor)))) {
        setBits(rawPtr(mActor), 0x854u, 0x40000u);
    }
}

void PlayerRideHorse::calc_() {
    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;
    updateFacingAngle();
    const u32 is_slow = botw::abi::call<u32>(0x02d35a30u, rawPtr(mActor)) != 0u ? 1u : 0u;
    botw::abi::call<void>(0x031729b8u, rawPtr(botw::global_at<gptr<void>, 0x1046ce48u>()), is_slow);
    if (virtualCall<u32>(vcallSelf<const void*, 0xd4u>(this), 0xcu, 5u) == 0u)
        return;
    resetInterruptedCut();

    void* horse_actor =
        resolveRideHorseFromLink(virtualCall<const void*>(rawPtr(mActor), 0xe8u, 129u));
    if (horse_actor == nullptr)
        return;
    const void* ride_unit = virtualCall<const void*>(horse_actor, 0xe8u, 132u);
    if (ride_unit == nullptr)
        return;
    updateWaistAngle(horse_actor);

    const void* child = vcallSelf<const void*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0xcu, 4u) != 0u || virtualCall<u32>(child, 0xcu, 3u) != 0u) {
        botw::GuestLocal<sead::SafeString> waiting_child(
            rodataStr<0x101e17e4u>("イベント開始待ち"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, waiting_child.ptr()) != 0u) {
            RideHorseChildParams params;
            params.addBool(0u, rodataStr<0x101e1780u>("HasToPlayRidingOnAS"));
            changeRideChild(this, rodataStr<0x101e1778u>("騎乗"), params.get());
            return;
        }
    }
    if (virtualCall<u32>(ride_unit, 0x24u, 3u) != 0u && vcallSelf<u32, 0x114u>(this) == 0u)
        return;

    RideState state;
    updateCutFlag(state);
    state.horse = dynamicCast<RideHorseMountType>(horse_actor, 0xe8u);
    if (state.horse != nullptr)
        updateHorseControl(state);
    updateNoise(state);
    if (updateDismountRequest(state))
        return;

    if (!state.isCutting || hasAsEvent<kAsElementCancel>(rawPtr(mActor), kAsEventCancel, nullptr)) {
        if (tryGetOff(state))
            return;
        botw::abi::call<void>(0x02d23d30u, this);
        if (state.canSteer)
            botw::abi::call<void>(0x02d24320u, this);
        if (state.canAim)
            botw::abi::call<void>(0x02da383cu, rawPtr(mActor));
        updateLowerBody(state);
    }
    if (virtualCall<u32>(rawPtr(mActor), 0xe8u, 201u) == 0u)
        updateCut(state);
    stopDamagePose();
    updateRideFlags();
}

void PlayerRideHorse::leave_() {
    void* player = rawPtr(mActor);
    fieldAt<u8>(player, 0xfc4u) = 0u;
    fieldAt<be<u32>>(player, 0x83cu) =
        static_cast<u32>(fieldAt<be<u32>>(player, 0x83cu)) & 0x7fffffffu;
    fieldAt<be<u32>>(player, 0x844u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x844u)) & ~0x100u;
    fieldAt<be<u32>>(player, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x840u)) & ~1u;
    fieldAt<be<u32>>(player, 0x848u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x848u)) | 0x1000u;
    fieldAt<be<u32>>(player, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x840u)) | 2u;
    fieldAt<be<u32>>(player, 0x8e0u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x8e0u)) | 0x200u;

    botw::abi::call<void>(0x031729b8u, rawPtr(botw::global_at<gptr<void>, 0x1046ce48u>()), 0u);

    const u32 c_163c_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101e163cu>());
    const u32 c_1608_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101e1608u>());
    const f32 c_18a8 = static_cast<f32>(botw::global_at<be<f32>, 0x101e18a8u>());

    botw::GuestLocal<sead::Vector3f> up_vec;
    fieldAt<be<u32>>(up_vec.ptr(), 0x0u) = c_1608_bits;
    fieldAt<be<u32>>(up_vec.ptr(), 0x4u) = c_163c_bits;
    fieldAt<be<u32>>(up_vec.ptr(), 0x8u) = c_1608_bits;
    botw::abi::call<void>(0x02d68cecu, player, up_vec.ptr(), c_18a8);

    player = rawPtr(mActor);
    const u32 action_arg = botw::abi::call<u32>(0x02da588cu, player);
    botw::GuestLocal<RideHorseActionParams> action_params{};
    action_params->field0 = 1u;
    action_params->field4 = 0u;
    action_params->field8 = c_163c_bits;
    action_params->fieldC = c_163c_bits;
    action_params->field10 = -1;
    action_params->flag14 = 0u;
    action_params->field18 = 1u;
    action_params->field1C = 1u;
    action_params->field20 = 0u;
    action_params->field24 = 1u;
    action_params->flag28 = 0u;
    botw::abi::call<void>(0x0294cbccu, player, action_arg, action_params.ptr());

    botw::GuestLocal<LocalStorage<8>> as_out{};
    fieldAt<be<u32>>(as_out.ptr(), 0x0u) = botw::global_at<be<u32>, 0x101e1270u>();
    fieldAt<be<u32>>(as_out.ptr(), 0x4u) = botw::global_at<be<u32>, 0x101e1274u>();
    const u32 as_ok = botw::abi::call<u32>(
        0x03712d8cu, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 1u, 1u, as_out.ptr());
    if ((as_ok & 0xffu) == 1u && matchesAnyRideHorseAsName(rawPtr(mActor))) {
        botw::abi::call<void>(0x02d4b3d4u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x02d4b63cu, rawPtr(mActor),
                              static_cast<f32>(botw::global_at<be<f32>, 0x101e160cu>()));
    }

    if ((static_cast<u16>(fieldAt<be<u16>>(rawPtr(mActor), 0x1f8cu)) & 1u) == 0u) {
        if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
            botw::abi::call<void>(0x0344a064u, phys);
    } else {
        const be<s32>* hp = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
        if (hp != nullptr && static_cast<s32>(*hp) <= 0) {
            if (void* sub3a0 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u))) {
                botw::abi::call<void>(0x034c44a4u, sub3a0,
                                      static_cast<u32>(fieldAt<be<u32>>(sub3a0, 0xd0u)));
            }
        }

        const void* owner = virtualCall<const void*>(rawPtr(mActor), 0xe8u, 129u);
        if (void* horse = resolveRideHorseFromLink(owner)) {
            const void* ride_unit = virtualCall<const void*>(horse, 0xe8u, 132u);
            void* bone_str = botw::abi::call<void*>(0x0331d954u, ride_unit);
            virtualCall<void>(bone_str, 0x4u, 2u);
            botw::GuestLocal<sead::SafeString> bone_key(
                rawPtr(fieldAt<gptr<const char>>(bone_str, 0x0u)));

            void* model = rawPtr(fieldAt<gptr<void>>(horse, 0x330u));
            const s32 bone_packed = botw::abi::call<s32>(0x03985f28u, model, bone_key.ptr());
            model = rawPtr(fieldAt<gptr<void>>(horse, 0x330u));
            const u32 unit_idx = static_cast<u32>(bone_packed >> 16);
            void* unit = nullptr;
            if (unit_idx < static_cast<u32>(fieldAt<be<u32>>(model, 0x1cu)))
                unit = rawPtr(fieldAt<gptr<gptr<void>>>(model, 0x24u)[unit_idx]);
            void* unit_inner = rawPtr(fieldAt<gptr<void>>(unit, 0x0u));

            botw::GuestLocal<RideHorseMatrix34> mtx;
            virtualCallThis<void>(unit_inner, 0x74u, 13u, unit_inner, mtx.ptr(),
                                  static_cast<s32>(static_cast<s16>(bone_packed)));
            void* cur_player = rawPtr(mActor);
            fieldAt<be<u32>>(cur_player, 0x1238u) = mtx->m[0][3];
            fieldAt<be<u32>>(cur_player, 0x123cu) = mtx->m[1][3];
            fieldAt<be<u32>>(cur_player, 0x1240u) = mtx->m[2][3];
        }

        void* event_mgr =
            botw::abi::call<void*>(0x031cb9ecu, rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>()));
        const bool is_forced_by_event = event_mgr != nullptr && matchesEventStrings(event_mgr);

        void* ride_mgr = rawPtr(botw::global_at<gptr<void>, 0x104637c0u>());
        bool force_dismount = (ride_mgr != nullptr && fieldAt<u8>(ride_mgr, 0xffu) != 0u &&
                               botw::abi::call<u32>(0x02a32e08u, ride_mgr, rawPtr(mActor)) != 0u) ||
                              is_forced_by_event;
        if (!force_dismount && botw::abi::call<u32>(0x02d33698u, rawPtr(mActor)) == 0u) {
            const be<s32>* hp2 = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
            if (hp2 == nullptr || static_cast<s32>(*hp2) > 0)
                force_dismount = true;
        }

        if (force_dismount) {
            botw::abi::call<void>(0x0330556cu, reinterpret_cast<u8*>(rawPtr(mActor)) + 0x1f74u);
            if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
                void* cur_player = rawPtr(mActor);
                const f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x101e16f0u>());
                botw::GuestLocal<sead::Vector3f> scaled_vel;
                scaled_vel->x = static_cast<f32>(fieldAt<be<f32>>(cur_player, 0x25cu)) * scale;
                scaled_vel->y = static_cast<f32>(fieldAt<be<f32>>(cur_player, 0x260u)) * scale;
                scaled_vel->z = static_cast<f32>(fieldAt<be<f32>>(cur_player, 0x264u)) * scale;
                botw::abi::call<void>(0x0344ae90u, phys, scaled_vel.ptr());

                void* cur_ride_mgr = rawPtr(botw::global_at<gptr<void>, 0x104637c0u>());
                if (cur_ride_mgr != nullptr && fieldAt<u8>(cur_ride_mgr, 0xffu) != 0u) {
                    botw::abi::call<void>(0x0344ae90u, phys, ptrFromGuest<const void>(0x10549dd0u));
                }
                botw::abi::call<void>(0x0344a064u, phys);
            }

            fieldAt<be<u32>>(rawPtr(mActor), 0x850u) =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(mActor), 0x850u)) | 8u;
            botw::abi::call<void>(0x03713120u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                                  0x42u, 0x1bu, 0u, 0u);
            void* cur_player = rawPtr(mActor);
            void* zora_str = botw::abi::call<void*>(0x02d331b4u, cur_player, 1u);
            if (fieldAt<sead::SafeString>(cur_player, kCurrentModeName)
                    .isEqual(*static_cast<const sead::SafeString*>(zora_str)) &&
                rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x914u)) == nullptr) {
                botw::abi::call<void>(0x02d98a3cu, rawPtr(mActor));
            }
        } else {
            if (void* horse =
                    resolveRideHorseFromLink(reinterpret_cast<u8*>(rawPtr(mActor)) + 0x1f74u)) {
                if (void* flag_obj = virtualCall<void*>(horse, 0xe8u, 132u)) {
                    atomicOrFlagWord(fieldAt<be<u32>>(flag_obj, 0x8u), 2u);
                    if (virtualCall<u32>(rawPtr(mActor), 0xe8u, 374u) == 0u)
                        atomicOrFlagWord(fieldAt<be<u32>>(flag_obj, 0x8u), 0x40u);
                }
            }
            const be<s32>* hp3 = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
            if (hp3 != nullptr && static_cast<s32>(*hp3) < 1) {
                if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
                    botw::abi::call<void>(0x0344a064u, phys);
            }
        }
    }

    botw::abi::call<void>(0x02da33b0u, rawPtr(mActor));
    fieldAt<be<u32>>(rawPtr(mActor), 0x19f0u) = c_1608_bits;

    if (void* comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 262u)) {
        botw::GuestLocal<sead::Vector3f> pos;
        copyActorPosBits(rawPtr(mActor), pos.ptr());
        u32 flag = 0u;
        if (mIsRidingNonAnimal != 0u && vcallSelf<u32, 0x24u>(this) != 0u)
            flag = 1u;
        botw::abi::call<void>(0x0335d6b0u, comp, flag, pos.ptr());
    }
    mIsRidingNonAnimal = 0u;
}

void PlayerRideHorse::loadParams_() {
    getStaticParam(&mDoForbidTime_s, "DoForbidTime");
    getStaticParam(&mThrowPowerY_s, "ThrowPowerY");
    getStaticParam(&mThrowPowerF_s, "ThrowPowerF");
    getStaticParam(&mBackDismountSpeed_s, "BackDismountSpeed");
    getStaticParam(&mWaistAngleApplyRateFoward_s, "WaistAngleApplyRateFoward");
    getStaticParam(&mWaistAngleApplyRateBack_s, "WaistAngleApplyRateBack");
    getStaticParam(&mMoveNoise_s, "MoveNoise");
    getStaticParam(&mSwordAttackNoise_s, "SwordAttackNoise");
    getStaticParam(&mAimAngleAddApplyAngle_s, "AimAngleAddApplyAngle");
    getStaticParam(&mAimAngleAdd_s, "AimAngleAdd");
    getStaticParam(&mAimAngleAddApplySpeed_s, "AimAngleAddApplySpeed");
    getStaticParam(&mLowerAngleWaitTime_s, "LowerAngleWaitTime");
#if BOTW_GUEST_LAYOUT
    {
        // The game looks this one up through an out-of-line copy of the getter.
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101e1950u>("HasToPlayRidingOnAS"));
        botw::GuestLocal<be<u32>> default_value(botw::abi::call<u32>(kGetDefaultBool));
        botw::GuestLocal<ksys::act::ai::GhsPmf> getter{};
        getter->delta = 0;
        getter->index = -1;
        getter->fn_or_vptr_off = 0x02d2b530u;
        getDynamicParamImpl<0x02d2b6b4u, false>(&mHasToPlayRidingOnAS_d, key.ptr(), getter.ptr(),
                                                default_value.ptr());
    }
#else
    getDynamicParam(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
#endif
    getStaticParam(&mLynelRodeoCutNum_s, "LynelRodeoCutNum");
}

BOTW_EXPORT(0x02d225f4, &PlayerRideHorse::enter_);
BOTW_EXPORT(0x02d24834, &PlayerRideHorse::calc_);
BOTW_EXPORT(0x02d29afc, &PlayerRideHorse::leave_);
BOTW_EXPORT(0x02d2a6c8, &PlayerRideHorse::loadParams_);

} // namespace uking::ai
