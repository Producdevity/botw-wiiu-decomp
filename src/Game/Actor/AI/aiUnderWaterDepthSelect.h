// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class UnderWaterDepthSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;
    bool isFinished() const;
    bool isChangeable() const;

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(UnderWaterDepthSelect, 0x2c);

} // namespace uking::ai
