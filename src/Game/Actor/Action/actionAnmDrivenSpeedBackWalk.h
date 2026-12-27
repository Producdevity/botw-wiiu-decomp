// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDrivenSpeedBackWalk : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mRotAddRatio_s{};
    gptr<const be<f32>> mFinishDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mCurRotSpd{};
    u8 mTurnState[0x24]{};
    be<f32> mTimer50{};
    be<f32> mTimer54{};
    be<f32> mTimer58{};
    be<f32> mTimer5C{};
    be<f32> mTimer60{};
    be<f32> mTimer64{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mWeaponIdx_s, 0x14);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mRotSpd_s, 0x18);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mRotAddRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mFinishDist_s, 0x20);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mCurRotSpd, 0x28);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTurnState, 0x2c);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTimer50, 0x50);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTimer54, 0x54);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTimer58, 0x58);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTimer5C, 0x5c);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTimer60, 0x60);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTimer64, 0x64);
    }
};
BOTW_CHECK_SIZE(AnmDrivenSpeedBackWalk, 0x68);

} // namespace uking::action
