// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StopCliffTongueAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    sead::SafeString mRigidName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x30, 0x4);
    be<u32> mState{};
    be<f32> mYaw{};
    be<f32> mPitch{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StopCliffTongueAttack, mRigidName_s, 0x24);
        BOTW_CHECK_OFFSET(StopCliffTongueAttack, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(StopCliffTongueAttack, mState, 0x34);
        BOTW_CHECK_OFFSET(StopCliffTongueAttack, mYaw, 0x38);
        BOTW_CHECK_OFFSET(StopCliffTongueAttack, mPitch, 0x3c);
    }
};
BOTW_CHECK_SIZE(StopCliffTongueAttack, 0x40);

} // namespace uking::action
