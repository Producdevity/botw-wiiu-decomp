// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DgnObj_DLC_CogWheel_Rotate : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mTargetAngularDisplPerSec_s{};
    gptr<be<bool>> mIsRegisteredFrame_d{};
    gptr<const be<f32>> mGearRatio_m{};
    gptr<const be<bool>> mIsClockWiseRotation_m{};
    gptr<be<f32>> mRotationOffset_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mTargetAngularDisplPerSec_s, 0x10);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mIsRegisteredFrame_d, 0x14);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mGearRatio_m, 0x18);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mIsClockWiseRotation_m, 0x1c);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_Rotate, mRotationOffset_a, 0x20);
    }
};
BOTW_CHECK_SIZE(DgnObj_DLC_CogWheel_Rotate, 0x24);

} // namespace uking::action
