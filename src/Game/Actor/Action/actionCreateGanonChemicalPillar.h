// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CreateGanonChemicalPillar : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<f32>> mScaleTime_s{};
    gptr<const be<f32>> mMaxScale_s{};
    sead::SafeString mCreateActorName_s{};
    gptr<const be<s32>> mAddAtkPower_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateGanonChemicalPillar, mAttackPower_s, 0x10);
        BOTW_CHECK_OFFSET(CreateGanonChemicalPillar, mAtMinDamage_s, 0x14);
        BOTW_CHECK_OFFSET(CreateGanonChemicalPillar, mScaleTime_s, 0x18);
        BOTW_CHECK_OFFSET(CreateGanonChemicalPillar, mMaxScale_s, 0x1c);
        BOTW_CHECK_OFFSET(CreateGanonChemicalPillar, mCreateActorName_s, 0x20);
        BOTW_CHECK_OFFSET(CreateGanonChemicalPillar, mAddAtkPower_m, 0x28);
    }
};
BOTW_CHECK_SIZE(CreateGanonChemicalPillar, 0x2c);

} // namespace uking::action
