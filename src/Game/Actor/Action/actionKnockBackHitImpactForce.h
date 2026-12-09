// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class KnockBackHitImpactForce : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mVelReduce_s{};
    gptr<const be<f32>> mHighSpeedY_s{};
    gptr<const be<f32>> mVelReduceY_s{};
    gptr<const be<f32>> mHitImpactForceSmallSwordS_s{};
    gptr<const be<f32>> mHitImpactForceSmallSwordL_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordS_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordL_s{};
    gptr<const be<f32>> mHitImpactForceSpearS_s{};
    gptr<const be<f32>> mHitImpactForceSpearL_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mVelReduce_s, 0x10);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mHighSpeedY_s, 0x14);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mVelReduceY_s, 0x18);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mHitImpactForceSmallSwordS_s, 0x1c);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mHitImpactForceSmallSwordL_s, 0x20);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mHitImpactForceLargeSwordS_s, 0x24);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mHitImpactForceLargeSwordL_s, 0x28);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mHitImpactForceSpearS_s, 0x2c);
        BOTW_CHECK_OFFSET(KnockBackHitImpactForce, mHitImpactForceSpearL_s, 0x30);
    }
};
BOTW_CHECK_SIZE(KnockBackHitImpactForce, 0x34);

} // namespace uking::action
