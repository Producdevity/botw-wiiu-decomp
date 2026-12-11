// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WizzrobeWeatherMagic : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct WeatherHandleView {
        BOTW_PAD(0x00, 0x8);
        be<u32> mState{};
    };
    BOTW_CHECK_OFFSET(WeatherHandleView, mState, 0x8);

    BOTW_PAD(0x20, 0x28);
    gptr<WeatherHandleView> mWeatherHandle{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(WizzrobeWeatherMagic, mWeatherHandle, 0x48); }
};

} // namespace uking::ai
