// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletWait.h"

namespace uking::action {

void RemainsWaterBulletWait::loadParams_() {
    botw::abi::call<void>(0x0237b144u,
                          this); // uking::action::RemainsWaterBulletAction::loadParams_
    getStaticParam(&mMaxChaseAngle_s, "MaxChaseAngle");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mChaseRate_s, "ChaseRate");
    getMapUnitParam(&mRemainsWaterBulletAngle_m, "RemainsWaterBulletAngle");
    getMapUnitParam(&mRemainsWaterBulletOffset_m, "RemainsWaterBulletOffset");
}

BOTW_EXPORT(0x0237de70, &RemainsWaterBulletWait::loadParams_);

} // namespace uking::action
