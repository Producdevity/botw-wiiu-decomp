// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseAttackBehavior.h"
#include "Game/Actor/Behavior/behaviorHorseCommon.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorse.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct GParamListView {
    BOTW_PAD(0x00, 0x240);
    sead::Buffer<gptr<void>> mObjects;

    template <typename T> const T* get(u32 index) const {
        return static_cast<const T*>(detail::ptrOf(mObjects[index]));
    }
};
BOTW_CHECK_OFFSET(GParamListView, mObjects, 0x240);

struct ActorParamView {
    BOTW_PAD(0x00, 0x78);
    gptr<GParamListView> mGParamList;
};
BOTW_CHECK_OFFSET(ActorParamView, mGParamList, 0x78);

struct HorsePhysicsActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<ActorParamView> mParam;
    gptr<void> mPhysics;
};
BOTW_CHECK_OFFSET(HorsePhysicsActorView, mParam, 0x39c);
BOTW_CHECK_OFFSET(HorsePhysicsActorView, mPhysics, 0x3a0);

struct BodySetView {
    BOTW_PAD(0x00, 0x0c);
    sead::PtrArray<void> mBodies;
};
BOTW_CHECK_OFFSET(BodySetView, mBodies, 0x0c);

const HorsePhysicsActorView* physicsActorView(const gptr<ksys::act::Actor>& actor) {
    return static_cast<const HorsePhysicsActorView*>(
        static_cast<const void*>(detail::ptrOf(actor)));
}

template <typename T> const T* getParams(const gptr<ksys::act::Actor>& actor, u32 index) {
    return detail::ptrOf(detail::ptrOf(physicsActorView(actor)->mParam)->mGParamList)
        ->template get<T>(index);
}

bool isPlayingAnimation(void* as_list, u32 name) {
    const auto* animation = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
    return animation->isEqual(*detail::globalPtr<const sead::SafeString>(name));
}

bool isEventActive(void* as_list, u32 event_type, u32 filter_function) {
    botw::GuestLocal<MemberFunction> filter(MemberFunction{filter_function});
    return botw::abi::call<u32>(0x0370f324u, as_list, event_type, 0u, 0u, 0u, filter.ptr(), 1u) !=
           0u;
}

/// Tracked bone: its key, followed by the object that looks it up.
const BoneKey& getKey(const u8 (&bone)[0x20]) {
    return *detail::fieldPtr<const BoneKey>(&bone[0], 0);
}

void findBone(u8 (&bone)[0x20], const ModelView* model, sead::SafeString name) {
    botw::GuestLocal<sead::SafeString> name_arg(name);
    botw::abi::call<void>(0x0398863cu, &bone[sizeof(BoneKey)], model, name_arg.ptr());
}

sead::Vector3f getBonePosition(const ModelView* model, const BoneKey& key) {
    return getTranslation(getBoneWorldMtx(model, key));
}

void moveBodies(void* body_set, const sead::Vector3f& position) {
    botw::GuestLocal<Mtx34> mtx(makeTranslation(position));
    botw::abi::call<void>(0x034a9c4cu, body_set, mtx.ptr());
}

void disableBodies(void* body_set) { botw::abi::call<void>(0x034a9b38u, body_set); }
#endif
} // namespace

