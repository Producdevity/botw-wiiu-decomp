// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSwimJump : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mEnergyJump_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSwimJump, mJumpHeight_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSwimJump, mJumpSpeedF_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerSwimJump, mEnergyJump_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerSwimJump, 0x20);

} // namespace uking::action
