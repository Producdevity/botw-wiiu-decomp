// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FishRoot : public ksys::act::ai::Ai {
  public:
    static FishRoot* construct(FishRoot* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x80]{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mOnGroundDepth_s{};
    gptr<const be<f32>> mNextJumpTimeBase_s{};
    gptr<const be<f32>> mNextJumpTimeRand_s{};
    gptr<const be<f32>> mAllowReturnThreatDist_s{};
    gptr<const be<f32>> mFrameUntilOutOfWater_s{};
    gptr<const be<f32>> mDistRunFromPlayerOnReturn_s{};
    gptr<const be<f32>> mIgnoreFoodBase_s{};
    gptr<const be<f32>> mIgnoreFoodRand_s{};
    gptr<const be<f32>> mIgnoreFoodAfterSuccessBase_s{};
    gptr<const be<f32>> mIgnoreFoodAfterSuccessRand_s{};
    u8 mLinkCc[0x30]{};
    sead::Vector3f mHomePos{};
    sead::Vector3f mDefaultHomePos{};
    be<f32> mField114{};
    be<f32> mField118{};
    be<f32> mField11c{};
    be<f32> mHalfHeight{};
    be<u32> mField124{};
    be<u32> mField128{};
    u8 mPad12c[0x10]{};
    be<u32> mField13c{};
    u8 mSub140[0x08]{};
    be<f32> mField148{};
    be<f32> mField14c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FishRoot, mInWaterDepth_s, 0xa0);
        BOTW_CHECK_OFFSET(FishRoot, mOnGroundDepth_s, 0xa4);
        BOTW_CHECK_OFFSET(FishRoot, mNextJumpTimeBase_s, 0xa8);
        BOTW_CHECK_OFFSET(FishRoot, mNextJumpTimeRand_s, 0xac);
        BOTW_CHECK_OFFSET(FishRoot, mAllowReturnThreatDist_s, 0xb0);
        BOTW_CHECK_OFFSET(FishRoot, mFrameUntilOutOfWater_s, 0xb4);
        BOTW_CHECK_OFFSET(FishRoot, mDistRunFromPlayerOnReturn_s, 0xb8);
        BOTW_CHECK_OFFSET(FishRoot, mIgnoreFoodBase_s, 0xbc);
        BOTW_CHECK_OFFSET(FishRoot, mIgnoreFoodRand_s, 0xc0);
        BOTW_CHECK_OFFSET(FishRoot, mIgnoreFoodAfterSuccessBase_s, 0xc4);
        BOTW_CHECK_OFFSET(FishRoot, mIgnoreFoodAfterSuccessRand_s, 0xc8);
        BOTW_CHECK_OFFSET(FishRoot, mLinkCc, 0xcc);
        BOTW_CHECK_OFFSET(FishRoot, mHomePos, 0xfc);
        BOTW_CHECK_OFFSET(FishRoot, mDefaultHomePos, 0x108);
        BOTW_CHECK_OFFSET(FishRoot, mField114, 0x114);
        BOTW_CHECK_OFFSET(FishRoot, mField118, 0x118);
        BOTW_CHECK_OFFSET(FishRoot, mHalfHeight, 0x120);
        BOTW_CHECK_OFFSET(FishRoot, mField124, 0x124);
        BOTW_CHECK_OFFSET(FishRoot, mField128, 0x128);
        BOTW_CHECK_OFFSET(FishRoot, mField13c, 0x13c);
        BOTW_CHECK_OFFSET(FishRoot, mSub140, 0x140);
        BOTW_CHECK_OFFSET(FishRoot, mField148, 0x148);
        BOTW_CHECK_OFFSET(FishRoot, mField14c, 0x14c);
    }
};
BOTW_CHECK_SIZE(FishRoot, 0x150);

} // namespace uking::ai
