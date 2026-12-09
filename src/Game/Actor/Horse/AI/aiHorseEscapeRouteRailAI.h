// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseEscapeRouteRailAI : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    gptr<const be<s32>> mCount_s{};
    gptr<const be<f32>> mUpdatePosDistance_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseEscapeRouteRailAI, mCount_s, 0x20);
        BOTW_CHECK_OFFSET(HorseEscapeRouteRailAI, mUpdatePosDistance_s, 0x24);
        BOTW_CHECK_OFFSET(HorseEscapeRouteRailAI, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(HorseEscapeRouteRailAI, 0x2c);

} // namespace uking::ai
