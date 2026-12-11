// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkNoWeaponAttackBase : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x18);
    gptr<const be<s32>> mAttackType_s{};
    gptr<const be<f32>> mAttackPowerScale_s{};
    gptr<const be<bool>> mIsImpulseLarge_s{};
    gptr<const be<bool>> mIsUseAttackParam_s{};
    sead::SafeString mAtkBodyName_s[3]{};
    sead::SafeString mChmName1_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackBase, mAttackType_s, 0x28);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackBase, mAttackPowerScale_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackBase, mIsImpulseLarge_s, 0x30);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackBase, mIsUseAttackParam_s, 0x34);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackBase, mAtkBodyName_s, 0x38);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttackBase, mChmName1_s, 0x50);
    }
};
BOTW_CHECK_SIZE(ForkNoWeaponAttackBase, 0x58);

} // namespace uking::action
