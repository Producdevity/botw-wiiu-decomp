// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerIce : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mEnergyIce_s{};
    gptr<const be<f32>> mCountRate_s{};
    gptr<const be<f32>> mInputInterval_s{};
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJumpSpeedFBlowOff_s{};
    gptr<const be<f32>> mJumpHeightBlowOff_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerIce, mEnergyIce_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerIce, mCountRate_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerIce, mInputInterval_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpSpeedF_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpHeight_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpSpeedFBlowOff_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerIce, mJumpHeightBlowOff_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerIce, 0x30);

} // namespace uking::action
