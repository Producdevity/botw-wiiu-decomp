// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EmitAttackBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<s32>> mAttackMinPower_s{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackPowerForPlayer_m{};
    gptr<const be<f32>> mScaleTime_m{};
    gptr<const be<f32>> mRange_m{};
    sead::SafeString mRigidBodyName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EmitAttackBase, mAttackIntensity_s, 0x10);
        BOTW_CHECK_OFFSET(EmitAttackBase, mAttackMinPower_s, 0x14);
        BOTW_CHECK_OFFSET(EmitAttackBase, mAttackPower_m, 0x18);
        BOTW_CHECK_OFFSET(EmitAttackBase, mAttackPowerForPlayer_m, 0x1c);
        BOTW_CHECK_OFFSET(EmitAttackBase, mScaleTime_m, 0x20);
        BOTW_CHECK_OFFSET(EmitAttackBase, mRange_m, 0x24);
        BOTW_CHECK_OFFSET(EmitAttackBase, mRigidBodyName_m, 0x28);
    }
};
BOTW_CHECK_SIZE(EmitAttackBase, 0x30);

} // namespace uking::action
