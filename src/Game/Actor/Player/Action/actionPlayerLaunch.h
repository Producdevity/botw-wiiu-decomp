// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerLaunch : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInitSpeed_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mAddLinearImpulse_s{};
    gptr<const be<f32>> mAddRollImpulse_s{};
    gptr<const be<f32>> mNoRagdollTime_s{};
    gptr<const be<s32>> mDamage_s{};
    gptr<sead::Vector3f> mBasePos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerLaunch, mInitSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerLaunch, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerLaunch, mAddLinearImpulse_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerLaunch, mAddRollImpulse_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerLaunch, mNoRagdollTime_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerLaunch, mDamage_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerLaunch, mBasePos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerLaunch, 0x30);

} // namespace uking::action
