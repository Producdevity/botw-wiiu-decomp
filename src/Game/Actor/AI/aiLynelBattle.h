// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mCloseBattleRepeatMax_s{};
    gptr<const be<s32>> mThroughAttackRepeatNum_s{};
    gptr<const be<f32>> mCloseBattleStartDist_s{};
    gptr<const be<f32>> mCloseBattleStartAngle_s{};
    gptr<const be<f32>> mHornAttackRate_s{};
    gptr<const be<f32>> mRoarRate_s{};
    gptr<const be<f32>> mBreathStartLifeRate_s{};
    gptr<const be<f32>> mRoarStartLifeRate_s{};
    gptr<const be<f32>> mBattleEndDist_s{};
    gptr<const be<f32>> mSkipBreathRoarRate_s{};
    sead::SafeString mRoarFlamePartsKey_s{};
    sead::SafeString mBreathPartsKey0_s{};
    sead::SafeString mBreathPartsKey1_s{};
    sead::SafeString mBreathPartsKey2_s{};
    gptr<be<s32>> mLynelAIFlags_a{};
    be<s32> mCloseBattleRepeatCount{};
    be<s32> mThroughAttackRepeatCount{};
    BOTW_PAD(0x78, 0x08);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelBattle, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(LynelBattle, mCloseBattleRepeatMax_s, 0x24);
        BOTW_CHECK_OFFSET(LynelBattle, mThroughAttackRepeatNum_s, 0x28);
        BOTW_CHECK_OFFSET(LynelBattle, mCloseBattleStartDist_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelBattle, mCloseBattleStartAngle_s, 0x30);
        BOTW_CHECK_OFFSET(LynelBattle, mHornAttackRate_s, 0x34);
        BOTW_CHECK_OFFSET(LynelBattle, mRoarRate_s, 0x38);
        BOTW_CHECK_OFFSET(LynelBattle, mBreathStartLifeRate_s, 0x3c);
        BOTW_CHECK_OFFSET(LynelBattle, mRoarStartLifeRate_s, 0x40);
        BOTW_CHECK_OFFSET(LynelBattle, mBattleEndDist_s, 0x44);
        BOTW_CHECK_OFFSET(LynelBattle, mSkipBreathRoarRate_s, 0x48);
        BOTW_CHECK_OFFSET(LynelBattle, mRoarFlamePartsKey_s, 0x4c);
        BOTW_CHECK_OFFSET(LynelBattle, mBreathPartsKey0_s, 0x54);
        BOTW_CHECK_OFFSET(LynelBattle, mBreathPartsKey1_s, 0x5c);
        BOTW_CHECK_OFFSET(LynelBattle, mBreathPartsKey2_s, 0x64);
        BOTW_CHECK_OFFSET(LynelBattle, mLynelAIFlags_a, 0x6c);
        BOTW_CHECK_OFFSET(LynelBattle, mCloseBattleRepeatCount, 0x70);
        BOTW_CHECK_OFFSET(LynelBattle, mThroughAttackRepeatCount, 0x74);
    }
};
BOTW_CHECK_SIZE(LynelBattle, 0x80);

} // namespace uking::ai
