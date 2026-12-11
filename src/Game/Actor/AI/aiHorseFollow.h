// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseFollow : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mDistanceSuccessEnd_s{};
    gptr<const be<f32>> mDistanceMovingToward_s{};
    gptr<const be<f32>> mDistanceRequestingPath_s{};
    gptr<const be<f32>> mDistanceGivingUp_s{};
    gptr<const be<f32>> mDistanceThresholdCry_s{};
    gptr<const be<f32>> mDistanceCheckAvoidance_s{};
    gptr<const be<f32>> mTargetVelocitySuccessEnd_s{};
    gptr<const be<f32>> mUpdateTargetPosFrames_s{};
    gptr<const be<f32>> mUpdateTargetPosFramesNear_s{};
    gptr<const be<f32>> mSuccessEndDelays_s{};
    gptr<const be<f32>> mSideDistance_s{};
    gptr<const be<f32>> mTargetVelocityDistanceSec_s{};
    gptr<const be<bool>> mIsAvoidNavMeshActor_s{};
    gptr<const be<bool>> mIsTargetPosEqualToLeaderPos_s{};
    gptr<const be<bool>> mCanIgnorePlayer_s{};
    gptr<const sead::Vector3f> mSelfPositionOffsetLocal_s{};
    gptr<be<f32>> mDistanceKept_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    be<f32> mFloat68{};
    be<f32> mFloat6C{};
    be<f32> mFloat70{};
    be<s32> mAvoidHandle74{};
    u8 mPad78[2]{};
    u8 mFlags7A{};
    u8 mPad7B{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseFollow, mDistanceSuccessEnd_s, 0x20);
        BOTW_CHECK_OFFSET(HorseFollow, mDistanceMovingToward_s, 0x24);
        BOTW_CHECK_OFFSET(HorseFollow, mDistanceRequestingPath_s, 0x28);
        BOTW_CHECK_OFFSET(HorseFollow, mDistanceGivingUp_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseFollow, mDistanceThresholdCry_s, 0x30);
        BOTW_CHECK_OFFSET(HorseFollow, mDistanceCheckAvoidance_s, 0x34);
        BOTW_CHECK_OFFSET(HorseFollow, mTargetVelocitySuccessEnd_s, 0x38);
        BOTW_CHECK_OFFSET(HorseFollow, mUpdateTargetPosFrames_s, 0x3c);
        BOTW_CHECK_OFFSET(HorseFollow, mUpdateTargetPosFramesNear_s, 0x40);
        BOTW_CHECK_OFFSET(HorseFollow, mSuccessEndDelays_s, 0x44);
        BOTW_CHECK_OFFSET(HorseFollow, mSideDistance_s, 0x48);
        BOTW_CHECK_OFFSET(HorseFollow, mTargetVelocityDistanceSec_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseFollow, mIsAvoidNavMeshActor_s, 0x50);
        BOTW_CHECK_OFFSET(HorseFollow, mIsTargetPosEqualToLeaderPos_s, 0x54);
        BOTW_CHECK_OFFSET(HorseFollow, mCanIgnorePlayer_s, 0x58);
        BOTW_CHECK_OFFSET(HorseFollow, mSelfPositionOffsetLocal_s, 0x5c);
        BOTW_CHECK_OFFSET(HorseFollow, mDistanceKept_d, 0x60);
        BOTW_CHECK_OFFSET(HorseFollow, mTargetActor_d, 0x64);
        BOTW_CHECK_OFFSET(HorseFollow, mFloat68, 0x68);
        BOTW_CHECK_OFFSET(HorseFollow, mFloat6C, 0x6c);
        BOTW_CHECK_OFFSET(HorseFollow, mFloat70, 0x70);
        BOTW_CHECK_OFFSET(HorseFollow, mAvoidHandle74, 0x74);
        BOTW_CHECK_OFFSET(HorseFollow, mFlags7A, 0x7a);
    }
};
BOTW_CHECK_SIZE(HorseFollow, 0x7c);

} // namespace uking::ai
