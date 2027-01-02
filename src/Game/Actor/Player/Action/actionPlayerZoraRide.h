// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerZoraRide : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mLowerAngleWaitTime_s{};
    gptr<const be<f32>> mAimAngleAddApplyAngle_s{};
    gptr<const be<f32>> mAimAngleAdd_s{};
    gptr<const be<f32>> mAimAngleAddApplySpeed_s{};
    u8 mAimLowerActive{};
    u8 mPad25[0x3]{};
    be<f32> mLowerAngleTimer{};
    be<f32> mLowerAngleDuration{};
    be<f32> mLowerAngleTimerStep{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerZoraRide, mLowerAngleWaitTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mAimAngleAddApplyAngle_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mAimAngleAdd_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mAimAngleAddApplySpeed_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mAimLowerActive, 0x24);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mLowerAngleTimer, 0x28);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mLowerAngleDuration, 0x2c);
        BOTW_CHECK_OFFSET(PlayerZoraRide, mLowerAngleTimerStep, 0x30);
    }
};
BOTW_CHECK_SIZE(PlayerZoraRide, 0x34);

} // namespace uking::action
