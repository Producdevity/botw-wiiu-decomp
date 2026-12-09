// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChildDeviceReflectArrow : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xa0]{};
    gptr<const be<s32>> mReflectCountMax_s{};
    gptr<const be<f32>> mReflectAimSpeed_s{};
    gptr<const be<f32>> mReflectAccel_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChildDeviceReflectArrow, mReflectCountMax_s, 0xc0);
        BOTW_CHECK_OFFSET(ChildDeviceReflectArrow, mReflectAimSpeed_s, 0xc4);
        BOTW_CHECK_OFFSET(ChildDeviceReflectArrow, mReflectAccel_s, 0xc8);
    }
};
BOTW_CHECK_SIZE(ChildDeviceReflectArrow, 0xcc);

} // namespace uking::ai
