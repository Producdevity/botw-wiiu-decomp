// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class IgnoreGiantArmorCondition : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<u8> mIgnoreFlag;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(IgnoreGiantArmorCondition, mIgnoreFlag, 0x14); }
};
BOTW_CHECK_SIZE(IgnoreGiantArmorCondition, 0x18);

} // namespace uking::behavior
