// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossGiantReaction : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x30]{};
    u8 mField50{};
    u8 mTailPad[0x3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PriestBossGiantReaction, mField50, 0x50); }
};
BOTW_CHECK_SIZE(PriestBossGiantReaction, 0x54);

} // namespace uking::ai
