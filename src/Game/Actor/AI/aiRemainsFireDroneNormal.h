// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsFireDroneNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<f32>> mLightLengthOffset_s{};
    gptr<const be<bool>> mAdjustRadius_s{};
    gptr<const be<s32>> mSearchLightType_m{};
    gptr<const be<f32>> mLightLength_m{};
    gptr<const be<f32>> mLightRadius_m{};
    gptr<be<f32>> mTargetSpeed_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightLengthOffset_s, 0x6c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mAdjustRadius_s, 0x70);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mSearchLightType_m, 0x74);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightLength_m, 0x78);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightRadius_m, 0x7c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mTargetSpeed_a, 0x80);
    }
};
BOTW_CHECK_SIZE(RemainsFireDroneNormal, 0x84);

} // namespace uking::ai
