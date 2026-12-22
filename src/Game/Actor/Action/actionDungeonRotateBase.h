// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonRotateBase : public ksys::act::ai::Action {
  public:
    static void destroy(DungeonRotateBase* self, u32 flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mRotateAxisIndex_s{};
    gptr<const be<s32>> mInitDgnPriority_m{};
    gptr<const be<s32>> mCameraPattern_m{};
    gptr<const be<s32>> mRemainsPartType_m{};
    gptr<const be<f32>> mTiltAngularSpeed_m{};
    gptr<const be<f32>> mInitDgnRotRad_m{};
    gptr<const be<f32>> mCameraPower_m{};
    gptr<const be<f32>> mCameraRange_m{};
    gptr<const be<f32>> mVelocityControlRate_m{};
    gptr<const be<f32>> mAngleVelocityControlAccelDeg_m{};
    BOTW_PAD(0x38, 0x28);
    gptr<void> mSoundHandleA{};
    gptr<void> mSoundHandleB{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateBase, mRotateAxisIndex_s, 0x10);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mInitDgnPriority_m, 0x14);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mCameraPattern_m, 0x18);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mRemainsPartType_m, 0x1c);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mTiltAngularSpeed_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mInitDgnRotRad_m, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mCameraPower_m, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mCameraRange_m, 0x2c);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mVelocityControlRate_m, 0x30);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mAngleVelocityControlAccelDeg_m, 0x34);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mSoundHandleA, 0x60);
        BOTW_CHECK_OFFSET(DungeonRotateBase, mSoundHandleB, 0x64);
    }
};
BOTW_CHECK_SIZE(DungeonRotateBase, 0x68);

} // namespace uking::action
