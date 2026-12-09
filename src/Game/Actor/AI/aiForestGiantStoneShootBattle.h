// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantStoneShootBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<s32>> mShootItemRate1_s{};
    gptr<const be<f32>> mForceAttackArea_s{};
    sead::SafeString mShootItemName2_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantStoneShootBattle, mShootItemRate1_s, 0x5c);
        BOTW_CHECK_OFFSET(ForestGiantStoneShootBattle, mForceAttackArea_s, 0x60);
        BOTW_CHECK_OFFSET(ForestGiantStoneShootBattle, mShootItemName2_s, 0x64);
    }
};
BOTW_CHECK_SIZE(ForestGiantStoneShootBattle, 0x6c);

} // namespace uking::ai
