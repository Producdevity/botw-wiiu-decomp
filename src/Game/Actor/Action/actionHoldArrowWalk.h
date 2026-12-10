// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HoldArrowWalk : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x80);
    gptr<const be<s32>> mHoldWeaponIdx_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HoldArrowWalk, mHoldWeaponIdx_s, 0x90); }
};
BOTW_CHECK_SIZE(HoldArrowWalk, 0x94);

} // namespace uking::action
