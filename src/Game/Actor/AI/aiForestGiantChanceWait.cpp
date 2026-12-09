// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantChanceWait.h"

namespace uking::ai {

bool ForestGiantChanceWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c000u, 0x1048bffcu, 0x100f8a04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f89f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f89e4u>>(type);
}

bool ForestGiantChanceWait::init_(sead::Heap* heap) { return true; }

void ForestGiantChanceWait::loadParams_() {
    getStaticParam(&mChanceRate_s, "ChanceRate");
    getStaticParam(&mCorrectRate_s, "CorrectRate");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0261f6bc, &ForestGiantChanceWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0261e134, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261e188, &ForestGiantChanceWait::init_);
BOTW_EXPORT(0x0261ed14, &ForestGiantChanceWait::loadParams_);

} // namespace uking::ai
