// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkFollowWait : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mTurnThreshold_s{};
    gptr<const be<f32>> mLockonTurnThreshold_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkFollowWait, mTurnThreshold_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkFollowWait, mLockonTurnThreshold_s, 0x24);
    }
};
BOTW_CHECK_SIZE(WolfLinkFollowWait, 0x28);

} // namespace uking::ai
