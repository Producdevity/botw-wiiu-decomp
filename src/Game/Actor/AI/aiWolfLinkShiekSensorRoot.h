// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkShiekSensorRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    gptr<const be<f32>> mDistanceUntilUpdateTarget_s{};
    gptr<be<bool>> mUpdateTarget_d{};
    be<f32> mDistanceUntilUpdateTargetSq{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkShiekSensorRoot, mDistanceUntilUpdateTarget_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkShiekSensorRoot, mUpdateTarget_d, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkShiekSensorRoot, mDistanceUntilUpdateTargetSq, 0x28);
    }
};
BOTW_CHECK_SIZE(WolfLinkShiekSensorRoot, 0x2c);

} // namespace uking::ai
