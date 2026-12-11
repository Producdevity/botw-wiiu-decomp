// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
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

void HorseRideShootingEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289d43cu, this, params);
    mField90 = 0u;
    mField80 = 0.0f;
    mField88 = 1.0f;
    mField84 = 0.0f;
    mField8c = 0u;
    mTrackTimeRandVal = randomU32(globalRandom(), static_cast<u32>(*rawPtr(mTrackTimeRand_s)));
    mSlowTimeRandVal = randomU32(globalRandom(), static_cast<u32>(*rawPtr(mSlowTimeRand_s)));
}

void HorseRideShootingEnemyBattle::leave_() { botw::abi::call<void>(0x0289d7e8u, this); }

BOTW_EXPORT(0x026c8848, &HorseRideShootingEnemyBattle::loadParams_);

BOTW_EXPORT(0x026c81e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0289d3e0u>);
BOTW_EXPORT(0x026c823c, &HorseRideShootingEnemyBattle::init_);
BOTW_EXPORT(0x026c8240, &HorseRideShootingEnemyBattle::enter_);
BOTW_EXPORT(0x026c8844, &HorseRideShootingEnemyBattle::leave_);
BOTW_EXPORT(0x026c8ab0, &aiHandlePendingChildChange);

} // namespace uking::ai
