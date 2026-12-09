// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterExplodeBulletMove.h"

namespace uking::action {

void RemainsWaterExplodeBulletMove::loadParams_() {
    botw::abi::call<void>(0x0237b144u,
                          this); // uking::action::RemainsWaterBulletAction::loadParams_
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mCloseRadius_s, "CloseRadius");
    getStaticParam(&mChaseAngleMulRate_s, "ChaseAngleMulRate");
    getStaticParam(&mFarRadius_s, "FarRadius");
    getStaticParam(&mChaseRotSpdRate_s, "ChaseRotSpdRate");
    getStaticParam(&mChaseSpdRate_s, "ChaseSpdRate");
    getMapUnitParam(&mRemainsWaterBulletAngle_m, "RemainsWaterBulletAngle");
    getMapUnitParam(&mRemainsWaterBulletOffset_m, "RemainsWaterBulletOffset");
}

BOTW_EXPORT(0x02382028, &RemainsWaterExplodeBulletMove::loadParams_);

} // namespace uking::action
