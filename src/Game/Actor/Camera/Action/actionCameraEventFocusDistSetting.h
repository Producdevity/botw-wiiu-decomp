// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CameraEventFocusDistSetting : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<be<s32>> mClipIndex_d{};
    gptr<be<f32>> mFocusDistStart_d{};
    gptr<be<f32>> mFocusDistEnd_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CameraEventFocusDistSetting, mClipIndex_d, 0x18);
        BOTW_CHECK_OFFSET(CameraEventFocusDistSetting, mFocusDistStart_d, 0x1c);
        BOTW_CHECK_OFFSET(CameraEventFocusDistSetting, mFocusDistEnd_d, 0x20);
    }
};
BOTW_CHECK_SIZE(CameraEventFocusDistSetting, 0x24);

} // namespace uking::action
