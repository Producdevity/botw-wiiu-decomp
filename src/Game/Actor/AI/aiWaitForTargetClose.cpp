// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaitForTargetClose.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WaitForTargetClose::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mFailRange_s, "FailRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool WaitForTargetClose::init_(sead::Heap* heap) { return true; }

void WaitForTargetClose::leave_() {}

bool WaitForTargetClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1a0u, 0x1048e1a4u, 0x1016f2dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016f2ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016f2bcu>>(type);
}

BOTW_EXPORT(0x02965930, &WaitForTargetClose::loadParams_);

BOTW_EXPORT(0x029653d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02965424, &WaitForTargetClose::init_);
BOTW_EXPORT(0x0296592c, &WaitForTargetClose::leave_);
BOTW_EXPORT(0x02966098, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029660e0, &WaitForTargetClose::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
