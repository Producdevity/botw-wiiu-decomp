// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordAfterImageMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveFrame_s{};
    gptr<const be<s32>> mPatternID_m{};
    gptr<void> mSiteBossSwordAfterImageUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mMoveFrame_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mPatternID_m, 0x14);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mSiteBossSwordAfterImageUnit_a, 0x18);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordAfterImageMove, 0x1c);

} // namespace uking::action
