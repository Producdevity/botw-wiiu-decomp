// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WaitForCloseOrWaterSide : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x10]{};
    gptr<const be<f32>> mDistFromWater_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitForCloseOrWaterSide, mDistFromWater_s, 0x30);
    }
};
BOTW_CHECK_SIZE(WaitForCloseOrWaterSide, 0x34);

} // namespace uking::ai
