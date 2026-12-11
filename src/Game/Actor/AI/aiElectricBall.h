// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ElectricBall : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x60);
    gptr<const be<f32>> mMaxCharge_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ElectricBall, mMaxCharge_s, 0x80); }
};
BOTW_CHECK_SIZE(ElectricBall, 0x84);

} // namespace uking::ai
