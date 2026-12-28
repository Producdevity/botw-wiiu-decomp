// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSwordApproachRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mKeepDistance_s{};
    gptr<const be<f32>> mMoveWidth_s{};
    gptr<const be<f32>> mBaseOffsetY_s{};
    gptr<const be<f32>> mPredictMoveFrame_s{};
    gptr<const be<bool>> mIsCloseMove_s{};
    gptr<const be<bool>> mIsPlayRunStartAS_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mOldTargetPos_d{};
    sead::Vector3f mVec40{};
    be<u32> mField4c{};
    be<f32> mTimer50{};
    u8 mFlag54{};
    u8 mPad55[3]{};
    std::array<sead::Vector3f, 4> mPoints58{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mKeepDistance_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mMoveWidth_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mBaseOffsetY_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mPredictMoveFrame_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mIsCloseMove_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mIsPlayRunStartAS_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mTargetPos_d, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mOldTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mVec40, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mField4c, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mTimer50, 0x50);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mFlag54, 0x54);
        BOTW_CHECK_OFFSET(SiteBossSwordApproachRoot, mPoints58, 0x58);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordApproachRoot, 0x88);

} // namespace uking::ai
