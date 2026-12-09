// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CliffCheckToTargetPosDirSelect : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
};
BOTW_CHECK_SIZE(CliffCheckToTargetPosDirSelect, 0x2c);

} // namespace uking::ai
