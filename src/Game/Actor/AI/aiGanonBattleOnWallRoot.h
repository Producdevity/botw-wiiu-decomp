// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonBattleOnWallRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<f32>> mGuardianActivateHP_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBattleOnWallRoot, mGuardianActivateHP_s, 0x20);
        BOTW_CHECK_OFFSET(GanonBattleOnWallRoot, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(GanonBattleOnWallRoot, 0x28);

} // namespace uking::ai
