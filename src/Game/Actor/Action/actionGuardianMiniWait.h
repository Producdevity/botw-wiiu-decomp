// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x1c);
    sead::SafeString mASName_s{};
    gptr<const be<s32>> mASSlotRight_s{};
    gptr<const be<s32>> mASSlotLeft_s{};
    gptr<const be<s32>> mASSlotBack_s{};
    gptr<be<s32>> mDynRightWeaponIdx_d{};
    gptr<be<s32>> mDynLeftWeaponIdx_d{};
    gptr<be<s32>> mDynBackWeaponIdx_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniWait, mASName_s, 0x2c);
        BOTW_CHECK_OFFSET(GuardianMiniWait, mASSlotRight_s, 0x34);
        BOTW_CHECK_OFFSET(GuardianMiniWait, mASSlotLeft_s, 0x38);
        BOTW_CHECK_OFFSET(GuardianMiniWait, mASSlotBack_s, 0x3c);
        BOTW_CHECK_OFFSET(GuardianMiniWait, mDynRightWeaponIdx_d, 0x40);
        BOTW_CHECK_OFFSET(GuardianMiniWait, mDynLeftWeaponIdx_d, 0x44);
        BOTW_CHECK_OFFSET(GuardianMiniWait, mDynBackWeaponIdx_d, 0x48);
    }
};
BOTW_CHECK_SIZE(GuardianMiniWait, 0x4c);

} // namespace uking::action
