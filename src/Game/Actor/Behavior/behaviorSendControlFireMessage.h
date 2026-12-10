// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"

namespace uking::behavior {

class SendControlFireMessage : public ksys::act::ai::Behavior {
  public:
    static SendControlFireMessage* construct(SendControlFireMessage* self, const InitArg* arg);

  protected:
    gptr<void> mParam;
    sead::Vector3f mOffset;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SendControlFireMessage, mParam, 0x14);
        BOTW_CHECK_OFFSET(SendControlFireMessage, mOffset, 0x18);
    }
};
BOTW_CHECK_SIZE(SendControlFireMessage, 0x24);

} // namespace uking::behavior
