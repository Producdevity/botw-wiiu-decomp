// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Stun : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mHitImpactForceSmallSwordS_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordS_s{};
    gptr<const be<f32>> mHitImpactForceSpearS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Stun, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(Stun, mHitImpactForceSmallSwordS_s, 0x14);
        BOTW_CHECK_OFFSET(Stun, mHitImpactForceLargeSwordS_s, 0x18);
        BOTW_CHECK_OFFSET(Stun, mHitImpactForceSpearS_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(Stun, 0x20);

} // namespace uking::action
