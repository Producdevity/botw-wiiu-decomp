// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyNormal : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mPlayerSoundSealRefCount_a{};
    gptr<be<s32>> mSealNoPlayerAwnRequestCount_a{};
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mSoundLostTimer_s{};
    gptr<const be<s32>> mNoActionReactTimeMin_s{};
    gptr<const be<s32>> mNoActionReactTimeMax_s{};
    gptr<const be<f32>> mTerritoryArea_s{};
    gptr<const be<f32>> mNpcTerritoryArea_s{};
    gptr<const be<f32>> mNoPlayerTerritoryArea_s{};
    gptr<const be<f32>> mSpreadDist_s{};
    gptr<const be<f32>> mEnlargeAwnRatio_s{};
    gptr<const be<f32>> mNoticeTerrorLevel_s{};
    gptr<const be<f32>> mSpeadDist2_s{};
    gptr<const be<f32>> mHomePosRadius_s{};
    gptr<const be<f32>> mSubsTerritoryArea_s{};
    gptr<const be<f32>> mLostExtinguishFireDist_s{};
    gptr<const be<f32>> mShortRangeTerritoryArea_s{};
    gptr<const be<f32>> mCloseRangeTerritoryArea_s{};
    gptr<const be<f32>> mPressBreakObject_s{};
    gptr<const be<f32>> mTerritoryHeight_s{};
    gptr<const be<bool>> mIsMindDoubtTarget_s{};
    sead::SafeString mFortressTag_s{};
    gptr<const be<f32>> mTerritoryArea_m{};
    be<f32> mTimer9C{};
    be<s32> mReactMinA0{};
    be<s32> mReactMaxA4{};
    u8 mFlagA8{};
    BOTW_PAD(0xa9, 0x10f);
    u8 mSub1B8[0x1c]{};
    u8 mFlag1D4{};
    BOTW_PAD(0x1d5, 0x03);
    gptr<void> mSub1B8Vtbl{};
    BOTW_PAD(0x1dc, 0x70);
    be<f32> mFloat24C{};
    be<f32> mFloat250{};
    be<f32> mFloat254{};
    BOTW_PAD(0x258, 0x34);
    be<u32> mFlags28C{};
    gptr<const be<f32>> mActiveTerritory290{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyNormal, mPlayerSoundSealRefCount_a, 0x20);
        BOTW_CHECK_OFFSET(EnemyNormal, mSealNoPlayerAwnRequestCount_a, 0x24);
        BOTW_CHECK_OFFSET(EnemyNormal, mWeaponIdx_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyNormal, mSoundLostTimer_s, 0x48);
        BOTW_CHECK_OFFSET(EnemyNormal, mNoActionReactTimeMin_s, 0x4c);
        BOTW_CHECK_OFFSET(EnemyNormal, mNoActionReactTimeMax_s, 0x50);
        BOTW_CHECK_OFFSET(EnemyNormal, mTerritoryArea_s, 0x54);
        BOTW_CHECK_OFFSET(EnemyNormal, mNpcTerritoryArea_s, 0x58);
        BOTW_CHECK_OFFSET(EnemyNormal, mNoPlayerTerritoryArea_s, 0x5c);
        BOTW_CHECK_OFFSET(EnemyNormal, mSpreadDist_s, 0x60);
        BOTW_CHECK_OFFSET(EnemyNormal, mEnlargeAwnRatio_s, 0x64);
        BOTW_CHECK_OFFSET(EnemyNormal, mNoticeTerrorLevel_s, 0x68);
        BOTW_CHECK_OFFSET(EnemyNormal, mSpeadDist2_s, 0x6c);
        BOTW_CHECK_OFFSET(EnemyNormal, mHomePosRadius_s, 0x70);
        BOTW_CHECK_OFFSET(EnemyNormal, mSubsTerritoryArea_s, 0x74);
        BOTW_CHECK_OFFSET(EnemyNormal, mLostExtinguishFireDist_s, 0x78);
        BOTW_CHECK_OFFSET(EnemyNormal, mShortRangeTerritoryArea_s, 0x7c);
        BOTW_CHECK_OFFSET(EnemyNormal, mCloseRangeTerritoryArea_s, 0x80);
        BOTW_CHECK_OFFSET(EnemyNormal, mPressBreakObject_s, 0x84);
        BOTW_CHECK_OFFSET(EnemyNormal, mTerritoryHeight_s, 0x88);
        BOTW_CHECK_OFFSET(EnemyNormal, mIsMindDoubtTarget_s, 0x8c);
        BOTW_CHECK_OFFSET(EnemyNormal, mFortressTag_s, 0x90);
        BOTW_CHECK_OFFSET(EnemyNormal, mTerritoryArea_m, 0x98);
        BOTW_CHECK_OFFSET(EnemyNormal, mTimer9C, 0x9c);
        BOTW_CHECK_OFFSET(EnemyNormal, mReactMinA0, 0xa0);
        BOTW_CHECK_OFFSET(EnemyNormal, mReactMaxA4, 0xa4);
        BOTW_CHECK_OFFSET(EnemyNormal, mFlagA8, 0xa8);
        BOTW_CHECK_OFFSET(EnemyNormal, mSub1B8, 0x1b8);
        BOTW_CHECK_OFFSET(EnemyNormal, mFlag1D4, 0x1d4);
        BOTW_CHECK_OFFSET(EnemyNormal, mFloat24C, 0x24c);
        BOTW_CHECK_OFFSET(EnemyNormal, mFloat250, 0x250);
        BOTW_CHECK_OFFSET(EnemyNormal, mFloat254, 0x254);
        BOTW_CHECK_OFFSET(EnemyNormal, mFlags28C, 0x28c);
        BOTW_CHECK_OFFSET(EnemyNormal, mActiveTerritory290, 0x290);
    }
};
BOTW_CHECK_SIZE(EnemyNormal, 0x294);

} // namespace uking::ai
