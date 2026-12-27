// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerCutNormal : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mAttackRatioNSwordS1_s{};
    gptr<const be<f32>> mAttackRatioNSwordS2_s{};
    gptr<const be<f32>> mAttackRatioNSwordS3_s{};
    gptr<const be<f32>> mAttackRatioLSwordS1_s{};
    gptr<const be<f32>> mAttackRatioLSwordS2_s{};
    gptr<const be<f32>> mAttackRatioLSwordS3_s{};
    gptr<const be<f32>> mAttackRatioSpearS1_s{};
    gptr<const be<f32>> mAttackRatioSpearS2_s{};
    gptr<const be<f32>> mAttackRatioSpearS3_s{};
    gptr<const be<f32>> mAttackRatioSpearS4_s{};
    gptr<const be<f32>> mAttackRatioSpearS5_s{};
    gptr<const be<f32>> mSwordSearchFrame_s{};
    gptr<const be<f32>> mSwordSearchAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioNSwordS1_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioNSwordS2_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioNSwordS3_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioLSwordS1_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioLSwordS2_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioLSwordS3_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioSpearS1_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioSpearS2_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioSpearS3_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioSpearS4_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mAttackRatioSpearS5_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mSwordSearchFrame_s, 0x40);
        BOTW_CHECK_OFFSET(PlayerCutNormal, mSwordSearchAngle_s, 0x44);
    }
};
BOTW_CHECK_SIZE(PlayerCutNormal, 0x48);

} // namespace uking::action
