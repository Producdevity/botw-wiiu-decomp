// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkCatchWeapon : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<bool>> mIsNoGrabSuccess_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkCatchWeapon, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkCatchWeapon, mIsNoGrabSuccess_s, 0x14);
        BOTW_CHECK_OFFSET(ForkCatchWeapon, mTargetActor_d, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkCatchWeapon, 0x1c);

} // namespace uking::action
