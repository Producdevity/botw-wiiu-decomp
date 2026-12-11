// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class YunBoIconInfo : public ksys::act::ai::Behavior {
  public:
    void calc();

  protected:
    gptr<const be<u32>> mIconMode;
    gptr<const u8> mShowIcon;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(YunBoIconInfo, mIconMode, 0x14);
        BOTW_CHECK_OFFSET(YunBoIconInfo, mShowIcon, 0x18);
    }
};
BOTW_CHECK_SIZE(YunBoIconInfo, 0x1c);

} // namespace uking::behavior
