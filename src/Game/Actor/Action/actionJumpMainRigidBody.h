// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class JumpMainRigidBody : public ksys::act::ai::Action {
  public:
    static void destroy(JumpMainRigidBody* self, u32 flags);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mPower_s{};
    gptr<const be<f32>> mVibrateStopCheck_s{};
    gptr<const be<f32>> mVibrateCheckFrame_s{};
    gptr<const be<f32>> mVibrateMemoryStep_s{};
    gptr<const be<bool>> mIsRotJumpDir_s{};
    sead::SafeString mPostBoundReactionKeys_s{};
    gptr<const sead::Vector3f> mJumpDir_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<void> mRefPosVibrateChecker_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mPower_s, 0x10);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mVibrateStopCheck_s, 0x14);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mVibrateCheckFrame_s, 0x18);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mVibrateMemoryStep_s, 0x1c);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mIsRotJumpDir_s, 0x20);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mPostBoundReactionKeys_s, 0x24);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mJumpDir_s, 0x2c);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(JumpMainRigidBody, mRefPosVibrateChecker_a, 0x34);
    }
};
BOTW_CHECK_SIZE(JumpMainRigidBody, 0x38);

} // namespace uking::action
