// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossFlyWait : public ksys::act::ai::Action {
  public:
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
    }
};
BOTW_CHECK_SIZE(LastBossFlyWait, 0x3c);

} // namespace uking::action
