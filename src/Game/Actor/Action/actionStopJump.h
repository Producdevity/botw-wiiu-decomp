// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StopJump : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool isFinished() const;

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mJumpHeight_s{};
    sead::SafeString mJumpLoopAS_s{};
    sead::SafeString mLandingAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StopJump, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(StopJump, mJumpLoopAS_s, 0x1c);
        BOTW_CHECK_OFFSET(StopJump, mLandingAS_s, 0x24);
    }
};
BOTW_CHECK_SIZE(StopJump, 0x2c);

} // namespace uking::action
