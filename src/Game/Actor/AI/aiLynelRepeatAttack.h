// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LynelRepeatAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;

    bool isFailed() const;

  protected:
    u8 mStatePad[0x10]{};
};
BOTW_CHECK_SIZE(LynelRepeatAttack, 0x30);

} // namespace uking::ai
