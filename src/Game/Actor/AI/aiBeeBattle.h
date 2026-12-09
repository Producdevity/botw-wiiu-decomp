// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeeBattle : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
};
BOTW_CHECK_SIZE(BeeBattle, 0x4c);

} // namespace uking::ai
