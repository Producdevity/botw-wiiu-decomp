// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HoldArrowBackWalk : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x78);
    gptr<const be<s32>> mHoldWeaponIdx_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HoldArrowBackWalk, mHoldWeaponIdx_s, 0x88); }
};
BOTW_CHECK_SIZE(HoldArrowBackWalk, 0x8c);

} // namespace uking::action
