// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseSwimAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mLandSearchRadius_s{};
    gptr<const be<f32>> mLandSearchNormalCos_s{};
    gptr<const be<f32>> mLandSearchMinArea_s{};
    gptr<const be<f32>> mLandSearchIntervalFrames_s{};
    gptr<const be<f32>> mResolvePenetrationRadiusScale_s{};
    gptr<const be<f32>> mResolvePenetrationSearchRadius_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchRadius_s, 0x10);
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchNormalCos_s, 0x14);
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchMinArea_s, 0x18);
        BOTW_CHECK_OFFSET(HorseSwimAction, mLandSearchIntervalFrames_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseSwimAction, mResolvePenetrationRadiusScale_s, 0x20);
        BOTW_CHECK_OFFSET(HorseSwimAction, mResolvePenetrationSearchRadius_s, 0x24);
    }
};
BOTW_CHECK_SIZE(HorseSwimAction, 0x28);

} // namespace uking::action
