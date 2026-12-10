// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASHoldLinearMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mRotRestRatio_s{};
    gptr<const be<f32>> mPosRestRatio_s{};
    gptr<const be<bool>> mGravityTransReduce_s{};
    gptr<const sead::Vector3f> mMoveDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASHoldLinearMove, mMoveSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASHoldLinearMove, mRotRestRatio_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASHoldLinearMove, mPosRestRatio_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASHoldLinearMove, mGravityTransReduce_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkASHoldLinearMove, mMoveDir_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkASHoldLinearMove, 0x24);

} // namespace uking::action
