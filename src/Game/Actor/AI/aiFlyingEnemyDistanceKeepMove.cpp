// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyingEnemyDistanceKeepMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void FlyingEnemyDistanceKeepMove::loadParams_() {
    getStaticParam(&mLostDistance_s, "LostDistance");
    getStaticParam(&mAngleRange_s, "AngleRange");
    getStaticParam(&mSpaceDistance_s, "SpaceDistance");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mBaseHeight_s, "BaseHeight");
    getStaticParam(&mLowHeight_s, "LowHeight");
    getStaticParam(&mHighHeight_s, "HighHeight");
}

bool FlyingEnemyDistanceKeepMove::init_(sead::Heap* heap) { return true; }

void FlyingEnemyDistanceKeepMove::leave_() {}

bool FlyingEnemyDistanceKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfacu, 0x1048bfb0u, 0x100f77b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f77a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f7798u>>(type);
}

BOTW_EXPORT(0x02618190, &FlyingEnemyDistanceKeepMove::loadParams_);

BOTW_EXPORT(0x0261681c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02616870, &FlyingEnemyDistanceKeepMove::init_);
BOTW_EXPORT(0x0261818c, &FlyingEnemyDistanceKeepMove::leave_);
BOTW_EXPORT(0x02618798, &FlyingEnemyDistanceKeepMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02616778, (&constructAiZero<FlyingEnemyDistanceKeepMove, kAiCtor, 0x100f78f4u>));

} // namespace uking::ai
