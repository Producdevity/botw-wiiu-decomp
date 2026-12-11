// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NPCTerrorNeckControl : public ksys::act::ai::Behavior {
  public:
    static void destroy(NPCTerrorNeckControl* self, u32 flags);
    bool init_();

  protected:
    BOTW_PAD(0x14, 0x08);
    gptr<void> mNpcActor;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCTerrorNeckControl, mNpcActor, 0x1c); }
};
BOTW_CHECK_SIZE(NPCTerrorNeckControl, 0x20);

} // namespace uking::behavior
