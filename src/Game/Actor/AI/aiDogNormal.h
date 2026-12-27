// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DogNormal : public ksys::act::ai::Ai {
  public:
    static DogNormal* construct(DogNormal* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    void leave_();

  protected:
    u8 mStatePad[0x27c]{};
    gptr<const be<s32>> mNumFriendlyFoodForLeadTreasure_s{};
    gptr<const be<f32>> mMaxFollowDist_s{};
    gptr<const be<f32>> mMaxFollowFriendDecayRate_s{};
    gptr<const be<f32>> mFoodFriendRate_s{};
    gptr<const be<f32>> mFoodFriendDist_s{};
    gptr<const be<f32>> mNearFriendRate_s{};
    gptr<const be<f32>> mNearFriendDist_s{};
    gptr<const be<f32>> mFarFriendDecayRate_s{};
    gptr<const be<f32>> mFarFriendDist_s{};
    gptr<const be<f32>> mFarFriendFriendlyDist_s{};
    gptr<const be<f32>> mAttackFriendDecayRate_s{};
    gptr<const be<f32>> mFriendTickRate_s{};
    gptr<const be<f32>> mNoMoveFriendDecayRate_s{};
    gptr<const be<f32>> mNoMoveThreshold_s{};
    gptr<const be<f32>> mFramesKeepMaxFriendly_s{};
    gptr<const be<f32>> mFramesStayAfterLead_s{};
    gptr<const be<f32>> mAngleTurnToPlayer_s{};
    be<f32> mFriendTickTimer{};
    be<f32> mFriendTickDuration{};
    BOTW_PAD(0x2e8, 0x04);
    be<u32> mPrevPlayerPosX{};
    be<u32> mPrevPlayerPosY{};
    be<u32> mPrevPlayerPosZ{};
    sead::Vector3f mPlayerPos{};
    be<u32> mHomePosX{};
    be<u32> mHomePosY{};
    be<u32> mHomePosZ{};
    be<f32> mHomeGroundY{};
    be<f32> mFriendliness{};
    BOTW_PAD(0x318, 0x04);
    be<u16> mDogFlags{};
    BOTW_PAD(0x31e, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DogNormal, mNumFriendlyFoodForLeadTreasure_s, 0x29c);
        BOTW_CHECK_OFFSET(DogNormal, mMaxFollowDist_s, 0x2a0);
        BOTW_CHECK_OFFSET(DogNormal, mMaxFollowFriendDecayRate_s, 0x2a4);
        BOTW_CHECK_OFFSET(DogNormal, mFoodFriendRate_s, 0x2a8);
        BOTW_CHECK_OFFSET(DogNormal, mFoodFriendDist_s, 0x2ac);
        BOTW_CHECK_OFFSET(DogNormal, mNearFriendRate_s, 0x2b0);
        BOTW_CHECK_OFFSET(DogNormal, mNearFriendDist_s, 0x2b4);
        BOTW_CHECK_OFFSET(DogNormal, mFarFriendDecayRate_s, 0x2b8);
        BOTW_CHECK_OFFSET(DogNormal, mFarFriendDist_s, 0x2bc);
        BOTW_CHECK_OFFSET(DogNormal, mFarFriendFriendlyDist_s, 0x2c0);
        BOTW_CHECK_OFFSET(DogNormal, mAttackFriendDecayRate_s, 0x2c4);
        BOTW_CHECK_OFFSET(DogNormal, mFriendTickRate_s, 0x2c8);
        BOTW_CHECK_OFFSET(DogNormal, mNoMoveFriendDecayRate_s, 0x2cc);
        BOTW_CHECK_OFFSET(DogNormal, mNoMoveThreshold_s, 0x2d0);
        BOTW_CHECK_OFFSET(DogNormal, mFramesKeepMaxFriendly_s, 0x2d4);
        BOTW_CHECK_OFFSET(DogNormal, mFramesStayAfterLead_s, 0x2d8);
        BOTW_CHECK_OFFSET(DogNormal, mAngleTurnToPlayer_s, 0x2dc);
        BOTW_CHECK_OFFSET(DogNormal, mFriendTickTimer, 0x2e0);
        BOTW_CHECK_OFFSET(DogNormal, mFriendTickDuration, 0x2e4);
        BOTW_CHECK_OFFSET(DogNormal, mPrevPlayerPosX, 0x2ec);
        BOTW_CHECK_OFFSET(DogNormal, mPrevPlayerPosY, 0x2f0);
        BOTW_CHECK_OFFSET(DogNormal, mPrevPlayerPosZ, 0x2f4);
        BOTW_CHECK_OFFSET(DogNormal, mPlayerPos, 0x2f8);
        BOTW_CHECK_OFFSET(DogNormal, mHomePosX, 0x304);
        BOTW_CHECK_OFFSET(DogNormal, mHomePosY, 0x308);
        BOTW_CHECK_OFFSET(DogNormal, mHomePosZ, 0x30c);
        BOTW_CHECK_OFFSET(DogNormal, mHomeGroundY, 0x310);
        BOTW_CHECK_OFFSET(DogNormal, mFriendliness, 0x314);
        BOTW_CHECK_OFFSET(DogNormal, mDogFlags, 0x31c);
    }
};
BOTW_CHECK_SIZE(DogNormal, 0x320);

} // namespace uking::ai
