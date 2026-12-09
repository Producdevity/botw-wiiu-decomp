// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CliffCheckTargetDirSelect : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x10]{};
};
BOTW_CHECK_SIZE(CliffCheckTargetDirSelect, 0x30);

} // namespace uking::ai
