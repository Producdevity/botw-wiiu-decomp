// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InsectEscape : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRunAwayDistanceMax_s{};
    gptr<const be<f32>> mRunAwayDistanceMin_s{};
    gptr<const be<f32>> mRunAwayHeightOffset_s{};
    gptr<const be<f32>> mAllowRandAngleVertical_s{};
    gptr<const be<f32>> mAllowRandAngleHorizontal_s{};
    gptr<const be<bool>> mInWater_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InsectEscape, mRunAwayDistanceMax_s, 0x20);
        BOTW_CHECK_OFFSET(InsectEscape, mRunAwayDistanceMin_s, 0x24);
        BOTW_CHECK_OFFSET(InsectEscape, mRunAwayHeightOffset_s, 0x28);
        BOTW_CHECK_OFFSET(InsectEscape, mAllowRandAngleVertical_s, 0x2c);
        BOTW_CHECK_OFFSET(InsectEscape, mAllowRandAngleHorizontal_s, 0x30);
        BOTW_CHECK_OFFSET(InsectEscape, mInWater_s, 0x34);
        BOTW_CHECK_OFFSET(InsectEscape, mTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(InsectEscape, 0x3c);

} // namespace uking::ai
