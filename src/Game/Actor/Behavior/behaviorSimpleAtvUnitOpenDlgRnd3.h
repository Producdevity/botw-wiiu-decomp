// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class SimpleAtvUnitOpenDlgRnd3 : public ksys::act::ai::Behavior {
  public:
    static void destroy(SimpleAtvUnitOpenDlgRnd3* self, u32 flags);
    void loadParams();
    bool updateForPreDelete();

  protected:
    BOTW_PAD(0x14, 0x28);
    gptr<gptr<void>> mAtvUnitHolder;
    BOTW_PAD(0x40, 0x10);
    sead::SafeString mLabelName2;
    sead::SafeString mLabelName3;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenDlgRnd3, mLabelName2, 0x50);
        BOTW_CHECK_OFFSET(SimpleAtvUnitOpenDlgRnd3, mLabelName3, 0x58);
    }
};
BOTW_CHECK_SIZE(SimpleAtvUnitOpenDlgRnd3, 0x60);

} // namespace uking::behavior
