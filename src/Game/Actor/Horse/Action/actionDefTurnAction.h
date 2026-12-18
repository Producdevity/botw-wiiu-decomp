// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DefTurnAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWaitRotate_s{};
    gptr<const be<f32>> mRotateSpeed_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    sead::SafeString mASKeyName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    sead::Vector3f mCurDir{};
    sead::Vector3f mTimer{};
    be<f32> mWaitTime{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DefTurnAction, mWaitRotate_s, 0x10);
        BOTW_CHECK_OFFSET(DefTurnAction, mRotateSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(DefTurnAction, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(DefTurnAction, mASKeyName_s, 0x1c);
        BOTW_CHECK_OFFSET(DefTurnAction, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(DefTurnAction, mCurDir, 0x28);
        BOTW_CHECK_OFFSET(DefTurnAction, mTimer, 0x34);
        BOTW_CHECK_OFFSET(DefTurnAction, mWaitTime, 0x40);
    }
};
BOTW_CHECK_SIZE(DefTurnAction, 0x44);

} // namespace uking::action
