// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelNoticeAttacked : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mRepeatMax_s{};
    gptr<const be<s32>> mRepeatResetTime_s{};
    gptr<const be<f32>> mForceReturnDistFromHomePos_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<be<s32>> mLynelNoticeAttackRepeatNum_a{};
    sead::Vector3f mStartPos{};
    be<f32> mResetTimer0{};
    be<f32> mResetTimer1{};
    be<f32> mResetTimer2{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mRepeatMax_s, 0x20);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mRepeatResetTime_s, 0x24);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mForceReturnDistFromHomePos_s, 0x28);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mLynelNoticeAttackRepeatNum_a, 0x30);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mStartPos, 0x34);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mResetTimer0, 0x40);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mResetTimer1, 0x44);
        BOTW_CHECK_OFFSET(LynelNoticeAttacked, mResetTimer2, 0x48);
    }
};
BOTW_CHECK_SIZE(LynelNoticeAttacked, 0x4c);

} // namespace uking::ai
