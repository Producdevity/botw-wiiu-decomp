// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::ai {

class EnemyRandomRepeatSideStep : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);

  protected:
    s8 getRandomRepeatNum() const;

    gptr<const be<s32>> mMinRepeatNum_s{};
    gptr<const be<s32>> mMaxRepeatNum_s{};
    gptr<const be<f32>> mStepDist_s{};
    gptr<const be<f32>> mStepAngle_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    s8 mRepeatNum{};
    u8 mPad41[0x3]{};
    be<f32> mStepTime{};
    be<f32> mPrevStepTime{};
    be<f32> mStepTimeRate{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mMinRepeatNum_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mMaxRepeatNum_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mStepDist_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mStepAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mWeaponIdx_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mBaseDist_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mOutDist_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mRepeatNum, 0x40);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mStepTime, 0x44);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mPrevStepTime, 0x48);
        BOTW_CHECK_OFFSET(EnemyRandomRepeatSideStep, mStepTimeRate, 0x4c);
    }
};
BOTW_CHECK_SIZE(EnemyRandomRepeatSideStep, 0x50);

} // namespace uking::ai
