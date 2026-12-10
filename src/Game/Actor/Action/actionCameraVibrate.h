// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraVibrate : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsSound_s{};
    sead::SafeString mStartSoundName_s{};
    sead::SafeString mLoopSoundName_s{};
    gptr<const be<s32>> mCameraPattern_m{};
    gptr<const be<f32>> mCameraPower_m{};
    gptr<const be<f32>> mCameraRange_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CameraVibrate, mIsSound_s, 0x10);
        BOTW_CHECK_OFFSET(CameraVibrate, mStartSoundName_s, 0x14);
        BOTW_CHECK_OFFSET(CameraVibrate, mLoopSoundName_s, 0x1c);
        BOTW_CHECK_OFFSET(CameraVibrate, mCameraPattern_m, 0x24);
        BOTW_CHECK_OFFSET(CameraVibrate, mCameraPower_m, 0x28);
        BOTW_CHECK_OFFSET(CameraVibrate, mCameraRange_m, 0x2c);
    }
};
BOTW_CHECK_SIZE(CameraVibrate, 0x30);

} // namespace uking::action
