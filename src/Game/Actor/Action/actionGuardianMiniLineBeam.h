// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniLineBeam : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mIceBlockBreakTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniLineBeam, mIceBlockBreakTime_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(GuardianMiniLineBeam, 0x30);

} // namespace uking::action
