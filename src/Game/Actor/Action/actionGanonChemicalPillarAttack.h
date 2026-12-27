// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonChemicalPillarAttack : public ksys::act::ai::Action {
  public:
    static void destroy(GanonChemicalPillarAttack* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAtMinPower_s{};
    gptr<const be<s32>> mAttackPowerForPlayer_s{};
    gptr<const be<s32>> mPillarNum_s{};
    gptr<const be<s32>> mPillarInterval_s{};
    gptr<const be<f32>> mPillarOffset_s{};
    gptr<const be<f32>> mAppearPosDist_s{};
    gptr<const be<f32>> mAppearPosHeight_s{};
    gptr<const be<f32>> mIgnitionInterval_s{};
    gptr<const be<f32>> mPileScale_s{};
    sead::SafeString mCreateActorName_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mWaitASName_s{};
    sead::SafeString mCreatePileASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mAttackPower_s, 0x10);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mAtMinPower_s, 0x14);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mAttackPowerForPlayer_s, 0x18);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mPillarNum_s, 0x1c);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mPillarInterval_s, 0x20);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mPillarOffset_s, 0x24);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mAppearPosDist_s, 0x28);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mAppearPosHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mIgnitionInterval_s, 0x30);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mPileScale_s, 0x34);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mCreateActorName_s, 0x38);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mASName_s, 0x40);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mWaitASName_s, 0x48);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mCreatePileASName_s, 0x50);
        BOTW_CHECK_OFFSET(GanonChemicalPillarAttack, mTargetPos_d, 0x58);
    }
};
BOTW_CHECK_SIZE(GanonChemicalPillarAttack, 0x5c);

} // namespace uking::action
