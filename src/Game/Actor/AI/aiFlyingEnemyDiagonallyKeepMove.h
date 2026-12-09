// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FlyingEnemyDiagonallyKeepMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<f32>> mDiagAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingEnemyDiagonallyKeepMove, mDiagAngle_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(FlyingEnemyDiagonallyKeepMove, 0x60);

} // namespace uking::ai