void HorseAttackBehavior::destroy(HorseAttackBehavior* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mAttackBone[0], 2u);
    botw::abi::call<void>(0x039883bcu, &self->mHead[0], 2u);
    botw::abi::call<void>(0x039883bcu, &self->mRightAnkle[0], 2u);
    botw::abi::call<void>(0x039883bcu, &self->mLeftAnkle[0], 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void HorseAttackBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03988318u, &mHead[4]);
    botw::abi::call<void>(0x03988318u, &mLeftAnkle[4]);
    botw::abi::call<void>(0x03988318u, &mRightAnkle[4]);
    botw::abi::call<void>(0x03988318u, &mAttackBone[4]);
    const auto* actor = reinterpret_cast<const HorsePhysicsActorView*>(static_cast<void*>(mActor));
    const u32 body_key = botw::abi::call<u32>(0x02c1960cu);
    const u32 body = botw::abi::call<u32>(0x034bcbbcu, actor->mPhysics.raw(), body_key);
    if (body == 0u)
        return;
    if (*mRemoveBodyOnLeave != 0) {
        botw::abi::call<void>(0x034a9b38u, body);
        return;
    }
    const u32 shape = botw::abi::call<u32>(0x034a9a10u, body, &mAttackBodyName);
    if (shape != 0u)
        botw::abi::call<void>(0x03485f68u, shape);
#endif
}

#if BOTW_GUEST_LAYOUT
HorseAttackBehavior::AttackSetting HorseAttackBehavior::findAttack_(const HorseInfo& info) const {
    static constexpr u32 kAttackEvent = 3u;
    static constexpr u32 kTrampleEvent = 71u;
    static constexpr u32 kIsActive = 0x03716640u;
    static constexpr u32 kIsActiveNow = 0x037165dcu;
    static constexpr u32 kHorseParams = 51u;

    auto* as_list = detail::ptrOf(actorView(mActor)->mASList);
    if (isPlayingAnimation(as_list, HorseAnimation::kKickBack) &&
        isEventActive(as_list, kAttackEvent, kIsActive)) {
        return {Attack::KickBack, 1.0f, 0};
    }
    if (isPlayingAnimation(as_list, HorseAnimation::kAttackFront) &&
        isEventActive(as_list, kAttackEvent, kIsActive)) {
        return {Attack::Charge, 1.0f, -1};
    }
    if (isEventActive(as_list, kTrampleEvent, kIsActiveNow))
        return {Attack::Trample, 0.0f, 0};

    const auto* params = getParams<ksys::res::GParamListObjectHorse>(mActor, kHorseParams);
    if (params == nullptr)
        return {};
    f32 power_scale = 0.0f;
    switch (info.getGear()) {
    case 2:
        power_scale = params->mAttackPowerMultiplierGear2.mValue;
        break;
    case 3:
        power_scale = params->mAttackPowerMultiplierGear3.mValue;
        break;
    case 4:
        power_scale = params->mAttackPowerMultiplierGearTop.mValue;
        break;
    default:
        break;
    }
    if (!(power_scale > 0.0f))
        return {};
    return {Attack::Charge, power_scale, -1};
}

void HorseAttackBehavior::startAttack_(const AttackSetting& setting, HorseInfo* info,
                                       const ModelView* model) {
    static constexpr u32 kAttackParams = 8u;

    auto* attack = botw::abi::call<void*>(0x02c199c0u, detail::ptrOf(mActor));
    const auto* params = getParams<ksys::res::GParamListObjectAttack>(mActor, kAttackParams);
    const s32 base_power = params->mPower.mValue;
    const s32 power = toInt(static_cast<f32>(base_power) * setting.mPowerScale);
    botw::abi::call<void>(
        0x02c14f90u, attack, 0x2000u, 0x01004004u, power, static_cast<s32>(params->mImpulse.mValue),
        static_cast<s32>(params->mGuardBreakPower.mValue), 1u, setting.mHitCount, 0u, 1u, -1, 0.0f);

    findBone(mHead, model, sead::SafeString::fromGuestAddr(0x1017cf4cu));
    findBone(mLeftAnkle, model, sead::SafeString::fromGuestAddr(0x1017cf3cu));
    findBone(mRightAnkle, model, sead::SafeString::fromGuestAddr(0x1017cf44u));
    const auto* attack_bone_name =
        botw::abi::call<const sead::SafeString*>(0x0331d954u, &info->mAttackType);
    attack_bone_name->callAssureTermination();
    findBone(mAttackBone, model, sead::SafeString(attack_bone_name->cstr()));
}

