// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetNPCTypeSelector : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
    bool isChangeable() const;
};
BOTW_CHECK_SIZE(TargetNPCTypeSelector, 0x20);

} // namespace uking::ai
