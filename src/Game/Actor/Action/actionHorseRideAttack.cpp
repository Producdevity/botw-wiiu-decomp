// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideAttack.h"

namespace uking::action {

bool HorseRideAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489518u, 0x1048951cu, 0x1006d854u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006d844u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006d834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006d824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006d814u>>(type);
}

bool HorseRideAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022989d0u, this, heap);
}

void HorseRideAttack::loadParams_() {
    botw::abi::call<void>(0x02298ab4u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

BOTW_EXPORT(0x022964a0, &HorseRideAttack::loadParams_);
BOTW_EXPORT(0x022961dc, &HorseRideAttack::init_);
BOTW_EXPORT(0x02296188, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0229897cu>);
BOTW_EXPORT(0x02296650, &HorseRideAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
