// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSquatWait : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mWaitTime_s{};
    gptr<const be<f32>> mAtnTurnDiffAng_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSquatWait, mWaitTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSquatWait, mAtnTurnDiffAng_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerSquatWait, 0x1c);

} // namespace uking::action
