#include "Game/Actor/AI/aiLeaveFromTarget.h"

namespace uking::ai {

bool LeaveFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c998u, 0x1048c994u, 0x1011ed20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011ed10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011ed00u>>(type);
}

void LeaveFromTarget::loadParams_() {
    getStaticParam(&mLeaveDist_s, "LeaveDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0272bd10, &LeaveFromTarget::loadParams_);
BOTW_EXPORT(0x0272b57c, (&constructAiZero<LeaveFromTarget, kAiCtor, 0x1011ed9cu>));
BOTW_EXPORT(0x0272b5ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0272c3d0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0272c40c, &aiPostLeave);
BOTW_EXPORT(0x0272c418, &LeaveFromTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
