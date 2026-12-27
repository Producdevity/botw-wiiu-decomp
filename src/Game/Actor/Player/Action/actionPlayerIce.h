// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerIce : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mEnergyIce_s{};
    gptr<const be<f32>> mCountRate_s{};
    gptr<const be<f32>> mInputInterval_s{};
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJumpSpeedFBlowOff_s{};
    gptr<const be<f32>> mJumpHeightBlowOff_s{};
    be<f32> mCachedRate{-1.0f};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerIce, mEnergyIce_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerIce, mCountRate_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerIce, mInputInterval_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpSpeedF_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpHeight_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpSpeedFBlowOff_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpHeightBlowOff_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerIce, mCachedRate, 0x30);
    }
};
BOTW_CHECK_SIZE(PlayerIce, 0x34);

} // namespace uking::action
