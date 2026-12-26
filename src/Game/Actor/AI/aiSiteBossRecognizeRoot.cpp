// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossRecognizeRoot.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void SiteBossRecognizeRoot::loadParams_() {
    botw::abi::call<void>(0x0271dcc4u, this); // uking::ai::LastBossRecognizeRoot::loadParams_
    getStaticParam(&mIgnoreWaprDistMax_s, "IgnoreWaprDistMax");
    getStaticParam(&mIsCheckChildDevice_s, "IsCheckChildDevice");
    getStaticParam(&mIgnoreWarpDistRetFromDamage_s, "IgnoreWarpDistRetFromDamage");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
}

bool SiteBossRecognizeRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0271d588u, this, heap);
}

void SiteBossRecognizeRoot::leave_() { botw::abi::call<void>(0x0271dcc0u, this); }

bool SiteBossRecognizeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db48u, 0x1048db4cu, 0x10157964u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c8d4u, 0x1048c8d8u, 0x10157954u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10157944u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10157934u>>(type);
}

void SiteBossRecognizeRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr uking::actor::RuntimeType kSiteBossType{0x10487aa4u, 0x10487aa0u, 0x101579b4u};
    constexpr u32 kLastBossRecognizeRootEnter = 0x0271d7f0u;
    constexpr s32 kChangeToDamage = 0x144;
    constexpr s32 kSiteBossFlags = 0xf00;
    constexpr u32 kSiteBossFlag_Damaged = 0x8000;
    constexpr u32 kActorFlag_Battle = 0x2000000;
    (void)params;
    const auto* boss =
        uking::actor::dynamicCast<uking::actor::ActorView, kSiteBossType>(detail::ptrOf(mActor));
    if (boss != nullptr && (boss->mFlags & kActorFlag_Battle) != 0u &&
        (detail::readField<u32>(boss, kSiteBossFlags) & kSiteBossFlag_Damaged) != 0u) {
        detail::vcallAt<void>(this, 0x0c, kChangeToDamage);
    } else {
        botw::abi::call<void>(kLastBossRecognizeRootEnter, this);
    }
}

BOTW_EXPORT(0x028c2410, &SiteBossRecognizeRoot::loadParams_);

BOTW_EXPORT(0x028c1b74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0271d534u>);
BOTW_EXPORT(0x028c1bc8, &SiteBossRecognizeRoot::init_);
BOTW_EXPORT(0x028c240c, &SiteBossRecognizeRoot::leave_);
BOTW_EXPORT(0x028c30f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028c3140, &SiteBossRecognizeRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028c1bcc, &SiteBossRecognizeRoot::enter_);

} // namespace uking::ai
