// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelAttackThroughMove.h"

namespace uking::ai {

bool LynelAttackThroughMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cab8u, 0x1048cab4u, 0x10121190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121180u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121170u>>(type);
}

bool LynelAttackThroughMove::init_(sead::Heap* heap) { return true; }

void LynelAttackThroughMove::loadParams_() {
    getStaticParam(&mSideOffsetDirType_s, "SideOffsetDirType");
    getStaticParam(&mCliffFailTime_s, "CliffFailTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSideOffset_s, "SideOffset");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mAcceptableRadius_s, "AcceptableRadius");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0273bbf4, &LynelAttackThroughMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0273a410, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0273a464, &LynelAttackThroughMove::init_);
BOTW_EXPORT(0x0273b340, &LynelAttackThroughMove::loadParams_);

} // namespace uking::ai
