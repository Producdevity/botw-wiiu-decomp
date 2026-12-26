// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ActorWaterDepthSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    bool isFailed() const;
    bool isFinished() const;
    bool isChangeable() const;
    bool isInDeepWater() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mDeepDepth_s{};
    gptr<const be<bool>> mOnEnterOnly_s{};
    gptr<const be<bool>> mForceDeepChange_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ActorWaterDepthSelect, mDeepDepth_s, 0x20);
        BOTW_CHECK_OFFSET(ActorWaterDepthSelect, mOnEnterOnly_s, 0x24);
        BOTW_CHECK_OFFSET(ActorWaterDepthSelect, mForceDeepChange_s, 0x28);
    }
};
BOTW_CHECK_SIZE(ActorWaterDepthSelect, 0x2c);

} // namespace uking::ai
