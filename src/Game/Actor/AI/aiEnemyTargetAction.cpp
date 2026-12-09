// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyTargetAction.h"

namespace uking::ai {

void EnemyTargetAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mActionDist_s, "ActionDist");
    getStaticParam(&mActionDir_s, "ActionDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyTargetAction::init_(sead::Heap* heap) { return true; }

void EnemyTargetAction::leave_() {}

bool EnemyTargetAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc6cu, 0x1048bc68u, 0x100f2ef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f2ee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f2ed8u>>(type);
}

BOTW_EXPORT(0x025f81d8, &EnemyTargetAction::loadParams_);

BOTW_EXPORT(0x025f7c20, &EnemyTargetAction::init_);
BOTW_EXPORT(0x025f81d4, &EnemyTargetAction::leave_);
BOTW_EXPORT(0x025f8b64, &EnemyTargetAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025f8c24, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
