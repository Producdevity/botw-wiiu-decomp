// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LandingChemicalBall : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<s32>> mAttackType_s{};
    gptr<const be<s32>> mCutGrassType_s{};
    gptr<const be<f32>> mScale_s{};
    gptr<const be<bool>> mIsUseAtCollision_s{};
    gptr<const be<bool>> mCheckColConInfo_s{};
    sead::SafeString mExpandActorName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandingChemicalBall, mAttackPower_s, 0x20);
        BOTW_CHECK_OFFSET(LandingChemicalBall, mAttackIntensity_s, 0x24);
        BOTW_CHECK_OFFSET(LandingChemicalBall, mAttackType_s, 0x28);
        BOTW_CHECK_OFFSET(LandingChemicalBall, mCutGrassType_s, 0x2c);
        BOTW_CHECK_OFFSET(LandingChemicalBall, mScale_s, 0x30);
        BOTW_CHECK_OFFSET(LandingChemicalBall, mIsUseAtCollision_s, 0x34);
        BOTW_CHECK_OFFSET(LandingChemicalBall, mCheckColConInfo_s, 0x38);
        BOTW_CHECK_OFFSET(LandingChemicalBall, mExpandActorName_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(LandingChemicalBall, 0x44);

} // namespace uking::ai
