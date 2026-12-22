// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordMove : public ksys::act::ai::Action {
  public:
    static SiteBossSwordMove* construct(SiteBossSwordMove* self, const InitArg* arg);
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAfterImage0AppearFrame_s{};
    gptr<const be<f32>> mAfterImage1AppearFrame_s{};
    gptr<const be<f32>> mAppearFrame_s{};
    gptr<be<f32>> mCurrentFrame_d{};
    gptr<be<bool>> mIsCloseMove_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveDstPos_d{};
    gptr<sead::Vector3f> mAfterImage0Pos_d{};
    gptr<sead::Vector3f> mAfterImage1Pos_d{};
    be<s32> mDelayFrames{};
    be<f32> mTimer0Current{};
    be<f32> mTimer0Duration{};
    be<f32> mTimer0Rate{};
    be<f32> mTimer1Current{};
    be<f32> mTimer1Duration{};
    be<f32> mTimer1Rate{};
    be<f32> mTimer2Current{};
    be<f32> mTimer2Duration{};
    be<f32> mTimer2Rate{};
    be<u8> mEffectFlags{};
    u8 mPad5d[3]{};
    sead::Vector3f mStartPos{};
    be<f32> mTurnMtx[3][3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mAfterImage0AppearFrame_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mAfterImage1AppearFrame_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mAppearFrame_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mCurrentFrame_d, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mIsCloseMove_d, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mMoveDstPos_d, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mAfterImage0Pos_d, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mAfterImage1Pos_d, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mDelayFrames, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mTimer0Current, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mTimer1Current, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mTimer2Current, 0x50);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mEffectFlags, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mStartPos, 0x60);
        BOTW_CHECK_OFFSET(SiteBossSwordMove, mTurnMtx, 0x6c);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordMove, 0x90);

} // namespace uking::action
