// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonRotateSymmetry : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mInitDgnPriority_m, 0x10);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mCameraPattern_m, 0x14);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mRemainsPartType_m, 0x18);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mTiltAngle_m, 0x1c);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mTiltAngularSpeed_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mInitDgnRotRad_m, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mCameraPower_m, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateSymmetry, mCameraRange_m, 0x2c);
    }
};
BOTW_CHECK_SIZE(DungeonRotateSymmetry, 0x30);

} // namespace uking::action
