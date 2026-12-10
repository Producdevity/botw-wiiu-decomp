// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordAfterImageAction : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mCount_m{};
    gptr<void> mSiteBossSwordAfterImageUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageAction, mCount_m, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageAction, mSiteBossSwordAfterImageUnit_a, 0x14);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordAfterImageAction, 0x18);

} // namespace uking::action
