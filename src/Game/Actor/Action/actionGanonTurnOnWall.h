// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonTurnOnWall : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mBaseRotRatio_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonTurnOnWall, mRotSpd_s, 0x10);
        BOTW_CHECK_OFFSET(GanonTurnOnWall, mFinRotate_s, 0x14);
        BOTW_CHECK_OFFSET(GanonTurnOnWall, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(GanonTurnOnWall, mBaseRotRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(GanonTurnOnWall, mIsChangeable_s, 0x20);
        BOTW_CHECK_OFFSET(GanonTurnOnWall, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(GanonTurnOnWall, 0x28);

} // namespace uking::action
