// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ForestGiantBattle : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x30]{};
};
BOTW_CHECK_SIZE(ForestGiantBattle, 0x50);

} // namespace uking::ai
