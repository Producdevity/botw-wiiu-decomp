// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyRangeKeepSwimMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();

  protected:
    u8 mStatePad20[0x04]{};
    gptr<const be<s32>> mInterval_s{};
    u8 mStatePad28[0x18]{};
    be<f32> mSwimTimer40{};
    u8 mStatePad44[0x08]{};
    be<f32> mTimer4C{};
    be<f32> mTimerMax50{};
    be<f32> mTimerStep54{};
    be<f32> mSubTimer58{};
    be<f32> mSubTimerMax5C{};
    be<f32> mSubTimerStep60{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mInterval_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mSwimTimer40, 0x40);
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mTimer4C, 0x4c);
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mTimerMax50, 0x50);
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mTimerStep54, 0x54);
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mSubTimer58, 0x58);
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mSubTimerMax5C, 0x5c);
        BOTW_CHECK_OFFSET(EnemyRangeKeepSwimMove, mSubTimerStep60, 0x60);
    }
};
BOTW_CHECK_SIZE(EnemyRangeKeepSwimMove, 0x64);

} // namespace uking::ai
