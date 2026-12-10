// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SpotBgmTrigger : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x4]{};
    sead::SafeString mSound_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SpotBgmTrigger, mSound_m, 0x24); }
};
BOTW_CHECK_SIZE(SpotBgmTrigger, 0x2c);

} // namespace uking::ai
