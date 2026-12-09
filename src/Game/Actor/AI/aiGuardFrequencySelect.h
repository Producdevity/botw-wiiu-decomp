// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardFrequencySelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(GuardFrequencySelect, 0x20);

} // namespace uking::ai
