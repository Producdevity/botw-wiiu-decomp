// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Stun : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mHitImpactForceSmallSwordS_s{};
    gptr<const be<f32>> mHitImpactForceLargeSwordS_s{};
    gptr<const be<f32>> mHitImpactForceSpearS_s{};
    be<f32> mTimer{};
    BOTW_PAD(0x24, 0x08);
    be<f32> mLinearSpeed{};
    BOTW_PAD(0x30, 0x08);
    sead::Vector3f mAngularVel{};
    BOTW_PAD(0x44, 0x18);
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Stun, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(Stun, mHitImpactForceSmallSwordS_s, 0x14);
        BOTW_CHECK_OFFSET(Stun, mHitImpactForceLargeSwordS_s, 0x18);
        BOTW_CHECK_OFFSET(Stun, mHitImpactForceSpearS_s, 0x1c);
        BOTW_CHECK_OFFSET(Stun, mTimer, 0x20);
        BOTW_CHECK_OFFSET(Stun, mLinearSpeed, 0x2c);
        BOTW_CHECK_OFFSET(Stun, mAngularVel, 0x38);
        BOTW_CHECK_OFFSET(Stun, mState, 0x5c);
    }
};
BOTW_CHECK_SIZE(Stun, 0x60);

} // namespace uking::action
