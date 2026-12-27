// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WaitNearTargetAwarenessRange : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mAddAwarenessRangeType_s{};
    gptr<const be<f32>> mStartCloseDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mEndCloseDist_s{};
    gptr<const be<bool>> mUseNavMeshRequest_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mCheckTimer{};
    be<f32> mCheckTime{};
    be<f32> mCheckTimerStep{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mAddAwarenessRangeType_s, 0x20);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mStartCloseDist_s, 0x24);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mOutDist_s, 0x28);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mEndCloseDist_s, 0x2c);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mUseNavMeshRequest_s, 0x30);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mCheckTimer, 0x38);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mCheckTime, 0x3c);
        BOTW_CHECK_OFFSET(WaitNearTargetAwarenessRange, mCheckTimerStep, 0x40);
    }
};
BOTW_CHECK_SIZE(WaitNearTargetAwarenessRange, 0x44);

} // namespace uking::ai
