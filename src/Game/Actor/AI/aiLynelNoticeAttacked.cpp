// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelNoticeAttacked.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool LynelNoticeAttacked::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb1cu, 0x1048cb20u, 0x10122f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10122f28u>>(type);
}

bool LynelNoticeAttacked::init_(sead::Heap* heap) { return true; }

void LynelNoticeAttacked::leave_() {}

void LynelNoticeAttacked::loadParams_() {
    getStaticParam(&mRepeatMax_s, "RepeatMax");
    getStaticParam(&mRepeatResetTime_s, "RepeatResetTime");
    getStaticParam(&mForceReturnDistFromHomePos_s, "ForceReturnDistFromHomePos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mLynelNoticeAttackRepeatNum_a, "LynelNoticeAttackRepeatNum");
}

bool LynelNoticeAttacked::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LynelNoticeAttacked::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02748d24, &LynelNoticeAttacked::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02747f3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02747f90, &LynelNoticeAttacked::init_);
BOTW_EXPORT(0x027485d0, &LynelNoticeAttacked::leave_);
BOTW_EXPORT(0x027485d4, &LynelNoticeAttacked::loadParams_);

BOTW_EXPORT(0x02748de0, &LynelNoticeAttacked::isFinished);
BOTW_EXPORT(0x02748e1c, &LynelNoticeAttacked::isFailed);

} // namespace uking::ai
