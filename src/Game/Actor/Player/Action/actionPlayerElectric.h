// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerElectric : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mJumpHeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerElectric, mJumpSpeedF_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerElectric, mJumpHeight_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerElectric, 0x1c);

} // namespace uking::action
