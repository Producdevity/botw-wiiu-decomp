// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetReceivedImpulseRate : public ksys::act::ai::Behavior {
  public:
    struct Delegate {
        gptr<const void> mVtable;
        gptr<SetReceivedImpulseRate> mObject;
        be<s16> mSlot;
        be<s16> mState;
        gptr<const void> mFn;
    };
    BOTW_CHECK_SIZE(Delegate, 0x10);

    static SetReceivedImpulseRate* construct(SetReceivedImpulseRate* self, const InitArg* arg);
    bool init_();

  protected:
    gptr<const be<f32>> mRateParam;
    Delegate mDelegate;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetReceivedImpulseRate, mRateParam, 0x14);
        BOTW_CHECK_OFFSET(SetReceivedImpulseRate, mDelegate, 0x18);
    }
};
BOTW_CHECK_SIZE(SetReceivedImpulseRate, 0x28);

} // namespace uking::behavior
