// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SandwormTeraShapeChanger : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<be<s32>> mEnterShapeIdx;
    gptr<be<s32>> mLeaveShapeIdx;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormTeraShapeChanger, mEnterShapeIdx, 0x14);
        BOTW_CHECK_OFFSET(SandwormTeraShapeChanger, mLeaveShapeIdx, 0x18);
    }
};
BOTW_CHECK_SIZE(SandwormTeraShapeChanger, 0x1c);

} // namespace uking::behavior
