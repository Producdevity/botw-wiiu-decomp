// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerJump : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJumpHeightAddByAngle_s{};
    gptr<const be<f32>> mJumpHeightAddBySpeed_s{};
    gptr<const be<f32>> mJumpHeightMaxDecRateByWater_s{};
    gptr<const be<f32>> mIgnoreWaterHeight_s{};
    gptr<const be<f32>> mEnergyJump_s{};
    gptr<const be<f32>> mEnergyDashJump_s{};
    gptr<const be<f32>> mEnergyUseDiam1_s{};
    gptr<const be<f32>> mEnergyUseDiam2_s{};
    gptr<const be<f32>> mEnergyUseDiam3_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerJump, mJumpHeight_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerJump, mJumpHeightAddByAngle_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerJump, mJumpHeightAddBySpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerJump, mJumpHeightMaxDecRateByWater_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerJump, mIgnoreWaterHeight_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerJump, mEnergyJump_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerJump, mEnergyDashJump_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerJump, mEnergyUseDiam1_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerJump, mEnergyUseDiam2_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerJump, mEnergyUseDiam3_s, 0x38);
    }
};
BOTW_CHECK_SIZE(PlayerJump, 0x3c);

} // namespace uking::action
