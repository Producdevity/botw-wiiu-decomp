// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyWarnNoticeSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyWarnNoticeSelect::loadParams_() {
    getStaticParam(&mWarnNoticeTime_s, "WarnNoticeTime");
    getStaticParam(&mWarnNoticeTimeRnd_s, "WarnNoticeTimeRnd");
    getStaticParam(&mWarnBlinkTime_s, "WarnBlinkTime");
    getStaticParam(&mLostCounter_s, "LostCounter");
    getStaticParam(&mIsSight_s, "IsSight");
    getStaticParam(&mIsWorry_s, "IsWorry");
    getDynamicParam(&mForceNotice_d, "ForceNotice");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mPenaltyStair2Num_s, "PenaltyStair2Num");
    getStaticParam(&mMaxCountUp_s, "MaxCountUp");
    getStaticParam(&mPenalty_s, "Penalty");
    getStaticParam(&mNoPenaltyNum_s, "NoPenaltyNum");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

bool EnemyWarnNoticeSelect::init_(sead::Heap* heap) { return true; }

bool EnemyWarnNoticeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bec4u, 0x1048bec8u, 0x100f46a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4680u>>(type);
}

bool EnemyWarnNoticeSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyWarnNoticeSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyWarnNoticeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02602164, &EnemyWarnNoticeSelect::loadParams_);

BOTW_EXPORT(0x02600b38, &EnemyWarnNoticeSelect::init_);
BOTW_EXPORT(0x02602fb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02603078, &EnemyWarnNoticeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026031fc, &EnemyWarnNoticeSelect::isChangeable);

BOTW_EXPORT(0x02603134, &EnemyWarnNoticeSelect::isFinished);
BOTW_EXPORT(0x02603198, &EnemyWarnNoticeSelect::isFailed);

} // namespace uking::ai
