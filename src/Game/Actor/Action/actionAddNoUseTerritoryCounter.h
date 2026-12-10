// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AddNoUseTerritoryCounter : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mCounter_s{};
    gptr<const be<f32>> mCamDist_s{};
    gptr<const be<f32>> mTerritoryArea_m{};
    gptr<be<bool>> mIsUseTerritory_a{};
    u8 mTimerObj[0x08]{};
    be<f32> mTimerValue{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mCounter_s, 0x10);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mCamDist_s, 0x14);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mTerritoryArea_m, 0x18);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mIsUseTerritory_a, 0x1c);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mTimerObj, 0x20);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mTimerValue, 0x28);
    }
};
BOTW_CHECK_SIZE(AddNoUseTerritoryCounter, 0x2c);

} // namespace uking::action
