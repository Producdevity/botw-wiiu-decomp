// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossNormalWarpRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LastBossNormalWarpRoot::loadParams_() {
    getStaticParam(&mIsKeepDisableDraw_s, "IsKeepDisableDraw");
    getStaticParam(&mSleepPartsActorName_s, "SleepPartsActorName");
    getDynamicParam(&mIsReturnHome_d, "IsReturnHome");
    getDynamicParam(&mIsForceWarp_d, "IsForceWarp");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossNormalWarpRoot::init_(sead::Heap* heap) { return true; }

bool LastBossNormalWarpRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8c4u, 0x1048c8c8u, 0x1011cc28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011cc18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011cc08u>>(type);
}

bool LastBossNormalWarpRoot::isChangeable() const { return false; }

BOTW_EXPORT(0x0271ba3c, &LastBossNormalWarpRoot::loadParams_);

BOTW_EXPORT(0x0271b528, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271b57c, &LastBossNormalWarpRoot::init_);
BOTW_EXPORT(0x0271cda8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0271cdf0, &LastBossNormalWarpRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0271ceac, &LastBossNormalWarpRoot::isChangeable);

} // namespace uking::ai
