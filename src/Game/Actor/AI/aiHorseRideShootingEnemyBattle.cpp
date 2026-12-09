// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideShootingEnemyBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void HorseRideShootingEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x0289d7ecu, this); // uking::ai::ShootingEnemyBattle::loadParams_
    getStaticParam(&mTrackTime_s, "TrackTime");
    getStaticParam(&mTrackTimeRand_s, "TrackTimeRand");
    getStaticParam(&mSlowTime_s, "SlowTime");
    getStaticParam(&mSlowTimeRand_s, "SlowTimeRand");
}

bool HorseRideShootingEnemyBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0289d434u, this, heap);
}

void HorseRideShootingEnemyBattle::leave_() { botw::abi::call<void>(0x0289d7e8u, this); }

BOTW_EXPORT(0x026c8848, &HorseRideShootingEnemyBattle::loadParams_);

BOTW_EXPORT(0x026c81e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0289d3e0u>);
BOTW_EXPORT(0x026c823c, &HorseRideShootingEnemyBattle::init_);
BOTW_EXPORT(0x026c8844, &HorseRideShootingEnemyBattle::leave_);
BOTW_EXPORT(0x026c8ab0, &aiHandlePendingChildChange);

} // namespace uking::ai
