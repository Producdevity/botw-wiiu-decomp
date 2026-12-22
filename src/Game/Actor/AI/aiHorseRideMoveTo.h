// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class HorseRideMoveTo : public ksys::act::ai::Ai {
  public:
    static HorseRideMoveTo* construct(HorseRideMoveTo* self, const InitArg* arg);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mUpperBodyASSlot_s{};
    gptr<const be<s32>> mLowerBodyASSlot_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mFinRadius_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideMoveTo, mUpperBodyASSlot_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRideMoveTo, mLowerBodyASSlot_s, 0x24);
        BOTW_CHECK_OFFSET(HorseRideMoveTo, mWeaponIdx_s, 0x28);
        BOTW_CHECK_OFFSET(HorseRideMoveTo, mFinRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseRideMoveTo, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(HorseRideMoveTo, 0x34);

} // namespace uking::ai
