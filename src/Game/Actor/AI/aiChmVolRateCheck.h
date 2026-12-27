// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ChmVolRateCheck : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mVolTh_s{};
    gptr<const be<f32>> mDebugScale_s{};
    gptr<const be<bool>> mDebugDraw_s{};
    gptr<const be<bool>> mIsInvalidBreakJudge_s{};
    gptr<const be<s32>> mFreezeTarget_m{};
    gptr<const be<f32>> mIceBreakScale_m{};
    sead::Vector3f mTargetMin{};
    sead::Vector3f mTargetMax{};
    be<u32> mMode{};
    sead::Vector3f mCorners[8]{};
    sead::Vector3f mActorMin{};
    sead::Vector3f mActorMax{};
    be<f32> mTargetVolume{};
    be<f32> mActorVolume{};
    u8 mHasTarget{};
    BOTW_PAD(0xd5, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mVolTh_s, 0x20);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mDebugScale_s, 0x24);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mDebugDraw_s, 0x28);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mIsInvalidBreakJudge_s, 0x2c);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mFreezeTarget_m, 0x30);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mIceBreakScale_m, 0x34);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mTargetMin, 0x38);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mTargetMax, 0x44);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mMode, 0x50);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mCorners, 0x54);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mActorMin, 0xb4);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mActorMax, 0xc0);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mTargetVolume, 0xcc);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mActorVolume, 0xd0);
        BOTW_CHECK_OFFSET(ChmVolRateCheck, mHasTarget, 0xd4);
    }
};
BOTW_CHECK_SIZE(ChmVolRateCheck, 0xd8);

} // namespace uking::ai
