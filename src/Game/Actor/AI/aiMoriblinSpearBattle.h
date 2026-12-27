// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MoriblinSpearBattle : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mAttackStartRotate_s{};
    gptr<const be<f32>> mForceAttackDist_s{};
    gptr<const be<f32>> mAttackIntervalIntensity_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mFarDist_s, 0x20);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mOutDist_s, 0x24);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mNearDist_s, 0x28);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mBaseDist_s, 0x2c);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mWeaponIdx_s, 0x30);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mAttackStartRotate_s, 0x38);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mForceAttackDist_s, 0x3c);
        BOTW_CHECK_OFFSET(MoriblinSpearBattle, mAttackIntervalIntensity_s, 0x40);
    }
};
BOTW_CHECK_SIZE(MoriblinSpearBattle, 0x44);

} // namespace uking::ai
