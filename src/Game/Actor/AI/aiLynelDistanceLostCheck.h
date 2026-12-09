// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LynelDistanceLostCheck : public ksys::act::ai::Ai {
  public:
    bool isFailed() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool isChangeable() const;
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
