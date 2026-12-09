// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TimeredNeckSpin : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mSpinSpeedRatio_s{};
    gptr<const be<f32>> mInitSpinSpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimeredNeckSpin, mTime_s, 0x3c);
        BOTW_CHECK_OFFSET(TimeredNeckSpin, mSpinSpeedRatio_s, 0x40);
        BOTW_CHECK_OFFSET(TimeredNeckSpin, mInitSpinSpeed_s, 0x44);
    }
};
BOTW_CHECK_SIZE(TimeredNeckSpin, 0x48);

} // namespace uking::action
