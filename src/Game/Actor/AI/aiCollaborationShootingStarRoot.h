// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CollaborationShootingStarRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::SafeString> mStarIdPtr20{};
    be<u32> mStarIdHash24{};
    sead::SafeString mStarIdStr28{};
    u8 mEffectHandle[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CollaborationShootingStarRoot, mStarIdPtr20, 0x20);
        BOTW_CHECK_OFFSET(CollaborationShootingStarRoot, mStarIdHash24, 0x24);
        BOTW_CHECK_OFFSET(CollaborationShootingStarRoot, mStarIdStr28, 0x28);
        BOTW_CHECK_OFFSET(CollaborationShootingStarRoot, mEffectHandle, 0x30);
    }
};
BOTW_CHECK_SIZE(CollaborationShootingStarRoot, 0x40);

} // namespace uking::ai
