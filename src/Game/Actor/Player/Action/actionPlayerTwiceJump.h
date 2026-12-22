// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerTwiceJump : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x10);
    gptr<const be<f32>> mJumpHeight_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerTwiceJump, mJumpHeight_s, 0x20); }
};
BOTW_CHECK_SIZE(PlayerTwiceJump, 0x24);

} // namespace uking::action
