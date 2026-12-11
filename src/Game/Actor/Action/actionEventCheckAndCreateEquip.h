// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventCheckAndCreateEquip : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mSharpWeaponAddValue_d{};
    gptr<be<s32>> mSharpWeaponAddType_d{};
    sead::SafeString mTargetActorName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventCheckAndCreateEquip, mSharpWeaponAddValue_d, 0x10);
        BOTW_CHECK_OFFSET(EventCheckAndCreateEquip, mSharpWeaponAddType_d, 0x14);
        BOTW_CHECK_OFFSET(EventCheckAndCreateEquip, mTargetActorName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(EventCheckAndCreateEquip, 0x20);

} // namespace uking::action
