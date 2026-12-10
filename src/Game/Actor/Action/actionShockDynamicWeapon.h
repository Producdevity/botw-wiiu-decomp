// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShockDynamicWeapon : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<ksys::act::BaseProcLink> mDropWeapon_d{};
    gptr<sead::Vector3f> mDropDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShockDynamicWeapon, mDropWeapon_d, 0x40);
        BOTW_CHECK_OFFSET(ShockDynamicWeapon, mDropDir_d, 0x44);
    }
};
BOTW_CHECK_SIZE(ShockDynamicWeapon, 0x48);

} // namespace uking::action
