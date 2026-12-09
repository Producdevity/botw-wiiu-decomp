// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DistanceLostCheck : public ksys::act::ai::Ai {
  public:
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFinished() const;
};

} // namespace uking::ai
