// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordCreateIronPile : public ksys::act::ai::Action {
  public:
    static void destroy(SiteBossSwordCreateIronPile* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mCreateNum_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAttackPowerForPlayer_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    gptr<const be<f32>> mAppearPosDist_s{};
    gptr<const be<f32>> mAppearPosHeight_s{};
    gptr<const be<f32>> mCreateWaitTime_s{};
    gptr<const be<f32>> mIgnitionInterval_s{};
    gptr<const be<f32>> mPileScale_s{};
    gptr<const be<f32>> mNotCreateRange_s{};
    gptr<const be<bool>> mIsRotate_s{};
    gptr<const be<bool>> mIsGuard_s{};
    gptr<const be<bool>> mIsChasePlayer_s{};
    gptr<const be<bool>> mIsRemainBoss_s{};
    sead::SafeString mWaitAS_s{};
    sead::SafeString mCreatePileAS_s{};
    sead::SafeString mThunderActorName_s{};
    gptr<const sead::Vector3f> mNotCreatePosBase_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mCreateNum_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mAttackPower_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mAtMinDamage_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mAttackPowerForPlayer_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mAddAttackPower_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mAppearPosDist_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mAppearPosHeight_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mCreateWaitTime_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mIgnitionInterval_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mPileScale_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mNotCreateRange_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mIsRotate_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mIsGuard_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mIsChasePlayer_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mIsRemainBoss_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mWaitAS_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mCreatePileAS_s, 0x54);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mThunderActorName_s, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mNotCreatePosBase_s, 0x64);
        BOTW_CHECK_OFFSET(SiteBossSwordCreateIronPile, mTargetPos_d, 0x68);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordCreateIronPile, 0x6c);

} // namespace uking::action
