// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossFlyWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mDamageCounter_s{};
    gptr<const be<f32>> mAmplitude_s{};
    gptr<const be<f32>> mTime_s{};
    gptr<const be<f32>> mMoveRate_s{};
    gptr<const be<f32>> mEndTime_s{};
    gptr<const be<f32>> mEndTimeRandRange_s{};
    gptr<const be<f32>> mBaseYOffset_s{};
    gptr<const be<bool>> mIsChemicalOff_s{};
    sead::SafeString mWaitAS_s{};
    gptr<be<bool>> mIsResetEndTime_d{};
    be<f32> mWaveTimer3c{};
    be<f32> mWaveTimerInit40{};
    be<f32> mWaveElapsed44{};
    be<f32> mEndTimer48{};
    be<f32> mEndTimerInit4c{};
    be<f32> mEndElapsed50{};
    be<f32> mBaseY54{};
    be<f32> mHalf58{};
    be<u32> mCounter5c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossFlyWait, mDamageCounter_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mAmplitude_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mTime_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mMoveRate_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mEndTime_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mEndTimeRandRange_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mBaseYOffset_s, 0x28);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mIsChemicalOff_s, 0x2c);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mWaitAS_s, 0x30);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mIsResetEndTime_d, 0x38);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mWaveTimer3c, 0x3c);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mWaveTimerInit40, 0x40);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mWaveElapsed44, 0x44);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mEndTimer48, 0x48);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mEndTimerInit4c, 0x4c);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mEndElapsed50, 0x50);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mBaseY54, 0x54);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mHalf58, 0x58);
        BOTW_CHECK_OFFSET(LastBossFlyWait, mCounter5c, 0x5c);
    }
};
BOTW_CHECK_SIZE(LastBossFlyWait, 0x60);

} // namespace uking::action
