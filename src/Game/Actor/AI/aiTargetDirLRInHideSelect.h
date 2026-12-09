// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetDirLRInHideSelect : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(TargetDirLRInHideSelect, 0x20);

} // namespace uking::ai
