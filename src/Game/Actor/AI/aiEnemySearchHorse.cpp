// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySearchHorse.h"

namespace uking::ai {

bool EnemySearchHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be2cu, 0x1048be30u, 0x100f1ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f1b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f1b88u>>(type);
}

bool EnemySearchHorse::init_(sead::Heap* heap) { return true; }

void EnemySearchHorse::leave_() {}

void EnemySearchHorse::loadParams_() {
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchDist_s, "SearchDist");
    getStaticParam(&mRideRadius_s, "RideRadius");
    getStaticParam(&mNoWeaponRiding_s, "NoWeaponRiding");
}

BOTW_EXPORT(0x025f0130, &EnemySearchHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025ee260, &EnemySearchHorse::init_);
BOTW_EXPORT(0x025efa7c, &EnemySearchHorse::leave_);
BOTW_EXPORT(0x025efa80, &EnemySearchHorse::loadParams_);

} // namespace uking::ai
