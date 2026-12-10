// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class BeastGanonLastBlowOffMes : public ksys::act::ai::Behavior {
  public:
    static void destroy(BeastGanonLastBlowOffMes* self, u32 flags);
    bool init_(sead::Heap* heap);

  protected:
    BOTW_PAD(0x14, 0x58);
    be<u32> mCallbackParam;
    BOTW_PAD(0x70, 0x04);
    be<u32> mMessageObj;
    be<u32> mMessageLink;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mCallbackParam, 0x6c);
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mMessageObj, 0x74);
        BOTW_CHECK_OFFSET(BeastGanonLastBlowOffMes, mMessageLink, 0x78);
    }
};
BOTW_CHECK_SIZE(BeastGanonLastBlowOffMes, 0x7c);

} // namespace uking::behavior
