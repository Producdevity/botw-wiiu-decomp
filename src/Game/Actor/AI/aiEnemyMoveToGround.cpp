// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyMoveToGround.h"

namespace uking::ai {

void EnemyMoveToGround::loadParams_() {
    getStaticParam(&mRetryTime_s, "RetryTime");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mSearchRadius_s, "SearchRadius");
}

bool EnemyMoveToGround::init_(sead::Heap* heap) { return true; }

void EnemyMoveToGround::leave_() {}

bool EnemyMoveToGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd5cu, 0x1048bd60u, 0x100ecfa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ecf98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ecf88u>>(type);
}

BOTW_EXPORT(0x025be804, &EnemyMoveToGround::loadParams_);

BOTW_EXPORT(0x025bde34, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025bde88, &EnemyMoveToGround::init_);
BOTW_EXPORT(0x025be800, &EnemyMoveToGround::leave_);
BOTW_EXPORT(0x025bec40, &EnemyMoveToGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
