// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LandHumEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mTerrorIgnoreDist_s, "TerrorIgnoreDist");
    getStaticParam(&mExplosivesSearchDist_s, "ExplosivesSearchDist");
    getStaticParam(&mExplosivesSearchSpeed_s, "ExplosivesSearchSpeed");
    getStaticParam(&mExplosivesSearchAng_s, "ExplosivesSearchAng");
}

bool LandHumEnemyNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void LandHumEnemyNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool LandHumEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b498u, 0x1048b49cu, 0x10119e74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x10119e54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10119e44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10119e34u>>(type);
}

BOTW_EXPORT(0x026fb114, &LandHumEnemyNormal::loadParams_);

BOTW_EXPORT(0x026fb104, &LandHumEnemyNormal::init_);
BOTW_EXPORT(0x026fb110, &LandHumEnemyNormal::leave_);
BOTW_EXPORT(0x026fc2ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026fc304, &LandHumEnemyNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
