#include "Game/Actor/AI/aiHorseRideEnemyFindPlayer.h"

namespace uking::ai {

bool HorseRideEnemyFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void HorseRideEnemyFindPlayer::leave_() { botw::abi::call<void>(0x02592d54u, this); }

bool HorseRideEnemyFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c624u, 0x1048c628u, 0x101116c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x101116a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10111690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10111680u>>(type);
}

void HorseRideEnemyFindPlayer::loadParams_() { botw::abi::call<void>(0x02594ef8u, this); }

BOTW_EXPORT(0x026c5390, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026c53e4, &HorseRideEnemyFindPlayer::init_);
BOTW_EXPORT(0x026c5464, &HorseRideEnemyFindPlayer::leave_);
BOTW_EXPORT(0x026c577c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c57b8, &aiPostLeave);
BOTW_EXPORT(0x026c5830, &HorseRideEnemyFindPlayer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026c5468, &HorseRideEnemyFindPlayer::loadParams_);

} // namespace uking::ai
