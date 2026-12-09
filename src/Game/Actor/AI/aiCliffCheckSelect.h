// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CliffCheckSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(CliffCheckSelect, 0x2c);

} // namespace uking::ai
