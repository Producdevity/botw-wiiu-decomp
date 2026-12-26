// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkDrownTimer : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<ksys::act::Actor> mTimerActor{};
    be<f32> mTimerRemaining{};
    be<u32> mTimerMin{};
    be<u32> mTimerMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkDrownTimer, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(ForkDrownTimer, mInWaterDepth_s, 0x14);
        BOTW_CHECK_OFFSET(ForkDrownTimer, mTimerActor, 0x18);
        BOTW_CHECK_OFFSET(ForkDrownTimer, mTimerRemaining, 0x1c);
        BOTW_CHECK_OFFSET(ForkDrownTimer, mTimerMin, 0x20);
        BOTW_CHECK_OFFSET(ForkDrownTimer, mTimerMax, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkDrownTimer, 0x28);

} // namespace uking::action
