// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterFloatBase : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mFloatDepth_s{};
    gptr<const be<f32>> mFloatRadius_s{};
    gptr<const be<f32>> mFloatCycleTime_s{};
    gptr<const be<f32>> mChangeDepthSpeed_s{};
    gptr<const be<bool>> mIsCheckWaterFall_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterFloatBase, mInWaterDepth_s, 0x10);
        BOTW_CHECK_OFFSET(WaterFloatBase, mFloatDepth_s, 0x14);
        BOTW_CHECK_OFFSET(WaterFloatBase, mFloatRadius_s, 0x18);
        BOTW_CHECK_OFFSET(WaterFloatBase, mFloatCycleTime_s, 0x1c);
        BOTW_CHECK_OFFSET(WaterFloatBase, mChangeDepthSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(WaterFloatBase, mIsCheckWaterFall_s, 0x24);
    }
};
BOTW_CHECK_SIZE(WaterFloatBase, 0x28);

} // namespace uking::action
