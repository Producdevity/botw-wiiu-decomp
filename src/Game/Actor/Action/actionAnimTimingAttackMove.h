// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimTimingAttackMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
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
    BOTW_PAD(0x30, 0x10);
    be<u8> mFlag40{};
    be<u8> mFlag41{};
    be<u8> mFlag42{};
    BOTW_PAD(0x43, 0x01);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mJumpHeight_s, 0x10);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mMaxSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mIsRound_s, 0x18);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mRigidBodyName_s, 0x24);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mFlag40, 0x40);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mFlag41, 0x41);
        BOTW_CHECK_OFFSET(AnimTimingAttackMove, mFlag42, 0x42);
    }
};
BOTW_CHECK_SIZE(AnimTimingAttackMove, 0x44);

} // namespace uking::action
