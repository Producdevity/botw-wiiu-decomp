// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ShootingEnemyFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();

  protected:
    u8 mStatePad[0xa4]{};
    gptr<const be<s32>> mReHideTime_s{};
    gptr<const be<f32>> mExplosivesAvoidDist_s{};
    gptr<const be<f32>> mExplosivesAvoidSpeed_s{};
    gptr<const be<f32>> mExplosivesAvoidAng_s{};
    gptr<const be<f32>> mHideStartDistMin_s{};
    gptr<const be<f32>> mHideStartDistMax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShootingEnemyFindPlayer, mReHideTime_s, 0xc4);
        BOTW_CHECK_OFFSET(ShootingEnemyFindPlayer, mExplosivesAvoidDist_s, 0xc8);
        BOTW_CHECK_OFFSET(ShootingEnemyFindPlayer, mExplosivesAvoidSpeed_s, 0xcc);
        BOTW_CHECK_OFFSET(ShootingEnemyFindPlayer, mExplosivesAvoidAng_s, 0xd0);
        BOTW_CHECK_OFFSET(ShootingEnemyFindPlayer, mHideStartDistMin_s, 0xd4);
        BOTW_CHECK_OFFSET(ShootingEnemyFindPlayer, mHideStartDistMax_s, 0xd8);
    }
};
BOTW_CHECK_SIZE(ShootingEnemyFindPlayer, 0xdc);

} // namespace uking::ai
