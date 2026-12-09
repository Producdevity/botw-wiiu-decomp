// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FlyingEnemyDistanceKeepMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mLostDistance_s{};
    gptr<const be<f32>> mAngleRange_s{};
    gptr<const be<f32>> mSpaceDistance_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mBaseHeight_s{};
    gptr<const be<f32>> mLowHeight_s{};
    gptr<const be<f32>> mHighHeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mLostDistance_s, 0x20);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mAngleRange_s, 0x24);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mSpaceDistance_s, 0x28);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mNearDist_s, 0x2c);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mFarDist_s, 0x30);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mBaseDist_s, 0x34);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mBaseHeight_s, 0x38);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mLowHeight_s, 0x3c);
        BOTW_CHECK_OFFSET(FlyingEnemyDistanceKeepMove, mHighHeight_s, 0x40);
    }
};
BOTW_CHECK_SIZE(FlyingEnemyDistanceKeepMove, 0x44);

} // namespace uking::ai
