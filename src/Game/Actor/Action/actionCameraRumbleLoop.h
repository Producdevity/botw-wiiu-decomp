// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraRumbleLoop : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mPattern_d{};
    gptr<be<f32>> mPower_d{};
    gptr<be<bool>> mSideways_d{};
    gptr<be<s32>> mCamVibId_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CameraRumbleLoop, mPattern_d, 0x10);
        BOTW_CHECK_OFFSET(CameraRumbleLoop, mPower_d, 0x14);
        BOTW_CHECK_OFFSET(CameraRumbleLoop, mSideways_d, 0x18);
        BOTW_CHECK_OFFSET(CameraRumbleLoop, mCamVibId_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(CameraRumbleLoop, 0x20);

} // namespace uking::action
