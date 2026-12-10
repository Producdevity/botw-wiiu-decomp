// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkFlyToTargetDirect : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x10]{};
    gptr<const be<f32>> mFinRadius_s{};
    gptr<const be<f32>> mMoveSpd_s{};
    gptr<const be<bool>> mOnEndForceStop_s{};
    gptr<const be<bool>> mOnGround_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkFlyToTargetDirect, mFinRadius_s, 0x20);
        BOTW_CHECK_OFFSET(ForkFlyToTargetDirect, mMoveSpd_s, 0x24);
        BOTW_CHECK_OFFSET(ForkFlyToTargetDirect, mOnEndForceStop_s, 0x28);
        BOTW_CHECK_OFFSET(ForkFlyToTargetDirect, mOnGround_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkFlyToTargetDirect, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(ForkFlyToTargetDirect, 0x34);

} // namespace uking::action
