// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEarthReleaseAttack.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EarthReleaseAttack::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mUseAfterAction_s, "UseAfterAction");
    getStaticParam(&mEarthReleaseActorName_s, "EarthReleaseActorName");
    getStaticParam(&mEarthReleasePartsName_s, "EarthReleasePartsName");
}

bool EarthReleaseAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbf0u, 0x1048bbf4u, 0x100e7118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e70f8u>>(type);
}

BOTW_EXPORT(0x0258d154, &EarthReleaseAttack::loadParams_);

BOTW_EXPORT(0x0258d5e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258d630, &EarthReleaseAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
