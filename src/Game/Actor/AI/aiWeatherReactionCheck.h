// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WeatherReactionCheck : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mRandTime_s{};
    gptr<const be<bool>> mIsReactionRain_s{};
    gptr<const be<bool>> mIsReactionSnow_s{};
    gptr<const be<bool>> mIsReturnNormal_s{};
    gptr<const be<bool>> mIsForceChangeable_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WeatherReactionCheck, mRandTime_s, 0x20);
        BOTW_CHECK_OFFSET(WeatherReactionCheck, mIsReactionRain_s, 0x24);
        BOTW_CHECK_OFFSET(WeatherReactionCheck, mIsReactionSnow_s, 0x28);
        BOTW_CHECK_OFFSET(WeatherReactionCheck, mIsReturnNormal_s, 0x2c);
        BOTW_CHECK_OFFSET(WeatherReactionCheck, mIsForceChangeable_s, 0x30);
    }
};
BOTW_CHECK_SIZE(WeatherReactionCheck, 0x34);

} // namespace uking::ai
