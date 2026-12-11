// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AssassinBossFirstRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();

  protected:
    u8 mPad20[0x114]{};
    gptr<const be<f32>> mChangeModeLifeRatio_s{};
    u8 mPad138[0x7c]{};
    be<u32> mField1b4{};
    u8 mPad1b8[0x10]{};
    u8 mFlag1c8{};
    u8 mFlag1c9{};
    u8 mPad1ca[2]{};
    u8 mFlag1cc{};
    u8 mPad1cd[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossFirstRoot, mChangeModeLifeRatio_s, 0x134);
        BOTW_CHECK_OFFSET(AssassinBossFirstRoot, mField1b4, 0x1b4);
        BOTW_CHECK_OFFSET(AssassinBossFirstRoot, mFlag1c8, 0x1c8);
        BOTW_CHECK_OFFSET(AssassinBossFirstRoot, mFlag1c9, 0x1c9);
        BOTW_CHECK_OFFSET(AssassinBossFirstRoot, mFlag1cc, 0x1cc);
    }
};
BOTW_CHECK_SIZE(AssassinBossFirstRoot, 0x1d0);

} // namespace uking::ai
