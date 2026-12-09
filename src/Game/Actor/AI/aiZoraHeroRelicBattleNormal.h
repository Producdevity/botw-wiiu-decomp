// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ZoraHeroRelicBattleNormal : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<f32>> mWarpDistanceXZ_s{};
    gptr<const be<f32>> mNearPlayerDistanceXZ_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ZoraHeroRelicBattleNormal, mWarpDistanceXZ_s, 0x70);
        BOTW_CHECK_OFFSET(ZoraHeroRelicBattleNormal, mNearPlayerDistanceXZ_s, 0x74);
    }
};
BOTW_CHECK_SIZE(ZoraHeroRelicBattleNormal, 0x78);

} // namespace uking::ai
