// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterFloatWait : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mTimeRand_s{};
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    gptr<const be<bool>> mIsEndWhenASFinished_s{};
    sead::SafeString mASName_s{};
    be<f32> mWaitTime{};
    be<f32> mRemainingTime{};
    be<f32> mBlendTime{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterFloatWait, mTime_s, 0x3c);
        BOTW_CHECK_OFFSET(WaterFloatWait, mTimeRand_s, 0x40);
        BOTW_CHECK_OFFSET(WaterFloatWait, mIsIgnoreSameAS_s, 0x44);
        BOTW_CHECK_OFFSET(WaterFloatWait, mIsEndWhenASFinished_s, 0x48);
        BOTW_CHECK_OFFSET(WaterFloatWait, mASName_s, 0x4c);
        BOTW_CHECK_OFFSET(WaterFloatWait, mWaitTime, 0x54);
        BOTW_CHECK_OFFSET(WaterFloatWait, mRemainingTime, 0x58);
        BOTW_CHECK_OFFSET(WaterFloatWait, mBlendTime, 0x5c);
    }
};
BOTW_CHECK_SIZE(WaterFloatWait, 0x60);

} // namespace uking::action
