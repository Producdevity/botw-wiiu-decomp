// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ViewWait : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mTurnStartAngle_s{};
    gptr<const be<bool>> mCheckOnce_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x2c, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ViewWait, mTurnStartAngle_s, 0x20);
        BOTW_CHECK_OFFSET(ViewWait, mCheckOnce_s, 0x24);
        BOTW_CHECK_OFFSET(ViewWait, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(ViewWait, 0x3c);

} // namespace uking::ai
