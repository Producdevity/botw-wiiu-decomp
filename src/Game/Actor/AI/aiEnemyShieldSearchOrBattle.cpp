// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyShieldSearchOrBattle.h"

namespace uking::ai {

bool EnemyShieldSearchOrBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be3cu, 0x1048be40u, 0x100f2194u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f2184u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f2174u>>(type);
}

bool EnemyShieldSearchOrBattle::init_(sead::Heap* heap) { return true; }

void EnemyShieldSearchOrBattle::leave_() {}

void EnemyShieldSearchOrBattle::loadParams_() {
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mNoShieldTargetNearDist_s, "NoShieldTargetNearDist");
    getStaticParam(&mShieldReachDist_s, "ShieldReachDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mNoShieldEquipWpIdx_s, "NoShieldEquipWpIdx");
}

BOTW_EXPORT(0x025f36f4, &EnemyShieldSearchOrBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025f204c, &EnemyShieldSearchOrBattle::init_);
BOTW_EXPORT(0x025f2dfc, &EnemyShieldSearchOrBattle::leave_);
BOTW_EXPORT(0x025f2e00, &EnemyShieldSearchOrBattle::loadParams_);

} // namespace uking::ai
