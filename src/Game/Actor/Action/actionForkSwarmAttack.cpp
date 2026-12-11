// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSwarmAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SwarmParamEntryView {
    BOTW_PAD(0x00, 0x2c);
    be<u32> mField2c;
    BOTW_PAD(0x30, 0x0c);
    be<u32> mField3c;
};
BOTW_CHECK_OFFSET(SwarmParamEntryView, mField2c, 0x2c);
BOTW_CHECK_OFFSET(SwarmParamEntryView, mField3c, 0x3c);

struct SwarmParamSubView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mEntryCount;
    gptr<gptr<SwarmParamEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(SwarmParamSubView, mEntryCount, 0x240);
BOTW_CHECK_OFFSET(SwarmParamSubView, mEntries, 0x244);

struct SwarmParamHolderView {
    BOTW_PAD(0x00, 0x78);
    gptr<SwarmParamSubView> mSub;
};
BOTW_CHECK_OFFSET(SwarmParamHolderView, mSub, 0x78);

struct SwarmActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<SwarmParamHolderView> mParamHolder;
};
BOTW_CHECK_OFFSET(SwarmActorView, mParamHolder, 0x39c);

} // namespace

void ForkSwarmAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    if (detail::readGlobal<u32>(0x104879bcu) == 0) {
        detail::writeGlobal<u32>(0x104879bcu, 1u);
        detail::writeGlobal<u32>(0x104879c8u, 0x1005a798u);
    }

    auto* actor = reinterpret_cast<SwarmActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104879c8u)) == 0) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    mHasAttacked = 0;
    botw::abi::call<void>(0x02b601f4u, actor);
    void* sub_actor = botw::abi::call<void*>(0x02c199c0u, actor);

    auto* sub = detail::ptrOf(detail::ptrOf(actor->mParamHolder)->mSub);
    auto* entries1 = detail::ptrOf(sub->mEntries);
    if (static_cast<u32>(sub->mEntryCount) > 8u)
        entries1 += 8;
    auto* entries2 = detail::ptrOf(sub->mEntries);
    if (static_cast<u32>(sub->mEntryCount) > 8u)
        entries2 += 8;

    const u32 attack_type = botw::abi::call<u32>(0x02224cecu, this);
    const u32 param2c = static_cast<u32>(detail::ptrOf(*entries1)->mField2c);
    const u32 param3c = static_cast<u32>(detail::ptrOf(*entries2)->mField3c);
    const f32 val = detail::readGlobal<f32>(0x1005a7acu);
    botw::abi::call<void>(0x02c14f90u, sub_actor, 0x2000u, attack_type, param2c, param3c, 0u, 1u,
                          -1, val, 0u, 1u, -1);
}

bool ForkSwarmAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e38u, 0x10488e3cu, 0x1005a748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a728u>>(type);
}

bool ForkSwarmAttack::init_(sead::Heap* heap) { return true; }

void ForkSwarmAttack::loadParams_() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsAttackOnce_s, "IsAttackOnce");
}

void ForkSwarmAttack::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104879bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02b60288u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x104879bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104879c8u, static_cast<u32>(0x1005a798u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02b60288u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x02224d10, &ForkSwarmAttack::enter_);
BOTW_EXPORT(0x02224f74, &ForkSwarmAttack::leave_);
BOTW_EXPORT(0x02225334, &ForkSwarmAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02224c90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02224ce4, &ForkSwarmAttack::init_);
BOTW_EXPORT(0x02224ff8, &ForkSwarmAttack::loadParams_);

} // namespace uking::action
