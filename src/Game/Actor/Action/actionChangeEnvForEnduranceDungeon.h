// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChangeEnvForEnduranceDungeon : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mWeather_m{};
    gptr<const be<s32>> mIgnitedLevel_m{};
    gptr<const be<s32>> mWeatherEff_m{};
    gptr<const be<s32>> mPaletteSel_m{};
    gptr<const be<s32>> mTimeForSkyEnv_m{};
    gptr<const be<f32>> mTemperatureDirectDay_m{};
    gptr<const be<f32>> mTemperatureDirectNight_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeEnvForEnduranceDungeon, mWeather_m, 0x14);
        BOTW_CHECK_OFFSET(ChangeEnvForEnduranceDungeon, mIgnitedLevel_m, 0x18);
        BOTW_CHECK_OFFSET(ChangeEnvForEnduranceDungeon, mWeatherEff_m, 0x1c);
        BOTW_CHECK_OFFSET(ChangeEnvForEnduranceDungeon, mPaletteSel_m, 0x20);
        BOTW_CHECK_OFFSET(ChangeEnvForEnduranceDungeon, mTimeForSkyEnv_m, 0x24);
        BOTW_CHECK_OFFSET(ChangeEnvForEnduranceDungeon, mTemperatureDirectDay_m, 0x28);
        BOTW_CHECK_OFFSET(ChangeEnvForEnduranceDungeon, mTemperatureDirectNight_m, 0x2c);
    }
};
BOTW_CHECK_SIZE(ChangeEnvForEnduranceDungeon, 0x30);

} // namespace uking::action
