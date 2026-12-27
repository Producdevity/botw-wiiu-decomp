// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerFrontRoll : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mEnergyDec_s{};
    gptr<const be<f32>> mSpeedDecByAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerFrontRoll, mEnergyDec_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerFrontRoll, mSpeedDecByAngle_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerFrontRoll, 0x1c);

} // namespace uking::action
