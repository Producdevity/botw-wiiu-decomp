// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerMove : public PlayerAction {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mEnergyDash_s{};
    gptr<const be<f32>> mForceApplyPushAnm_s{};
    gptr<const be<f32>> mEnergyDashTrig_s{};
    gptr<const be<f32>> mPushContinueTime_s{};
    gptr<const be<f32>> mPushStopDistY_s{};
    gptr<const be<f32>> mInvalidFallFrame_s{};
    be<f32> mLeanRate{};

    void updateMoveSpeed_(void* body) const;
    void updatePushState_(void* body);
    void updateMoveTilt_();
    void updateLeanRate_();

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerMove, mEnergyDash_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerMove, mForceApplyPushAnm_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerMove, mEnergyDashTrig_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerMove, mPushContinueTime_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerMove, mPushStopDistY_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerMove, mInvalidFallFrame_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerMove, mLeanRate, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerMove, 0x30);

} // namespace uking::action
