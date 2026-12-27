// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChangeWeatherTagRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    void leave_();

  protected:
    gptr<const be<s32>> mWeather_m{};
    gptr<const be<s32>> mWeatherEff_m{};
    gptr<const be<s32>> mPaletteSel_m{};
    gptr<const be<s32>> mPSelSpeed_m{};
    gptr<const be<s32>> mIgnitedLevel_m{};
    gptr<const be<f32>> mTemperatureDay_m{};
    gptr<const be<f32>> mTemperatureNight_m{};
    gptr<const be<f32>> mTemperatureDirectDay_m{};
    gptr<const be<f32>> mTemperatureDirectNight_m{};
    gptr<const be<bool>> mCloudShadowOff_m{};
    gptr<const be<bool>> mBluffThunderOff_m{};
    gptr<const be<bool>> mFogMinusCorrection_m{};
    u8 mField50{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mWeather_m, 0x20);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mWeatherEff_m, 0x24);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mPaletteSel_m, 0x28);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mPSelSpeed_m, 0x2c);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mIgnitedLevel_m, 0x30);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mTemperatureDay_m, 0x34);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mTemperatureNight_m, 0x38);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mTemperatureDirectDay_m, 0x3c);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mTemperatureDirectNight_m, 0x40);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mCloudShadowOff_m, 0x44);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mBluffThunderOff_m, 0x48);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mFogMinusCorrection_m, 0x4c);
        BOTW_CHECK_OFFSET(ChangeWeatherTagRoot, mField50, 0x50);
    }
};
BOTW_CHECK_SIZE(ChangeWeatherTagRoot, 0x54);

} // namespace uking::ai
