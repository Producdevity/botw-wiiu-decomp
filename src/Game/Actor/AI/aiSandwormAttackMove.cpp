// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormAttackMove.h"

namespace uking::ai {

bool SandwormAttackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d824u, 0x1048d820u, 0x1014c598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014c560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014c550u>>(type);
}

bool SandwormAttackMove::init_(sead::Heap* heap) { return true; }

void SandwormAttackMove::loadParams_() {
    getStaticParam(&mSecessionDist_s, "SecessionDist");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mDamageAngle_s, "DamageAngle");
    getStaticParam(&mLostDist_s, "LostDist");
    getStaticParam(&mDamageBaseNode_s, "DamageBaseNode");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0287d93c, &SandwormAttackMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0287c550, &SandwormAttackMove::init_);
BOTW_EXPORT(0x0287cbcc, &SandwormAttackMove::loadParams_);

} // namespace uking::ai
