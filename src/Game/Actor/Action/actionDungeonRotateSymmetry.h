// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include <math/seadVector.h>

namespace uking::action {

class DungeonRotateSymmetry : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mInitDgnPriority_m{};
    gptr<const be<s32>> mCameraPattern_m{};
    gptr<const be<s32>> mRemainsPartType_m{};
    gptr<const be<f32>> mTiltAngle_m{};
    gptr<const be<f32>> mTiltAngularSpeed_m{};
    gptr<const be<f32>> mInitDgnRotRad_m{};
    gptr<const be<f32>> mCameraPower_m{};
    gptr<const be<f32>> mCameraRange_m{};
    sead::Vector3f mAxis30{};
    be<f32> mTargetAngle3c{};
    be<f32> mCurAngle40{};
    be<f32> mAngSpeedRad44{};
    be<u32> mSaved3b8{};
    be<s32> mIdx4c{};
    be<u8> mRotDir50{};
    be<u8> mFlag51{};
    be<u8> mFlag52{};
    be<u8> mPad53{};
    gptr<void> mObj54{};
    be<u32> mState58{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mInitDgnPriority_m, 0x10);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mCameraPattern_m, 0x14);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mRemainsPartType_m, 0x18);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mTiltAngle_m, 0x1c);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mTiltAngularSpeed_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mInitDgnRotRad_m, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mCameraPower_m, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mCameraRange_m, 0x2c);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mAxis30, 0x30);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mTargetAngle3c, 0x3c);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mCurAngle40, 0x40);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mAngSpeedRad44, 0x44);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mSaved3b8, 0x48);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mIdx4c, 0x4c);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mRotDir50, 0x50);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mFlag51, 0x51);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mFlag52, 0x52);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mObj54, 0x54);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mState58, 0x58);
    }
};
BOTW_CHECK_SIZE(DungeonRotateSymmetry, 0x5c);

} // namespace uking::action
