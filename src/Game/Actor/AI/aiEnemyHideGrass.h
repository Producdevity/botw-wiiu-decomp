// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyHideGrass : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mSightRatio_s{};
    gptr<const be<f32>> mHearingRatio_s{};
    be<f32> mPrevSightRatio{};
    be<f32> mPrevHearingRatio{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyHideGrass, mSightRatio_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyHideGrass, mHearingRatio_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyHideGrass, mPrevSightRatio, 0x28);
        BOTW_CHECK_OFFSET(EnemyHideGrass, mPrevHearingRatio, 0x2c);
    }
};
BOTW_CHECK_SIZE(EnemyHideGrass, 0x30);

} // namespace uking::ai
