// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerClimbRest : public ksys::act::ai::Action {
  public:
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mEnergyClimb_s{};
    u8 mActorLink18[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerClimbRest, mEnergyClimb_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerClimbRest, mActorLink18, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerClimbRest, 0x28);

} // namespace uking::action
