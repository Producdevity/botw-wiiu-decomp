// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace uking::act {
struct WeaponModifierInfo {
    be<u32> flags;
    be<s32> value;
};
BOTW_CHECK_SIZE(WeaponModifierInfo, 0x08);
} // namespace uking::act

namespace uking::ui {

class PauseMenuDataMgr {
  public:
    bool getFromShop(const sead::SafeString& name, s32 value,
                     const act::WeaponModifierInfo* modifier);
    void initInventoryForOpenWorldDemo();

  protected:
    BOTW_PAD(0x00, 0x10);
    u8 mCritSection[0x3c];
    u8 mItemList[0x10];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PauseMenuDataMgr, mCritSection, 0x10);
        BOTW_CHECK_OFFSET(PauseMenuDataMgr, mItemList, 0x4c);
    }
};
BOTW_CHECK_SIZE(PauseMenuDataMgr, 0x5c);

} // namespace uking::ui
