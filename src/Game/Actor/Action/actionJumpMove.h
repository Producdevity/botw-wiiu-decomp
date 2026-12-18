// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class JumpMove : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mPreJumpWait_s{};
    gptr<const be<f32>> mMaxMoveSpeed_s{};
    gptr<const be<f32>> mMinMoveSpeed_s{};
    gptr<const be<f32>> mRandAngleLimit_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    sead::SafeString mASKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(JumpMove, mPreJumpWait_s, 0x10);
        BOTW_CHECK_OFFSET(JumpMove, mMaxMoveSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(JumpMove, mMinMoveSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(JumpMove, mRandAngleLimit_s, 0x1c);
        BOTW_CHECK_OFFSET(JumpMove, mJumpHeight_s, 0x20);
        BOTW_CHECK_OFFSET(JumpMove, mASKey_s, 0x24);
    }
};
BOTW_CHECK_SIZE(JumpMove, 0x2c);

} // namespace uking::action
