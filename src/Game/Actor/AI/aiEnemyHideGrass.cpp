// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyHideGrass.h"

namespace uking::ai {

bool EnemyHideGrass::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd08u, 0x1048bd0cu, 0x100ebd18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ebd08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ebcf8u>>(type);
}

bool EnemyHideGrass::init_(sead::Heap* heap) { return true; }

void EnemyHideGrass::loadParams_() {
    getStaticParam(&mSightRatio_s, "SightRatio");
    getStaticParam(&mHearingRatio_s, "HearingRatio");
}

BOTW_EXPORT(0x025b5598, &EnemyHideGrass::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025b513c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025b5190, &EnemyHideGrass::init_);
BOTW_EXPORT(0x025b5450, &EnemyHideGrass::loadParams_);

} // namespace uking::ai
