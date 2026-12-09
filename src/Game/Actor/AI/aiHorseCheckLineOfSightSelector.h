// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class HorseCheckLineOfSightSelector : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0x10]{};
};
BOTW_CHECK_SIZE(HorseCheckLineOfSightSelector, 0x30);

} // namespace uking::ai
