// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerPullSword : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mLifeDecInterval1_s{};
    gptr<const be<f32>> mLifeDecInterval2_s{};
    gptr<const be<f32>> mLifeDecInterval3_s{};
    gptr<const be<f32>> mLifeDecInterval4_s{};
    gptr<const be<f32>> mLifeDecInterval5_s{};
    gptr<const be<f32>> mInterruptInterval_s{};
    u8 mPad_1[0x4]{};
    gptr<const be<s32>> mSuccessLife_s{};
    be<s8> mPullState{};
    BOTW_PAD(0x39, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerPullSword, mLifeDecInterval1_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerPullSword, mLifeDecInterval2_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerPullSword, mLifeDecInterval3_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerPullSword, mLifeDecInterval4_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerPullSword, mLifeDecInterval5_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerPullSword, mInterruptInterval_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerPullSword, mSuccessLife_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerPullSword, mPullState, 0x38);
    }
};
BOTW_CHECK_SIZE(PlayerPullSword, 0x3c);

} // namespace uking::action
