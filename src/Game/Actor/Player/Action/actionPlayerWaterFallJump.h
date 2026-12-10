// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerWaterFallJump : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJumpHeightWaterRemain_s{};
    gptr<const be<f32>> mJumpHeightWithZora_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerWaterFallJump, mJumpSpeedF_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerWaterFallJump, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerWaterFallJump, mJumpHeightWaterRemain_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerWaterFallJump, mJumpHeightWithZora_s, 0x20);
    }
};
BOTW_CHECK_SIZE(PlayerWaterFallJump, 0x24);

} // namespace uking::action
