// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerHorseJump : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mJumpSpeedF_s{};
    gptr<const be<f32>> mJumpSpeedF2_s{};
    gptr<const be<f32>> mJumpSpeedF3_s{};
    gptr<const be<f32>> mJumpSpeedF4_s{};
    gptr<const be<f32>> mJumpMaxSpeedF_s{};
    gptr<const be<f32>> mAimDistOffset_s{};
    gptr<be<s32>> mJumpGear_d{};
    gptr<be<bool>> mIsLargeHorse_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerHorseJump, mJumpHeight_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mJumpSpeedF_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mJumpSpeedF2_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mJumpSpeedF3_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mJumpSpeedF4_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mJumpMaxSpeedF_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mAimDistOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mJumpGear_d, 0x30);
        BOTW_CHECK_OFFSET(PlayerHorseJump, mIsLargeHorse_d, 0x34);
    }
};
BOTW_CHECK_SIZE(PlayerHorseJump, 0x38);

} // namespace uking::action
