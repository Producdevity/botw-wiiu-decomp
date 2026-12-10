// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormDamageJumpReaction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mTargetSandOffset_s{};
    gptr<const be<f32>> mSandOffsetSpeed_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mReduceGravityRate_s{};
    gptr<const be<f32>> mReduceRotRate_s{};
    gptr<const be<bool>> mWaitASFinish_s{};
    gptr<const be<bool>> mWaitSandOffset_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mTargetSandOffset_s, 0x10);
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mSandOffsetSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mJumpHeight_s, 0x18);
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mReduceGravityRate_s, 0x1c);
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mReduceRotRate_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mWaitASFinish_s, 0x24);
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mWaitSandOffset_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormDamageJumpReaction, mASName_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(SandwormDamageJumpReaction, 0x34);

} // namespace uking::action
