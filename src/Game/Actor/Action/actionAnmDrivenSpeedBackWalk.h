// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDrivenSpeedBackWalk : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mRotAddRatio_s{};
    gptr<const be<f32>> mFinishDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mWeaponIdx_s, 0x14);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mRotSpd_s, 0x18);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mRotAddRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mFinishDist_s, 0x20);
        BOTW_CHECK_OFFSET(AnmDrivenSpeedBackWalk, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(AnmDrivenSpeedBackWalk, 0x28);

} // namespace uking::action
