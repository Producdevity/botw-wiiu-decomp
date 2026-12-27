// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FishSafeReturn : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mDivePercent_s{};
    gptr<const be<f32>> mAllowReturnThreatDist_s{};
    gptr<be<bool>> mIsEscape_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    sead::Vector3f mReturnPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FishSafeReturn, mInWaterDepth_s, 0x20);
        BOTW_CHECK_OFFSET(FishSafeReturn, mDivePercent_s, 0x24);
        BOTW_CHECK_OFFSET(FishSafeReturn, mAllowReturnThreatDist_s, 0x28);
        BOTW_CHECK_OFFSET(FishSafeReturn, mIsEscape_d, 0x2c);
        BOTW_CHECK_OFFSET(FishSafeReturn, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(FishSafeReturn, mReturnPos, 0x34);
    }
};
BOTW_CHECK_SIZE(FishSafeReturn, 0x40);

} // namespace uking::ai
