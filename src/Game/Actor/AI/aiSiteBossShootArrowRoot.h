// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossShootArrowRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mChildDeviceMax_s{};
    gptr<const be<s32>> mChildDeviceSupplyNum_s{};
    gptr<const be<s32>> mChildDeviceSupplyInterval_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mArrowRainBaseDamage_s{};
    gptr<const be<s32>> mArrowRainAddDamage_s{};
    gptr<const be<s32>> mAvoidCountMax_s{};
    gptr<const be<s32>> mSeqAvoidRate_s{};
    gptr<const be<s32>> mUpDownAvoidRate_s{};
    gptr<const be<f32>> mPatternShiftFirstLifeRate_s{};
    gptr<const be<f32>> mPatternShiftSecondLifeRate_s{};
    gptr<const be<f32>> mPatternShiftThirdLifeRate_s{};
    gptr<const be<f32>> mCancelCreateTornadoHeight_s{};
    gptr<const be<f32>> mAvoidAngle_s{};
    gptr<const be<f32>> mAvoidLifeRate_s{};
    gptr<const be<f32>> mAvoidDist_s{};
    gptr<const be<f32>> mAvoidDistRand_s{};
    gptr<const be<f32>> mAvoidWaitCount_s{};
    gptr<const be<f32>> mAvoidWaitCountRand_s{};
    gptr<const be<f32>> mTornadoCreateHeight_s{};
    sead::SafeString mNoWaitWarpAttackKey_s{};
    gptr<const sead::Vector3f> mChaseDist_s{};
    gptr<const sead::Vector3f> mChaseDistOffset_s{};
    gptr<be<bool>> mIsAttackPatternFixed_d{};
    gptr<be<bool>> mIsCancelAttack_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mChildDeviceMax_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mChildDeviceSupplyNum_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mChildDeviceSupplyInterval_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAtMinDamage_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mArrowRainBaseDamage_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mArrowRainAddDamage_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAvoidCountMax_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mSeqAvoidRate_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mUpDownAvoidRate_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mPatternShiftFirstLifeRate_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mPatternShiftSecondLifeRate_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mPatternShiftThirdLifeRate_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mCancelCreateTornadoHeight_s, 0x50);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAvoidAngle_s, 0x54);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAvoidLifeRate_s, 0x58);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAvoidDist_s, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAvoidDistRand_s, 0x60);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAvoidWaitCount_s, 0x64);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mAvoidWaitCountRand_s, 0x68);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mTornadoCreateHeight_s, 0x6c);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mNoWaitWarpAttackKey_s, 0x70);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mChaseDist_s, 0x78);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mChaseDistOffset_s, 0x7c);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mIsAttackPatternFixed_d, 0x80);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mIsCancelAttack_d, 0x84);
        BOTW_CHECK_OFFSET(SiteBossShootArrowRoot, mTargetPos_d, 0x88);
    }
};
BOTW_CHECK_SIZE(SiteBossShootArrowRoot, 0x8c);

} // namespace uking::ai
