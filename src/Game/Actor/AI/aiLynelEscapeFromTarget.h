// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelEscapeFromTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mKeepTime_s{};
    gptr<const be<f32>> mSpaceDistMin_s{};
    gptr<const be<f32>> mSpaceDist_s{};
    gptr<const be<f32>> mMoveDistMin_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mTimer34{};
    be<s32> mTimerMin38{};
    be<s32> mTimerMax3C{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mKeepTime_s, 0x20);
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mSpaceDistMin_s, 0x24);
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mSpaceDist_s, 0x28);
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mMoveDistMin_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mTimer34, 0x34);
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mTimerMin38, 0x38);
        BOTW_CHECK_OFFSET(LynelEscapeFromTarget, mTimerMax3C, 0x3c);
    }
};
BOTW_CHECK_SIZE(LynelEscapeFromTarget, 0x40);

} // namespace uking::ai
