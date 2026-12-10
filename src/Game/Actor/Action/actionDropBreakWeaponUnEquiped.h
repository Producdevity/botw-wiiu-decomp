// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DropBreakWeaponUnEquiped : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mBoundNum_s{};
    gptr<const be<s32>> mKillTimer_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DropBreakWeaponUnEquiped, mBoundNum_s, 0x10);
        BOTW_CHECK_OFFSET(DropBreakWeaponUnEquiped, mKillTimer_s, 0x14);
    }
};
BOTW_CHECK_SIZE(DropBreakWeaponUnEquiped, 0x18);

} // namespace uking::action
