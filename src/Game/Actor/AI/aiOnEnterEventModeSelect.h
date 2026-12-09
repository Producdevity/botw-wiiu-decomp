// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class OnEnterEventModeSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
};
BOTW_CHECK_SIZE(OnEnterEventModeSelect, 0x20);

} // namespace uking::ai
