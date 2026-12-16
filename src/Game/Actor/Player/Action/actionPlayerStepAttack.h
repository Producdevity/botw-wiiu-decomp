// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerStepAttack : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u8> mChangeable{};
    BOTW_PAD(0x11, 0x3);
    gptr<const be<f32>> mJumpHeight_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerStepAttack, mJumpHeight_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerStepAttack, 0x18);

} // namespace uking::action
