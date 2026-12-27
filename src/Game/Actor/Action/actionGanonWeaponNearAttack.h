// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonWeaponNearAttack : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAtkMinPower_s{};
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};
    gptr<const be<f32>> mAttackCancelDist_s{};
    gptr<const be<f32>> mAttackCancelAng_s{};
    gptr<const be<f32>> mBattleNodeOffsetLR_s{};
    gptr<const be<f32>> mBattleNodeOffsetUD_s{};
    gptr<const be<bool>> mIsGuardPierce_s{};
    gptr<const be<bool>> mIsGuardBreak_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mAttackPower_s, 0x14);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mAtkMinPower_s, 0x18);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mAtAttr_s, 0x1c);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mJustAvoidSideDist_s, 0x20);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mJustAvoidBackDist_s, 0x24);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mJustAvoidAngle_s, 0x28);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mAttackCancelDist_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mAttackCancelAng_s, 0x30);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mBattleNodeOffsetLR_s, 0x34);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mBattleNodeOffsetUD_s, 0x38);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mIsGuardPierce_s, 0x3c);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mIsGuardBreak_s, 0x40);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mASName_s, 0x44);
        BOTW_CHECK_OFFSET(GanonWeaponNearAttack, mTargetPos_d, 0x4c);
    }
};
BOTW_CHECK_SIZE(GanonWeaponNearAttack, 0x50);

} // namespace uking::action
