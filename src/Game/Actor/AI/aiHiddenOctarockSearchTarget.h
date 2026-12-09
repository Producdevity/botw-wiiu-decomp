// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class HiddenOctarockSearchTarget : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x8]{};
};
BOTW_CHECK_SIZE(HiddenOctarockSearchTarget, 0x28);

} // namespace uking::ai
