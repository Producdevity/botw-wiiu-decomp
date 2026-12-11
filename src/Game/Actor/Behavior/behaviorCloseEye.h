// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class CloseEye : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    sead::SafeString mASName1;
    sead::SafeString mASName2;
    gptr<void> mParam24;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CloseEye, mASName1, 0x14);
        BOTW_CHECK_OFFSET(CloseEye, mASName2, 0x1c);
        BOTW_CHECK_OFFSET(CloseEye, mParam24, 0x24);
    }
};
BOTW_CHECK_SIZE(CloseEye, 0x28);

} // namespace uking::behavior
