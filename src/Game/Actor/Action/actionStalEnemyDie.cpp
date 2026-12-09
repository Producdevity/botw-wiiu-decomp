// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyDie.h"

namespace uking::action {

bool StalEnemyDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a910u, 0x1048a914u, 0x100a8460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8440u>>(type);
}

bool StalEnemyDie::init_(sead::Heap* heap) { return true; }

void StalEnemyDie::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mForceDropWeapon_s, "ForceDropWeapon");
    getStaticParam(&mPreDieASName_s, "PreDieASName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mPosBaseRagdollName_s, "PosBaseRagdollName");
    getStaticParam(&mEnableConstraintName_s, "EnableConstraintName");
}

BOTW_EXPORT(0x023f3a7c, &StalEnemyDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f2b24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f2b78, &StalEnemyDie::init_);
BOTW_EXPORT(0x023f3684, &StalEnemyDie::loadParams_);

} // namespace uking::action
