// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ZokuchoSunazarashi : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPlayerLostDis_s{};
    gptr<const be<f32>> mLeadPlayerAngle_s{};
    gptr<const be<f32>> mMoveTargetDist_s{};
    gptr<const be<f32>> mStopMoveDist_s{};
    gptr<const be<f32>> mStayAwayDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mPlayerLostDis_s, 0x20);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mLeadPlayerAngle_s, 0x24);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mMoveTargetDist_s, 0x28);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mStopMoveDist_s, 0x2c);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mStayAwayDist_s, 0x30);
    }
};
BOTW_CHECK_SIZE(ZokuchoSunazarashi, 0x34);

} // namespace uking::ai
