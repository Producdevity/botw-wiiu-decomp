// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RemainsWindBatteryRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u32> mState{};
    be<f32> mTimer{};
    u8 mFlag28{};
    u8 mFlag29{};
    BOTW_PAD(0x2a, 0x4a);
    sead::Vector3f mTargetPos{};
    be<f32> mField80{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWindBatteryRoot, mState, 0x20);
        BOTW_CHECK_OFFSET(RemainsWindBatteryRoot, mTimer, 0x24);
        BOTW_CHECK_OFFSET(RemainsWindBatteryRoot, mFlag28, 0x28);
        BOTW_CHECK_OFFSET(RemainsWindBatteryRoot, mFlag29, 0x29);
        BOTW_CHECK_OFFSET(RemainsWindBatteryRoot, mTargetPos, 0x74);
        BOTW_CHECK_OFFSET(RemainsWindBatteryRoot, mField80, 0x80);
    }
};
BOTW_CHECK_SIZE(RemainsWindBatteryRoot, 0x84);

} // namespace uking::ai
