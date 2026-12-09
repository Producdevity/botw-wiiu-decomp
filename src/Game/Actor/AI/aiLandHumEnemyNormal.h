// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LandHumEnemyNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<f32>> mTerrorIgnoreDist_s{};
    gptr<const be<f32>> mExplosivesSearchDist_s{};
    gptr<const be<f32>> mExplosivesSearchSpeed_s{};
    gptr<const be<f32>> mExplosivesSearchAng_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandHumEnemyNormal, mTerrorIgnoreDist_s, 0x2a4);
        BOTW_CHECK_OFFSET(LandHumEnemyNormal, mExplosivesSearchDist_s, 0x2a8);
        BOTW_CHECK_OFFSET(LandHumEnemyNormal, mExplosivesSearchSpeed_s, 0x2ac);
        BOTW_CHECK_OFFSET(LandHumEnemyNormal, mExplosivesSearchAng_s, 0x2b0);
    }
};
BOTW_CHECK_SIZE(LandHumEnemyNormal, 0x2b4);

} // namespace uking::ai
