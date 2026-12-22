// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LookAtOwnedHorse : public ksys::act::ai::Behavior {
  public:
    static void destroy(LookAtOwnedHorse* self, u32 flags);
    bool init_(sead::Heap* heap);
    void calc();
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x2c);
    gptr<const be<f32>> mDistance;
    gptr<void> mHorseOwner;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LookAtOwnedHorse, mDistance, 0x40);
        BOTW_CHECK_OFFSET(LookAtOwnedHorse, mHorseOwner, 0x44);
    }
};
BOTW_CHECK_SIZE(LookAtOwnedHorse, 0x48);

} // namespace uking::behavior
