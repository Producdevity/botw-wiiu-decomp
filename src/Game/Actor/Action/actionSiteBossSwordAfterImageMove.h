// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordAfterImageMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveFrame_s{};
    gptr<const be<s32>> mPatternID_m{};
    gptr<void> mSiteBossSwordAfterImageUnit_a{};
    be<f32> mRemainFrame{};
    be<f32> mTotalFrame{};
    be<f32> mElapsedFrame{};
    be<f32> mStartPosX{};
    be<f32> mStartPosY{};
    be<f32> mStartPosZ{};
    BOTW_PAD(0x34, 0x0c);
    be<u8> mFlag40{};
    be<u8> mFlag41{};
    be<u8> mFlag42{};
    BOTW_PAD(0x43, 0x01);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mMoveFrame_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mPatternID_m, 0x14);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mSiteBossSwordAfterImageUnit_a, 0x18);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mRemainFrame, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mTotalFrame, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mElapsedFrame, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mStartPosX, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mStartPosY, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mStartPosZ, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mFlag40, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mFlag41, 0x41);
        BOTW_CHECK_OFFSET(SiteBossSwordAfterImageMove, mFlag42, 0x42);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordAfterImageMove, 0x44);

} // namespace uking::action
