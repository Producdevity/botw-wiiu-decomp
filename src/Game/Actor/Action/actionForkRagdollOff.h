// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkRagdollOff : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mOffTiming_s{};
    gptr<void> mCRBOffsetUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkRagdollOff, mOffTiming_s, 0x10);
        BOTW_CHECK_OFFSET(ForkRagdollOff, mCRBOffsetUnit_a, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkRagdollOff, 0x18);

} // namespace uking::action
