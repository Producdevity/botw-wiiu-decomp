// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsElectricBGCamera : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x8c]{};
    sead::SafeString mParentActorName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsElectricBGCamera, mParentActorName_s, 0xac);
    }
};
BOTW_CHECK_SIZE(RemainsElectricBGCamera, 0xb4);

} // namespace uking::ai
