// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimTimingAttackMove : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<bool>> mIsRound_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mRigidBodyName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mJumpHeight_s, 0x10);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mMaxSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mIsRound_s, 0x18);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mRigidBodyName_s, 0x24);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(AnimTimingAttackMove, 0x30);

} // namespace uking::action
