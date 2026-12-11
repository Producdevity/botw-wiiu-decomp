// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CollaboShootingStarBrightTower : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::SafeString> mCollaboShootingStarId_a{};
    u8 mEffectHandle[0x10]{};
    be<u32> mTowerHash{};
    sead::SafeString mTowerName{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CollaboShootingStarBrightTower, mCollaboShootingStarId_a, 0x10);
        BOTW_CHECK_OFFSET(CollaboShootingStarBrightTower, mEffectHandle, 0x14);
        BOTW_CHECK_OFFSET(CollaboShootingStarBrightTower, mTowerHash, 0x24);
        BOTW_CHECK_OFFSET(CollaboShootingStarBrightTower, mTowerName, 0x28);
    }
};

} // namespace uking::action
