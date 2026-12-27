// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::ai {

class AnimalEscapeAI : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x3c]{};
    gptr<const be<s32>> mNumTimesAllowStuck_s{};
    gptr<const be<f32>> mContinueDistance_s{};
    gptr<const be<f32>> mShouldEscapeDistance_s{};
    gptr<const be<f32>> mShouldEscapeDistanceRand_s{};
    gptr<const be<f32>> mPenaltyScale_s{};
    gptr<const be<f32>> mNavMeshRadiusScale_s{};
    gptr<const be<f32>> mFramesStuckOnTerrainAction_s{};
    gptr<const be<bool>> mIsSendGoalPos_s{};
    gptr<const be<bool>> mIsUseBeforeAction_s{};
    gptr<const be<bool>> mIsDynamicallyOffsetNavChar_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<be<bool>> mIsUseTerritory_a{};
    sead::Vector3f mStartPos{};
    BOTW_PAD(0x98, 0xc);
    sead::Vector3f mSavedNavOffset{};
    be<f32> mSavedNavRadius{};
    be<f32> mTimerB4{};
    be<f32> mTimerB8{};
    BOTW_PAD(0xbc, 0x4);
    be<f32> mTimerC0{};
    be<f32> mTimerC4{};
    be<f32> mTimerC8{};
    be<f32> mEscapeDistance{};
    be<s32> mStuckCount{};
    u8 mFlagD4{};
    BOTW_PAD(0xd5, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mNumTimesAllowStuck_s, 0x5c);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mContinueDistance_s, 0x60);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mShouldEscapeDistance_s, 0x64);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mShouldEscapeDistanceRand_s, 0x68);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mPenaltyScale_s, 0x6c);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mNavMeshRadiusScale_s, 0x70);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mFramesStuckOnTerrainAction_s, 0x74);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mIsSendGoalPos_s, 0x78);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mIsUseBeforeAction_s, 0x7c);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mIsDynamicallyOffsetNavChar_s, 0x80);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mTargetPos_d, 0x84);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mIsUseTerritory_a, 0x88);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mStartPos, 0x8c);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mSavedNavOffset, 0xa4);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mSavedNavRadius, 0xb0);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mTimerB4, 0xb4);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mTimerB8, 0xb8);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mTimerC0, 0xc0);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mTimerC4, 0xc4);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mTimerC8, 0xc8);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mEscapeDistance, 0xcc);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mStuckCount, 0xd0);
        BOTW_CHECK_OFFSET(AnimalEscapeAI, mFlagD4, 0xd4);
    }
};
BOTW_CHECK_SIZE(AnimalEscapeAI, 0xd8);

} // namespace uking::ai
