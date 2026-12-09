// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyHideGrass : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mSightRatio_s{};
    gptr<const be<f32>> mHearingRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyHideGrass, mSightRatio_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyHideGrass, mHearingRatio_s, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyHideGrass, 0x28);

} // namespace uking::ai
