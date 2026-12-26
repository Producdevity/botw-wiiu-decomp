// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"

namespace uking::behavior {

class SendControlFireMessage : public ksys::act::ai::Behavior {
  public:
    static SendControlFireMessage* construct(SendControlFireMessage* self, const InitArg* arg);
    void enter();
    void calc();

  protected:
    struct Timer {
        be<f32> mValue;
        be<f32> mPrevValue;
        be<f32> mRate;
    };
    BOTW_CHECK_SIZE(Timer, 0x0c);

    void sendToLinkedActors(u32 message_type);

    gptr<const be<bool>> mIsIgnite_s;
    Timer mTimer;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SendControlFireMessage, mIsIgnite_s, 0x14);
        BOTW_CHECK_OFFSET(SendControlFireMessage, mTimer, 0x18);
    }
};
BOTW_CHECK_SIZE(SendControlFireMessage, 0x24);

} // namespace uking::behavior
