// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterExplode : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mSpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterExplode, mRadius_s, 0x10);
        BOTW_CHECK_OFFSET(WaterExplode, mSpeed_s, 0x14);
    }
};
BOTW_CHECK_SIZE(WaterExplode, 0x18);

} // namespace uking::action
