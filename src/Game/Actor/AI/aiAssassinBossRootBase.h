// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossRootBase : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<s32>> mRockBallDamage_s{};
    gptr<const be<f32>> mChangeModeLifeRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mRockBallDamage_s, 0x130);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mChangeModeLifeRatio_s, 0x134);
    }
};
BOTW_CHECK_SIZE(AssassinBossRootBase, 0x138);

} // namespace uking::ai
