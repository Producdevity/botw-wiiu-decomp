// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IgnitedThrown : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mReactionLevel_s{};
    gptr<const be<f32>> mDamageScale_s{};
    gptr<const be<f32>> mFinishWaterDepth_s{};
    gptr<const be<bool>> mIsScaling_s{};
    gptr<const be<bool>> mIsFinishedByOneHit_s{};
    gptr<const be<bool>> mIsFadeIn_s{};
    gptr<const be<bool>> mIsAbleGuard_s{};
    gptr<const be<bool>> mIsForceOnly_s{};
    sead::SafeString mAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IgnitedThrown, mReactionLevel_s, 0x10);
        BOTW_CHECK_OFFSET(IgnitedThrown, mDamageScale_s, 0x14);
        BOTW_CHECK_OFFSET(IgnitedThrown, mFinishWaterDepth_s, 0x18);
        BOTW_CHECK_OFFSET(IgnitedThrown, mIsScaling_s, 0x1c);
        BOTW_CHECK_OFFSET(IgnitedThrown, mIsFinishedByOneHit_s, 0x20);
        BOTW_CHECK_OFFSET(IgnitedThrown, mIsFadeIn_s, 0x24);
        BOTW_CHECK_OFFSET(IgnitedThrown, mIsAbleGuard_s, 0x28);
        BOTW_CHECK_OFFSET(IgnitedThrown, mIsForceOnly_s, 0x2c);
        BOTW_CHECK_OFFSET(IgnitedThrown, mAS_s, 0x30);
    }
};
BOTW_CHECK_SIZE(IgnitedThrown, 0x38);

} // namespace uking::action
