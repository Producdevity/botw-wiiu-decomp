// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetEnableResetToInitialState : public ksys::act::ai::Behavior {
  public:
    static SetEnableResetToInitialState* construct(SetEnableResetToInitialState* self,
                                                   const InitArg* arg);
    void enter();
    void calc();

  protected:
    gptr<ksys::act::Actor> mOwnerActor;
    be<f32> mResetTime;
    be<f32> mCurrentTime;
    be<f32> mExtraTime;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetEnableResetToInitialState, mOwnerActor, 0x14);
        BOTW_CHECK_OFFSET(SetEnableResetToInitialState, mResetTime, 0x18);
        BOTW_CHECK_OFFSET(SetEnableResetToInitialState, mCurrentTime, 0x1c);
        BOTW_CHECK_OFFSET(SetEnableResetToInitialState, mExtraTime, 0x20);
    }
};
BOTW_CHECK_SIZE(SetEnableResetToInitialState, 0x24);

} // namespace uking::behavior
