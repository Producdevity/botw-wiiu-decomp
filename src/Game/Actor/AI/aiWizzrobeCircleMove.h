// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WizzrobeCircleMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<f32>> mFinRadius_s{};
    gptr<const be<f32>> mRadiusTimer_s{};
    gptr<const be<f32>> mEndTimer_s{};
    gptr<const be<bool>> mIsAttCentral_s{};
    u8 mIsEndTimerMode{};
    u8 mPad4d[0x3]{};
    be<f32> mTimer{};
    be<f32> mTimerMax{};
    be<f32> mTimerState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mFinRadius_s, 0x3c);
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mRadiusTimer_s, 0x40);
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mEndTimer_s, 0x44);
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mIsAttCentral_s, 0x48);
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mIsEndTimerMode, 0x4c);
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mTimer, 0x50);
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mTimerMax, 0x54);
        BOTW_CHECK_OFFSET(WizzrobeCircleMove, mTimerState, 0x58);
    }
};
BOTW_CHECK_SIZE(WizzrobeCircleMove, 0x5c);

} // namespace uking::ai
