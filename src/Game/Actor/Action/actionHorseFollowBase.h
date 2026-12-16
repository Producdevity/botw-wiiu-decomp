// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseFollowBase : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mUseGearType_s{};
    gptr<const be<f32>> mWaitDistanceToLeader_s{};
    gptr<const be<f32>> mGear1DistanceToLeader_s{};
    gptr<const be<f32>> mGear2DistanceToLeader_s{};
    gptr<const be<f32>> mGear3DistanceToLeader_s{};
    gptr<const be<f32>> mDistanceFactorAtGearDown_s{};
    gptr<const be<f32>> mWaitDistanceIncreaseDistance_s{};
    gptr<const be<f32>> mWaitDistanceIncreasePerFrame_s{};
    gptr<const be<f32>> mAutoStopAndTurnDistance_s{};
    gptr<const be<f32>> mDesiredDirAngleDeltaSecMax_s{};
    gptr<const be<f32>> mNavMeshCharacterRadiusScale_s{};
    gptr<const be<bool>> mCanUseHorseGearInput_s{};
    gptr<const be<bool>> mIsAutoGearDownEnabled_s{};
    gptr<const be<bool>> mIsEndAtAutoStop_s{};
    gptr<const be<bool>> mUseMinRadius_s{};
    gptr<const be<bool>> mIsAvoidNavMeshActor_s{};
    gptr<const be<bool>> mIsTargetPosEqualToLeaderPos_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<s32> mNavState{};
    be<f32> mSavedRadius{};
    be<f32> mElapsedTime{};
    be<u8> mFlag64{};
    BOTW_PAD(0x65, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseFollowBase, mUseGearType_s, 0x10);
        BOTW_CHECK_OFFSET(HorseFollowBase, mWaitDistanceToLeader_s, 0x14);
        BOTW_CHECK_OFFSET(HorseFollowBase, mGear1DistanceToLeader_s, 0x18);
        BOTW_CHECK_OFFSET(HorseFollowBase, mGear2DistanceToLeader_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseFollowBase, mGear3DistanceToLeader_s, 0x20);
        BOTW_CHECK_OFFSET(HorseFollowBase, mDistanceFactorAtGearDown_s, 0x24);
        BOTW_CHECK_OFFSET(HorseFollowBase, mWaitDistanceIncreaseDistance_s, 0x28);
        BOTW_CHECK_OFFSET(HorseFollowBase, mWaitDistanceIncreasePerFrame_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseFollowBase, mAutoStopAndTurnDistance_s, 0x30);
        BOTW_CHECK_OFFSET(HorseFollowBase, mDesiredDirAngleDeltaSecMax_s, 0x34);
        BOTW_CHECK_OFFSET(HorseFollowBase, mNavMeshCharacterRadiusScale_s, 0x38);
        BOTW_CHECK_OFFSET(HorseFollowBase, mCanUseHorseGearInput_s, 0x3c);
        BOTW_CHECK_OFFSET(HorseFollowBase, mIsAutoGearDownEnabled_s, 0x40);
        BOTW_CHECK_OFFSET(HorseFollowBase, mIsEndAtAutoStop_s, 0x44);
        BOTW_CHECK_OFFSET(HorseFollowBase, mUseMinRadius_s, 0x48);
        BOTW_CHECK_OFFSET(HorseFollowBase, mIsAvoidNavMeshActor_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseFollowBase, mIsTargetPosEqualToLeaderPos_s, 0x50);
        BOTW_CHECK_OFFSET(HorseFollowBase, mTargetPos_d, 0x54);
        BOTW_CHECK_OFFSET(HorseFollowBase, mNavState, 0x58);
        BOTW_CHECK_OFFSET(HorseFollowBase, mSavedRadius, 0x5c);
        BOTW_CHECK_OFFSET(HorseFollowBase, mElapsedTime, 0x60);
        BOTW_CHECK_OFFSET(HorseFollowBase, mFlag64, 0x64);
    }
};
BOTW_CHECK_SIZE(HorseFollowBase, 0x68);

} // namespace uking::action
