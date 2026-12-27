// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSwimMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mMaxSpeedF_s{};
    gptr<const be<f32>> mMaxSpeedS_s{};
    gptr<const be<f32>> mMaxSpeedB_s{};
    gptr<const be<f32>> mMaxSpeedDash_s{};
    gptr<const be<f32>> mEnergyMove_s{};
    gptr<const be<f32>> mEnergyDash_s{};
    gptr<const be<f32>> mDecSpeedRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSwimMove, mMaxSpeedF_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSwimMove, mMaxSpeedS_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerSwimMove, mMaxSpeedB_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerSwimMove, mMaxSpeedDash_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerSwimMove, mEnergyMove_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerSwimMove, mEnergyDash_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerSwimMove, mDecSpeedRate_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerSwimMove, 0x30);

} // namespace uking::action
