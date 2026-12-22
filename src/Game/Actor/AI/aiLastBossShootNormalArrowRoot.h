// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LastBossShootNormalArrowRoot : public ksys::act::ai::Ai {
  public:
    static void destroy(LastBossShootNormalArrowRoot* self, u32 flags);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mArrowNum_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAttackPowerForPlayer_s{};
    gptr<const be<f32>> mBattleNodeOffsetLR_s{};
    gptr<const be<f32>> mBattleNodeOffsetUD_s{};
    gptr<const be<bool>> mIsPrepreNextArrow_s{};
    sead::SafeString mArrowName_s{};
    sead::SafeString mPartsName_s{};
    gptr<const sead::Vector3f> mReflectOffset_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mArrowNum_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mAtMinDamage_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mAttackPower_s, 0x28);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mAttackPowerForPlayer_s, 0x2c);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mBattleNodeOffsetLR_s, 0x30);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mBattleNodeOffsetUD_s, 0x34);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mIsPrepreNextArrow_s, 0x38);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mArrowName_s, 0x3c);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mPartsName_s, 0x44);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mReflectOffset_s, 0x4c);
        BOTW_CHECK_OFFSET(LastBossShootNormalArrowRoot, mTargetPos_d, 0x50);
    }
};
BOTW_CHECK_SIZE(LastBossShootNormalArrowRoot, 0x54);

} // namespace uking::ai
