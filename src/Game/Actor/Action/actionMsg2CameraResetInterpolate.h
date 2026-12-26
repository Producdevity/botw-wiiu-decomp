// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Msg2CameraResetInterpolate : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mInterpolateParam_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Msg2CameraResetInterpolate, mInterpolateParam_d, 0x10);
    }
};
BOTW_CHECK_SIZE(Msg2CameraResetInterpolate, 0x14);

} // namespace uking::action
