// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CreateBgm : public ksys::act::ai::Behavior {
  public:
    static void destroy(CreateBgm* self, u32 flags);
    bool init_(void* heap);

  protected:
    BOTW_PAD(0x14, 0x08);
    be<s32> mBgmId;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CreateBgm, mBgmId, 0x1c); }
};
BOTW_CHECK_SIZE(CreateBgm, 0x20);

} // namespace uking::behavior
