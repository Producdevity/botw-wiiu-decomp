#include "Game/Actor/AI/aiHorseRideShooterFindPlayer.h"

namespace uking::ai {

bool HorseRideShooterFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028a68a4u, this, heap);
}

void HorseRideShooterFindPlayer::leave_() { botw::abi::call<void>(0x028a68b0u, this); }

void HorseRideShooterFindPlayer::loadParams_() { botw::abi::call<void>(0x028a68b4u, this); }

BOTW_EXPORT(0x026c7d10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028a6850u>);
BOTW_EXPORT(0x026c7d64, &HorseRideShooterFindPlayer::init_);
BOTW_EXPORT(0x026c7d70, &HorseRideShooterFindPlayer::leave_);
BOTW_EXPORT(0x026c7f28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c7f64, &aiPostLeave);

BOTW_EXPORT(0x026c7d74, &HorseRideShooterFindPlayer::loadParams_);

} // namespace uking::ai
