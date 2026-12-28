// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerSuperBlow : public PlayerAction {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mInitSpeed_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mDecSpeed_s{};
    gptr<const be<f32>> mNoRagdollTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSuperBlow, mInitSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSuperBlow, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerSuperBlow, mDecSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerSuperBlow, mNoRagdollTime_s, 0x20);
    }
};
BOTW_CHECK_SIZE(PlayerSuperBlow, 0x24);

} // namespace uking::action
