// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ControllerRumble : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mPattern_s{};
    gptr<be<s32>> mCount_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ControllerRumble, mPattern_s, 0x10);
        BOTW_CHECK_OFFSET(ControllerRumble, mCount_d, 0x14);
    }
};
BOTW_CHECK_SIZE(ControllerRumble, 0x18);

} // namespace uking::action
