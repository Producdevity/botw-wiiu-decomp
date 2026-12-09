// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Grab : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mGrabIdx_s{};
    gptr<const be<f32>> mCheckRadius_s{};
    gptr<const be<f32>> mCheckSpeed_s{};
    gptr<const sead::Vector3f> mAttOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Grab, mGrabIdx_s, 0x18);
        BOTW_CHECK_OFFSET(Grab, mCheckRadius_s, 0x1c);
        BOTW_CHECK_OFFSET(Grab, mCheckSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(Grab, mAttOffset_s, 0x24);
    }
};
BOTW_CHECK_SIZE(Grab, 0x28);

} // namespace uking::action
