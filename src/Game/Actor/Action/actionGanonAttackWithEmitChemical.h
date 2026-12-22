// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonAttackWithEmitChemical : public ksys::act::ai::Action {
  public:
    static GanonAttackWithEmitChemical* construct(GanonAttackWithEmitChemical* self,
                                                  const InitArg* arg);
    static void destroy(GanonAttackWithEmitChemical* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x44]{};
    gptr<const be<s32>> mEmitNum_s{};
    gptr<const be<s32>> mEmitInterval_s{};
    gptr<const be<s32>> mEmitAttackPower_s{};
    gptr<const be<s32>> mEmitMinDamage_s{};
    gptr<const be<s32>> mChildCreateLimit_s{};
    gptr<const be<f32>> mEmitOffsetFromParent_s{};
    gptr<const be<f32>> mEmitIntervalDist_s{};
    gptr<const be<f32>> mEmitIntervalRotate_s{};
    gptr<const be<f32>> mEmitScale_s{};
    gptr<const be<f32>> mEmitMaxScale_s{};
    gptr<const be<f32>> mScaleTime_s{};
    gptr<const be<f32>> mEmitStartFrame_s{};
    gptr<const be<f32>> mEmitAngleFromParent_s{};
    gptr<const be<f32>> mEmitActorSpeedRotate_s{};
    sead::SafeString mEmitActorName_s{};
    sead::SafeString mEmitBaseBoneName_s{};
    sead::SafeString mEmitPartsName_s{};
    sead::SafeString mCallSEKeyAtAtOn_s{};
    gptr<const sead::Vector3f> mEmitActorSpeed_s{};
    gptr<const sead::Vector3f> mEmitBoneRotateOffset_s{};
    be<f32> mEmitTimerCurrent{};
    be<f32> mEmitTimerDuration{};
    be<f32> mEmitTimerRate{};
    be<s32> mEmitCount{};
    be<u8> mIsEmitting{};
    be<u8> mHasPlayedSE{};
    u8 mPadC6[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitNum_s, 0x54);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitInterval_s, 0x58);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitAttackPower_s, 0x5c);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitMinDamage_s, 0x60);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mChildCreateLimit_s, 0x64);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitOffsetFromParent_s, 0x68);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitIntervalDist_s, 0x6c);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitIntervalRotate_s, 0x70);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitScale_s, 0x74);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitMaxScale_s, 0x78);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mScaleTime_s, 0x7c);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitStartFrame_s, 0x80);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitAngleFromParent_s, 0x84);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitActorSpeedRotate_s, 0x88);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitActorName_s, 0x8c);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitBaseBoneName_s, 0x94);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitPartsName_s, 0x9c);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mCallSEKeyAtAtOn_s, 0xa4);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitActorSpeed_s, 0xac);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitBoneRotateOffset_s, 0xb0);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitTimerCurrent, 0xb4);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitTimerDuration, 0xb8);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitTimerRate, 0xbc);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mEmitCount, 0xc0);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mIsEmitting, 0xc4);
        BOTW_CHECK_OFFSET(GanonAttackWithEmitChemical, mHasPlayedSE, 0xc5);
    }
};
BOTW_CHECK_SIZE(GanonAttackWithEmitChemical, 0xc8);

} // namespace uking::action
