// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerMiddleDamage : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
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
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mBaseInitSpeedNSword_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mBaseInitSpeedLSword_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mBaseInitSpeedSpear_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mBaseInitSpeedOther_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mAddSpeedNSword_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mAddSpeedLSword_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mAddSpeedSpear_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mAddSpeedOther_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mMaxSpeedNSword_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mMaxSpeedLSword_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mMaxSpeedSpear_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mMaxSpeedOther_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mDecSpeedNSword_s, 0x44);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mDecSpeedLSword_s, 0x48);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mDecSpeedSpear_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerMiddleDamage, mDecSpeedOther_s, 0x50);
    }
};
BOTW_CHECK_SIZE(PlayerMiddleDamage, 0x54);

} // namespace uking::action
