// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SimpleEscapeFromTarget : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mKeepTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mSpaceDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mTimer{};
    be<s32> mMinFrames{};
    be<s32> mMaxFrames{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mKeepTime_s, 0x20);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mWeaponIdx_s, 0x24);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mSpaceDist_s, 0x28);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mTimer, 0x30);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mMinFrames, 0x34);
        BOTW_CHECK_OFFSET(SimpleEscapeFromTarget, mMaxFrames, 0x38);
    }
};
BOTW_CHECK_SIZE(SimpleEscapeFromTarget, 0x3c);

} // namespace uking::ai
