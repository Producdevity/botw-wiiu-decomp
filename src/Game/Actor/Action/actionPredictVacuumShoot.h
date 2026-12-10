// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PredictVacuumShoot : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mAngReduceRatio_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<bool>> mIsReuseBullet_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PredictVacuumShoot, mPosReduceRatio_s, 0x10);
        BOTW_CHECK_OFFSET(PredictVacuumShoot, mAngReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(PredictVacuumShoot, mRotSpd_s, 0x18);
        BOTW_CHECK_OFFSET(PredictVacuumShoot, mIsReuseBullet_s, 0x1c);
        BOTW_CHECK_OFFSET(PredictVacuumShoot, mASName_s, 0x20);
    }
};
BOTW_CHECK_SIZE(PredictVacuumShoot, 0x28);

} // namespace uking::action
