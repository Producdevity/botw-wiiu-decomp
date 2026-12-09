// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaitNearTargetAwarenessRange.h"

namespace uking::ai {

bool WaitNearTargetAwarenessRange::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1bcu, 0x1048e1b8u, 0x1016f6e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016f6d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016f6c4u>>(type);
}

bool WaitNearTargetAwarenessRange::init_(sead::Heap* heap) { return true; }

void WaitNearTargetAwarenessRange::leave_() {}

void WaitNearTargetAwarenessRange::loadParams_() {
    getStaticParam(&mAddAwarenessRangeType_s, "AddAwarenessRangeType");
    getStaticParam(&mStartCloseDist_s, "StartCloseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mEndCloseDist_s, "EndCloseDist");
    getStaticParam(&mUseNavMeshRequest_s, "UseNavMeshRequest");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0296885c, &WaitNearTargetAwarenessRange::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0296723c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02967290, &WaitNearTargetAwarenessRange::init_);
BOTW_EXPORT(0x02967d9c, &WaitNearTargetAwarenessRange::leave_);
BOTW_EXPORT(0x02967da0, &WaitNearTargetAwarenessRange::loadParams_);

} // namespace uking::ai
