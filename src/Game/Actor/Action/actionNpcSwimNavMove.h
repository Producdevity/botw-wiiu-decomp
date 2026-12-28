// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NpcSwimNavMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<s32>> mUpdateTargetPosInterval_s{};
    gptr<const be<f32>> mRotRadPerSec_s{};
    gptr<const be<f32>> mWallHitTime_s{};
    gptr<const be<f32>> mFinRadius_s{};
    gptr<const be<f32>> mFinHeight_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mFloatDepth_s{};
    gptr<const be<f32>> mFloatRadius_s{};
    gptr<const be<f32>> mFloatCycleTime_s{};
    gptr<const be<f32>> mChangeDepthSpeed_s{};
    gptr<const be<bool>> mIsClampRotVel_s{};
    sead::SafeString mASName_s{};
    gptr<const sead::Vector3f> mAddCalcStickX_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x64, 0x5c);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mUpdateTargetPosInterval_s, 0x24);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mRotRadPerSec_s, 0x28);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mWallHitTime_s, 0x2c);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mFinRadius_s, 0x30);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mFinHeight_s, 0x34);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mFinRotate_s, 0x38);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mInWaterDepth_s, 0x3c);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mFloatDepth_s, 0x40);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mFloatRadius_s, 0x44);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mFloatCycleTime_s, 0x48);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mChangeDepthSpeed_s, 0x4c);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mIsClampRotVel_s, 0x50);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mASName_s, 0x54);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mAddCalcStickX_s, 0x5c);
        BOTW_CHECK_OFFSET(NpcSwimNavMove, mTargetPos_d, 0x60);
    }
};
BOTW_CHECK_SIZE(NpcSwimNavMove, 0xc0);

} // namespace uking::action
