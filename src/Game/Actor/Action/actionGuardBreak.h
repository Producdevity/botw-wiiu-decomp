// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardBreak : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mKnockBackTime_s{};
    gptr<const be<s32>> mDropIdx_s{};
    gptr<const be<f32>> mHitImpactForce_s{};
    gptr<const be<f32>> mVelReduce_s{};
    gptr<const be<f32>> mWeaponVel_s{};
    gptr<const be<f32>> mWeaponVelY_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardBreak, mKnockBackTime_s, 0x10);
        BOTW_CHECK_OFFSET(GuardBreak, mDropIdx_s, 0x14);
        BOTW_CHECK_OFFSET(GuardBreak, mHitImpactForce_s, 0x18);
        BOTW_CHECK_OFFSET(GuardBreak, mVelReduce_s, 0x1c);
        BOTW_CHECK_OFFSET(GuardBreak, mWeaponVel_s, 0x20);
        BOTW_CHECK_OFFSET(GuardBreak, mWeaponVelY_s, 0x24);
    }
};
BOTW_CHECK_SIZE(GuardBreak, 0x28);

} // namespace uking::action
