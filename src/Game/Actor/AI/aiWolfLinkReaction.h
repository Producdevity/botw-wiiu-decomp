// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WolfLinkReaction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();

  protected:
    u8 mFlag20{};
    u8 mPad21[3]{};
    gptr<void> mField24{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkReaction, mFlag20, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkReaction, mField24, 0x24);
    }
};
BOTW_CHECK_SIZE(WolfLinkReaction, 0x28);

} // namespace uking::ai
