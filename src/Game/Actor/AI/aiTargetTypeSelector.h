// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetTypeSelector : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();

  protected:
    u8 mStatePad[0x8]{};
};
BOTW_CHECK_SIZE(TargetTypeSelector, 0x28);

} // namespace uking::ai
