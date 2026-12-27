// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonRotateGyro : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mSlerpRatio_s{};
    gptr<const be<bool>> mIsUseInstParamSlerpRatio_s{};
    gptr<const be<s32>> mInitDgnPriority_m{};
    gptr<const be<f32>> mGyroSlerpRatio_m{};
    be<u32> mCtrlArg20{};
    be<u32> mCtrlArg24{};
    sead::Vector3f mCachedAxes[3]{};
    be<f32> mCurRotMtx[3][3]{};
    be<f32> mBaseGyroMtx[3][3]{};
    be<f32> mInitCamMtx[3][3]{};
    be<f32> mPrevRotMtx[3][3]{};
    gptr<void> mSoundHandle{};
    be<f32> mSpeedHistory[6]{};
    be<s32> mSpeedHistoryIdx{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mSlerpRatio_s, 0x10);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mIsUseInstParamSlerpRatio_s, 0x14);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mInitDgnPriority_m, 0x18);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mGyroSlerpRatio_m, 0x1c);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mCtrlArg20, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mCtrlArg24, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mCachedAxes, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mCurRotMtx, 0x4c);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mBaseGyroMtx, 0x70);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mInitCamMtx, 0x94);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mPrevRotMtx, 0xb8);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mSoundHandle, 0xdc);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mSpeedHistory, 0xe0);
        BOTW_CHECK_OFFSET(DungeonRotateGyro, mSpeedHistoryIdx, 0xf8);
    }
};
BOTW_CHECK_SIZE(DungeonRotateGyro, 0xfc);

/// Rotates from one rotation matrix towards another by a ratio from 0 to 1. `out` can be `from`.
void slerpRotation(be<f32> (*out)[3], const be<f32> (*from)[3], const be<f32> (*to)[3], f32 ratio);

} // namespace uking::action
