// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TemperatureRandSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mBaseChangeRatio_s{};
    gptr<const be<s32>> museBaseRatioTiming_s{};
    gptr<const be<f32>> mTemperatureChangeRatio_s{};
    gptr<const be<f32>> mBaseTemperature_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TemperatureRandSelect, mBaseChangeRatio_s, 0x20);
        BOTW_CHECK_OFFSET(TemperatureRandSelect, museBaseRatioTiming_s, 0x24);
        BOTW_CHECK_OFFSET(TemperatureRandSelect, mTemperatureChangeRatio_s, 0x28);
        BOTW_CHECK_OFFSET(TemperatureRandSelect, mBaseTemperature_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(TemperatureRandSelect, 0x30);

} // namespace uking::ai
