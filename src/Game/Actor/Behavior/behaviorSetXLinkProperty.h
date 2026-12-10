// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetXLinkProperty : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    gptr<const be<s32>> mPropertyType;
    gptr<const be<f32>> mEnterValue;
    gptr<const be<f32>> mLeaveValue;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetXLinkProperty, mPropertyType, 0x14);
        BOTW_CHECK_OFFSET(SetXLinkProperty, mEnterValue, 0x18);
        BOTW_CHECK_OFFSET(SetXLinkProperty, mLeaveValue, 0x1c);
    }
};
BOTW_CHECK_SIZE(SetXLinkProperty, 0x20);

} // namespace uking::behavior
