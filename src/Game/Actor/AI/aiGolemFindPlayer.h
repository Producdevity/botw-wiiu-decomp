// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolemFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x9c]{};
    gptr<const be<f32>> mSearchExplosiveDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemFindPlayer, mSearchExplosiveDist_s, 0xbc);
    }
};
BOTW_CHECK_SIZE(GolemFindPlayer, 0xc0);

} // namespace uking::ai
