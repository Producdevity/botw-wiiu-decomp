// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::eft {

class EmitEffectLoopAction : public act::ai::ActionBase {
  public:
    struct Handle {
        gptr<void> node{};
        be<u32> id{};
    };

    void calc_();
    void leave_();
    void loadParams_();

    gptr<const be<f32>> mScale_d;
    gptr<const be<f32>> mX_d;
    gptr<const be<f32>> mY_d;
    gptr<const be<f32>> mZ_d;
    gptr<const be<f32>> mRX_d;
    gptr<const be<f32>> mRY_d;
    gptr<const be<f32>> mRZ_d;
    gptr<const be<f32>> mR_d;
    gptr<const be<f32>> mG_d;
    gptr<const be<f32>> mB_d;
    gptr<const be<f32>> mA_d;
    gptr<const be<bool>> mOverWrite_d;
    gptr<const be<bool>> mNoFade_d;
    sead::SafeString mActor_d;
    sead::SafeString mInstanceName_d;
    sead::SafeString mELinkKey_d;
    sead::SafeString mOption_d;
    gptr<const be<bool>> mCutChangeReset_d;
    Handle mHandle{};
    Handle mKillHandle{};
};
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mScale_d, 0x10);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mOverWrite_d, 0x3c);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mNoFade_d, 0x40);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mActor_d, 0x44);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mInstanceName_d, 0x4c);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mELinkKey_d, 0x54);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mOption_d, 0x5c);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mCutChangeReset_d, 0x64);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mHandle, 0x68);
BOTW_CHECK_OFFSET(EmitEffectLoopAction, mKillHandle, 0x70);
BOTW_CHECK_SIZE(EmitEffectLoopAction, 0x78);

} // namespace ksys::eft
