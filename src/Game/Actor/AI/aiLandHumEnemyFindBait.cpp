// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyFindBait.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LandHumEnemyFindBait::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mRepathTime_s, "RepathTime");
    getDynamicParam(&mTargetBait_d, "TargetBait");
    getDynamicParam(&mIsNotice_d, "IsNotice");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mIsValidForceNeck_s, "IsValidForceNeck");
}

bool LandHumEnemyFindBait::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool LandHumEnemyFindBait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c838u, 0x1048c834u, 0x10119400u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x101193f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101193e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101193d0u>>(type);
}

BOTW_EXPORT(0x026f4aa4, &LandHumEnemyFindBait::loadParams_);

BOTW_EXPORT(0x026f3510, &LandHumEnemyFindBait::isChangeable);
BOTW_EXPORT(0x026f64b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f6500, &LandHumEnemyFindBait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
