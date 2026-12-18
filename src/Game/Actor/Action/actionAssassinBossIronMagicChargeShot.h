// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AssassinBossIronMagicChargeShot : public ksys::act::ai::Action {
  public:
    static void destroy(AssassinBossIronMagicChargeShot* self, u32 flags);

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<s32>> mAttackType_s{};
    gptr<const be<f32>> mLevel2AttackLifeRatio_s{};
    sead::SafeString mIronBallPartsName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossIronMagicChargeShot, mIronBallNum_s, 0x10);
        BOTW_CHECK_OFFSET(AssassinBossIronMagicChargeShot, mAttackType_s, 0x14);
        BOTW_CHECK_OFFSET(AssassinBossIronMagicChargeShot, mLevel2AttackLifeRatio_s, 0x18);
        BOTW_CHECK_OFFSET(AssassinBossIronMagicChargeShot, mIronBallPartsName_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(AssassinBossIronMagicChargeShot, 0x24);

} // namespace uking::action
