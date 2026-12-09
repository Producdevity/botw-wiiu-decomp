// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinMiddleMagicAfter : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);

  protected:
    u8 mStatePad[0xc]{};
    gptr<be<bool>> mIsInterseptAttack_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinMiddleMagicAfter, mIsInterseptAttack_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(AssassinMiddleMagicAfter, 0x30);

} // namespace uking::ai
