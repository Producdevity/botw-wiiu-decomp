// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordIronPileRoot.h"

namespace uking::ai {

bool SiteBossSwordIronPileRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db8cu, 0x1048db88u, 0x1015ac90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015ac80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015ac70u>>(type);
}

void SiteBossSwordIronPileRoot::loadParams_() {
    getStaticParam(&mFallWaitCount_s, "FallWaitCount");
    getStaticParam(&mFallSpeed_s, "FallSpeed");
    getStaticParam(&mSlopeRate_s, "SlopeRate");
    getMapUnitParam(&mAddAtkPower_m, "AddAtkPower");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mActorName_m, "ActorName");
}

BOTW_EXPORT(0x028e291c, &SiteBossSwordIronPileRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028e25f0, &SiteBossSwordIronPileRoot::loadParams_);

} // namespace uking::ai
