// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class SimpleAtvUnitOpDlgRestWpTimeR3 : public ksys::act::ai::Behavior {
  public:
    static void destroy(SimpleAtvUnitOpDlgRestWpTimeR3* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x38);
    sead::SafeString mLabelName3;
    sead::SafeString mLabelName2;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpDlgRestWpTimeR3, mLabelName3, 0x4c);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpDlgRestWpTimeR3, mLabelName2, 0x54);
    }
};
BOTW_CHECK_SIZE(SimpleAtvUnitOpDlgRestWpTimeR3, 0x5c);

} // namespace uking::behavior
