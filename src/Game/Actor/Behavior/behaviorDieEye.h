// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class DieEye : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    sead::SafeString mASName1;
    sead::SafeString mASName2;
    gptr<void> mParam24;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DieEye, mASName1, 0x14);
        BOTW_CHECK_OFFSET(DieEye, mASName2, 0x1c);
        BOTW_CHECK_OFFSET(DieEye, mParam24, 0x24);
    }
};
BOTW_CHECK_SIZE(DieEye, 0x28);

} // namespace uking::behavior
