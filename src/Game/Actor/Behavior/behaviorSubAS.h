// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SubAS : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    BOTW_PAD(0x14, 0x0c);
    sead::SafeString mEnterASName;
    sead::SafeString mLeaveASName;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SubAS, mEnterASName, 0x20);
        BOTW_CHECK_OFFSET(SubAS, mLeaveASName, 0x28);
    }
};
BOTW_CHECK_SIZE(SubAS, 0x30);

} // namespace uking::behavior
