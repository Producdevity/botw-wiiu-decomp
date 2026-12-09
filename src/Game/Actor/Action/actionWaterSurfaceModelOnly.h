// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterSurfaceModelOnly : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mFlowSpeedFactor_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterSurfaceModelOnly, mFlowSpeedFactor_m, 0x10);
    }
};
BOTW_CHECK_SIZE(WaterSurfaceModelOnly, 0x14);

} // namespace uking::action
