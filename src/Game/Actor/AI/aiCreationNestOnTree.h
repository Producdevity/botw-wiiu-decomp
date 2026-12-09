// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CreationNestOnTree : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x48]{};
    gptr<const be<s32>> mActorNum_s{};
    gptr<const be<f32>> mTargetEscapedRadius_s{};
    gptr<const be<bool>> mIsRemainNum_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreationNestOnTree, mActorNum_s, 0x68);
        BOTW_CHECK_OFFSET(CreationNestOnTree, mTargetEscapedRadius_s, 0x6c);
        BOTW_CHECK_OFFSET(CreationNestOnTree, mIsRemainNum_s, 0x70);
    }
};
BOTW_CHECK_SIZE(CreationNestOnTree, 0x74);

} // namespace uking::ai
