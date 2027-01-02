// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LumberjackFallenTree : public ksys::act::ai::Ai {
  public:
    static LumberjackFallenTree* construct(LumberjackFallenTree* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void loadParams_();

    bool hasUpdateForPreDeleteCb();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<f32>> mToLogAngVel_s{};
    gptr<const be<f32>> mMaxCheckAng_s{};
    gptr<const be<f32>> mCheckDis_s{};
    gptr<const be<f32>> mCheckHeightRate_s{};
    gptr<const be<f32>> mTerrorRegistAng_s{};
    gptr<const be<f32>> mTerrorUnregistTimelimit_s{};
    gptr<const be<f32>> mNoiseLevel_s{};
    gptr<const be<bool>> mIsCheckHeight_s{};
    gptr<const sead::Vector3f> mTerrorOffsetPos4Falling_s{};
    gptr<be<s32>> mLumberjackType_a{};
    gptr<sead::Vector3f> mForceSetDropPos_a{};
    gptr<sead::Vector3f> mMoveDirection_a{};
    gptr<void> mTerrorHelper{};
    BOTW_PAD(0x84, 0x110);
    be<f32> mTreeHeight{};
    sead::Vector3f mDropPos{};
    sead::Vector3f mBaseUp{};
    be<f32> mCheckHeight{};
    be<f32> mTerrorTimer{};
    u8 mHasLanded{};
    u8 mIsTerrorRegistered{};
    u8 mHasBonePair{};
    u8 mPad1bb{};
    gptr<void> mBonePairPtr{};
    be<u32> mBonePairToken{};
    be<s32> mStopCount{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mToLogAngVel_s, 0x50);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mMaxCheckAng_s, 0x54);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mCheckDis_s, 0x58);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mCheckHeightRate_s, 0x5c);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mTerrorRegistAng_s, 0x60);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mTerrorUnregistTimelimit_s, 0x64);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mNoiseLevel_s, 0x68);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mIsCheckHeight_s, 0x6c);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mTerrorOffsetPos4Falling_s, 0x70);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mLumberjackType_a, 0x74);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mForceSetDropPos_a, 0x78);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mMoveDirection_a, 0x7c);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mTerrorHelper, 0x80);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mTreeHeight, 0x194);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mDropPos, 0x198);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mBaseUp, 0x1a4);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mCheckHeight, 0x1b0);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mTerrorTimer, 0x1b4);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mHasLanded, 0x1b8);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mIsTerrorRegistered, 0x1b9);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mHasBonePair, 0x1ba);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mBonePairPtr, 0x1bc);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mBonePairToken, 0x1c0);
        BOTW_CHECK_OFFSET(LumberjackFallenTree, mStopCount, 0x1c4);
    }
};
BOTW_CHECK_SIZE(LumberjackFallenTree, 0x1c8);

} // namespace uking::ai
