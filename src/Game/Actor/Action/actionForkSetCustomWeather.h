// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSetCustomWeather : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeatherType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkSetCustomWeather, mWeatherType_s, 0x10); }
};
BOTW_CHECK_SIZE(ForkSetCustomWeather, 0x14);

} // namespace uking::action
