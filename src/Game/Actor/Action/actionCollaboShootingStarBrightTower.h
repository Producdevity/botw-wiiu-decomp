// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CollaboShootingStarBrightTower : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x04);
    u8 mEffectHandle[0x10]{};
    u8 mTowerQuery[0x04]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CollaboShootingStarBrightTower, mEffectHandle, 0x14);
        BOTW_CHECK_OFFSET(CollaboShootingStarBrightTower, mTowerQuery, 0x24);
    }
};

} // namespace uking::action
