// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BokoblinRestraint : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mLostVMin_s{};
    gptr<const be<f32>> mLostVMax_s{};
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<f32>> mLostRange_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BokoblinRestraint, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(BokoblinRestraint, mBaseDist_s, 0x24);
        BOTW_CHECK_OFFSET(BokoblinRestraint, mLostVMin_s, 0x28);
        BOTW_CHECK_OFFSET(BokoblinRestraint, mLostVMax_s, 0x2c);
        BOTW_CHECK_OFFSET(BokoblinRestraint, mLostTimer_s, 0x30);
        BOTW_CHECK_OFFSET(BokoblinRestraint, mLostRange_s, 0x34);
    }
};
BOTW_CHECK_SIZE(BokoblinRestraint, 0x38);

} // namespace uking::ai
