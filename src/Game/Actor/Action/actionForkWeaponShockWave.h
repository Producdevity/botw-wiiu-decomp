// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkWeaponShockWave : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    gptr<const be<f32>> mShockWaveRadius_s{};
    gptr<const be<f32>> mUnderRayLength_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkWeaponShockWave, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkWeaponShockWave, mSeqBank_s, 0x14);
        BOTW_CHECK_OFFSET(ForkWeaponShockWave, mTargetBone_s, 0x18);
        BOTW_CHECK_OFFSET(ForkWeaponShockWave, mShockWaveRadius_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkWeaponShockWave, mUnderRayLength_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkWeaponShockWave, 0x24);

} // namespace uking::action
