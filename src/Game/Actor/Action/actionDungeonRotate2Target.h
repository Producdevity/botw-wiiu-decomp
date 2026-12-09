// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonRotate2Target : public ksys::act::ai::Action {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<s32>> mDgnRotDir_s{};
    gptr<const be<f32>> mRotSpAccel_s{};
    gptr<const be<f32>> mRotSpSlowDown_s{};
    gptr<const be<f32>> mRotSpSlowDownTh_s{};
    gptr<const be<f32>> mMinRotSp_s{};
    gptr<const be<f32>> mRotReverseSlowDown_s{};
    gptr<be<f32>> mTargetRad_a{};
    gptr<be<f32>> mTargetRadMax_a{};
    gptr<be<f32>> mTargetRadMin_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mDgnRotDir_s, 0x80);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mRotSpAccel_s, 0x84);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mRotSpSlowDown_s, 0x88);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mRotSpSlowDownTh_s, 0x8c);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mMinRotSp_s, 0x90);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mRotReverseSlowDown_s, 0x94);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mTargetRad_a, 0x98);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mTargetRadMax_a, 0x9c);
        BOTW_CHECK_OFFSET(DungeonRotate2Target, mTargetRadMin_a, 0xa0);
    }
};
BOTW_CHECK_SIZE(DungeonRotate2Target, 0xa4);

} // namespace uking::action
