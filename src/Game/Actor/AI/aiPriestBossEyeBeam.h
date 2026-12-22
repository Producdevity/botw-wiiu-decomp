// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossEyeBeam : public ksys::act::ai::Ai {
  public:
    static void destroy(PriestBossEyeBeam* self, u32 flags);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAttackPowerForPlayer_s{};
    gptr<const be<s32>> mShotReviseAngleXU_s{};
    gptr<const be<s32>> mShotReviseAngleXD_s{};
    gptr<const be<s32>> mShotReviseAngleY_s{};
    gptr<const be<bool>> mIsCreateGuardEffect_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const sead::Vector3f> mReflectOffset_s{};
    gptr<const sead::Vector3f> mShotOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mAtMinDamage_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mAttackPower_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mAttackPowerForPlayer_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mShotReviseAngleXU_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mShotReviseAngleXD_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mShotReviseAngleY_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mIsCreateGuardEffect_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mIsChangeable_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mReflectOffset_s, 0x40);
        BOTW_CHECK_OFFSET(PriestBossEyeBeam, mShotOffset_s, 0x44);
    }
};
BOTW_CHECK_SIZE(PriestBossEyeBeam, 0x48);

} // namespace uking::ai
