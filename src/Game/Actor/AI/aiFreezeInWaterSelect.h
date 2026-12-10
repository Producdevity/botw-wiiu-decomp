// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiInWaterSelect.h"

namespace uking::ai {

class FreezeInWaterSelect : public InWaterSelect {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<s32>> mIceBreakTime_s{};
    gptr<be<bool>> mIsKeepFreeze_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreezeInWaterSelect, mIceBreakTime_s, 0x30);
        BOTW_CHECK_OFFSET(FreezeInWaterSelect, mIsKeepFreeze_a, 0x34);
    }
};
BOTW_CHECK_SIZE(FreezeInWaterSelect, 0x38);

} // namespace uking::ai
