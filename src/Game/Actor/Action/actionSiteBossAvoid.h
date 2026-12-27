// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossAvoid : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mAvoidEndTime_s{};
    gptr<const be<f32>> mAvoidMoveSpeed_s{};
    gptr<be<f32>> mAvoidDist_d{};
    gptr<be<bool>> mIsAvoidHorizon_d{};
    gptr<be<bool>> mIsSlerp_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mAvoidVec_d{};
    gptr<sead::Vector3f> mPlayerPos_d{};
    be<f32> mTimer{};
    be<f32> mTimerEnd{};
    be<f32> mTimerElapsed{};
    std::array<std::array<be<f32>, 3>, 3> mTurnMtx{};
    sead::Vector3f mGoalPos{};
    be<f32> mTotalDist{};
    be<f32> mCurrentDist{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossAvoid, mAvoidEndTime_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mAvoidMoveSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mAvoidDist_d, 0x18);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mIsAvoidHorizon_d, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mIsSlerp_d, 0x20);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mAvoidVec_d, 0x28);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mPlayerPos_d, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mTimer, 0x30);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mTimerEnd, 0x34);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mTimerElapsed, 0x38);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mTurnMtx, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mGoalPos, 0x60);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mTotalDist, 0x6c);
        BOTW_CHECK_OFFSET(SiteBossAvoid, mCurrentDist, 0x70);
    }
};
BOTW_CHECK_SIZE(SiteBossAvoid, 0x74);

} // namespace uking::action
