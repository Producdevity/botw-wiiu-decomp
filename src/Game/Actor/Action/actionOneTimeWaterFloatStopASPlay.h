// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OneTimeWaterFloatStopASPlay : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x2c);
    gptr<const be<bool>> mIgnoreSameAS_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OneTimeWaterFloatStopASPlay, mIgnoreSameAS_s, 0x3c);
        BOTW_CHECK_OFFSET(OneTimeWaterFloatStopASPlay, mASName_s, 0x40);
    }
};
BOTW_CHECK_SIZE(OneTimeWaterFloatStopASPlay, 0x48);

} // namespace uking::action
