// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WizzrobeRoot : public ksys::act::ai::Ai {
  public:
    static WizzrobeRoot* construct(WizzrobeRoot* self, const InitArg* arg);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<s32>> mMagicTargetIdx_s{};
    sead::SafeString mStartASName_s{};
    sead::SafeString mStopASName_s{};
    gptr<void> mWizzrobeMagicWeatherUnit_a{};
    BOTW_PAD(0x148, 0xb4);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeRoot, mMagicTargetIdx_s, 0x130);
        BOTW_CHECK_OFFSET(WizzrobeRoot, mStartASName_s, 0x134);
        BOTW_CHECK_OFFSET(WizzrobeRoot, mStopASName_s, 0x13c);
        BOTW_CHECK_OFFSET(WizzrobeRoot, mWizzrobeMagicWeatherUnit_a, 0x144);
    }
};
BOTW_CHECK_SIZE(WizzrobeRoot, 0x1fc);

} // namespace uking::ai
