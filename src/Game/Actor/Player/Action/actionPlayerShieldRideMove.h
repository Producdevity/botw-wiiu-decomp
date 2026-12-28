// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerShieldRideMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mContJumpSpeedF_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mContJumpInterval_s{};
    gptr<const be<f32>> mShieldBreakHeight_s{};
    gptr<const be<f32>> mFinishSpeed_s{};
    gptr<const be<f32>> mMaxJumpSpeed_s{};
    gptr<const be<f32>> mLandSEOnInAirFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mMaxSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mJumpSpeedF_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mContJumpSpeedF_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mJumpHeight_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mContJumpInterval_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mShieldBreakHeight_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mFinishSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mMaxJumpSpeed_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerShieldRideMove, mLandSEOnInAirFrame_s, 0x34);
    }
};
BOTW_CHECK_SIZE(PlayerShieldRideMove, 0x38);

} // namespace uking::action
