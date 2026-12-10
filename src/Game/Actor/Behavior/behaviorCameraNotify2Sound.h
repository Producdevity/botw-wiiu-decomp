// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CameraNotify2Sound : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x04);
    u8 mModeIdx;
    BOTW_PAD(0x19, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CameraNotify2Sound, mModeIdx, 0x18); }
};
BOTW_CHECK_SIZE(CameraNotify2Sound, 0x1c);

} // namespace uking::behavior
