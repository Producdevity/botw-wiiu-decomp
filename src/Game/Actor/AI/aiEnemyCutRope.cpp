// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyCutRope.h"

namespace uking::ai {

bool EnemyCutRope::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc84u, 0x1048bc80u, 0x100e954cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e953cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e952cu>>(type);
}

bool EnemyCutRope::init_(sead::Heap* heap) { return true; }

void EnemyCutRope::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCutDist_s, "CutDist");
    getStaticParam(&mCutAngle_s, "CutAngle");
    getStaticParam(&mCutFlyAttack_s, "CutFlyAttack");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mCommanderID_d, "CommanderID");
}

BOTW_EXPORT(0x025a02a4, &EnemyCutRope::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0259e53c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0259e590, &EnemyCutRope::init_);
BOTW_EXPORT(0x0259f86c, &EnemyCutRope::loadParams_);

} // namespace uking::ai
