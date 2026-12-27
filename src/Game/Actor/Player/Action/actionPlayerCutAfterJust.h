// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerCutAfterJust : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mSlowContTime_s{};
    gptr<const be<f32>> mLastCutAcceptTime_s{};
    gptr<const be<f32>> mLastCutAcceptTimeLSword_s{};
    gptr<const be<f32>> mLastCutAcceptTimeSpear_s{};
    gptr<const be<f32>> mForceSlowTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerCutAfterJust, mSlowContTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerCutAfterJust, mLastCutAcceptTime_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerCutAfterJust, mLastCutAcceptTimeLSword_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerCutAfterJust, mLastCutAcceptTimeSpear_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerCutAfterJust, mForceSlowTime_s, 0x24);
    }
};
BOTW_CHECK_SIZE(PlayerCutAfterJust, 0x28);

} // namespace uking::action
