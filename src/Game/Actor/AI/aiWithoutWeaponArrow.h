// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WithoutWeaponArrow : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<s32>> mStickTime_s{};
    gptr<const be<f32>> mAccel_s{};
    gptr<const be<f32>> mAimSpeed_s{};
    gptr<const be<f32>> mFallAccel_s{};
    gptr<const be<f32>> mFallAimSpeed_s{};
    gptr<const be<f32>> mGravity_s{};
    gptr<const be<f32>> mAtRange_s{};
    gptr<const be<f32>> mAtImpulse_s{};
    gptr<const be<f32>> mAtImpact_s{};
    gptr<const be<f32>> mReflectDamageRate_s{};
    gptr<const be<bool>> mCanReflect_s{};
    gptr<const be<bool>> mIsReflectToParent_s{};
    gptr<const be<bool>> mIsDelete_s{};
    gptr<const be<bool>> mIsBreakIceBlock_s{};
    gptr<const be<bool>> mIsAtHitPlayerIgnore_s{};
    gptr<const be<bool>> mIsDeleteAtHit_s{};
    sead::SafeString mBindNodeName_s{};
    sead::SafeString mCallHitSEKey_s{};
    gptr<const sead::Vector3f> mReflectOffset_s{};
    gptr<const sead::Vector3f> mRotOffset_s{};
    gptr<const sead::Vector3f> mTransOffset_s{};
    gptr<const be<s32>> mAtMinDamage_m{};
    gptr<const be<s32>> mAttackPower_m{};
    BOTW_PAD(0x88, 0x0c);
    be<u8> mFlag94{};
    be<u8> mFlag95{};
    be<u8> mFlag96{};
    u8 mPad97{};
    sead::Vector3f mVec98{};
    sead::Vector3f mParentPosA4{};
    BOTW_PAD(0xb0, 0x0c);
    be<s32> mAtAttrBc{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAtAttr_s, 0x20);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mStickTime_s, 0x24);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAccel_s, 0x28);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAimSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mFallAccel_s, 0x30);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mFallAimSpeed_s, 0x34);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mGravity_s, 0x38);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAtRange_s, 0x3c);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAtImpulse_s, 0x40);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAtImpact_s, 0x44);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mReflectDamageRate_s, 0x48);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mCanReflect_s, 0x4c);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mIsReflectToParent_s, 0x50);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mIsDelete_s, 0x54);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mIsBreakIceBlock_s, 0x58);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mIsAtHitPlayerIgnore_s, 0x5c);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mIsDeleteAtHit_s, 0x60);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mBindNodeName_s, 0x64);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mCallHitSEKey_s, 0x6c);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mReflectOffset_s, 0x74);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mRotOffset_s, 0x78);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mTransOffset_s, 0x7c);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAtMinDamage_m, 0x80);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAttackPower_m, 0x84);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mFlag94, 0x94);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mFlag95, 0x95);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mFlag96, 0x96);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mVec98, 0x98);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mParentPosA4, 0xa4);
        BOTW_CHECK_OFFSET(WithoutWeaponArrow, mAtAttrBc, 0xbc);
    }
};
BOTW_CHECK_SIZE(WithoutWeaponArrow, 0xc0);

} // namespace uking::ai
