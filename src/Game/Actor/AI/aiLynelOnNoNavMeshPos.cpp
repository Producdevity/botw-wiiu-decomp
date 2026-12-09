// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelOnNoNavMeshPos.h"

namespace uking::ai {

bool LynelOnNoNavMeshPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb30u, 0x1048cb2cu, 0x10123318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101232f8u>>(type);
}

bool LynelOnNoNavMeshPos::init_(sead::Heap* heap) { return true; }

void LynelOnNoNavMeshPos::leave_() {}

void LynelOnNoNavMeshPos::loadParams_() {
    getStaticParam(&mJumpTimer_s, "JumpTimer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mHeavySlopeAngle_s, "HeavySlopeAngle");
    getStaticParam(&mNoJumpDist_s, "NoJumpDist");
    getStaticParam(&mHyperJumpDist_s, "HyperJumpDist");
}

BOTW_EXPORT(0x0274a2d8, &LynelOnNoNavMeshPos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0274933c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02749390, &LynelOnNoNavMeshPos::init_);
BOTW_EXPORT(0x02749e58, &LynelOnNoNavMeshPos::leave_);
BOTW_EXPORT(0x02749e5c, &LynelOnNoNavMeshPos::loadParams_);

} // namespace uking::ai
