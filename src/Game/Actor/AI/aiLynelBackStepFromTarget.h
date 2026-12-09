// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelBackStepFromTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mMoveDistMin_s{};
    gptr<const be<f32>> mMoveDist_s{};
    gptr<const be<f32>> mAddCheckAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelBackStepFromTarget, mMoveDistMin_s, 0x20);
        BOTW_CHECK_OFFSET(LynelBackStepFromTarget, mMoveDist_s, 0x24);
        BOTW_CHECK_OFFSET(LynelBackStepFromTarget, mAddCheckAngle_s, 0x28);
        BOTW_CHECK_OFFSET(LynelBackStepFromTarget, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(LynelBackStepFromTarget, 0x30);

} // namespace uking::ai
