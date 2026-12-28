// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ViewMove : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFailed() const;

  protected:
    gptr<const be<f32>> mTurnStartAngle_s{};
    gptr<const be<bool>> mCheckOnce_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mTimer[3]{};
    u8 mTimerStarted{};
    BOTW_PAD(0x39, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ViewMove, mTurnStartAngle_s, 0x20);
        BOTW_CHECK_OFFSET(ViewMove, mCheckOnce_s, 0x24);
        BOTW_CHECK_OFFSET(ViewMove, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(ViewMove, mTimer, 0x2c);
        BOTW_CHECK_OFFSET(ViewMove, mTimerStarted, 0x38);
    }
};
BOTW_CHECK_SIZE(ViewMove, 0x3c);

} // namespace uking::ai
