// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordAttackRoot.h"

namespace uking::ai {

bool SiteBossLswordAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db08u, 0x1048db0cu, 0x1015607cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015606cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015605cu>>(type);
}

void SiteBossLswordAttackRoot::leave_() {}

void SiteBossLswordAttackRoot::loadParams_() {
    getStaticParam(&mHighSlashRate_s, "HighSlashRate");
    getStaticParam(&mWhirlSlashRate_s, "WhirlSlashRate");
    getStaticParam(&mFireBallRate_s, "FireBallRate");
    getStaticParam(&mCrossSlashRate_s, "CrossSlashRate");
    getStaticParam(&mTornadoAttackRate_s, "TornadoAttackRate");
    getStaticParam(&mChemicalPlusHPRate_s, "ChemicalPlusHPRate");
    getStaticParam(&mIsFarDist_s, "IsFarDist");
    getStaticParam(&mPatternShiftFirstLifeRate_s, "PatternShiftFirstLifeRate");
    getStaticParam(&mReturnWaitCount_s, "ReturnWaitCount");
    getStaticParam(&mForceApproachCount_s, "ForceApproachCount");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
}

BOTW_EXPORT(0x028b8afc, &SiteBossLswordAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028b8008, &SiteBossLswordAttackRoot::leave_);
BOTW_EXPORT(0x028b800c, &SiteBossLswordAttackRoot::loadParams_);

} // namespace uking::ai
