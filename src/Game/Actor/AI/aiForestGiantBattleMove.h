// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantBattleMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    gptr<const be<f32>> mAttackHeightMin_s{};
    gptr<const be<f32>> mAttackHeightMax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantBattleMove, mAttackHeightMin_s, 0x38);
        BOTW_CHECK_OFFSET(ForestGiantBattleMove, mAttackHeightMax_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(ForestGiantBattleMove, 0x40);

} // namespace uking::ai
