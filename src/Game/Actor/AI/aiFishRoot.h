// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FishRoot : public ksys::act::ai::Ai {
  public:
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
    }
};
BOTW_CHECK_SIZE(FishRoot, 0xcc);

} // namespace uking::ai
