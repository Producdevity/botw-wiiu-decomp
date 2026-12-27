// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BokoblinArrowBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mHoldInterval_s{};
    gptr<const be<s32>> mHoldIntervalLast_s{};
    gptr<const be<s32>> mHoldIntervalRand_s{};
    gptr<const be<f32>> mLeaveStartDist_s{};
    gptr<const be<f32>> mLeaveEndDist_s{};
    gptr<const be<s32>> mLeaveWaitTime_s{};
    gptr<const be<s32>> mLeaveTime_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mOutDistVMin_s{};
    gptr<const be<f32>> mOutDistVMax_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mBlindlyAttackMinNum_s{};
    gptr<const be<s32>> mBlindlyAttackMaxNum_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mShootDistRatio_s{};
    gptr<const be<bool>> mIsEndAfterAttack_s{};
    gptr<const be<bool>> mIsUpdateNoticeState_s{};
    u8 mStatePad68[0x3c]{};
    be<s32> mBlindlyAttackCountA4{};
    be<s32> mBlindlyAttackMaxA8{};
    be<f32> mTargetPosX{};
    be<f32> mTargetPosY{};
    be<f32> mTargetPosZ{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mHoldInterval_s, 0x20);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mHoldIntervalLast_s, 0x24);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mHoldIntervalRand_s, 0x28);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mLeaveStartDist_s, 0x2c);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mLeaveEndDist_s, 0x30);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mLeaveWaitTime_s, 0x34);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mLeaveTime_s, 0x38);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mBaseDist_s, 0x3c);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mOutDist_s, 0x40);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mOutDistVMin_s, 0x44);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mOutDistVMax_s, 0x48);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mWeaponIdx_s, 0x4c);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mBlindlyAttackMinNum_s, 0x50);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mBlindlyAttackMaxNum_s, 0x54);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mTargetPos_d, 0x58);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mShootDistRatio_s, 0x5c);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mIsEndAfterAttack_s, 0x60);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mIsUpdateNoticeState_s, 0x64);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mBlindlyAttackCountA4, 0xa4);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mBlindlyAttackMaxA8, 0xa8);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mTargetPosX, 0xac);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mTargetPosY, 0xb0);
        BOTW_CHECK_OFFSET(BokoblinArrowBattle, mTargetPosZ, 0xb4);
    }
};
BOTW_CHECK_SIZE(BokoblinArrowBattle, 0xb8);

} // namespace uking::ai
