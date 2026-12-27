// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PreyNormal : public ksys::act::ai::Ai {
  public:
    static PreyNormal* construct(PreyNormal* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mChangeBattleStateRadius_s{};
    gptr<const be<f32>> mCounterAttackRadius_s{};
    gptr<const be<f32>> mCounterAttackRate_s{};
    gptr<const be<f32>> mAddCautionLevelVal_s{};
    gptr<const be<f32>> mAutoReduceCautionLevelVal_s{};
    gptr<const be<f32>> mLimitOverReduceCautionLevelVal_s{};
    gptr<const be<f32>> mAwnRangeScaleWhenAttention_s{};
    gptr<const be<f32>> mTargetLostTime_s{};
    gptr<const be<f32>> mAllowRoarRadius_s{};
    gptr<const be<f32>> mEscapeWaterFlowLimit_s{};
    gptr<const be<f32>> mNewFoodAddTime_s{};
    gptr<const be<bool>> mIsUseEscapeState_s{};
    gptr<const be<bool>> mIsPositiveAttacker_s{};
    gptr<const be<bool>> mIsSearchTarget_s{};
    gptr<const be<bool>> mIsEmitForceEscapeSignal_s{};
    gptr<const be<bool>> mIsReceivedForceEscapeSignal_s{};
    gptr<const be<bool>> mIsCheckSandStorm_s{};
    gptr<const be<bool>> mIsLocatorCreate_m{};
    gptr<const be<bool>> mEnableNoEntryAreaCheck_m{};
    BOTW_PAD(0x6c, 0x1f4);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreyNormal, mChangeBattleStateRadius_s, 0x20);
        BOTW_CHECK_OFFSET(PreyNormal, mCounterAttackRadius_s, 0x24);
        BOTW_CHECK_OFFSET(PreyNormal, mCounterAttackRate_s, 0x28);
        BOTW_CHECK_OFFSET(PreyNormal, mAddCautionLevelVal_s, 0x2c);
        BOTW_CHECK_OFFSET(PreyNormal, mAutoReduceCautionLevelVal_s, 0x30);
        BOTW_CHECK_OFFSET(PreyNormal, mLimitOverReduceCautionLevelVal_s, 0x34);
        BOTW_CHECK_OFFSET(PreyNormal, mAwnRangeScaleWhenAttention_s, 0x38);
        BOTW_CHECK_OFFSET(PreyNormal, mTargetLostTime_s, 0x3c);
        BOTW_CHECK_OFFSET(PreyNormal, mAllowRoarRadius_s, 0x40);
        BOTW_CHECK_OFFSET(PreyNormal, mEscapeWaterFlowLimit_s, 0x44);
        BOTW_CHECK_OFFSET(PreyNormal, mNewFoodAddTime_s, 0x48);
        BOTW_CHECK_OFFSET(PreyNormal, mIsUseEscapeState_s, 0x4c);
        BOTW_CHECK_OFFSET(PreyNormal, mIsPositiveAttacker_s, 0x50);
        BOTW_CHECK_OFFSET(PreyNormal, mIsSearchTarget_s, 0x54);
        BOTW_CHECK_OFFSET(PreyNormal, mIsEmitForceEscapeSignal_s, 0x58);
        BOTW_CHECK_OFFSET(PreyNormal, mIsReceivedForceEscapeSignal_s, 0x5c);
        BOTW_CHECK_OFFSET(PreyNormal, mIsCheckSandStorm_s, 0x60);
        BOTW_CHECK_OFFSET(PreyNormal, mIsLocatorCreate_m, 0x64);
        BOTW_CHECK_OFFSET(PreyNormal, mEnableNoEntryAreaCheck_m, 0x68);
    }
};
BOTW_CHECK_SIZE(PreyNormal, 0x260);

} // namespace uking::ai
