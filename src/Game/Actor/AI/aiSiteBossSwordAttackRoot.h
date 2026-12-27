// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSwordAttackRoot : public ksys::act::ai::Ai {
  public:
    static void destroy(SiteBossSwordAttackRoot* self, u32 flags);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mCloseAttackRate_s{};
    gptr<const be<s32>> mChemicalPlusRate_s{};
    gptr<const be<s32>> mThrowAttackPower_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    gptr<const be<s32>> mThrowMinDamage_s{};
    gptr<const be<s32>> mThrowRate_s{};
    gptr<const be<s32>> mPillarMax_s{};
    gptr<const be<s32>> mElectricCounterMax_s{};
    gptr<const be<f32>> mChemicalPlusHPRate_s{};
    gptr<const be<f32>> mShieldRepairTime_s{};
    gptr<const be<f32>> mFirstAttackHPRate_s{};
    gptr<const be<f32>> mSecondAttackHPRate_s{};
    gptr<const be<f32>> mBeamAttackHPRate_s{};
    gptr<const be<f32>> mElectricBallScaleTime_s{};
    gptr<const be<f32>> mElectricBallScale_s{};
    gptr<const be<f32>> mElectricBallRange_s{};
    gptr<const be<f32>> mThrowDist_s{};
    sead::SafeString mDemoName_s{};
    sead::SafeString mEntryPointName_s{};
    sead::SafeString mThrowActorName_s{};
    gptr<be<bool>> mIsCancelAttack_d{};
    BOTW_PAD(0x80, 0x10);
    be<u16> mField90{};
    BOTW_PAD(0x92, 0x2);
    be<s32> mElectricCounter{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mCloseAttackRate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mChemicalPlusRate_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mThrowAttackPower_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mAddAttackPower_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mThrowMinDamage_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mThrowRate_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mPillarMax_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mElectricCounterMax_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mChemicalPlusHPRate_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mShieldRepairTime_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mFirstAttackHPRate_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mSecondAttackHPRate_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mBeamAttackHPRate_s, 0x50);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mElectricBallScaleTime_s, 0x54);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mElectricBallScale_s, 0x58);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mElectricBallRange_s, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mThrowDist_s, 0x60);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mDemoName_s, 0x64);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mEntryPointName_s, 0x6c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mThrowActorName_s, 0x74);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mIsCancelAttack_d, 0x7c);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mField90, 0x90);
        BOTW_CHECK_OFFSET(SiteBossSwordAttackRoot, mElectricCounter, 0x94);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordAttackRoot, 0x98);

} // namespace uking::ai
