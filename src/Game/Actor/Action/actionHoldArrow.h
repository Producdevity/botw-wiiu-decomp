// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HoldArrow : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<s32>> mWeaponIdx_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(HoldArrow, mWeaponIdx_s, 0x18); }
};
BOTW_CHECK_SIZE(HoldArrow, 0x1c);

} // namespace uking::action
