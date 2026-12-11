#include "Game/Actor/AI/aiHorseRideMoveTo.h"

namespace uking::ai {

bool HorseRideMoveTo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c63cu, 0x1048c640u, 0x10111c14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10111c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10111bf4u>>(type);
}

void HorseRideMoveTo::loadParams_() {
    getStaticParam(&mUpperBodyASSlot_s, "UpperBodyASSlot");
    getStaticParam(&mLowerBodyASSlot_s, "LowerBodyASSlot");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x026c6938, &HorseRideMoveTo::loadParams_);
BOTW_EXPORT(0x026c717c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c71b8, &aiPostLeave);
BOTW_EXPORT(0x026c71c8, &HorseRideMoveTo::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
