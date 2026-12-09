// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DangerAvoidFlagSelect : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(DangerAvoidFlagSelect, 0x20);

} // namespace uking::ai
