// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossLswordAttackRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mHighSlashRate_s{};
    gptr<const be<s32>> mWhirlSlashRate_s{};
    gptr<const be<s32>> mFireBallRate_s{};
    gptr<const be<s32>> mCrossSlashRate_s{};
    gptr<const be<s32>> mTornadoAttackRate_s{};
    gptr<const be<f32>> mChemicalPlusHPRate_s{};
    gptr<const be<f32>> mIsFarDist_s{};
    gptr<const be<f32>> mPatternShiftFirstLifeRate_s{};
    gptr<const be<f32>> mReturnWaitCount_s{};
    gptr<const be<f32>> mForceApproachCount_s{};
    gptr<be<bool>> mIsAttackPatternFixed_d{};
    gptr<be<bool>> mIsCancelAttack_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mHighSlashRate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mWhirlSlashRate_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mFireBallRate_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mCrossSlashRate_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mTornadoAttackRate_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mChemicalPlusHPRate_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mIsFarDist_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mPatternShiftFirstLifeRate_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mReturnWaitCount_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mForceApproachCount_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mIsAttackPatternFixed_d, 0x48);
        BOTW_CHECK_OFFSET(SiteBossLswordAttackRoot, mIsCancelAttack_d, 0x4c);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordAttackRoot, 0x50);

} // namespace uking::ai
