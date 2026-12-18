// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DragonRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool reenter_(ksys::act::ai::ActionBase* other);
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x5c]{};
    gptr<const be<s32>> mChemicalBulletRate_s{};
    gptr<const be<s32>> mChemicalBulletNum_s{};
    gptr<const be<s32>> mUpdraftInterval_s{};
    gptr<const be<s32>> mReturnTime_s{};
    gptr<const be<s32>> mBodyHitDamage_s{};
    gptr<const be<s32>> mBodyHitPower_s{};
    gptr<const be<s32>> mBodyHitImpact_s{};
    gptr<const be<s32>> mBodyHitShieldDamage_s{};
    gptr<const be<f32>> mOnRailDistance_s{};
    gptr<const be<f32>> mFarDistance_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mChemicalBulletArea_s{};
    gptr<const be<f32>> mChemicalWindArea_s{};
    gptr<const be<f32>> mChemicalWindPower_s{};
    gptr<const be<f32>> mChemicalWindLimitHeight_s{};
    gptr<const be<f32>> mUpdraftPower_s{};
    gptr<const be<f32>> mUpdraftTime_s{};
    gptr<const be<f32>> mUpdraftBoost_s{};
    gptr<const be<f32>> mInitBackRailDistance_s{};
    gptr<const be<bool>> mIsEmitChemical_s{};
    sead::SafeString mCommonTableName_s{};
    sead::SafeString mTsunoTableName_s{};
    sead::SafeString mTsumeTableName_s{};
    sead::SafeString mKibaTableName_s{};
    sead::SafeString mChemicalBulletActor_s{};
    sead::SafeString mDefaultMaterialAnmName_s{};
    sead::SafeString mHornAnmName_s{};
    gptr<sead::SafeString> mCreateRailName_a{};
    BOTW_PAD(0x108, 0x8);
    be<f32> mField110{};
    BOTW_PAD(0x114, 0x40);
    be<f32> mField154{};
    be<u16> mFlags158{};
    u8 mPad15a[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonRoot, mChemicalBulletRate_s, 0x7c);
        BOTW_CHECK_OFFSET(DragonRoot, mChemicalBulletNum_s, 0x80);
        BOTW_CHECK_OFFSET(DragonRoot, mUpdraftInterval_s, 0x84);
        BOTW_CHECK_OFFSET(DragonRoot, mReturnTime_s, 0x88);
        BOTW_CHECK_OFFSET(DragonRoot, mBodyHitDamage_s, 0x8c);
        BOTW_CHECK_OFFSET(DragonRoot, mBodyHitPower_s, 0x90);
        BOTW_CHECK_OFFSET(DragonRoot, mBodyHitImpact_s, 0x94);
        BOTW_CHECK_OFFSET(DragonRoot, mBodyHitShieldDamage_s, 0x98);
        BOTW_CHECK_OFFSET(DragonRoot, mOnRailDistance_s, 0x9c);
        BOTW_CHECK_OFFSET(DragonRoot, mFarDistance_s, 0xa0);
        BOTW_CHECK_OFFSET(DragonRoot, mSpeed_s, 0xa4);
        BOTW_CHECK_OFFSET(DragonRoot, mChemicalBulletArea_s, 0xa8);
        BOTW_CHECK_OFFSET(DragonRoot, mChemicalWindArea_s, 0xac);
        BOTW_CHECK_OFFSET(DragonRoot, mChemicalWindPower_s, 0xb0);
        BOTW_CHECK_OFFSET(DragonRoot, mChemicalWindLimitHeight_s, 0xb4);
        BOTW_CHECK_OFFSET(DragonRoot, mUpdraftPower_s, 0xb8);
        BOTW_CHECK_OFFSET(DragonRoot, mUpdraftTime_s, 0xbc);
        BOTW_CHECK_OFFSET(DragonRoot, mUpdraftBoost_s, 0xc0);
        BOTW_CHECK_OFFSET(DragonRoot, mInitBackRailDistance_s, 0xc4);
        BOTW_CHECK_OFFSET(DragonRoot, mIsEmitChemical_s, 0xc8);
        BOTW_CHECK_OFFSET(DragonRoot, mCommonTableName_s, 0xcc);
        BOTW_CHECK_OFFSET(DragonRoot, mTsunoTableName_s, 0xd4);
        BOTW_CHECK_OFFSET(DragonRoot, mTsumeTableName_s, 0xdc);
        BOTW_CHECK_OFFSET(DragonRoot, mKibaTableName_s, 0xe4);
        BOTW_CHECK_OFFSET(DragonRoot, mChemicalBulletActor_s, 0xec);
        BOTW_CHECK_OFFSET(DragonRoot, mDefaultMaterialAnmName_s, 0xf4);
        BOTW_CHECK_OFFSET(DragonRoot, mHornAnmName_s, 0xfc);
        BOTW_CHECK_OFFSET(DragonRoot, mCreateRailName_a, 0x104);
        BOTW_CHECK_OFFSET(DragonRoot, mField110, 0x110);
        BOTW_CHECK_OFFSET(DragonRoot, mField154, 0x154);
        BOTW_CHECK_OFFSET(DragonRoot, mFlags158, 0x158);
    }
};
BOTW_CHECK_SIZE(DragonRoot, 0x15c);

} // namespace uking::ai
