// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSuperBlow : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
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
