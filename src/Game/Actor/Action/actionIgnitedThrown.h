// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IgnitedThrown : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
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
    u8 mFlag38{};
    u8 mFlag39{};
    u8 mFlag3a{};
    BOTW_PAD(0x3b, 0x01);
    be<f32> mTimer{};
    be<f32> mMaxTimer{};
    be<f32> mField44{};
    BOTW_PAD(0x48, 0x08);
    sead::Vector3f mVec50{};
    u8 mFlag5c{};
    u8 mFlag5d{};
    u8 mFlag5e{};
    BOTW_PAD(0x5f, 0x01);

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
        BOTW_CHECK_OFFSET(IgnitedThrown, mFlag38, 0x38);
        BOTW_CHECK_OFFSET(IgnitedThrown, mFlag39, 0x39);
        BOTW_CHECK_OFFSET(IgnitedThrown, mFlag3a, 0x3a);
        BOTW_CHECK_OFFSET(IgnitedThrown, mTimer, 0x3c);
        BOTW_CHECK_OFFSET(IgnitedThrown, mMaxTimer, 0x40);
        BOTW_CHECK_OFFSET(IgnitedThrown, mField44, 0x44);
        BOTW_CHECK_OFFSET(IgnitedThrown, mVec50, 0x50);
        BOTW_CHECK_OFFSET(IgnitedThrown, mFlag5c, 0x5c);
        BOTW_CHECK_OFFSET(IgnitedThrown, mFlag5d, 0x5d);
        BOTW_CHECK_OFFSET(IgnitedThrown, mFlag5e, 0x5e);
    }
};
BOTW_CHECK_SIZE(IgnitedThrown, 0x60);

} // namespace uking::action
