// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GuardianMiniGuardSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(GuardianMiniGuardSelect, 0x2c);

} // namespace uking::ai
