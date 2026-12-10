// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OnChangeXLinkCreateTrgDrop : public ksys::act::ai::Behavior {
  public:
    static void destroy(OnChangeXLinkCreateTrgDrop* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x0c);
    gptr<const u8> mIsDrop;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OnChangeXLinkCreateTrgDrop, mIsDrop, 0x20); }
};
BOTW_CHECK_SIZE(OnChangeXLinkCreateTrgDrop, 0x24);

} // namespace uking::behavior
