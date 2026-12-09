// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSpearRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<s32>> mThrowSpearAttackPower_s{};
    gptr<const be<s32>> mThrowSpearMinDmage_s{};
    gptr<const be<s32>> mIceSplinterAttackPower_s{};
    gptr<const be<s32>> mIceSplinterMinDamage_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mThrowSpearAttackPower_s, 0x90);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mThrowSpearMinDmage_s, 0x94);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mIceSplinterAttackPower_s, 0x98);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mIceSplinterMinDamage_s, 0x9c);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearRoot, 0xa0);

} // namespace uking::ai
