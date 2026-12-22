// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkRagdollOff : public ksys::act::ai::Action {
  public:
    static void destroy(ForkRagdollOff* self, u32 flags);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mOffTiming_s{};
    gptr<void> mCRBOffsetUnit_a{};
    gptr<gptr<void>> mRagdollUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkRagdollOff, mOffTiming_s, 0x10);
        BOTW_CHECK_OFFSET(ForkRagdollOff, mCRBOffsetUnit_a, 0x14);
        BOTW_CHECK_OFFSET(ForkRagdollOff, mRagdollUnit_a, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkRagdollOff, 0x1c);

} // namespace uking::action
