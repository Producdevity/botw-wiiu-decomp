// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TargetCircleSwim : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4c);
    gptr<const be<f32>> mFloatDepth_s{};
    gptr<const be<f32>> mFloatRadius_s{};
    gptr<const be<f32>> mFloatCycleTime_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mChangeDepthSpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetCircleSwim, mFloatDepth_s, 0x5c);
        BOTW_CHECK_OFFSET(TargetCircleSwim, mFloatRadius_s, 0x60);
        BOTW_CHECK_OFFSET(TargetCircleSwim, mFloatCycleTime_s, 0x64);
        BOTW_CHECK_OFFSET(TargetCircleSwim, mInWaterDepth_s, 0x68);
        BOTW_CHECK_OFFSET(TargetCircleSwim, mChangeDepthSpeed_s, 0x6c);
    }
};
BOTW_CHECK_SIZE(TargetCircleSwim, 0x70);

} // namespace uking::action
