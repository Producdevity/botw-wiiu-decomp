// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SetTargetPosForAngryKokko : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    u8 mStatePad[0x2c]{};
};
BOTW_CHECK_SIZE(SetTargetPosForAngryKokko, 0x4c);

} // namespace uking::ai
