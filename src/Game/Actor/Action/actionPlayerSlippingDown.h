// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSlippingDown : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDamageInterval_s{};
    gptr<const be<s32>> mDamageVal_s{};
    gptr<const be<f32>> mChangeableInterval_s{};
    gptr<const be<f32>> mChangeableIntervalInAir_s{};
    gptr<const be<f32>> mEnableSpeedDamage_s{};
    gptr<be<f32>> mInitAddLinearImpulse_d{};
    gptr<be<f32>> mInitAddRollImpulse_d{};
    gptr<be<bool>> mIsAddImpulse_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mDamageInterval_s, 0x10);
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mDamageVal_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mChangeableInterval_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mChangeableIntervalInAir_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mEnableSpeedDamage_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mInitAddLinearImpulse_d, 0x24);
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mInitAddRollImpulse_d, 0x28);
        BOTW_CHECK_OFFSET(PlayerSlippingDown, mIsAddImpulse_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerSlippingDown, 0x30);

} // namespace uking::action
