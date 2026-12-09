// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DrawnSwordBowSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mCloseWeaponIdx_s{};
    gptr<const be<s32>> mBowWeaponIdx_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DrawnSwordBowSelect, mCloseWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(DrawnSwordBowSelect, mBowWeaponIdx_s, 0x24);
    }
};
BOTW_CHECK_SIZE(DrawnSwordBowSelect, 0x28);

} // namespace uking::ai
