// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OctarockHideForm : public ksys::act::ai::Behavior {
  public:
    void calc();
    void leave();

  protected:
    gptr<gptr<void>> mUnitHolder;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OctarockHideForm, mUnitHolder, 0x14); }
};
BOTW_CHECK_SIZE(OctarockHideForm, 0x18);

} // namespace uking::behavior
