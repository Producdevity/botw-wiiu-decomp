// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipedWeaponChild : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    gptr<const be<bool>> mIsChangeScale_s{};
    sead::Vector3f mSavedScale{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipedWeaponChild, mIsChangeScale_s, 0x8c);
        BOTW_CHECK_OFFSET(EquipedWeaponChild, mSavedScale, 0x90);
    }
};
BOTW_CHECK_SIZE(EquipedWeaponChild, 0x9c);

} // namespace uking::action
