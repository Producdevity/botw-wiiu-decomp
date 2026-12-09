// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MagneGrabbedPartsRangeSelector : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool isFailed() const;
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::ai
