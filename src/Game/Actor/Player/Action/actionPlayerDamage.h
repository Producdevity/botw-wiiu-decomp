// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerDamage : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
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
        BOTW_CHECK_OFFSET(PlayerDamage, mBaseInitSpeedNSword_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerDamage, mBaseInitSpeedLSword_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerDamage, mBaseInitSpeedSpear_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerDamage, mBaseInitSpeedOther_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerDamage, mAddSpeedNSword_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerDamage, mAddSpeedLSword_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerDamage, mAddSpeedSpear_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerDamage, mAddSpeedOther_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerDamage, mMaxSpeedNSword_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerDamage, mMaxSpeedLSword_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerDamage, mMaxSpeedSpear_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerDamage, mMaxSpeedOther_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerDamage, mDecSpeedNSword_s, 0x44);
        BOTW_CHECK_OFFSET(PlayerDamage, mDecSpeedLSword_s, 0x48);
        BOTW_CHECK_OFFSET(PlayerDamage, mDecSpeedSpear_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerDamage, mDecSpeedOther_s, 0x50);
    }
};
BOTW_CHECK_SIZE(PlayerDamage, 0x54);

} // namespace uking::action
