// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerGuardSlip : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    be<u8> mChangeable{};
    BOTW_PAD(0x11, 0x3);
    gptr<const be<f32>> mBaseInitSpeedNSword_s{};
    gptr<const be<f32>> mBaseInitSpeedLSword_s{};
    gptr<const be<f32>> mBaseInitSpeedSpear_s{};
    gptr<const be<f32>> mBaseInitSpeedOther_s{};
    gptr<const be<f32>> mAddSpeedNSword_s{};
    gptr<const be<f32>> mAddSpeedLSword_s{};
    gptr<const be<f32>> mAddSpeedSpear_s{};
    gptr<const be<f32>> mAddSpeedOther_s{};
    gptr<const be<f32>> mMaxSpeedNSword_s{};
    gptr<const be<f32>> mMaxSpeedLSword_s{};
    gptr<const be<f32>> mMaxSpeedSpear_s{};
    gptr<const be<f32>> mMaxSpeedOther_s{};
    gptr<const be<f32>> mDecSpeedNSword_s{};
    gptr<const be<f32>> mDecSpeedLSword_s{};
    gptr<const be<f32>> mDecSpeedSpear_s{};
    gptr<const be<f32>> mDecSpeedOther_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mBaseInitSpeedNSword_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mBaseInitSpeedLSword_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mBaseInitSpeedSpear_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mBaseInitSpeedOther_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mAddSpeedNSword_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mAddSpeedLSword_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mAddSpeedSpear_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mAddSpeedOther_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mMaxSpeedNSword_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mMaxSpeedLSword_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mMaxSpeedSpear_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mMaxSpeedOther_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mDecSpeedNSword_s, 0x44);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mDecSpeedLSword_s, 0x48);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mDecSpeedSpear_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerGuardSlip, mDecSpeedOther_s, 0x50);
    }
};
BOTW_CHECK_SIZE(PlayerGuardSlip, 0x54);

} // namespace uking::action
