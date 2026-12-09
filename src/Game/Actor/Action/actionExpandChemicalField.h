// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ExpandChemicalField : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackAttr_m{};
    gptr<const be<s32>> mAttackType_m{};
    gptr<const be<s32>> mCutGrassType_m{};
    gptr<const be<s32>> mAttackTarget_m{};
    gptr<const be<s32>> mAttackDirType_m{};
    gptr<const be<f32>> mScaleTime_m{};
    gptr<const be<bool>> mIsReuseActor_m{};
    gptr<const be<bool>> mIsUseAtCollision_m{};
    sead::SafeString mXLinkKey_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackPower_m, 0x10);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackAttr_m, 0x14);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackType_m, 0x18);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mCutGrassType_m, 0x1c);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackTarget_m, 0x20);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mAttackDirType_m, 0x24);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mScaleTime_m, 0x28);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mIsReuseActor_m, 0x2c);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mIsUseAtCollision_m, 0x30);
        BOTW_CHECK_OFFSET(ExpandChemicalField, mXLinkKey_m, 0x34);
    }
};
BOTW_CHECK_SIZE(ExpandChemicalField, 0x3c);

} // namespace uking::action
