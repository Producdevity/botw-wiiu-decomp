// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerGuidedMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mDecSpdDist_s{};
    gptr<be<f32>> mStickValue_d{};
    gptr<const be<f32>> mForceTurnDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mDecSpdDist_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mStickValue_d, 0x18);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mForceTurnDist_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerGuidedMove, 0x20);

} // namespace uking::action
