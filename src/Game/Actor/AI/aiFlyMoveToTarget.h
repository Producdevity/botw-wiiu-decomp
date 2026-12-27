// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FlyMoveToTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mMoveFailCount_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mOffsetHeight_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mStatePad0[0x8]{};
    be<s32> mFailCounter{};
    be<s32> mRetryCounter{};
    u8 mStatePad1[0x24]{};
    sead::Vector3f mGoalPos{};
    be<bool> mHasArrived{};
    u8 mAlignPad[0x3]{};
    be<f32> mMoveTimer{};
    be<f32> mStuckTimer{};
    be<f32> mSpeedScale{};
    be<s32> mMoveState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mMoveFailCount_s, 0x20);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mFarDist_s, 0x24);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mOutDist_s, 0x28);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mOffsetHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mFailCounter, 0x3c);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mRetryCounter, 0x40);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mGoalPos, 0x68);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mHasArrived, 0x74);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mMoveTimer, 0x78);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mStuckTimer, 0x7c);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mSpeedScale, 0x80);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mMoveState, 0x84);
    }
};
BOTW_CHECK_SIZE(FlyMoveToTarget, 0x88);

} // namespace uking::ai
