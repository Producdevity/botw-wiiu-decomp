// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossLswordRoot : public ksys::act::ai::Ai {
  public:
    static void destroy(SiteBossLswordRoot* self, u32 flags);
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<s32>> mFireBallAttackPower_s{};
    gptr<const be<s32>> mFireBallMinDamage_s{};
    gptr<const be<s32>> mBigFireBallAttackPower_s{};
    gptr<const be<s32>> mBigFireBallMinDamage_s{};
    gptr<const be<s32>> mWearFlameAttackPower_s{};
    gptr<const be<s32>> mWearFlameMinDamage_s{};
    gptr<const be<f32>> mBigFireBallScaleTime0_s{};
    gptr<const be<f32>> mBigFireBallScaleMax_s{};
    gptr<const be<f32>> mBigFireBallScaleTime1_s{};
    gptr<const be<f32>> mBigFireBallMoveSpeed0_s{};
    gptr<const be<f32>> mBigFireBallMoveSpeed1_s{};
    gptr<const sead::Vector3f> mBigFireBallPosOffset_s{};
    gptr<const sead::Vector3f> mBigFireBallRotOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mFireBallAttackPower_s, 0x90);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mFireBallMinDamage_s, 0x94);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallAttackPower_s, 0x98);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallMinDamage_s, 0x9c);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mWearFlameAttackPower_s, 0xa0);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mWearFlameMinDamage_s, 0xa4);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallScaleTime0_s, 0xa8);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallScaleMax_s, 0xac);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallScaleTime1_s, 0xb0);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallMoveSpeed0_s, 0xb4);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallMoveSpeed1_s, 0xb8);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallPosOffset_s, 0xbc);
        BOTW_CHECK_OFFSET(SiteBossLswordRoot, mBigFireBallRotOffset_s, 0xc0);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordRoot, 0xc4);

} // namespace uking::ai
