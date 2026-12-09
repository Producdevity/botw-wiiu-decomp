// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonBattleOnFloorRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFarAttackDist_s{};
    gptr<be<bool>> mIsNoWait_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBattleOnFloorRoot, mFarAttackDist_s, 0x20);
        BOTW_CHECK_OFFSET(GanonBattleOnFloorRoot, mIsNoWait_d, 0x24);
        BOTW_CHECK_OFFSET(GanonBattleOnFloorRoot, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(GanonBattleOnFloorRoot, 0x2c);

} // namespace uking::ai
