// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonRotateApp : public ksys::act::ai::Action {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<s32>> mRotDirType_s{};
    gptr<be<f32>> mDynTargetAng_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateApp, mRotDirType_s, 0x80);
        BOTW_CHECK_OFFSET(DungeonRotateApp, mDynTargetAng_d, 0x84);
    }
};
BOTW_CHECK_SIZE(DungeonRotateApp, 0x88);

} // namespace uking::action
