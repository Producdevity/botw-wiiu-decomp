#include "Game/Actor/AI/aiGolemNoticeWorry.h"

namespace uking::ai {

bool GolemNoticeWorry::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c274u, 0x1048c270u, 0x101028f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101028e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101028d8u>>(type);
}

void GolemNoticeWorry::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0265c7fc, &GolemNoticeWorry::loadParams_);
BOTW_EXPORT(0x0265bf94, (&constructAiZero<GolemNoticeWorry, kAiCtor, 0x10102990u>));
BOTW_EXPORT(0x0265c020, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0265cfd8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265d014, &aiPostLeave);
BOTW_EXPORT(0x0265d020, &GolemNoticeWorry::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
