// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetLastAttacker : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mFlag20{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TargetLastAttacker, mFlag20, 0x20); }
};
BOTW_CHECK_SIZE(TargetLastAttacker, 0x24);

} // namespace uking::ai
