#include "Game/Actor/AI/aiLynelNavMoveNoStop.h"

namespace uking::ai {

bool LynelNavMoveNoStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb08u, 0x1048cb04u, 0x10122788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10122768u>>(type);
}

void LynelNavMoveNoStop::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02745a48, &LynelNavMoveNoStop::loadParams_);
BOTW_EXPORT(0x027449a4, (&constructAiZero<LynelNavMoveNoStop, kAiCtor, 0x1012287cu>));
BOTW_EXPORT(0x02744a64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02746334, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02746370, &aiPostLeave);
BOTW_EXPORT(0x0274637c, &LynelNavMoveNoStop::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
