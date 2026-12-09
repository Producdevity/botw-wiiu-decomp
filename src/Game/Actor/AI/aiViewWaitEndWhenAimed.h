// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ViewWaitEndWhenAimed : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();

  protected:
    u8 mStatePad[0x28]{};
    gptr<const be<s32>> mEndTime_s{};
    gptr<const be<f32>> mAimedAngle_s{};
    gptr<const be<f32>> mBowRange_s{};
    sead::SafeString mBoneName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ViewWaitEndWhenAimed, mEndTime_s, 0x48);
        BOTW_CHECK_OFFSET(ViewWaitEndWhenAimed, mAimedAngle_s, 0x4c);
        BOTW_CHECK_OFFSET(ViewWaitEndWhenAimed, mBowRange_s, 0x50);
        BOTW_CHECK_OFFSET(ViewWaitEndWhenAimed, mBoneName_s, 0x54);
    }
};
BOTW_CHECK_SIZE(ViewWaitEndWhenAimed, 0x5c);

} // namespace uking::ai
