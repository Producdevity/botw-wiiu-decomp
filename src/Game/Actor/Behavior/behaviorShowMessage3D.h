// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ShowMessage3D : public ksys::act::ai::Behavior {
  public:
    static void destroy(ShowMessage3D* self, u32 flags);
    void calc();

  protected:
    BOTW_PAD(0x14, 0x14);
    be<u32> mMessageCtrl;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ShowMessage3D, mMessageCtrl, 0x28); }
};

} // namespace uking::behavior
