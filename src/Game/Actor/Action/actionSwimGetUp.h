// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwimGetUp : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xf0]{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mFloatDepth_s{};
    gptr<const be<f32>> mFloatRadius_s{};
    gptr<const be<f32>> mFloatCycleTime_s{};
    gptr<const be<f32>> mChangeDepthSpeed_s{};
    gptr<const be<f32>> mUnderWaterDepth_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwimGetUp, mInWaterDepth_s, 0x100);
        BOTW_CHECK_OFFSET(SwimGetUp, mFloatDepth_s, 0x104);
        BOTW_CHECK_OFFSET(SwimGetUp, mFloatRadius_s, 0x108);
        BOTW_CHECK_OFFSET(SwimGetUp, mFloatCycleTime_s, 0x10c);
        BOTW_CHECK_OFFSET(SwimGetUp, mChangeDepthSpeed_s, 0x110);
        BOTW_CHECK_OFFSET(SwimGetUp, mUnderWaterDepth_s, 0x114);
    }
};
BOTW_CHECK_SIZE(SwimGetUp, 0x118);

} // namespace uking::action
