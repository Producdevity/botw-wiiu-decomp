// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniBattle : public ksys::act::ai::Ai {
  public:
    static GuardianMiniBattle* construct(GuardianMiniBattle* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x28]{};
    u8 mFlag48{};
    u8 mPad49[3]{};
    sead::SafeString mRootNodeName_s{};
    sead::SafeString mArm1NodeName_s{};
    sead::SafeString mArm2NodeName_s{};
    sead::SafeString mArm3NodeName_s{};
    gptr<const be<s32>> mASSlotRight_s{};
    gptr<const be<s32>> mASSlotLeft_s{};
    gptr<const be<s32>> mASSlotBack_s{};
    gptr<const be<s32>> mRollingInterval_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<bool>> mIsIgnoreArmCondition_s{};
    gptr<const be<s32>> mTurnMoveTime_s{};
    gptr<const be<s32>> mTurnMovePer_s{};
    gptr<const be<f32>> mTurnMoveStartDist_s{};
    gptr<const be<s32>> mCounterStartDamageCount_s{};
    gptr<const be<s32>> mCounterStartTime_s{};
    gptr<const be<bool>> mCheckOnNoNavMesh_s{};
    gptr<be<s32>> mDamagedCount_a{};
    u8 mFlagA4{};
    u8 mFlagA5{};
    u8 mPadA6[0x32]{};
    be<f32> mRollingTimerA{};
    be<f32> mRollingTimerB{};
    be<f32> mRollingTimerC{};
    u8 mPadE4[0x0c]{};
    be<f32> mCounterTimerA{};
    be<f32> mCounterTimerB{};
    be<f32> mCounterTimerC{};
    be<f32> mSubTimerA{};
    be<f32> mSubTimerB{};
    be<f32> mSubTimerC{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mFlag48, 0x48);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mRootNodeName_s, 0x4c);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mArm1NodeName_s, 0x54);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mArm2NodeName_s, 0x5c);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mArm3NodeName_s, 0x64);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mASSlotRight_s, 0x6c);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mASSlotLeft_s, 0x70);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mASSlotBack_s, 0x74);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mRollingInterval_s, 0x78);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mBaseDist_s, 0x7c);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mFarDist_s, 0x80);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mIsIgnoreArmCondition_s, 0x84);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mTurnMoveTime_s, 0x88);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mTurnMovePer_s, 0x8c);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mTurnMoveStartDist_s, 0x90);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mCounterStartDamageCount_s, 0x94);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mCounterStartTime_s, 0x98);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mCheckOnNoNavMesh_s, 0x9c);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mDamagedCount_a, 0xa0);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mFlagA4, 0xa4);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mFlagA5, 0xa5);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mRollingTimerA, 0xd8);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mCounterTimerA, 0xf0);
        BOTW_CHECK_OFFSET(GuardianMiniBattle, mSubTimerA, 0xfc);
    }
};
BOTW_CHECK_SIZE(GuardianMiniBattle, 0x108);

} // namespace uking::ai
