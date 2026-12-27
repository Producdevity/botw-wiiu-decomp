// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerZoraRide : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mLowerAngleWaitTime_s{};
    gptr<const be<f32>> mAimAngleAddApplyAngle_s{};
    gptr<const be<f32>> mAimAngleAdd_s{};
    gptr<const be<f32>> mAimAngleAddApplySpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerZoraRide, mLowerAngleWaitTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mAimAngleAddApplyAngle_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mAimAngleAdd_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mAimAngleAddApplySpeed_s, 0x20);
    }
};
BOTW_CHECK_SIZE(PlayerZoraRide, 0x24);

} // namespace uking::action
