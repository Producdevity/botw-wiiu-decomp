// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSideStep : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mSpeedF_s{};
    gptr<const be<f32>> mHeight_s{};
    gptr<const be<f32>> mFSpeedF_s{};
    gptr<const be<f32>> mFHeight_s{};
    gptr<const be<f32>> mUHeight_s{};
    gptr<const be<f32>> mNoDamageTime_s{};
    gptr<const be<f32>> mJustAvoidTime_s{};
    gptr<const be<f32>> mForceSlowTime_s{};
    gptr<const be<f32>> mMySlowStartFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSideStep, mSpeedF_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSideStep, mHeight_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerSideStep, mFSpeedF_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerSideStep, mFHeight_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerSideStep, mUHeight_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerSideStep, mNoDamageTime_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerSideStep, mJustAvoidTime_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerSideStep, mForceSlowTime_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerSideStep, mMySlowStartFrame_s, 0x34);
    }
};
BOTW_CHECK_SIZE(PlayerSideStep, 0x38);

} // namespace uking::action
