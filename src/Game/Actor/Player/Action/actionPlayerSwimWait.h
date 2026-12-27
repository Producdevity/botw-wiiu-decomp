// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSwimWait : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    bool isFinished() const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mEnergyWait_s{};
    gptr<const be<f32>> mDecSpeedRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSwimWait, mEnergyWait_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSwimWait, mDecSpeedRate_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerSwimWait, 0x1c);

} // namespace uking::action
