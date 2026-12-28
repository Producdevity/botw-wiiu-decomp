// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NpcSwimMove : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NpcSwimMove, mRotRadPerSec_s, 0x10);
        BOTW_CHECK_OFFSET(NpcSwimMove, mWallHitTime_s, 0x14);
        BOTW_CHECK_OFFSET(NpcSwimMove, mFinRadius_s, 0x18);
        BOTW_CHECK_OFFSET(NpcSwimMove, mFinHeight_s, 0x1c);
        BOTW_CHECK_OFFSET(NpcSwimMove, mFinRotate_s, 0x20);
        BOTW_CHECK_OFFSET(NpcSwimMove, mInWaterDepth_s, 0x24);
        BOTW_CHECK_OFFSET(NpcSwimMove, mFloatDepth_s, 0x28);
        BOTW_CHECK_OFFSET(NpcSwimMove, mFloatRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(NpcSwimMove, mFloatCycleTime_s, 0x30);
        BOTW_CHECK_OFFSET(NpcSwimMove, mChangeDepthSpeed_s, 0x34);
        BOTW_CHECK_OFFSET(NpcSwimMove, mIsClampRotVel_s, 0x38);
        BOTW_CHECK_OFFSET(NpcSwimMove, mASName_s, 0x3c);
        BOTW_CHECK_OFFSET(NpcSwimMove, mAddCalcStickX_s, 0x44);
        BOTW_CHECK_OFFSET(NpcSwimMove, mTargetPos_d, 0x48);
    }
};
BOTW_CHECK_SIZE(NpcSwimMove, 0x4c);

} // namespace uking::action
