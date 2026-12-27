// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossLswordAtkWithChemical : public ksys::act::ai::Action {
  public:
    static SiteBossLswordAtkWithChemical* construct(SiteBossLswordAtkWithChemical* self,
                                                    const InitArg* arg);
    static void destroy(SiteBossLswordAtkWithChemical* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    gptr<const be<s32>> mEmitNum_s{};
    gptr<const be<s32>> mEmitInterval_s{};
    gptr<const be<s32>> mEmitAttackDamage_s{};
    gptr<const be<s32>> mEmitActorMinDamage_s{};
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
    sead::SafeString mEmitPartsName_s{};
    sead::SafeString mCallSEKeyAtAtOn_s{};
    gptr<const sead::Vector3f> mEmitActorSpeed_s{};
    be<u8> mIsEmitting{};
    be<u8> mHasPlayedSE{};
    be<u8> mFlagDE{};
    u8 mPadDF{};
    be<f32> mEmitTimerCurrent{};
    be<f32> mEmitTimerDuration{};
    be<f32> mEmitTimerRate{};
    be<s32> mEmitCount{};
    gptr<void> mBoneHandle{};
    sead::Buffer<be<u8>> mEmitActiveFlags{};
    sead::Buffer<sead::Vector3f> mEmitPositions{};
    u8 mSub104[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitNum_s, 0x8c);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitInterval_s, 0x90);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitAttackDamage_s, 0x94);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitActorMinDamage_s, 0x98);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitOffsetFromParent_s, 0x9c);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitIntervalDist_s, 0xa0);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitIntervalRotate_s, 0xa4);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitScale_s, 0xa8);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitMaxScale_s, 0xac);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mScaleTime_s, 0xb0);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitStartFrame_s, 0xb4);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitAngleFromParent_s, 0xb8);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitActorSpeedRotate_s, 0xbc);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitActorName_s, 0xc0);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitPartsName_s, 0xc8);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mCallSEKeyAtAtOn_s, 0xd0);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitActorSpeed_s, 0xd8);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mIsEmitting, 0xdc);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mHasPlayedSE, 0xdd);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mFlagDE, 0xde);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitTimerCurrent, 0xe0);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitTimerDuration, 0xe4);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitTimerRate, 0xe8);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitCount, 0xec);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mBoneHandle, 0xf0);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitActiveFlags, 0xf4);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mEmitPositions, 0xfc);
        BOTW_CHECK_OFFSET(SiteBossLswordAtkWithChemical, mSub104, 0x104);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordAtkWithChemical, 0x114);

} // namespace uking::action
