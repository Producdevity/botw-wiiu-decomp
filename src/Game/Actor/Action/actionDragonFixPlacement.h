// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonFixPlacement : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<s32>> mBlendStartFrame_s{};
    gptr<const be<s32>> mHeadFixedModeTime_s{};
    gptr<const be<s32>> mRailAdjustModeTime_s{};
    gptr<const be<s32>> mCameraVibStartFrame_s{};
    gptr<const be<s32>> mCameraVibLoop_s{};
    gptr<const be<f32>> mBlendStartRate_s{};
    gptr<const be<f32>> mBlendTime_s{};
    gptr<const be<f32>> mCameraVibPower_s{};
    gptr<const be<f32>> mCameraVibRange_s{};
    gptr<const sead::Vector3f> mRotate_s{};
    gptr<const sead::Vector3f> mPosition_s{};
    be<f32> mTimer{};
    be<f32> mBlendRate{};
    be<u8> mCamVibStarted1{};
    be<u8> mCamVibStarted2{};
    u8 mPad5A[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonFixPlacement, mBlendStartFrame_s, 0x24);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mHeadFixedModeTime_s, 0x28);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mRailAdjustModeTime_s, 0x2c);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mCameraVibStartFrame_s, 0x30);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mCameraVibLoop_s, 0x34);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mBlendStartRate_s, 0x38);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mBlendTime_s, 0x3c);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mCameraVibPower_s, 0x40);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mCameraVibRange_s, 0x44);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mRotate_s, 0x48);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mPosition_s, 0x4c);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mTimer, 0x50);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mBlendRate, 0x54);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mCamVibStarted1, 0x58);
        BOTW_CHECK_OFFSET(DragonFixPlacement, mCamVibStarted2, 0x59);
    }
};
BOTW_CHECK_SIZE(DragonFixPlacement, 0x5c);

} // namespace uking::action
