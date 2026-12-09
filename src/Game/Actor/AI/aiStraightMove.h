// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StraightMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAngleLimit_s{};
    gptr<const be<f32>> mDistanceMax_s{};
    gptr<const be<f32>> mDistanceMin_s{};
    gptr<const be<f32>> mRetryAngleMax_s{};
    gptr<const be<f32>> mRetryAngleMin_s{};
    gptr<const be<bool>> mIsRetryMove_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StraightMove, mAngleLimit_s, 0x20);
        BOTW_CHECK_OFFSET(StraightMove, mDistanceMax_s, 0x24);
        BOTW_CHECK_OFFSET(StraightMove, mDistanceMin_s, 0x28);
        BOTW_CHECK_OFFSET(StraightMove, mRetryAngleMax_s, 0x2c);
        BOTW_CHECK_OFFSET(StraightMove, mRetryAngleMin_s, 0x30);
        BOTW_CHECK_OFFSET(StraightMove, mIsRetryMove_s, 0x34);
    }
};
BOTW_CHECK_SIZE(StraightMove, 0x38);

} // namespace uking::ai
