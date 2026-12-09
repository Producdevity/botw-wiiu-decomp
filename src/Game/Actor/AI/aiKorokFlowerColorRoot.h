// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokFlowerColorRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    gptr<const be<s32>> mKorokFlowerColorNum_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokFlowerColorRoot, mKorokFlowerColorNum_m, 0x20);
    }
};
BOTW_CHECK_SIZE(KorokFlowerColorRoot, 0x24);

} // namespace uking::ai
