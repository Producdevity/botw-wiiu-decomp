// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChemicalStayObject : public ksys::act::ai::Action {
  public:
    static ChemicalStayObject* construct(ChemicalStayObject* self, const InitArg* arg);
    static void destroy(ChemicalStayObject* self, u32 flags);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<f32>> mDeleteTime_s{};
    gptr<const be<f32>> mCurveAng_s{};
    gptr<const be<f32>> mReduceVelRate_s{};
    gptr<const be<f32>> mCurveAngRandomRange_s{};
    gptr<const be<f32>> mReduceVelRandomRange_s{};
    gptr<const be<f32>> mSideAmplitude_s{};
    gptr<const be<bool>> mIsBindToGeneratedActor_s{};
    gptr<const be<bool>> mIsChemicalAttack_s{};
    sead::SafeString mBindNodeName_s{};
    gptr<const sead::Vector3f> mBindOffset_s{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAtMinDamage_m{};
    gptr<const be<s32>> mCreateLimit_m{};
    gptr<const be<f32>> mScaleTime_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChemicalStayObject, mAtAttr_s, 0x10);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mDeleteTime_s, 0x14);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCurveAng_s, 0x18);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mReduceVelRate_s, 0x1c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCurveAngRandomRange_s, 0x20);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mReduceVelRandomRange_s, 0x24);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mSideAmplitude_s, 0x28);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mIsBindToGeneratedActor_s, 0x2c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mIsChemicalAttack_s, 0x30);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mBindNodeName_s, 0x34);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mBindOffset_s, 0x3c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mAttackPower_m, 0x40);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mAtMinDamage_m, 0x44);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCreateLimit_m, 0x48);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mScaleTime_m, 0x4c);
    }
};
BOTW_CHECK_SIZE(ChemicalStayObject, 0x50);

} // namespace uking::action
