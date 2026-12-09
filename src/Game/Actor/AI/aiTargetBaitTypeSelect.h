// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetBaitTypeSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    u8 mStatePad[0x8]{};
};
BOTW_CHECK_SIZE(TargetBaitTypeSelect, 0x28);

} // namespace uking::ai
