// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MotorcycleDisappear : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mModelWarpEffectFrames_s{};
    sead::SafeString mDisappearEffectName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MotorcycleDisappear, mModelWarpEffectFrames_s, 0x10);
        BOTW_CHECK_OFFSET(MotorcycleDisappear, mDisappearEffectName_d, 0x14);
    }
};
BOTW_CHECK_SIZE(MotorcycleDisappear, 0x1c);

} // namespace uking::action
