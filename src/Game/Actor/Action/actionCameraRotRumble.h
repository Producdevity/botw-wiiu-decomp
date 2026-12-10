// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraRotRumble : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mPattern_d{};
    gptr<be<s32>> mCount_d{};
    gptr<be<f32>> mPower_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CameraRotRumble, mPattern_d, 0x10);
        BOTW_CHECK_OFFSET(CameraRotRumble, mCount_d, 0x14);
        BOTW_CHECK_OFFSET(CameraRotRumble, mPower_d, 0x18);
    }
};
BOTW_CHECK_SIZE(CameraRotRumble, 0x1c);

} // namespace uking::action
