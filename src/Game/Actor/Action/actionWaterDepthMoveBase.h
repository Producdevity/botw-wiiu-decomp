// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterDepthMoveBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    gptr<const be<f32>> mAccRatio_s{};
    gptr<const be<f32>> mWaterFloatRadius_s{};
    gptr<const be<f32>> mWaterFloatCycleTime_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterDepthMoveBase, mInWaterDepth_s, 0x10);
        BOTW_CHECK_OFFSET(WaterDepthMoveBase, mPosReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(WaterDepthMoveBase, mRotReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(WaterDepthMoveBase, mAccRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(WaterDepthMoveBase, mWaterFloatRadius_s, 0x20);
        BOTW_CHECK_OFFSET(WaterDepthMoveBase, mWaterFloatCycleTime_s, 0x24);
        BOTW_CHECK_OFFSET(WaterDepthMoveBase, mASName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(WaterDepthMoveBase, 0x30);

} // namespace uking::action
