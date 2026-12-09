// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaitForFrame : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mValidInput_s{};
    gptr<be<s32>> mFrame_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitForFrame, mValidInput_s, 0x10);
        BOTW_CHECK_OFFSET(WaitForFrame, mFrame_d, 0x14);
    }
};
BOTW_CHECK_SIZE(WaitForFrame, 0x18);

} // namespace uking::action
