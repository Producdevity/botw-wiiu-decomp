// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GelJumpBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mJumpNum_s{};
    gptr<const be<f32>> mMoveBoneRotRatio_s{};
    gptr<const be<f32>> mMoveBoneRotSpeedMin_s{};
    gptr<const be<f32>> mTurnSpeed_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GelJumpBase, mJumpNum_s, 0x10);
        BOTW_CHECK_OFFSET(GelJumpBase, mMoveBoneRotRatio_s, 0x14);
        BOTW_CHECK_OFFSET(GelJumpBase, mMoveBoneRotSpeedMin_s, 0x18);
        BOTW_CHECK_OFFSET(GelJumpBase, mTurnSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(GelJumpBase, mPosReduceRatio_s, 0x20);
        BOTW_CHECK_OFFSET(GelJumpBase, mJumpHeight_s, 0x24);
        BOTW_CHECK_OFFSET(GelJumpBase, mASName_s, 0x28);
        BOTW_CHECK_OFFSET(GelJumpBase, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(GelJumpBase, 0x34);

} // namespace uking::action
