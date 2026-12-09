// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRiddenByNPCBase : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsEscapeFromSameActorType_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRiddenByNPCBase, mIsEscapeFromSameActorType_s, 0x20);
    }
};
BOTW_CHECK_SIZE(HorseRiddenByNPCBase, 0x24);

} // namespace uking::ai
