// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantWeaponGrabAS : public ksys::act::ai::Behavior {
  public:
    static GiantWeaponGrabAS* construct(GiantWeaponGrabAS* self, const InitArg* arg);
    static void destroy(GiantWeaponGrabAS* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const be<s32>> mTargetBone_s;
    gptr<const be<s32>> mWeaponIdx_s;
    gptr<const be<s32>> mLeftTargetBone_s;
    gptr<const be<f32>> mVeryThinFrame_s;
    gptr<const be<f32>> mThinFrame_s;
    gptr<const be<f32>> mNormalFrame_s;
    gptr<const be<f32>> mThickFrame_s;
    sead::SafeString mASName_s;
    sead::SafeString mPartialBone0_s;
    sead::SafeString mPartialBone1_s;
    sead::SafeString mPartialBone2_s;
    sead::SafeString mLeftPartialBone0_s;
    sead::SafeString mLeftPartialBone1_s;
    sead::SafeString mLeftPartialBone2_s;
    gptr<gptr<void>> mGiantPartBoneUnit_a;
    u8 mIsGrabbing;
    u8 mFlag6d;
    BOTW_PAD(0x6e, 2);
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mTargetBone_s, 0x14);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mLeftTargetBone_s, 0x1c);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mVeryThinFrame_s, 0x20);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mThinFrame_s, 0x24);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mNormalFrame_s, 0x28);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mThickFrame_s, 0x2c);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mPartialBone0_s, 0x38);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mPartialBone1_s, 0x40);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mPartialBone2_s, 0x48);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mLeftPartialBone0_s, 0x50);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mLeftPartialBone1_s, 0x58);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mLeftPartialBone2_s, 0x60);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mGiantPartBoneUnit_a, 0x68);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mIsGrabbing, 0x6c);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mFlag6d, 0x6d);
        BOTW_CHECK_OFFSET(GiantWeaponGrabAS, mUnitHolder, 0x70);
    }
};
BOTW_CHECK_SIZE(GiantWeaponGrabAS, 0x74);

} // namespace uking::behavior
