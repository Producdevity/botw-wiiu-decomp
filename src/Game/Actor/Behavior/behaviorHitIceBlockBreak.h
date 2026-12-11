// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class HitIceBlockBreak : public ksys::act::ai::Behavior {
  public:
    bool init_(sead::Heap* heap);
    void calc();

  protected:
    sead::SafeString mBodyName;
    gptr<void> mIceBlock;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HitIceBlockBreak, mBodyName, 0x14);
        BOTW_CHECK_OFFSET(HitIceBlockBreak, mIceBlock, 0x1c);
    }
};
BOTW_CHECK_SIZE(HitIceBlockBreak, 0x20);

} // namespace uking::behavior