void HorseAttackBehavior::enableAttackBody_(void* body_set, Attack attack,
                                            const HorseInfo& info) const {
    static constexpr u32 kTrampleLayer = 48u;

    const auto& bodies = static_cast<const BodySetView*>(body_set)->mBodies;
    const u32 animal_type = static_cast<u8>(info.mAttackType);
    const s32 count = bodies.size();
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::NoInitTag{});
    for (s32 i = 0; i < count; ++i) {
        const auto get_body = [&bodies, i] {
            return static_cast<u32>(i) < static_cast<u32>(bodies.size()) ? bodies.at(i) : nullptr;
        };
        botw::abi::call<void>(0x03485b3cu, get_body(), name.ptr());
        if (!name->isEqual(mAttackBodyName))
            continue;

        botw::GuestLocal<be<u32>> layer(kTrampleLayer);
        if (attack != Attack::Trample) {
            if (animal_type == 1u || animal_type == 3u)
                *layer = 39u;
            else if (animal_type == 2u)
                *layer = 40u;
        }
        botw::abi::call<void>(0x03487360u, get_body(), layer.ptr());
        botw::abi::call<void>(0x03485e4cu, get_body());
        return;
    }
}
#endif

void HorseAttackBehavior::calc() {
#if BOTW_GUEST_LAYOUT
    auto* info =
        detail::vcallAt<HorseInfo*>(detail::ptrOf(mActor), ActorView::kVtableOffset, 0x41c);
    const auto* model = info != nullptr ? detail::ptrOf(actorView(mActor)->mModel) : nullptr;
    void* body_set = nullptr;
    if (model != nullptr) {
        const auto* actor = physicsActorView(mActor);
        const auto* set_name = botw::abi::call<const void*>(0x02c1960cu);
        body_set = botw::abi::call<void*>(0x034bcbbcu, detail::ptrOf(actor->mPhysics), set_name);
    }
    if (body_set == nullptr) {
        mAttack = Attack::None;
        return;
    }

    const auto setting = findAttack_(*info);
    if (setting.mAttack == Attack::None) {
        if (mAttack != Attack::None) {
            mAttack = Attack::None;
            disableBodies(body_set);
        }
        return;
    }

    if (mAttack == Attack::None)
        startAttack_(setting, info, model);
    if (mAttack != setting.mAttack)
        enableAttackBody_(body_set, setting.mAttack, *info);
    mAttack = setting.mAttack;

    switch (setting.mAttack) {
    case Attack::KickBack:
        if (getKey(mLeftAnkle).isValid() && getKey(mRightAnkle).isValid()) {
            const auto left = getBonePosition(model, getKey(mLeftAnkle));
            const auto right = getBonePosition(model, getKey(mRightAnkle));
            moveBodies(body_set, {(left.x + right.x) * 0.5f, (left.y + right.y) * 0.5f,
                                  (left.z + right.z) * 0.5f});
        }
        break;
    case Attack::Trample:
        if (getKey(mAttackBone).isValid())
            moveBodies(body_set, getBonePosition(model, getKey(mAttackBone)));
        break;
    case Attack::Charge:
        if (getKey(mHead).isValid()) {
            auto position = getBonePosition(model, getKey(mHead));
            position.y = position.y + *mChargeAttackOffsetY_s;
            moveBodies(body_set, position);
        }
        break;
    default:
        break;
    }
#endif
}

void HorseAttackBehavior::enter() { mAttack = Attack::None; }

BOTW_EXPORT(0x029c1820, &HorseAttackBehavior::enter);

BOTW_EXPORT(0x029c17a0, &HorseAttackBehavior::destroy);
BOTW_EXPORT(0x029c182c, &HorseAttackBehavior::calc);
BOTW_EXPORT(0x029c2350, &HorseAttackBehavior::leave);

} // namespace uking::behavior
