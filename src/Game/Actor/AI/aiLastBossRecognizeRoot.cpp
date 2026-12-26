// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossRecognizeRoot.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void LastBossRecognizeRoot::loadParams_() {
    getStaticParam(&mAttackNum_s, "AttackNum");
    getStaticParam(&mAttackRandNum_s, "AttackRandNum");
    getStaticParam(&mWarpStartDist_s, "WarpStartDist");
    getStaticParam(&mForceWarpRetryDist_s, "ForceWarpRetryDist");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
}

bool LastBossRecognizeRoot::init_(sead::Heap* heap) { return true; }

void LastBossRecognizeRoot::leave_() {}

bool LastBossRecognizeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8d4u, 0x1048c8d8u, 0x1011d11cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d10cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d0fcu>>(type);
}

void LastBossRecognizeRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kIsRecognized = 0x02000000u;
    auto* actor = actor::actorView(mActor);
    if (actor == nullptr)
        return;
    mAttackCount = 0;
    if (const auto* attack_num = detail::ptrOf(mAttackNum_s)) {
        const auto rand_num = static_cast<u32>(*mAttackRandNum_s);
        mMaxAttackCount = static_cast<s32>(actor::globalRandom()->getU32(rand_num + 1) +
                                           static_cast<u32>(static_cast<s32>(*attack_num)));
    } else {
        mMaxAttackCount = 1;
    }
    if ((actor->mFlags & kIsRecognized) == 0u)
        botw::abi::call<void>(0x0271d73cu, this);
    else if (detail::vcallAt<u32>(this, 0x0c, 0x11c) == 0u)
        botw::abi::call<void>(0x0271d5d8u, this);
    else
        detail::vcallAt<void>(this, 0x0c, 0x144);
    actor->mFlags = actor->mFlags | kIsRecognized;
}

BOTW_EXPORT(0x0271dcc4, &LastBossRecognizeRoot::loadParams_);

BOTW_EXPORT(0x0271d534, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271d588, &LastBossRecognizeRoot::init_);
BOTW_EXPORT(0x0271dcc0, &LastBossRecognizeRoot::leave_);
BOTW_EXPORT(0x0271eb1c, &LastBossRecognizeRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0271d7f0, &LastBossRecognizeRoot::enter_);

} // namespace uking::ai
