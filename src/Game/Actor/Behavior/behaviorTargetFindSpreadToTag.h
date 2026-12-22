// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class TargetFindSpreadToTag : public ksys::act::ai::Behavior {
  public:
    static TargetFindSpreadToTag* construct(TargetFindSpreadToTag* self, const InitArg* arg);
    static void destroy(TargetFindSpreadToTag* self, u32 flags);

  protected:
    BOTW_PAD(0x14, 0x18);
    u8 mFirstHandle[0x0c];
    u8 mSecondHandle[0x0c];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetFindSpreadToTag, mFirstHandle, 0x2c);
        BOTW_CHECK_OFFSET(TargetFindSpreadToTag, mSecondHandle, 0x38);
    }
};
BOTW_CHECK_SIZE(TargetFindSpreadToTag, 0x44);

} // namespace uking::behavior
