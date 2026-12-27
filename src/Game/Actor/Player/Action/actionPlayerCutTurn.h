// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerCutTurn : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mMaxChargeLvNSword_s{};
    gptr<const be<f32>> mAttackRatioNSword_s{};
    gptr<const be<f32>> mAttackRatioLSword_s{};
    gptr<const be<f32>> mAttackRatioSpear_s{};
    gptr<const be<f32>> mEnergyAttack_s{};
    gptr<const be<f32>> mEnergyChargeStart_s{};
    gptr<const be<f32>> mRangeDiam_s{};
    gptr<const be<f32>> mRangeDiamAdd_s{};
    gptr<const be<f32>> mRangeDiamAddNSword_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerCutTurn, mMaxChargeLvNSword_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mAttackRatioNSword_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mAttackRatioLSword_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mAttackRatioSpear_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mEnergyAttack_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mEnergyChargeStart_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mRangeDiam_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mRangeDiamAdd_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerCutTurn, mRangeDiamAddNSword_s, 0x34);
    }
};
BOTW_CHECK_SIZE(PlayerCutTurn, 0x38);

} // namespace uking::action
