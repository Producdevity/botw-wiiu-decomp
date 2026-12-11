#include "Game/Actor/AI/aiTargetPosLostCheck.h"

namespace uking::ai {

bool TargetPosLostCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df5cu, 0x1048df60u, 0x10168878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168858u>>(type);
}

bool TargetPosLostCheck::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool TargetPosLostCheck::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosLostCheck::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void TargetPosLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0292cc90, &TargetPosLostCheck::loadParams_);
BOTW_EXPORT(0x0292c744, (&constructAiZero<TargetPosLostCheck, kAiCtor, 0x1016890cu>));
BOTW_EXPORT(0x0292c804, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292d390, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292d3cc, &aiPostLeave);
BOTW_EXPORT(0x0292d3d8, &TargetPosLostCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0292d494, &TargetPosLostCheck::isChangeable);
BOTW_EXPORT(0x0292d4d0, &TargetPosLostCheck::isFinished);

BOTW_EXPORT(0x0292d50c, &TargetPosLostCheck::isFailed);

} // namespace uking::ai
