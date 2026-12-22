// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackStepToTargetPos : public ksys::act::ai::Action {
  public:
    static BackStepToTargetPos* construct(BackStepToTargetPos* self, const InitArg* arg);
    static void destroy(BackStepToTargetPos* self, u32 flags);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x74]{};
    gptr<const be<bool>> mIsJumpHeightFromHigherPos_s{};
    sead::SafeString mStartAS_s{};
    sead::SafeString mLoopAS_s{};
    sead::SafeString mPreLandAS_s{};
    sead::SafeString mEndAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackStepToTargetPos, mIsJumpHeightFromHigherPos_s, 0x84);
        BOTW_CHECK_OFFSET(BackStepToTargetPos, mStartAS_s, 0x88);
        BOTW_CHECK_OFFSET(BackStepToTargetPos, mLoopAS_s, 0x90);
        BOTW_CHECK_OFFSET(BackStepToTargetPos, mPreLandAS_s, 0x98);
        BOTW_CHECK_OFFSET(BackStepToTargetPos, mEndAS_s, 0xa0);
    }
};
BOTW_CHECK_SIZE(BackStepToTargetPos, 0xa8);

} // namespace uking::action
