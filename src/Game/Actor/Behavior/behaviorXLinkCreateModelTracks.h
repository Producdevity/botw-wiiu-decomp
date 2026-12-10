// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class XLinkCreateModelTracks : public ksys::act::ai::Behavior {
  public:
    static void destroy(XLinkCreateModelTracks* self, u32 flags);
    void enter();

  protected:
    BOTW_PAD(0x14, 0x28);
    be<u32> mTrackState;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(XLinkCreateModelTracks, mTrackState, 0x3c); }
};
BOTW_CHECK_SIZE(XLinkCreateModelTracks, 0x40);

} // namespace uking::behavior
