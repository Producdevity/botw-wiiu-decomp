// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MoriblinUnarmedBattle : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mAttackStartRotate_s{};
    gptr<const be<f32>> mAttackIntervalIntensity_s{};
    gptr<const be<s32>> mPursuingAttackInterval_s{};
    gptr<const be<f32>> mPursuingAttackStartAng_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mFarDist_s, 0x20);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mOutDist_s, 0x24);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mBaseDist_s, 0x28);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mWeaponIdx_s, 0x2c);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mAttackStartRotate_s, 0x34);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mAttackIntervalIntensity_s, 0x38);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mPursuingAttackInterval_s, 0x3c);
        BOTW_CHECK_OFFSET(MoriblinUnarmedBattle, mPursuingAttackStartAng_s, 0x40);
    }
};
BOTW_CHECK_SIZE(MoriblinUnarmedBattle, 0x44);

} // namespace uking::ai
