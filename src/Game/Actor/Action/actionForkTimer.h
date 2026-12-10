// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkTimer : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0xc);
    gptr<const be<s32>> mWaitFrame_s{};
    gptr<const be<s32>> mWaitFrameRand_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkTimer, mWaitFrame_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkTimer, mWaitFrameRand_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkTimer, 0x24);

} // namespace uking::action
