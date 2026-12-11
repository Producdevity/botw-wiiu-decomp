// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianChargeBeam : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mTime_s{};
    gptr<const be<f32>> mTimeRand_s{};
    gptr<const be<f32>> mChargeRadius_s{};
    gptr<const sead::Vector3f> mColor_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mElapsed{};
    be<f32> mTargetTime{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianChargeBeam, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(GuardianChargeBeam, mTimeRand_s, 0x14);
        BOTW_CHECK_OFFSET(GuardianChargeBeam, mChargeRadius_s, 0x18);
        BOTW_CHECK_OFFSET(GuardianChargeBeam, mColor_s, 0x1c);
        BOTW_CHECK_OFFSET(GuardianChargeBeam, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(GuardianChargeBeam, mElapsed, 0x24);
        BOTW_CHECK_OFFSET(GuardianChargeBeam, mTargetTime, 0x28);
    }
};
BOTW_CHECK_SIZE(GuardianChargeBeam, 0x2c);

} // namespace uking::action
