// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/linkHandle.h"

namespace uking::action {

class UKingEmitEffectLoopAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mScale_d{};
    gptr<be<f32>> mX_d{};
    gptr<be<f32>> mY_d{};
    gptr<be<f32>> mZ_d{};
    gptr<be<f32>> mRX_d{};
    gptr<be<f32>> mRY_d{};
    gptr<be<f32>> mRZ_d{};
    gptr<be<f32>> mR_d{};
    gptr<be<f32>> mG_d{};
    gptr<be<f32>> mB_d{};
    gptr<be<f32>> mA_d{};
    gptr<be<bool>> mNoFade_d{};
    gptr<be<bool>> mOverWrite_d{};
    gptr<be<bool>> mCutChangeReset_d{};
    sead::SafeString mActor_d{};
    sead::SafeString mInstanceName_d{};
    sead::SafeString mELinkKey_d{};
    sead::SafeString mOption_d{};
    actor::LinkHandle mEffect{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mScale_d, 0x10);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mX_d, 0x14);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mY_d, 0x18);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mZ_d, 0x1c);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mRX_d, 0x20);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mRY_d, 0x24);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mRZ_d, 0x28);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mR_d, 0x2c);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mG_d, 0x30);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mB_d, 0x34);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mA_d, 0x38);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mNoFade_d, 0x3c);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mOverWrite_d, 0x40);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mCutChangeReset_d, 0x44);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mActor_d, 0x48);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mInstanceName_d, 0x50);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mELinkKey_d, 0x58);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mOption_d, 0x60);
        BOTW_CHECK_OFFSET(UKingEmitEffectLoopAction, mEffect, 0x68);
    }
};
BOTW_CHECK_SIZE(UKingEmitEffectLoopAction, 0x70);

} // namespace uking::action
