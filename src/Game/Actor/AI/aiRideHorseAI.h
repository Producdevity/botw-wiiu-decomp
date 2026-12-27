// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RideHorseAI : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    be<s32> mCalcCount{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RideHorseAI, mCalcCount, 0x24); }
};
BOTW_CHECK_SIZE(RideHorseAI, 0x28);

} // namespace uking::ai
