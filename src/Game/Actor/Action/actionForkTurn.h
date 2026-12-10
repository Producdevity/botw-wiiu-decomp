// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkTurn : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mBaseRotRatio_s{};
    gptr<const be<f32>> mRotAccRatio_s{};
    gptr<const be<f32>> mRotAccMaxSpeedRatio_s{};
    gptr<const be<bool>> mIsUpdateTarget_s{};
    gptr<const be<bool>> mIsFollowGround_s{};
    gptr<const be<bool>> mIsRotEndFinish_s{};
    gptr<const be<bool>> mIsFinishForceStopRot_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mIsUpFollow_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkTurn, mRotSpd_s, 0x10);
        BOTW_CHECK_OFFSET(ForkTurn, mFinRotate_s, 0x14);
        BOTW_CHECK_OFFSET(ForkTurn, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(ForkTurn, mBaseRotRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkTurn, mRotAccRatio_s, 0x20);
        BOTW_CHECK_OFFSET(ForkTurn, mRotAccMaxSpeedRatio_s, 0x24);
        BOTW_CHECK_OFFSET(ForkTurn, mIsUpdateTarget_s, 0x28);
        BOTW_CHECK_OFFSET(ForkTurn, mIsFollowGround_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkTurn, mIsRotEndFinish_s, 0x30);
        BOTW_CHECK_OFFSET(ForkTurn, mIsFinishForceStopRot_s, 0x34);
        BOTW_CHECK_OFFSET(ForkTurn, mIsChangeable_s, 0x38);
        BOTW_CHECK_OFFSET(ForkTurn, mIsUpFollow_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(ForkTurn, 0x40);

} // namespace uking::action
