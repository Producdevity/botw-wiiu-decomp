// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerElectric : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mJumpHeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerElectric, mJumpSpeedF_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerElectric, mJumpHeight_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerElectric, 0x1c);

} // namespace uking::action
