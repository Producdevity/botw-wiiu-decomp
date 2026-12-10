// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraRumbleStop : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mCamVibId_a{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CameraRumbleStop, mCamVibId_a, 0x10); }
};
BOTW_CHECK_SIZE(CameraRumbleStop, 0x14);

} // namespace uking::action
