// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SubsAngleSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<f32>> mSubsAngle_s{};
    gptr<const be<bool>> mCheckOnce_s{};
    gptr<const be<bool>> mYRotOnly_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SubsAngleSelect, mSubsAngle_s, 0x20);
        BOTW_CHECK_OFFSET(SubsAngleSelect, mCheckOnce_s, 0x24);
        BOTW_CHECK_OFFSET(SubsAngleSelect, mYRotOnly_s, 0x28);
        BOTW_CHECK_OFFSET(SubsAngleSelect, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(SubsAngleSelect, 0x30);

} // namespace uking::ai
