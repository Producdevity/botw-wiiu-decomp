// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AddNoUseTerritoryCounter : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mCounter_s{};
    gptr<const be<f32>> mCamDist_s{};
    gptr<const be<f32>> mTerritoryArea_m{};
    gptr<be<bool>> mIsUseTerritory_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mCounter_s, 0x10);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mCamDist_s, 0x14);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mTerritoryArea_m, 0x18);
        BOTW_CHECK_OFFSET(AddNoUseTerritoryCounter, mIsUseTerritory_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(AddNoUseTerritoryCounter, 0x20);

} // namespace uking::action
