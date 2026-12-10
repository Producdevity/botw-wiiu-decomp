// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerWaterDivingJump : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mDiveSpeedF_s{};
    gptr<const be<f32>> mDiveHeight_s{};
    gptr<const be<f32>> mDiveSpeedDec_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerWaterDivingJump, mDiveSpeedF_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerWaterDivingJump, mDiveHeight_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerWaterDivingJump, mDiveSpeedDec_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerWaterDivingJump, 0x20);

} // namespace uking::action
