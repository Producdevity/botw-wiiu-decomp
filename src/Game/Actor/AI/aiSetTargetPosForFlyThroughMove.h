// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SetTargetPosForFlyThroughMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    gptr<const be<f32>> mTargetPosFixDist_s{};
    gptr<const be<f32>> mThroughDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetTargetPosForFlyThroughMove, mTargetPosFixDist_s, 0x20);
        BOTW_CHECK_OFFSET(SetTargetPosForFlyThroughMove, mThroughDist_s, 0x24);
        BOTW_CHECK_OFFSET(SetTargetPosForFlyThroughMove, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(SetTargetPosForFlyThroughMove, 0x2c);

} // namespace uking::ai
