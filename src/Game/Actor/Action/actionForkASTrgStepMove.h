// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgStepMove : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mCloseDist_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mFinishDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgStepMove, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASTrgStepMove, mCloseDist_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASTrgStepMove, mSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASTrgStepMove, mRotSpd_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkASTrgStepMove, mFinishDist_s, 0x20);
        BOTW_CHECK_OFFSET(ForkASTrgStepMove, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkASTrgStepMove, 0x28);

} // namespace uking::action
