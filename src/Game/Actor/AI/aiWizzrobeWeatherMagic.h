// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WizzrobeWeatherMagic : public ksys::act::ai::Ai {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct WeatherHandleView {
        BOTW_PAD(0x00, 0x8);
        be<u32> mState{};
    };
    BOTW_CHECK_OFFSET(WeatherHandleView, mState, 0x8);

    gptr<void> mWizzrobeMagicWeatherUnit_a{};
    gptr<const be<f32>> mRiseLength_s{};
    gptr<const be<f32>> mTimer_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x30, 0x18);
    gptr<WeatherHandleView> mWeatherHandle{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeWeatherMagic, mWizzrobeMagicWeatherUnit_a, 0x20);
        BOTW_CHECK_OFFSET(WizzrobeWeatherMagic, mRiseLength_s, 0x24);
        BOTW_CHECK_OFFSET(WizzrobeWeatherMagic, mTimer_s, 0x28);
        BOTW_CHECK_OFFSET(WizzrobeWeatherMagic, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(WizzrobeWeatherMagic, mWeatherHandle, 0x48);
    }
};
BOTW_CHECK_SIZE(WizzrobeWeatherMagic, 0x4c);

} // namespace uking::ai
