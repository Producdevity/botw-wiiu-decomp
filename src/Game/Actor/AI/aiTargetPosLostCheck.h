// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class TargetPosLostCheck : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<f32>> mLostVMin_s{};
    gptr<const be<f32>> mLostVMax_s{};
    gptr<const be<f32>> mLostRange_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mLostTimerCur{};
    be<s32> mLostTimerMin{};
    be<s32> mLostTimerMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mLostTimer_s, 0x20);
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mLostVMin_s, 0x24);
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mLostVMax_s, 0x28);
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mLostRange_s, 0x2c);
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mLostTimerCur, 0x34);
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mLostTimerMin, 0x38);
        BOTW_CHECK_OFFSET(TargetPosLostCheck, mLostTimerMax, 0x3c);
    }
};
BOTW_CHECK_SIZE(TargetPosLostCheck, 0x40);

} // namespace uking::ai
