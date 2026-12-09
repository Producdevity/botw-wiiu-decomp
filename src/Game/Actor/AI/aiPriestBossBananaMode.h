// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossBananaMode : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<s32>> mHealAmount_s{};
    gptr<const be<f32>> mTimeUpFrames_s{};
    gptr<be<bool>> mReturnFromBananaMode_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mHealAmount_s, 0x50);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mTimeUpFrames_s, 0x54);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mReturnFromBananaMode_a, 0x58);
    }
};
BOTW_CHECK_SIZE(PriestBossBananaMode, 0x5c);

} // namespace uking::ai
