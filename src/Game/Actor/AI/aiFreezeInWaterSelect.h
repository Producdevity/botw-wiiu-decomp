// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FreezeInWaterSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x10]{};
    gptr<const be<s32>> mIceBreakTime_s{};
    gptr<be<bool>> mIsKeepFreeze_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreezeInWaterSelect, mIceBreakTime_s, 0x30);
        BOTW_CHECK_OFFSET(FreezeInWaterSelect, mIsKeepFreeze_a, 0x34);
    }
};
BOTW_CHECK_SIZE(FreezeInWaterSelect, 0x38);

} // namespace uking::ai
