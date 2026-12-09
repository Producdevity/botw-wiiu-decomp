// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordCreateIronPile.h"

namespace uking::action {

bool SiteBossSwordCreateIronPile::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7e4u, 0x1048a7e0u, 0x100a4ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4ed4u>>(type);
}

void SiteBossSwordCreateIronPile::leave_() {}

void SiteBossSwordCreateIronPile::loadParams_() {
    getStaticParam(&mCreateNum_s, "CreateNum");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mAppearPosDist_s, "AppearPosDist");
    getStaticParam(&mAppearPosHeight_s, "AppearPosHeight");
    getStaticParam(&mCreateWaitTime_s, "CreateWaitTime");
    getStaticParam(&mIgnitionInterval_s, "IgnitionInterval");
    getStaticParam(&mPileScale_s, "PileScale");
    getStaticParam(&mNotCreateRange_s, "NotCreateRange");
    getStaticParam(&mIsRotate_s, "IsRotate");
    getStaticParam(&mIsGuard_s, "IsGuard");
    getStaticParam(&mIsChasePlayer_s, "IsChasePlayer");
    getStaticParam(&mIsRemainBoss_s, "IsRemainBoss");
    getStaticParam(&mWaitAS_s, "WaitAS");
    getStaticParam(&mCreatePileAS_s, "CreatePileAS");
    getStaticParam(&mThunderActorName_s, "ThunderActorName");
    getStaticParam(&mNotCreatePosBase_s, "NotCreatePosBase");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x023df314, &SiteBossSwordCreateIronPile::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023de75c, &SiteBossSwordCreateIronPile::leave_);
BOTW_EXPORT(0x023de760, &SiteBossSwordCreateIronPile::loadParams_);

} // namespace uking::action
