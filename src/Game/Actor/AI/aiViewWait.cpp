#include "Game/Actor/AI/aiViewWait.h"

namespace uking::ai {

bool ViewWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1016e3a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016e390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016e380u>>(type);
}

bool ViewWait::isChangeable() const { return forwardChildBool<0x34u>(this); }

void ViewWait::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0295f99c, &ViewWait::loadParams_);
BOTW_EXPORT(0x029606d0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296070c, &aiPostLeave);
BOTW_EXPORT(0x02960718, &ViewWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029607d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02962a10, &ViewWait::isChangeable);

} // namespace uking::ai
