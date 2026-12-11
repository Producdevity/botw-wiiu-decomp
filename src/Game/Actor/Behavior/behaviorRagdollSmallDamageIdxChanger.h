// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class RagdollSmallDamageIdxChanger : public ksys::act::ai::Behavior {
  public:
    void enter();
    void calc();

  protected:
    gptr<const u8> mEnableCheckParam;
    BOTW_PAD(0x18, 0x0c);
    u8 mApplied;
    BOTW_PAD(0x25, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RagdollSmallDamageIdxChanger, mEnableCheckParam, 0x14);
        BOTW_CHECK_OFFSET(RagdollSmallDamageIdxChanger, mApplied, 0x24);
    }
};
BOTW_CHECK_SIZE(RagdollSmallDamageIdxChanger, 0x28);

} // namespace uking::behavior
