// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossShootArrowRoot.h"

namespace uking::ai {

bool SiteBossShootArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db54u, 0x1048db50u, 0x10158430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10158420u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10158410u>>(type);
}

void SiteBossShootArrowRoot::leave_() {}

void SiteBossShootArrowRoot::loadParams_() {
    getStaticParam(&mChildDeviceMax_s, "ChildDeviceMax");
    getStaticParam(&mChildDeviceSupplyNum_s, "ChildDeviceSupplyNum");
    getStaticParam(&mChildDeviceSupplyInterval_s, "ChildDeviceSupplyInterval");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mArrowRainBaseDamage_s, "ArrowRainBaseDamage");
    getStaticParam(&mArrowRainAddDamage_s, "ArrowRainAddDamage");
    getStaticParam(&mAvoidCountMax_s, "AvoidCountMax");
    getStaticParam(&mSeqAvoidRate_s, "SeqAvoidRate");
    getStaticParam(&mUpDownAvoidRate_s, "UpDownAvoidRate");
    getStaticParam(&mPatternShiftFirstLifeRate_s, "PatternShiftFirstLifeRate");
    getStaticParam(&mPatternShiftSecondLifeRate_s, "PatternShiftSecondLifeRate");
    getStaticParam(&mPatternShiftThirdLifeRate_s, "PatternShiftThirdLifeRate");
    getStaticParam(&mCancelCreateTornadoHeight_s, "CancelCreateTornadoHeight");
    getStaticParam(&mAvoidAngle_s, "AvoidAngle");
    getStaticParam(&mAvoidLifeRate_s, "AvoidLifeRate");
    getStaticParam(&mAvoidDist_s, "AvoidDist");
    getStaticParam(&mAvoidDistRand_s, "AvoidDistRand");
    getStaticParam(&mAvoidWaitCount_s, "AvoidWaitCount");
    getStaticParam(&mAvoidWaitCountRand_s, "AvoidWaitCountRand");
    getStaticParam(&mTornadoCreateHeight_s, "TornadoCreateHeight");
    getStaticParam(&mNoWaitWarpAttackKey_s, "NoWaitWarpAttackKey");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028caabc, &SiteBossShootArrowRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028c9978, &SiteBossShootArrowRoot::leave_);
BOTW_EXPORT(0x028c997c, &SiteBossShootArrowRoot::loadParams_);

} // namespace uking::ai
