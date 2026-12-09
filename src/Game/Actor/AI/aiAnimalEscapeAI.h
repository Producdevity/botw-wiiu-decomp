// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalEscapeAI : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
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
    }
};
BOTW_CHECK_SIZE(AnimalEscapeAI, 0x8c);

} // namespace uking::ai
