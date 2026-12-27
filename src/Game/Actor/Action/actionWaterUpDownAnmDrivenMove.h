// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterUpDownAnmDrivenMove : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mTargetDepth_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterUpDownAnmDrivenMove, mInWaterDepth_s, 0x10);
        BOTW_CHECK_OFFSET(WaterUpDownAnmDrivenMove, mTargetDepth_s, 0x14);
        BOTW_CHECK_OFFSET(WaterUpDownAnmDrivenMove, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(WaterUpDownAnmDrivenMove, mRotReduceRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(WaterUpDownAnmDrivenMove, mASName_s, 0x20);
    }
};
BOTW_CHECK_SIZE(WaterUpDownAnmDrivenMove, 0x28);

} // namespace uking::action
